#include "global.h"
#include "event_data.h"
#include "field_move.h"
#include "main.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "pokemon.h"
#include "regions.h"
#include "saga_influence.h"
#include "saga_progression.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/field_move.h"
#include "constants/metatile_behaviors.h"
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
