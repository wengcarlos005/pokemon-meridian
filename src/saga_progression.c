#include "global.h"
#include "difficulty.h"
#include "event_data.h"
#include "item.h"
#include "overworld.h"
#include "pokedex.h"
#include "random.h"
#include "rtc.h"
#include "string_util.h"
#include "pokemon.h"
#include "regions.h"
#include "saga_progression.h"
#include "saga_trainer_style.h"
#include "config/saga.h"
#include "constants/battle.h"
#include "constants/form_change_types.h"
#include "constants/opponents.h"
#include "constants/items.h"
#include "constants/game_stat.h"
#include "constants/weather.h"

// Level bands. See docs/saga/BALANCE.md. Adding a region = filling one line.
static const struct SagaRegionProfile sRegionProfiles[REGIONS_COUNT] =
{
    [REGION_NONE]   = {   0,  100, 63 },
    [REGION_KANTO]  = {   0,  100, 63 },
    [REGION_HOENN]  = { 100,  200, 58 },
    [REGION_JOHTO]  = { 200,  300, 50 }, // episode 1 ends here
    [REGION_SINNOH] = { 300,  400, 66 },
    [REGION_UNOVA]  = { 400,  500, 59 },
    [REGION_KALOS]  = { 500,  600, 68 },
    [REGION_ALOLA]  = { 600,  700, 60 },
    [REGION_GALAR]  = { 700,  850, 65 },
    [REGION_PALDEA] = { 850, 1050, 62 },
    [REGION_HISUI]  = { 1050, 1200, 62 }, // the same Sinnoh, long ago: the end of the journey
    [REGION_ORANGE] = {  85,  135, 58 }, // a detour for the Champion of Kanto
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
    if (level >= 25)
    {
        u32 bonus = min(SAGA_BOSS_LEVEL_PERCENT + GetSagaRegionProfile(GetTrainerRegion(trainerId))->minLevel * 3 / 200, SAGA_BOSS_LEVEL_CAP);

        level += level * bonus * Saga_GetTrainerStanding(trainerId) / 200;
    }
    u32 partyLevel = GetPartyReferenceLevel();
    enum DifficultyLevel difficulty = GetCurrentDifficultyLevel();

    if (difficulty == DIFFICULTY_HARD)
        level += level * SAGA_HARD_LEVEL_PERCENT / 100;
    else if (difficulty == DIFFICULTY_EASY)
        level -= level * SAGA_EASY_LEVEL_PERCENT / 100;

    // Never lowers a level: being underlevelled is answered by the catch-up experience.
    if (difficulty != DIFFICULTY_EASY && partyLevel > level)
    {
        if (level >= SAGA_BOSS_ADAPTIVE_MIN_LEVEL && Saga_GetTrainerStanding(trainerId) == STANDING_BOSS)
            level += (partyLevel - level) * SAGA_BOSS_ADAPTIVE_PERCENT / 100;
        else
            level += min((partyLevel - level) / SAGA_ADAPTIVE_DIVISOR, level * SAGA_ADAPTIVE_CAP_PERCENT / 100);
    }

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

// ---------------------------------------------------------------- the sky

// The weather of the open air changes every three hours of the journey, the same over the whole region.
u32 GetSagaMapWeather(void)
{
#if IS_SAGA && !TESTING
    if (gMapHeader.weather == WEATHER_SUNNY && MapHasNaturalLight(gMapHeader.mapType) && FlagGet(FLAG_SYS_POKEDEX_GET))
    {
        u32 hash;

        RtcCalcLocalTime();
        hash = ISO_RANDOMIZE1(((u32)gLocalTime.days * 8 + gLocalTime.hours / 3) * 9 + GetCurrentRegion());
        hash = (hash >> 16) % 16;
        if (hash < 3 && gLocalTime.hours >= 3 && gLocalTime.hours < 9)
            return WEATHER_FOG_HORIZONTAL;
        if (hash < 11) // not WEATHER_SUNNY_CLOUDS: its clouds are only drawn to be seen in water
            return WEATHER_SUNNY;
        if (hash < 14)
            return WEATHER_RAIN;
        return hash == 14 ? WEATHER_SHADE : WEATHER_RAIN_THUNDERSTORM;
    }
#endif
    return gMapHeader.weather;
}

// ---------------------------------------------------------------- rewards of the journey

struct Reward
{
    u16 goal;
    u16 item;
    u16 count;
};

static const struct Reward sCatchRewards[] =
{
    {5, ITEM_GREAT_BALL, 5}, {10, ITEM_QUICK_BALL, 5}, {20, ITEM_RARE_CANDY, 3}, {30, ITEM_ULTRA_BALL, 10},
    {40, ITEM_EXP_CANDY_M, 5}, {50, ITEM_LUCKY_EGG, 1}, {60, ITEM_RARE_CANDY, 5}, {75, ITEM_PP_MAX, 2},
    {90, ITEM_EXP_CANDY_L, 5}, {100, ITEM_MASTER_BALL, 1}, {125, ITEM_BEAST_BALL, 5}, {150, ITEM_SHINY_CHARM, 1},
    {175, ITEM_EXP_CANDY_XL, 5}, {200, ITEM_MASTER_BALL, 1},
};

static const struct Reward sBattleRewards[] =
{
    {5, ITEM_SUPER_POTION, 3}, {10, ITEM_EXP_CANDY_S, 5}, {20, ITEM_REVIVE, 3}, {35, ITEM_RARE_CANDY, 3},
    {50, ITEM_AMULET_COIN, 1}, {75, ITEM_EXP_CANDY_M, 5}, {100, ITEM_NUGGET, 3}, {125, ITEM_MAX_REVIVE, 3},
    {150, ITEM_EXP_CANDY_L, 5}, {200, ITEM_ABILITY_CAPSULE, 1}, {250, ITEM_BIG_NUGGET, 2}, {300, ITEM_ABILITY_PATCH, 1},
};

// After the last line, one every 50, forever.
static struct Reward GetReward(const struct Reward *table, u32 count, u32 given)
{
    struct Reward reward = {0};

    if (given < count)
        return table[given];
    reward.goal = table[count - 1].goal + 50 * (given - count + 1);
    reward.item = (given - count) % 2 ? ITEM_EXP_CANDY_XL : ITEM_RARE_CANDY;
    reward.count = 5;
    return reward;
}

// Called now and then while walking. Returns the script that hands over the next reward, if one was earned.
const u8 *SagaProgression_TryReward(void)
{
#if IS_SAGA && !TESTING
    static EWRAM_DATA u16 sFullBagMap = 0;
    u32 map = (gSaveBlock1Ptr->location.mapGroup << 8 | (u8)gSaveBlock1Ptr->location.mapNum) + 1;
    struct Reward reward;

    if (map == sFullBagMap || !FlagGet(FLAG_SYS_POKEDEX_GET))
        return NULL;

    reward = GetReward(sCatchRewards, ARRAY_COUNT(sCatchRewards), VarGet(VAR_SAGA_CATCH_REWARDS));
    gSpecialVar_0x8006 = VAR_SAGA_CATCH_REWARDS;
    if (GetNationalPokedexCount(FLAG_GET_CAUGHT) < reward.goal)
    {
        reward = GetReward(sBattleRewards, ARRAY_COUNT(sBattleRewards), VarGet(VAR_SAGA_BATTLE_REWARDS));
        gSpecialVar_0x8006 = VAR_SAGA_BATTLE_REWARDS;
        if (GetGameStat(GAME_STAT_TRAINER_BATTLES) < reward.goal)
            return NULL;
    }
    if (!CheckBagHasSpace(reward.item, reward.count))
    {
        sFullBagMap = map; // tries again somewhere else
        return NULL;
    }
    ConvertIntToDecimalStringN(gStringVar1, reward.goal, STR_CONV_MODE_LEFT_ALIGN, 5);
    gSpecialVar_0x8004 = reward.item;
    gSpecialVar_0x8005 = reward.count;
    VarSet(gSpecialVar_0x8006, VarGet(gSpecialVar_0x8006) + 1);
    return gSpecialVar_0x8006 == VAR_SAGA_CATCH_REWARDS ? Saga_EventScript_CatchReward : Saga_EventScript_BattleReward;
#else
    return NULL;
#endif
}

// ---------------------------------------------------------------- services of the S.S. Meridian

// VAR_0x8004 = party slot. RESULT: 0 the species has no Gigantamax form, 1 it does, 2 it can already use it
void Saga_CanGigantamax(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    const struct FormChange *forms = GetSpeciesFormChanges(GetMonData(mon, MON_DATA_SPECIES_OR_EGG));
    u32 i;

    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    gSpecialVar_Result = 0;
    for (i = 0; forms != NULL && forms[i].method != FORM_CHANGE_TERMINATOR; i++)
    {
        if (forms[i].method == FORM_CHANGE_BATTLE_GIGANTAMAX)
            gSpecialVar_Result = GetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR) ? 2 : 1;
    }
}

// VAR_0x8004 = party slot, VAR_0x8005 = line of the menu, which has every type but the mystery one
void Saga_SetTeraType(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    enum Type type = TYPE_NORMAL + gSpecialVar_0x8005;

    if (type >= TYPE_MYSTERY)
        type++;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    SetMonData(mon, MON_DATA_TERA_TYPE, &type);
}

#if IS_SAGA && !defined(NDEBUG)
void Saga_Test_DropItem(void)
{
    enum Item none = ITEM_NONE;

    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM, &none);
}
#endif
