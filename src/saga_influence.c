#include "global.h"
#include "berry.h"
#include "event_data.h"
#include "field_move.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "list_menu.h"
#include "main.h"
#include "malloc.h"
#include "metatile_behavior.h"
#include "money.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "region_map.h"
#include "regions.h"
#include "roamer.h"
#include "rtc.h"
#include "saga_influence.h"
#include "saga_progression.h"
#include "script.h"
#include "script_menu.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "constants/event_bg.h"
#include "constants/item.h"
#include "constants/items.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/regions.h"

// World influence of legendary and mythical Pokemon. docs/saga/INFLUENCIAS.md
//
//   caught  -> HandleSetPokedexFlag* -> SagaInfluence_RegisterCaught  (saved for good)
//   passive -> an engine hook asks IsInfluenceActive(INFLUENCE_X)
//   power   -> sPowers: script run from the ANCHOR COMPASS
//   event   -> sResonances: place + requirement -> battle or script

struct Influence
{
    enum Species species;
    u8 region;
    bool8 active:1;     // has code behind it in this version
    bool8 needsParty:1;
    const u8 *name;
    const u8 *description;
};

struct InfluencePower
{
    u8 influence;
    const u8 *script;
};

struct Resonance
{
    u8 mapGroup;
    u8 mapNum;
    u8 needs[3];        // INFLUENCE_*, padded with INFLUENCE_NONE
    bool8 needsParty;   // FALSE: owning them is enough
    enum Species species; // SPECIES_NONE: only runs `script`
    u8 level;           // 1-100 scale; converted to the band of the region
    const u8 *text;
    const u8 *script;
};

struct ResearchReward
{
    u8 count;           // entities needed, 0: use `needs`
    u8 needs[3];
    enum Item item;
    const u8 *text;
};

#include "data/saga/influences.h"
#include "data/saga/influence_events.h"

STATIC_ASSERT(INFLUENCE_COUNT <= 128, SagaInfluenceCaughtBits);
STATIC_ASSERT(ARRAY_COUNT(sResonances) <= 64, SagaInfluenceEventBits);
STATIC_ASSERT(ARRAY_COUNT(sResearchRewards) <= 32, SagaInfluenceRewardBits);

#define SAVE (gSaveBlock3Ptr->influence)

// ---------------------------------------------------------------- state

u32 SpeciesToInfluence(enum Species species)
{
    u32 i;
    enum Species base;

    if (species == SPECIES_NONE || species >= SPECIES_EGG)
        return INFLUENCE_NONE;
    if (!gSpeciesInfo[species].isRestrictedLegendary && !gSpeciesInfo[species].isSubLegendary && !gSpeciesInfo[species].isMythical)
        return INFLUENCE_NONE;
    // Exact species first: regional forms are entities of their own.
    for (i = 0; i < INFLUENCE_COUNT; i++)
    {
        if (sInfluences[i].species == species)
            return i;
    }
    base = GetFormSpeciesId(species, 0);
    for (i = 0; i < INFLUENCE_COUNT; i++)
    {
        if (GetFormSpeciesId(sInfluences[i].species, 0) == base)
            return i;
    }
    return INFLUENCE_NONE;
}

bool32 IsInfluenceOwned(u32 influence)
{
    return influence < INFLUENCE_COUNT && (SAVE.caught[influence / 32] >> (influence % 32)) & 1;
}

static u32 GetInfluencePartySlot(u32 influence)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_NONE)
            break;
        if (species != SPECIES_EGG && SpeciesToInfluence(species) == influence)
            return i;
    }
    return PARTY_SIZE;
}

bool32 IsInfluenceInParty(u32 influence)
{
    return GetInfluencePartySlot(influence) != PARTY_SIZE;
}

bool32 IsInfluenceActive(u32 influence)
{
    // The saved bit is checked first: it is nearly free, and these run on every step.
    if (!IsInfluenceOwned(influence) || !sInfluences[influence].active)
        return FALSE;
    return !sInfluences[influence].needsParty || IsInfluenceInParty(influence);
}

u32 CountInfluencesOwned(void)
{
    u32 i, count = 0;

    for (i = 0; i < INFLUENCE_COUNT; i++)
        count += IsInfluenceOwned(i);
    return count;
}

void SagaInfluence_RegisterCaught(enum Species species)
{
    u32 influence = SpeciesToInfluence(species);

    if (influence == INFLUENCE_NONE || IsInfluenceOwned(influence))
        return;
    SAVE.caught[influence / 32] |= 1u << (influence % 32);
}

// ---------------------------------------------------------------- passives

// Badges needed for a field move when a legendary does it: one less than usual, so its
// power is a real shortcut without letting the player skip half a region.
static bool32 HasEarlyBadgeFor(enum FieldMove fieldMove)
{
    u32 needed = GetBadgesForFieldMove(fieldMove);
    return CountBadgesInRegion(GetCurrentRegion()) + 1 >= needed;
}

// Party slot of the legendary able to do this field move without knowing it, or PARTY_SIZE.
u32 SagaInfluence_GetFieldMoveUser(enum FieldMove fieldMove)
{
    static const u8 sSpecialists[][2] =
    {
        {FIELD_MOVE_SURF,       INFLUENCE_ARTICUNO},
        {FIELD_MOVE_WATERFALL,  INFLUENCE_LUGIA},
        {FIELD_MOVE_ROCK_SMASH, INFLUENCE_REGIROCK},
        {FIELD_MOVE_STRENGTH,   INFLUENCE_REGIGIGAS},
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSpecialists); i++)
    {
        if (sSpecialists[i][0] == fieldMove && IsInfluenceActive(sSpecialists[i][1]) && HasEarlyBadgeFor(fieldMove))
            return GetInfluencePartySlot(sSpecialists[i][1]);
    }
    if (IsInfluenceActive(INFLUENCE_MEW) && IsFieldMoveUnlocked(fieldMove))
        return GetInfluencePartySlot(INFLUENCE_MEW);
    return PARTY_SIZE;
}

bool32 SagaInfluence_CanUseFieldMove(enum FieldMove fieldMove)
{
    return SagaInfluence_GetFieldMoveUser(fieldMove) != PARTY_SIZE;
}

bool32 SagaInfluence_BlocksWildEncounter(void)
{
    if (SAVE.barrier && IsInfluenceActive(INFLUENCE_MEWTWO))
        return TRUE;
    return TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) && IsInfluenceActive(INFLUENCE_ARTICUNO);
}

bool32 SagaInfluence_TakeRarestEncounter(void)
{
    if (!SAVE.anomaly || !IsInfluenceActive(INFLUENCE_DEOXYS))
        return FALSE;
    SAVE.anomaly = FALSE;
    return TRUE;
}

bool32 SagaInfluence_IgnoresForcedMovement(u8 behavior)
{
    if (MetatileBehavior_IsIce_2(behavior))
        return IsInfluenceActive(INFLUENCE_REGICE);
    if (MetatileBehavior_IsNorthwardCurrent(behavior) || MetatileBehavior_IsSouthwardCurrent(behavior)
     || MetatileBehavior_IsWestwardCurrent(behavior) || MetatileBehavior_IsEastwardCurrent(behavior))
        return IsInfluenceActive(INFLUENCE_LUGIA);
    if (MetatileBehavior_IsSpinRight(behavior) || MetatileBehavior_IsSpinLeft(behavior)
     || MetatileBehavior_IsSpinUp(behavior) || MetatileBehavior_IsSpinDown(behavior)
     || MetatileBehavior_IsSlideSouth(behavior) || MetatileBehavior_IsSlideNorth(behavior)
     || MetatileBehavior_IsSlideWest(behavior) || MetatileBehavior_IsSlideEast(behavior))
        return IsInfluenceActive(INFLUENCE_REGISTEEL);
    return FALSE;
}

static void CureOneTeamMember(void)
{
    u32 i, status = STATUS1_NONE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_HP) != 0
         && GetMonData(mon, MON_DATA_STATUS) != STATUS1_NONE)
        {
            SetMonData(mon, MON_DATA_STATUS, &status);
            return;
        }
    }
}

static void ReviveOneTeamMember(void)
{
    u32 i, status = STATUS1_NONE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

        if (species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(mon, MON_DATA_HP) == 0)
        {
            u32 hp = max(1, GetMonData(mon, MON_DATA_MAX_HP) / 4);
            SetMonData(mon, MON_DATA_HP, &hp);
            SetMonData(mon, MON_DATA_STATUS, &status);
            return;
        }
    }
}

// ---------------------------------------------------------------- resonances

static bool32 AreNeedsMet(const u8 *needs, bool32 inParty)
{
    u32 i;

    for (i = 0; i < 3 && needs[i] != INFLUENCE_NONE; i++)
    {
        if (!IsInfluenceOwned(needs[i]) || (inParty && !IsInfluenceInParty(needs[i])))
            return FALSE;
    }
    return TRUE;
}

static bool32 IsResonanceDone(u32 id)
{
    return (SAVE.events[id / 32] >> (id % 32)) & 1;
}

static u32 FindResonanceHere(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sResonances); i++)
    {
        const struct Resonance *r = &sResonances[i];

        if (r->mapGroup == gSaveBlock1Ptr->location.mapGroup && r->mapNum == gSaveBlock1Ptr->location.mapNum
         && !IsResonanceDone(i) && AreNeedsMet(r->needs, r->needsParty)
         && (r->species == SPECIES_NONE || !IsInfluenceOwned(SpeciesToInfluence(r->species))))
            return i;
    }
    return INFLUENCE_NONE;
}

static u32 GetInfluenceToAnnounce(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(SAVE.caught); i++)
    {
        u32 pending = SAVE.caught[i] & ~SAVE.announced[i];
        if (pending != 0)
            return i * 32 + __builtin_ctz(pending);
    }
    return INFLUENCE_NONE;
}

const u8 *SagaInfluence_OnStep(void)
{
    static EWRAM_DATA u16 sLastMap = 0;
    u32 map = (gSaveBlock1Ptr->location.mapGroup << 8) | (u8)gSaveBlock1Ptr->location.mapNum;

    SAVE.stepCounter++;
    if (SAVE.stepCounter % 32 == 0 && IsInfluenceActive(INFLUENCE_SUICUNE))
        CureOneTeamMember();
    if (SAVE.stepCounter % 128 == 0 && IsInfluenceActive(INFLUENCE_HO_OH))
        ReviveOneTeamMember();

    if (!CheckBagHasItem(ITEM_ANCHOR_COMPASS, 1))
        return NULL;
    if (GetInfluenceToAnnounce() != INFLUENCE_NONE)
        return Saga_EventScript_NewInfluence;
    if (map != sLastMap)
    {
        sLastMap = map;
        if (FindResonanceHere() != INFLUENCE_NONE)
            return Saga_EventScript_CompassTrembles;
    }
    return NULL;
}

// ---------------------------------------------------------------- script natives

void Saga_BufferNewInfluence(void)
{
    u32 influence = GetInfluenceToAnnounce();

    if (influence == INFLUENCE_NONE)
        return;
    SAVE.announced[influence / 32] |= 1u << (influence % 32);
    StringCopy(gStringVar1, GetSpeciesName(sInfluences[influence].species));
    StringCopy(gStringVar2, sInfluences[influence].name);
    StringCopy(gStringVar3, sInfluences[influence].description);
    gSpecialVar_Result = sInfluences[influence].active;
}

// VAR_0x8004 = resonance id. RESULT: 0 nothing here, 1 battle, 2 script
void Saga_PrepareResonance(void)
{
    u32 id = FindResonanceHere();

    gSpecialVar_0x8004 = id;
    if (id == INFLUENCE_NONE)
    {
        gSpecialVar_Result = 0;
        return;
    }
    gSpecialVar_0x8005 = sResonances[id].species;
    gSpecialVar_Result = sResonances[id].script != NULL ? 2 : 1;
    if (sResonances[id].text != NULL)
        StringExpandPlaceholders(gStringVar4, sResonances[id].text);
}

void Saga_CreateResonanceMon(void)
{
    const struct Resonance *r = &sResonances[gSpecialVar_0x8004];
    CreateScriptedWildMon(r->species, ScaleWildLevel(r->level), ITEM_NONE);
}

// A legend that was defeated or fled returns another day: only catching it ends the event.
void Saga_FinishResonance(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= ARRAY_COUNT(sResonances))
        return;
    if (sResonances[id].species != SPECIES_NONE && !IsInfluenceOwned(SpeciesToInfluence(sResonances[id].species)))
        return;
    SAVE.events[id / 32] |= 1u << (id % 32);
}

void ScrCmd_saga_callresonance(struct ScriptContext *ctx)
{
    ScriptJump(ctx, sResonances[gSpecialVar_0x8004].script);
}

static void PushOption(const u8 *text, u32 id)
{
    u8 *buffer = Alloc(100);

    if (MultichoiceDynamic_StackEmpty())
        MultichoiceDynamic_InitStack(8);
    if (MultichoiceDynamic_StackFull())
        MultichoiceDynamic_ReallocStack(MultichoiceDynamic_StackSize() + 16);
    StringExpandPlaceholders(buffer, text);
    MultichoiceDynamic_PushElement((struct ListMenuItem){buffer, id});
}

// RESULT = number of powers available
void Saga_PushPowers(void)
{
    u32 i, count = 0;

    for (i = 0; i < ARRAY_COUNT(sPowers); i++)
    {
        if (!IsInfluenceActive(sPowers[i].influence))
            continue;
        StringCopy(gStringVar1, GetSpeciesName(sInfluences[sPowers[i].influence].species));
        StringCopy(gStringVar2, sInfluences[sPowers[i].influence].name);
        PushOption(COMPOUND_STRING("{STR_VAR_1}: {STR_VAR_2}"), i);
        count++;
    }
    gSpecialVar_Result = count;
}

void ScrCmd_saga_jumptopower(struct ScriptContext *ctx)
{
    if (gSpecialVar_Result < ARRAY_COUNT(sPowers))
        ScriptJump(ctx, sPowers[gSpecialVar_Result].script);
}

// VAR_0x8006 = region. Seen ones show the name, the others are a mystery.
void Saga_PushArchive(void)
{
    u32 i;

    for (i = 0; i < INFLUENCE_COUNT; i++)
    {
        enum Species species = sInfluences[i].species;

        if (sInfluences[i].region != gSpecialVar_0x8006)
            continue;
        if (IsInfluenceOwned(i))
            PushOption(GetSpeciesName(species), i);
        else if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN))
        {
            StringCopy(gStringVar1, GetSpeciesName(species));
            PushOption(COMPOUND_STRING("{STR_VAR_1} ?"), i);
        }
        else
            PushOption(COMPOUND_STRING("? ? ?"), i);
    }
}

// In: RESULT = influence. Out: RESULT = 0 unknown, 1 seen, 2 owned, 3 owned but not coded yet
void Saga_BufferArchiveEntry(void)
{
    u32 id = gSpecialVar_Result;
    enum Species species;

    if (id >= INFLUENCE_COUNT)
        return;
    species = sInfluences[id].species;
    StringCopy(gStringVar1, GetSpeciesName(species));
    StringCopy(gStringVar2, sInfluences[id].name);
    StringCopy(gStringVar3, sInfluences[id].description);
    if (IsInfluenceOwned(id))
        gSpecialVar_Result = sInfluences[id].active ? 2 : 3;
    else
        gSpecialVar_Result = GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN) ? 1 : 0;
}

void Saga_CountInfluences(void)
{
    gSpecialVar_Result = CountInfluencesOwned();
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, INFLUENCE_COUNT, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Where the legends already owned would wake something up. RESULT = TRUE, STR_VAR_1 = place
void Saga_BufferResonanceHint(void)
{
    u32 i;

    gSpecialVar_Result = FALSE;
    for (i = 0; i < ARRAY_COUNT(sResonances); i++)
    {
        const struct Resonance *r = &sResonances[i];

        if (IsResonanceDone(i) || !AreNeedsMet(r->needs, FALSE)
         || (r->species != SPECIES_NONE && IsInfluenceOwned(SpeciesToInfluence(r->species))))
            continue;
        GetMapName(gStringVar1, Overworld_GetMapHeaderByGroupAndId(r->mapGroup, r->mapNum)->regionMapSectionId, 0);
        gSpecialVar_Result = TRUE;
        return;
    }
}

// How the world talks about the collection: 0 nothing, 1 birds, 2 tower duo, 3 weather trio
void Saga_GetWorldMood(void)
{
    static const u8 sMoods[][3] =
    {
        {INFLUENCE_ARTICUNO, INFLUENCE_ZAPDOS, INFLUENCE_MOLTRES},
        {INFLUENCE_LUGIA, INFLUENCE_HO_OH, INFLUENCE_NONE},
        {INFLUENCE_GROUDON, INFLUENCE_KYOGRE, INFLUENCE_RAYQUAZA},
    };
    u32 i;

    gSpecialVar_Result = 0;
    for (i = 0; i < ARRAY_COUNT(sMoods); i++)
    {
        if (AreNeedsMet(sMoods[i], FALSE))
            gSpecialVar_Result = i + 1;
    }
}

// Next research reward not yet received. RESULT = item or ITEM_NONE; VAR_0x8007 = reward id
void Saga_GetResearchReward(void)
{
    u32 i, owned = CountInfluencesOwned();

    gSpecialVar_Result = ITEM_NONE;
    for (i = 0; i < ARRAY_COUNT(sResearchRewards); i++)
    {
        const struct ResearchReward *reward = &sResearchRewards[i];

        if ((SAVE.rewards >> i) & 1)
            continue;
        if (reward->count != 0 ? owned >= reward->count : AreNeedsMet(reward->needs, FALSE))
        {
            gSpecialVar_Result = reward->item;
            gSpecialVar_0x8007 = i;
            StringExpandPlaceholders(gStringVar4, reward->text);
            return;
        }
    }
}

void Saga_TakeResearchReward(void)
{
    SAVE.rewards |= 1u << gSpecialVar_0x8007;
}

// ---------------------------------------------------------------- powers

// Zapdos. RESULT = items left; STR_VAR_1 count, STR_VAR_2 direction of the nearest
void Saga_PowerHiddenPulse(void)
{
    static const u8 *const sDirections[] = {COMPOUND_STRING("north"), COMPOUND_STRING("south"), COMPOUND_STRING("west"), COMPOUND_STRING("east")};
    const struct MapEvents *events = gMapHeader.events;
    u32 i, count = 0, best = UINT32_MAX;
    s16 x, y;

    PlayerGetDestCoords(&x, &y);
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < events->bgEventCount; i++)
    {
        const struct BgEvent *bg = &events->bgEvents[i];
        s32 dx = bg->x - x, dy = bg->y - y;

        if (bg->kind != BG_EVENT_HIDDEN_ITEM || FlagGet(bg->bgUnion.hiddenItem.hiddenItemId + FLAG_HIDDEN_ITEMS_START))
            continue;
        count++;
        if (abs(dx) + abs(dy) < best)
        {
            best = abs(dx) + abs(dy);
            if (abs(dy) >= abs(dx))
                StringCopy(gStringVar2, sDirections[dy > 0]);
            else
                StringCopy(gStringVar2, sDirections[2 + (dx > 0)]);
        }
    }
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, best, STR_CONV_MODE_LEFT_ALIGN, 3);
    gSpecialVar_Result = count;
}

void Saga_PowerToggleBarrier(void)
{
    SAVE.barrier ^= 1;
    gSpecialVar_Result = SAVE.barrier;
}

// VAR_0x8006 = roamer index. RESULT = TRUE if that one is roaming
void Saga_PowerThunderTrail(void)
{
    u32 index = gSpecialVar_0x8006;
    u8 group, num;

    gSpecialVar_Result = FALSE;
    if (index >= ROAMER_COUNT || !gSaveBlock1Ptr->roamer[index].active)
        return;
    GetRoamerLocation(index, &group, &num);
    StringCopy(gStringVar1, GetSpeciesName(gSaveBlock1Ptr->roamer[index].species));
    GetMapName(gStringVar2, Overworld_GetMapHeaderByGroupAndId(group, num)->regionMapSectionId, 0);
    gSpecialVar_Result = TRUE;
}

void Saga_PowerVolcanicRoar(void)
{
    VarSet(VAR_REPEL_STEP_COUNT, 200 | REPEL_LURE_MASK);
}

static bool32 TrySpendDaily(u16 *lastDay)
{
    u16 today;

    RtcCalcLocalTime();
    today = gLocalTime.days + 1; // 0 = never used
    if (*lastDay == today)
        return FALSE;
    *lastDay = today;
    return TRUE;
}

void Saga_PowerBreathOfTime(void)
{
    gSpecialVar_Result = TrySpendDaily(&SAVE.lastBerryDay);
    if (gSpecialVar_Result)
        BerryTreeTimeUpdate(24 * 60);
}

void Saga_CheckWishReady(void)
{
    RtcCalcLocalTime();
    gSpecialVar_Result = SAVE.lastWishDay != (u16)(gLocalTime.days + 1);
}

void Saga_SpendWish(void)
{
    TrySpendDaily(&SAVE.lastWishDay);
}

void Saga_WishMoney(void)
{
    u32 amount = 3000 + 1000 * (CountBadgesInRegion(REGION_KANTO) + CountBadgesInRegion(REGION_HOENN));

    AddMoney(&gSaveBlock1Ptr->money, amount);
    ConvertIntToDecimalStringN(gStringVar1, amount, STR_CONV_MODE_LEFT_ALIGN, 6);
}

void Saga_WishItem(void)
{
    static const u16 sGifts[] = {ITEM_RARE_CANDY, ITEM_PP_UP, ITEM_BIG_NUGGET, ITEM_ABILITY_CAPSULE, ITEM_MAX_REVIVE, ITEM_BOTTLE_CAP};
    gSpecialVar_Result = sGifts[Random() % ARRAY_COUNT(sGifts)];
}

void Saga_PowerAnomaly(void)
{
    SAVE.anomaly = TRUE;
}

// RESULT = TRUE when the sky can be reached (or weather changed) from here
void Saga_IsOutdoors(void)
{
    gSpecialVar_Result = Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType);
}

void Saga_CanTakeSkyRoute(void)
{
    gSpecialVar_Result = Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType)
                      || (gMapHeader.mapType == MAP_TYPE_UNDERGROUND && gMapHeader.allowEscaping);
}

void Saga_PowerSkyRoute(void)
{
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_OpenFlyMap);
}
