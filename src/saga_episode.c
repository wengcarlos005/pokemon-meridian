#include "global.h"
#include "berry.h"
#include "daycare.h"
#include "event_data.h"
#include "follower_npc.h"
#include "heal_location.h"
#include "load_save.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "regions.h"
#include "roamer.h"
#include "saga_episode.h"
#include "saga_progression.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "secret_base.h"
#include "tv.h"
#include "constants/heal_locations.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"

// The saga is split in cartridges that share one engine and one save layout.
// docs/saga/EPISODIOS.md
//
//   every save  -> SagaEpisode_StampSave writes the episode, badges and titles
//   title menu  -> SagaEpisode_GetSaveStatus decides whether the file can be used
//   CONTINUE    -> SagaEpisode_StartTransferredGame turns the old save into a new journey

#define RECORD (gSaveBlock3Ptr->episode)

#define NO_REGION REGION_NONE

static const u8 sEpisodeRegions[SAGA_EPISODE_COUNT][10] =
{
    // The ten regions fit in one cartridge. The other places are kept for what may come after them.
    {REGION_KANTO, REGION_HOENN, REGION_JOHTO, REGION_SINNOH, REGION_UNOVA, REGION_KALOS, REGION_ALOLA, REGION_GALAR, REGION_PALDEA, REGION_HISUI},
};

STATIC_ASSERT(REGIONS_COUNT <= 12, SagaEpisodeBadgeSlots);

#if IS_SAGA && !TESTING
// A save must mean the same thing in every episode. If one of these fails, the change breaks
// the saves already out there: undo it, or raise SAGA_SAVE_FORMAT and write a conversion.
STATIC_ASSERT(sizeof(struct SaveBlock1) == SAGA_SIZE_SAVEBLOCK1, SagaSaveBlock1Layout);
STATIC_ASSERT(sizeof(struct SaveBlock2) == SAGA_SIZE_SAVEBLOCK2, SagaSaveBlock2Layout);
STATIC_ASSERT(sizeof(struct SaveBlock3) == SAGA_SIZE_SAVEBLOCK3, SagaSaveBlock3Layout);
STATIC_ASSERT(sizeof(struct PokemonStorage) == SAGA_SIZE_STORAGE, SagaStorageLayout);
STATIC_ASSERT(SAGA_FLAGS_START == SAGA_PINNED_FLAGS_START, SagaFlagBank);
STATIC_ASSERT(SAGA_VARS_START == SAGA_PINNED_VARS_START, SagaVarBank);
#endif

void SagaEpisode_StampSave(u32 episode)
{
#if IS_SAGA
    u32 i;

    if (RECORD.magic != SAGA_SAVE_MAGIC)
        memset(&RECORD, 0, sizeof(RECORD));
    RECORD.magic = SAGA_SAVE_MAGIC;
    RECORD.format = SAGA_SAVE_FORMAT;
    RECORD.episode = episode;
    RECORD.mapRevision = SAGA_MAP_REVISION;
    for (i = 0; i < ARRAY_COUNT(sEpisodeRegions[0]); i++)
    {
        enum Region region = sEpisodeRegions[episode - 1][i];

        if (region == NO_REGION)
            break;
        RECORD.badges[region] = CountBadgesInRegion(region);
        if (FlagGetInRegion(region, FLAG_SYS_GAME_CLEAR))
            RECORD.championOf |= 1 << region;
    }
#endif
}

bool32 SagaEpisode_WasChampionOf(enum Region region)
{
    return (RECORD.championOf >> region) & 1;
}

bool32 SagaEpisode_IsFinished(u32 episode)
{
    u32 i;

    if (sEpisodeRegions[episode - 1][0] == NO_REGION)
        return FALSE;
    for (i = 0; i < ARRAY_COUNT(sEpisodeRegions[0]); i++)
    {
        enum Region region = sEpisodeRegions[episode - 1][i];

        if (region != NO_REGION && !SagaEpisode_WasChampionOf(region))
            return FALSE;
    }
    return TRUE;
}

// Every region of the journey, including those of past episodes.
u32 SagaEpisode_CountAllBadges(u32 episode)
{
    u32 i, count = 0;

    if (RECORD.magic != SAGA_SAVE_MAGIC)
        SagaEpisode_StampSave(episode);
    for (i = 0; i < ARRAY_COUNT(RECORD.badges); i++)
        count += RECORD.badges[i];
    return count;
}

// `episode` is the running cartridge.
enum SagaSaveStatus SagaEpisode_GetSaveStatus(u32 episode)
{
    if (RECORD.magic != SAGA_SAVE_MAGIC) // from before episodes existed
        return episode == 1 ? SAGA_SAVE_CURRENT : SAGA_SAVE_UNFINISHED;
    if (RECORD.format != SAGA_SAVE_FORMAT || RECORD.episode > episode)
        return SAGA_SAVE_NEWER;
    if (RECORD.episode == episode)
        return SAGA_SAVE_CURRENT;
    if (RECORD.episode + 1 == episode && SagaEpisode_IsFinished(RECORD.episode))
        return SAGA_SAVE_TRANSFER;
    return SAGA_SAVE_UNFINISHED;
}

// Forgets the places of the previous cartridge and nothing else. Party, boxes, bag, money,
// Pokedex, options, records, influences and the saga's own flags and vars are left alone.
void SagaEpisode_CarryOver(u32 episode)
{
    MoveDaycareMonsToPC();

    // Region banks. The saga bank starts right after them and is kept.
    memset(gSaveBlock1Ptr->flags, 0, SAGA_FLAGS_START / 8);
    memset(gSaveBlock1Ptr->vars, 0, (SAGA_VARS_START - VARS_START) * sizeof(u16));

    ClearBerryTrees();
    ClearSecretBases();
    ClearTVShowData();
    ResetGabbyAndTy();
    DeactivateAllRoamers();
    ClearRamScript();
    ClearFollowerNPCData();
#if FREE_MATCH_CALL == FALSE
    gSaveBlock1Ptr->trainerRematchStepCounter = 0;
    memset(gSaveBlock1Ptr->trainerRematches, 0, sizeof(gSaveBlock1Ptr->trainerRematches));
#endif
    memset(gSaveBlock1Ptr->objectEvents, 0, sizeof(gSaveBlock1Ptr->objectEvents));
    memset(gSaveBlock1Ptr->objectEventTemplates, 0, sizeof(gSaveBlock1Ptr->objectEventTemplates));
    memset(gSaveBlock1Ptr->mapView, 0, sizeof(gSaveBlock1Ptr->mapView));
    gSaveBlock1Ptr->flashLevel = 0;
    gSaveBlock1Ptr->savedMusic = 0;
    gSaveBlock2Ptr->specialSaveWarpFlags = 0;

    HealPlayerParty();
    RECORD.episode = episode;
}

static void MakeShinyIfOaksStarter(struct BoxPokemon *mon)
{
    bool32 isShiny = TRUE;

    // Pallet Town has nothing else of level 5 to give.
    if (GetBoxMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetBoxMonData(mon, MON_DATA_IS_SHINY)
     || GetBoxMonData(mon, MON_DATA_MET_LOCATION) != MAPSEC_PALLET_TOWN || GetBoxMonData(mon, MON_DATA_MET_LEVEL) != 5
     || GetBoxMonData(mon, MON_DATA_OT_ID) != READ_OTID_FROM_SAVE)
        return;
    SetBoxMonData(mon, MON_DATA_IS_SHINY, &isShiny);
}

// On every new map too: an emulator's save state skips CONTINUE.
void SagaEpisode_MakePartyStarterShiny(void)
{
#if IS_SAGA && !TESTING
    for (u32 i = 0; i < PARTY_SIZE; i++)
        MakeShinyIfOaksStarter(&gParties[B_TRAINER_PLAYER][i].box);
#endif
}

// First partners are shiny now. Whoever got theirs before that has it changed on CONTINUE.
void SagaEpisode_MakeStarterShiny(void)
{
#if IS_SAGA && !TESTING
    u32 i, j;

    SagaEpisode_MakePartyStarterShiny();
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
        for (j = 0; j < IN_BOX_COUNT; j++)
            MakeShinyIfOaksStarter(&gPokemonStoragePtr->boxes[i][j]);
#endif
}

// The save stores coordinates, which mean nothing once a map is redrawn. Called on CONTINUE.
bool32 SagaEpisode_AreMapsOutdated(void)
{
    return RECORD.magic != SAGA_SAVE_MAGIC || RECORD.mapRevision != SAGA_MAP_REVISION;
}

void SagaEpisode_UpdateSavedPlaces(void)
{
    const struct HealLocation *heal;
    struct WarpData warp = gSaveBlock1Ptr->lastHealLocation;

    if (!SagaEpisode_AreMapsOutdated())
        return;

    if (warp.mapGroup != MAP_GROUP(MAP_SS_MERIDIAN_DECK) || warp.mapNum != MAP_NUM(MAP_SS_MERIDIAN_DECK))
    {
        heal = GetHealLocationByMap(warp.mapGroup, warp.mapNum);
        if (heal == NULL)
            heal = GetHealLocation(HEAL_LOCATION_PALLET_TOWN);
        warp.mapGroup = heal->mapGroup;
        warp.mapNum = heal->mapNum;
        warp.warpId = WARP_ID_NONE;
        warp.x = heal->x;
        warp.y = heal->y;
    }
    gSaveBlock1Ptr->lastHealLocation = warp;
    gSaveBlock1Ptr->escapeWarp = warp;
    gSaveBlock1Ptr->dynamicWarp = warp;
    gSaveBlock1Ptr->continueGameWarp = warp;
    SetContinueGameWarpStatus();
}

// Until version 3 both regions wrote their starter to the same var. Called on CONTINUE.
void SagaEpisode_SplitStarters(void)
{
    if (FlagGet(FLAG_SAGA_HOENN_STARTER_KEPT) || !FlagGet(FLAG_RESCUED_BIRCH))
        return;
    VarSet(VAR_SAGA_HOENN_STARTER_MON, VarGet(VAR_STARTER_MON));
    FlagSet(FLAG_SAGA_HOENN_STARTER_KEPT);
}

// Every episode opens aboard the S.S. Meridian. Nothing is written until the player saves.
void SagaEpisode_StartTransferredGame(void)
{
    const struct WarpData deck = {MAP_GROUP(MAP_SS_MERIDIAN_DECK), MAP_NUM(MAP_SS_MERIDIAN_DECK), WARP_ID_NONE, 10, 9};

    SagaEpisode_CarryOver(SAGA_EPISODE);
    gSaveBlock1Ptr->continueGameWarp = deck;
    gSaveBlock1Ptr->dynamicWarp = deck;
    gSaveBlock1Ptr->escapeWarp = deck;
    gSaveBlock1Ptr->lastHealLocation = deck;
    SetWarpDestinationToContinueGameWarp();
    WarpIntoMap();
    RunScriptImmediately(Saga_EventScript_StartEpisode);
    EnableNationalPokedex();
}

// Script natives

void Saga_IsEpisodeFinished(void)
{
    SagaEpisode_StampSave(SAGA_EPISODE);
    gSpecialVar_Result = SagaEpisode_IsFinished(SAGA_EPISODE);
}

// VAR_0x8004: enum Region
void Saga_IsChampionOf(void)
{
    gSpecialVar_Result = FlagGetInRegion(gSpecialVar_0x8004, FLAG_SYS_GAME_CLEAR);
}

void Saga_CountBadgesHere(void)
{
    gSpecialVar_Result = CountBadgesInRegion(GetCurrentRegion());
}

void Saga_CountJohtoBadges(void)
{
    gSpecialVar_Result = CountBadgesInRegion(REGION_JOHTO);
}
