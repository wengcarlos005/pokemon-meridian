#include "global.h"
#include "difficulty.h"
#include "event_data.h"
#include "pokemon.h"
#include "regions.h"
#include "saga_progression.h"
#include "config/saga.h"
#include "constants/battle.h"
#include "constants/opponents.h"

// Level bands. See docs/saga/BALANCE.md. Adding a region = filling one line.
static const struct SagaRegionProfile sRegionProfiles[REGIONS_COUNT] =
{
    [REGION_NONE]   = {   0,  100, 63 },
    [REGION_KANTO]  = {   0,  100, 63 },
    [REGION_JOHTO]  = { 100,  200, 50 },
#if SAGA_JOHTO_PLAYABLE
    [REGION_HOENN]  = { 200,  300, 58 },
#else
    [REGION_HOENN]  = { 100,  200, 58 },
#endif
    [REGION_SINNOH] = { 300,  400, 66 },
    [REGION_UNOVA]  = { 400,  500, 59 },
    [REGION_KALOS]  = { 500,  600, 68 },
    [REGION_ALOLA]  = { 600,  700, 60 },
    [REGION_GALAR]  = { 700,  850, 65 },
    [REGION_PALDEA] = { 850, 1050, 62 },
};

// Position inside the band (in %) for a level of the original data, normalised so that
// every Champion sits at x = 63. Early levels are untouched: Kanto starts like the original.
static const u8 sCurve[][2] =
{
    {0, 0}, {20, 20}, {40, 44}, {63, 90}, {75, 97}, {100, 100},
};

const struct SagaRegionProfile *GetSagaRegionProfile(enum Region region)
{
    if (region >= REGIONS_COUNT || sRegionProfiles[region].maxLevel == 0)
        region = REGION_KANTO;
    return &sRegionProfiles[region];
}

u32 RegionScaleLevel(enum Region region, u32 dataLevel)
{
#if IS_SAGA
    const struct SagaRegionProfile *profile = GetSagaRegionProfile(region);
    u32 x = dataLevel * 63 * 16 / profile->championLevel; // Q4, so low levels do not collapse
    u32 i, level;

    for (i = 1; i < ARRAY_COUNT(sCurve) - 1 && x > sCurve[i][0] * 16; i++)
        ;
    x = min(x, 100 * 16);

    // percent * 16
    u32 pct = sCurve[i - 1][1] * 16
            + (x - sCurve[i - 1][0] * 16) * (sCurve[i][1] - sCurve[i - 1][1]) / (sCurve[i][0] - sCurve[i - 1][0]);
    level = profile->minLevel + (pct * (profile->maxLevel - profile->minLevel) + 800) / 1600;
    return max(level, MIN_LEVEL);
#else
    return dataLevel;
#endif
}

u32 GetTrainerRegion(u32 trainerId)
{
#if IS_SAGA
    if (trainerId >= HOENN_TRAINERS_START && trainerId < SAGA_TRAINERS_START)
        return REGION_HOENN;
    if (trainerId < HOENN_TRAINERS_START)
        return REGION_KANTO;
#endif
    return GetCurrentRegion(); // saga trainers fight at the level of the place they are in
}

// Average of the three strongest Pokemon: one overlevelled member does not raise everything.
u32 GetPartyReferenceLevel(void)
{
    u32 best[3] = {0, 0, 0}, count, i, j;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 level;
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_NONE || species == SPECIES_EGG)
            continue;
        level = GetMonData(mon, MON_DATA_LEVEL);
        for (j = 0; j < ARRAY_COUNT(best); j++)
        {
            if (level > best[j])
            {
                u32 temp = best[j];
                best[j] = level;
                level = temp;
            }
        }
    }
    for (count = 0; count < ARRAY_COUNT(best) && best[count] != 0; count++)
        ;
    return count == 0 ? 0 : (best[0] + best[1] + best[2]) / count;
}

u32 ScaleTrainerLevel(u32 trainerId, u32 dataLevel)
{
#if IS_SAGA
    u32 level;

#if IS_SAGA
    // The Meridian Cup is the endgame: it follows the player, 2% harder with every title.
    if (trainerId >= TRAINER_MERIDIAN_CUP_1 && trainerId <= TRAINER_MERIDIAN_CUP_3)
    {
        level = GetPartyReferenceLevel() * (100 + 2 * min(VarGet(VAR_SAGA_CUP_BEST), 10)) / 100;
        return min(max(level + trainerId - TRAINER_MERIDIAN_CUP_1, dataLevel), MAX_LEVEL);
    }
#endif
    level = RegionScaleLevel(GetTrainerRegion(trainerId), dataLevel);
    u32 partyLevel = GetPartyReferenceLevel();
    enum DifficultyLevel difficulty = GetCurrentDifficultyLevel();

    if (difficulty == DIFFICULTY_HARD)
        level += level * SAGA_HARD_LEVEL_PERCENT / 100;
    else if (difficulty == DIFFICULTY_EASY)
        level -= level * SAGA_EASY_LEVEL_PERCENT / 100;

    // Never lowers a level: being underlevelled is answered by the catch-up experience.
    if (difficulty != DIFFICULTY_EASY && partyLevel > level)
        level += min((partyLevel - level) / SAGA_ADAPTIVE_DIVISOR, level * SAGA_ADAPTIVE_CAP_PERCENT / 100);

    return max(MIN_LEVEL, min(level, MAX_LEVEL));
#else
    return dataLevel;
#endif
}

// From the second region on everybody has trained for a hundred levels: a trainer's
// Pokemon that evolves by level is met already evolved. Wild Pokemon are not affected.
enum Species GetSpeciesForScaledLevel(enum Species species, u32 level)
{
    u32 step, i;

    if (level <= 100)
        return species;
    for (step = 0; step < 2; step++)
    {
        const struct Evolution *evolutions = GetSpeciesEvolutions(species);
        enum Species next = SPECIES_NONE;

        if (evolutions == NULL)
            break;
        for (i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            if (evolutions[i].method == EVO_LEVEL && evolutions[i].params == NULL && evolutions[i].param != 0
             && IsSpeciesEnabled(evolutions[i].targetSpecies))
            {
                next = evolutions[i].targetSpecies;
                break;
            }
        }
        if (next == SPECIES_NONE)
            break;
        species = next;
    }
    return species;
}

u32 ScaleWildLevel(u32 dataLevel)
{
    return RegionScaleLevel(GetCurrentRegion(), dataLevel);
}

u32 CountBadgesInRegion(enum Region region)
{
    u32 i, count = 0;

    for (i = 0; i < NUM_BADGES; i++)
        count += FlagGetInRegion(region, FLAG_BADGE01_GET + i);
    return count;
}
