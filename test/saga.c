#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "item.h"
#include "money.h"
#include "pokemon_storage_system.h"
#include "field_move.h"
#include "main.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "pokemon.h"
#include "regions.h"
#include "saga_episode.h"
#include "saga_influence.h"
#include "saga_progression.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/field_move.h"
#include "constants/items.h"
#include "constants/metatile_behaviors.h"
#include "constants/opponents.h"
#include "constants/regions.h"

static void ResetInfluences(void)
{
    memset(&gSaveBlock3Ptr->influence, 0, sizeof(gSaveBlock3Ptr->influence));
    ZeroPlayerPartyMons();
}

static void PutInParty(enum Species species)
{
    CreateMon(&gParties[B_TRAINER_PLAYER][0], species, 60, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    CalculatePlayerPartyCount();
}

TEST("Saga: levels, experience and stats survive up to MAX_LEVEL")
{
    u32 level;
    PARAMETRIZE { level = 100; }
    PARAMETRIZE { level = 255; }
    PARAMETRIZE { level = 256; }
    PARAMETRIZE { level = 999; }
    PARAMETRIZE { level = 1000; }
    PARAMETRIZE { level = MAX_LEVEL; }
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    CreateMon(mon, SPECIES_BLISSEY, level, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(mon);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), level);
    EXPECT_EQ(GetLevelFromMonExp(mon), level);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MET_LEVEL), level);
    EXPECT_GT(GetMonData(mon, MON_DATA_MAX_HP), level * 5);
    EXPECT_LT(GetMonData(mon, MON_DATA_MAX_HP), 32768);
}

TEST("Saga: every growth rate is strictly increasing and fits in 30 bits")
{
    u32 growth = 0, level;
    for (u32 j = 0; j < 6; j++)
        PARAMETRIZE { growth = j; }
    for (level = 2; level <= MAX_LEVEL; level++)
    {
        if (gExperienceTables[growth][level] <= gExperienceTables[growth][level - 1])
            EXPECT_EQ(level, 0);
    }
    EXPECT_LT(gExperienceTables[growth][MAX_LEVEL], 1u << 30);
}

TEST("Saga: region bands start and end where they should")
{
    EXPECT_EQ(RegionScaleLevel(REGION_KANTO, 5), 5);
    EXPECT_EQ(RegionScaleLevel(REGION_KANTO, 14), 14);
    EXPECT_GE(RegionScaleLevel(REGION_HOENN, 2), 101);
    EXPECT_LE(RegionScaleLevel(REGION_HOENN, 100), 200);
    EXPECT_GE(RegionScaleLevel(REGION_PALDEA, 2), 850);
    EXPECT_LE(RegionScaleLevel(REGION_PALDEA, 100), MAX_LEVEL);
}

TEST("Saga: every legendary or mythical species has an influence, nothing else does")
{
    u32 species;
    for (species = 1; species < SPECIES_EGG; species++)
    {
        bool32 legend = gSpeciesInfo[species].isRestrictedLegendary || gSpeciesInfo[species].isSubLegendary || gSpeciesInfo[species].isMythical;
        if ((SpeciesToInfluence(species) != INFLUENCE_NONE) != legend)
            EXPECT_EQ(species, SPECIES_NONE);
    }
}

TEST("Saga: forms share the influence of their species, Galarian birds do not")
{
    EXPECT_EQ(SpeciesToInfluence(SPECIES_MEWTWO_MEGA_X), INFLUENCE_MEWTWO);
    EXPECT_EQ(SpeciesToInfluence(SPECIES_GROUDON_PRIMAL), INFLUENCE_GROUDON);
    EXPECT_EQ(SpeciesToInfluence(SPECIES_DEOXYS_SPEED), INFLUENCE_DEOXYS);
    EXPECT_EQ(SpeciesToInfluence(SPECIES_ARTICUNO), INFLUENCE_ARTICUNO);
    EXPECT_NE(SpeciesToInfluence(SPECIES_ARTICUNO_GALAR), INFLUENCE_ARTICUNO);
    EXPECT_NE(SpeciesToInfluence(SPECIES_ARTICUNO_GALAR), INFLUENCE_NONE);
    EXPECT_EQ(SpeciesToInfluence(SPECIES_PIKACHU), INFLUENCE_NONE);
}

TEST("Saga: catching is remembered, but most passives need the legend in the party")
{
    ResetInfluences();
    SagaInfluence_RegisterCaught(SPECIES_ARTICUNO);
    EXPECT(IsInfluenceOwned(INFLUENCE_ARTICUNO));
    EXPECT_EQ(CountInfluencesOwned(), 1);
    EXPECT(!IsInfluenceActive(INFLUENCE_ARTICUNO));
    PutInParty(SPECIES_ARTICUNO);
    EXPECT(IsInfluenceActive(INFLUENCE_ARTICUNO));
    ResetInfluences();
    PutInParty(SPECIES_ARTICUNO); // never registered
    EXPECT(!IsInfluenceActive(INFLUENCE_ARTICUNO));
}

TEST("Saga: field move specialists work one badge early, and only for their move")
{
    enum Species species = SPECIES_NONE;
    enum FieldMove move = FIELD_MOVE_SURF;
    PARAMETRIZE { species = SPECIES_ARTICUNO;  move = FIELD_MOVE_SURF; }
    PARAMETRIZE { species = SPECIES_LUGIA;     move = FIELD_MOVE_WATERFALL; }
    PARAMETRIZE { species = SPECIES_REGIROCK;  move = FIELD_MOVE_ROCK_SMASH; }
    PARAMETRIZE { species = SPECIES_REGIGIGAS; move = FIELD_MOVE_STRENGTH; }
    u32 i, needed = GetBadgesForFieldMove(move);

    ResetInfluences();
    SagaInfluence_RegisterCaught(species);
    PutInParty(species);
    for (i = 0; i < 8; i++)
        FlagClear(FLAG_BADGE01_GET + i);
    for (i = 0; i + 2 < needed; i++)
        FlagSet(FLAG_BADGE01_GET + i);
    if (needed >= 2)
        EXPECT(!SagaInfluence_CanUseFieldMove(move));
    if (needed >= 2)
        FlagSet(FLAG_BADGE01_GET + needed - 2);
    EXPECT(SagaInfluence_CanUseFieldMove(move));
    EXPECT(!IsFieldMoveUnlocked(move));
    EXPECT(!SagaInfluence_CanUseFieldMove(FIELD_MOVE_FLY));
    for (i = 0; i < 8; i++)
        FlagClear(FLAG_BADGE01_GET + i);
}

TEST("Saga: Mew uses any field move already unlocked")
{
    ResetInfluences();
    SagaInfluence_RegisterCaught(SPECIES_MEW);
    PutInParty(SPECIES_MEW);
    FlagClear(FLAG_BADGE02_GET);
    FlagClear(FLAG_BADGE01_GET);
    EXPECT(!SagaInfluence_CanUseFieldMove(FIELD_MOVE_FLASH) || IsFieldMoveUnlocked(FIELD_MOVE_FLASH));
    FlagSet(FLAG_BADGE01_GET + GetBadgesForFieldMove(FIELD_MOVE_CUT) - 1);
    EXPECT(SagaInfluence_CanUseFieldMove(FIELD_MOVE_CUT));
    FlagClear(FLAG_BADGE01_GET + GetBadgesForFieldMove(FIELD_MOVE_CUT) - 1);
}

TEST("Saga: each terrain only yields to its own legend")
{
    enum Species species = SPECIES_NONE;
    u32 behavior = 0, i;
    static const u8 sBehaviors[] = {MB_ICE, MB_EASTWARD_CURRENT, MB_SLIDE_EAST};
    PARAMETRIZE { species = SPECIES_REGICE;    behavior = MB_ICE; }
    PARAMETRIZE { species = SPECIES_LUGIA;     behavior = MB_EASTWARD_CURRENT; }
    PARAMETRIZE { species = SPECIES_REGISTEEL; behavior = MB_SLIDE_EAST; }
    ResetInfluences();
    EXPECT(!SagaInfluence_IgnoresForcedMovement(behavior));
    SagaInfluence_RegisterCaught(species);
    PutInParty(species);
    for (i = 0; i < ARRAY_COUNT(sBehaviors); i++)
        EXPECT_EQ(SagaInfluence_IgnoresForcedMovement(sBehaviors[i]), sBehaviors[i] == behavior);
}

TEST("Saga: Mewtwo's barrier and Deoxys' anomaly are switched on, used and gone")
{
    ResetInfluences();
    SagaInfluence_RegisterCaught(SPECIES_MEWTWO);
    PutInParty(SPECIES_MEWTWO);
    EXPECT(!SagaInfluence_BlocksWildEncounter());
    gSaveBlock3Ptr->influence.barrier = TRUE;
    EXPECT(SagaInfluence_BlocksWildEncounter());
    SagaInfluence_RegisterCaught(SPECIES_DEOXYS_NORMAL);
    PutInParty(SPECIES_DEOXYS_NORMAL);
    EXPECT(!SagaInfluence_BlocksWildEncounter());
    EXPECT(!SagaInfluence_TakeRarestEncounter());
    gSaveBlock3Ptr->influence.anomaly = TRUE;
    EXPECT(SagaInfluence_TakeRarestEncounter());
    EXPECT(!SagaInfluence_TakeRarestEncounter());
}

TEST("Saga: Suicune cures and Ho-Oh revives while walking")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][1];
    u32 i, status = STATUS1_POISON, hp = 0;

    ResetInfluences();
    SagaInfluence_RegisterCaught(SPECIES_SUICUNE);
    SagaInfluence_RegisterCaught(SPECIES_HO_OH);
    PutInParty(SPECIES_SUICUNE);
    CreateMon(mon, SPECIES_WOBBUFFET, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(mon);
    SetMonData(mon, MON_DATA_STATUS, &status);
    for (i = 0; i < 32; i++)
        SagaInfluence_OnStep();
    EXPECT_EQ(GetMonData(mon, MON_DATA_STATUS), STATUS1_NONE);
    SetMonData(mon, MON_DATA_HP, &hp);
    for (i = 0; i < 128; i++)
        SagaInfluence_OnStep();
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), 0); // Ho-Oh is not in the party
    PutInParty(SPECIES_HO_OH);
    for (i = 0; i < 128; i++)
        SagaInfluence_OnStep();
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP) / 4);
}

TEST("Saga: Pokemon caught at the start of a region always obey")
{
    EXPECT_GE(RegionScaleLevel(REGION_HOENN, 10), RegionScaleLevel(REGION_HOENN, 7));
    EXPECT_GT(RegionScaleLevel(REGION_HOENN, 10), 105);
}

TEST("Saga: wider level and experience fields leave long nicknames intact")
{
    static const u8 sName[] = _("Abcdefghijkl");
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u8 name[POKEMON_NAME_LENGTH + 1];
    u32 i;

    CreateMon(mon, SPECIES_MEWTWO, MAX_LEVEL, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(mon, MON_DATA_NICKNAME, sName);
    GetMonData(mon, MON_DATA_NICKNAME, name);
    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
        EXPECT_EQ(name[i], sName[i]);
    EXPECT_EQ(GetLevelFromMonExp(mon), MAX_LEVEL);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MET_LEVEL), MAX_LEVEL);
}

static void MakeFinishedEpisode1(void)
{
    memset(gSaveBlock1Ptr->flags, 0, sizeof(gSaveBlock1Ptr->flags));
    memset(gSaveBlock1Ptr->vars, 0, sizeof(gSaveBlock1Ptr->vars));
    memset(&gSaveBlock3Ptr->episode, 0, sizeof(gSaveBlock3Ptr->episode));
    ResetPokemonStorageSystem();
    ResetInfluences();
    // Written straight to the banks: FlagSet depends on the current map.
    gSaveBlock1Ptr->flags[FLAG_SYS_GAME_CLEAR / 8] |= 1 << (FLAG_SYS_GAME_CLEAR % 8);
    gSaveBlock1Ptr->flags[HOENN_FLAG_GAME_CLEAR / 8] |= 1 << (HOENN_FLAG_GAME_CLEAR % 8);
    gSaveBlock1Ptr->flags[FLAG_SAGA_JOHTO_CHAMPION / 8] |= 1 << (FLAG_SAGA_JOHTO_CHAMPION % 8);
    gSaveBlock1Ptr->flags[HOENN_FLAG_BADGE01_GET / 8] |= 1 << (HOENN_FLAG_BADGE01_GET % 8);
}

TEST("Saga: a save only opens in the episode it belongs to, or in the next one")
{
    MakeFinishedEpisode1();
    EXPECT_EQ(SagaEpisode_GetSaveStatus(1), SAGA_SAVE_CURRENT);    // older save, no stamp
    EXPECT_EQ(SagaEpisode_GetSaveStatus(2), SAGA_SAVE_UNFINISHED);

    SagaEpisode_StampSave(1);
    EXPECT_EQ(SagaEpisode_GetSaveStatus(1), SAGA_SAVE_CURRENT);
    EXPECT_EQ(SagaEpisode_GetSaveStatus(2), SAGA_SAVE_UNFINISHED); // seven of the ten regions are still to win
    for (u32 region = REGION_KANTO; region < REGIONS_COUNT; region++)
        gSaveBlock3Ptr->episode.championOf |= 1 << region;
    EXPECT_EQ(SagaEpisode_GetSaveStatus(2), SAGA_SAVE_TRANSFER);
    EXPECT_EQ(SagaEpisode_GetSaveStatus(3), SAGA_SAVE_UNFINISHED); // no skipping

    gSaveBlock3Ptr->episode.championOf &= ~(1 << REGION_HOENN);
    EXPECT_EQ(SagaEpisode_GetSaveStatus(2), SAGA_SAVE_UNFINISHED);

    SagaEpisode_StampSave(2);
    EXPECT_EQ(SagaEpisode_GetSaveStatus(2), SAGA_SAVE_CURRENT);
    EXPECT_EQ(SagaEpisode_GetSaveStatus(1), SAGA_SAVE_NEWER);
    gSaveBlock3Ptr->episode.format++;
    EXPECT_EQ(SagaEpisode_GetSaveStatus(2), SAGA_SAVE_NEWER);
}

TEST("Saga: the next episode keeps the journey and forgets the places")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    enum Item heldItem = ITEM_LEFTOVERS;
    u32 trainerFlag = GetTrainerFlagFromId(TRAINER_ROXANNE_1);

    MakeFinishedEpisode1();
    PutInParty(SPECIES_ZAPDOS);
    SetMonData(mon, MON_DATA_HELD_ITEM, &heldItem);
    SagaInfluence_RegisterCaught(SPECIES_ZAPDOS);
    ClearBag();
    AddBagItem(ITEM_MASTER_BALL, 7);
    SetMoney(&gSaveBlock1Ptr->money, 123456);
    VarSet(VAR_SAGA_CHAPTER, 3);
    VarSet(VAR_SAGA_DIFFICULTY, 2);
    VarSet(VAR_MAP_SCENE_VERMILION_CITY, 3);
    FlagSet(FLAG_SAGA_VESPER_VERMILION);
    FlagSet(trainerFlag);
    SagaEpisode_StampSave(1);

    SagaEpisode_CarryOver(2);
    EXPECT_EQ(SagaEpisode_GetSaveStatus(2), SAGA_SAVE_CURRENT);
    // kept
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_ZAPDOS);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 60);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT(IsInfluenceOwned(INFLUENCE_ZAPDOS));
    EXPECT(CheckBagHasItem(ITEM_MASTER_BALL, 7));
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 123456);
    EXPECT_EQ(VarGet(VAR_SAGA_CHAPTER), 3);
    EXPECT_EQ(VarGet(VAR_SAGA_DIFFICULTY), 2);
    EXPECT(FlagGet(FLAG_SAGA_VESPER_VERMILION));
    EXPECT(SagaEpisode_WasChampionOf(REGION_KANTO));
    EXPECT(SagaEpisode_WasChampionOf(REGION_HOENN));
    EXPECT_EQ(gSaveBlock3Ptr->episode.badges[REGION_HOENN], 1);
    // forgotten
    EXPECT(!FlagGet(trainerFlag));
    EXPECT(!FlagGetInRegion(REGION_HOENN, FLAG_SYS_GAME_CLEAR));
    EXPECT_EQ(CountBadgesInRegion(REGION_HOENN), 0);
    EXPECT_EQ(VarGet(VAR_MAP_SCENE_VERMILION_CITY), 0);

    // Saving in episode 2 must not erase what episode 1 wrote.
    SagaEpisode_StampSave(2);
    EXPECT(SagaEpisode_WasChampionOf(REGION_HOENN));
    EXPECT_EQ(gSaveBlock3Ptr->episode.badges[REGION_HOENN], 1);
    EXPECT(SagaEpisode_WasChampionOf(REGION_JOHTO));
    EXPECT(!SagaEpisode_WasChampionOf(REGION_SINNOH));
    EXPECT_EQ(SagaEpisode_CountAllBadges(2), 1);
}

TEST("Saga: Pokemon left at a Day Care travel in the boxes")
{
    u32 box, pos, found = 0;
    bool32 fullBoxes;
    PARAMETRIZE { fullBoxes = FALSE; }
    PARAMETRIZE { fullBoxes = TRUE; }

    MakeFinishedEpisode1();
    PutInParty(SPECIES_PIDGEY);
    if (fullBoxes)
    {
        for (box = 0; box < TOTAL_BOXES_COUNT; box++)
            for (pos = 0; pos < IN_BOX_COUNT; pos++)
                *GetBoxedMonPtr(box, pos) = gParties[B_TRAINER_PLAYER][0].box;
    }
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_EEVEE, 40, 0, OTID_STRUCT_PLAYER_ID);
    gSaveBlock1Ptr->daycare.mons[1].mon = gParties[B_TRAINER_PLAYER][1].box; // second slot only
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_LAPRAS, 40, 0, OTID_STRUCT_PLAYER_ID);
    gSaveBlock1Ptr->route5DayCareMon.mon = gParties[B_TRAINER_PLAYER][1].box;
    ZeroMonData(&gParties[B_TRAINER_PLAYER][1]);

    MoveDaycareMonsToPC();
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            enum Species species = GetBoxMonData(GetBoxedMonPtr(box, pos), MON_DATA_SPECIES);
            found += (species == SPECIES_EEVEE || species == SPECIES_LAPRAS);
        }
    }
    EXPECT_EQ(found, fullBoxes ? 0 : 2);
    EXPECT_EQ(GetBoxMonData(&gSaveBlock1Ptr->route5DayCareMon.mon, MON_DATA_SPECIES), fullBoxes ? SPECIES_LAPRAS : SPECIES_NONE);
    EXPECT_EQ(CountPokemonInDaycare(&gSaveBlock1Ptr->daycare), fullBoxes ? 1 : 0);
    gSaveBlock1Ptr->route5DayCareMon = (struct DaycareMon){};
    memset(&gSaveBlock1Ptr->daycare, 0, sizeof(gSaveBlock1Ptr->daycare));
}

// Three vars and flags of Hoenn were left at 0, which reads and writes outside the save.
TEST("Saga: every var and flag that the scripts use exists")
{
    EXPECT_NE(VAR_ASH_GATHER_COUNT, 0);
    EXPECT_NE(VAR_CRUISE_STEP_COUNT, 0);
    EXPECT_NE(FLAG_SYS_TV_START, 0);
    EXPECT(GetVarPointer(VAR_SAGA_HOENN_STARTER_MON) != NULL);
}

TEST("Saga: Birch's gift does not change the team of Kanto's rival")
{
    FlagClear(FLAG_SAGA_HOENN_STARTER_KEPT);
    VarSet(VAR_SAGA_HOENN_STARTER_MON, 0);
    VarSet(VAR_STARTER_MON, 2);

    // A save that has not met Birch has nothing to split
    FlagClear(FLAG_RESCUED_BIRCH);
    SagaEpisode_SplitStarters();
    EXPECT(!FlagGet(FLAG_SAGA_HOENN_STARTER_KEPT));

    // One from version 2 that has: both regions used the same var
    FlagSet(FLAG_RESCUED_BIRCH);
    SagaEpisode_SplitStarters();
    EXPECT_EQ(VarGet(VAR_SAGA_HOENN_STARTER_MON), 2);

    // Afterwards they never touch each other
    VarSet(VAR_STARTER_MON, 1);
    SagaEpisode_SplitStarters();
    EXPECT_EQ(VarGet(VAR_SAGA_HOENN_STARTER_MON), 2);
    EXPECT_EQ(VarGet(VAR_STARTER_MON), 1);
}
