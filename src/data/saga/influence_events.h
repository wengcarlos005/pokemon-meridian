// Powers and resonances. Adding one = adding a line here (docs/saga/ARQUITETURA.md).

extern const u8 Saga_EventScript_NewInfluence[];
extern const u8 Saga_EventScript_CompassTrembles[];
extern const u8 Saga_EventScript_PowerHiddenPulse[];
extern const u8 Saga_EventScript_PowerBarrier[];
extern const u8 Saga_EventScript_PowerThunderTrail[];
extern const u8 Saga_EventScript_PowerRoar[];
extern const u8 Saga_EventScript_PowerBreathOfTime[];
extern const u8 Saga_EventScript_PowerSkyRoute[];
extern const u8 Saga_EventScript_PowerDeluge[];
extern const u8 Saga_EventScript_PowerScorchedLand[];
extern const u8 Saga_EventScript_PowerClearSkies[];
extern const u8 Saga_EventScript_PowerWish[];
extern const u8 Saga_EventScript_PowerAnomaly[];
extern const u8 Saga_EventScript_MansionBeforeTheFire[];
extern const u8 Saga_EventScript_LastDiary[];

static const struct InfluencePower sPowers[] =
{
    {INFLUENCE_ZAPDOS,   Saga_EventScript_PowerHiddenPulse},
    {INFLUENCE_MEWTWO,   Saga_EventScript_PowerBarrier},
    {INFLUENCE_RAIKOU,   Saga_EventScript_PowerThunderTrail},
    {INFLUENCE_ENTEI,    Saga_EventScript_PowerRoar},
    {INFLUENCE_CELEBI,   Saga_EventScript_PowerBreathOfTime},
    {INFLUENCE_LATIOS,   Saga_EventScript_PowerSkyRoute},
    {INFLUENCE_KYOGRE,   Saga_EventScript_PowerDeluge},
    {INFLUENCE_GROUDON,  Saga_EventScript_PowerScorchedLand},
    {INFLUENCE_RAYQUAZA, Saga_EventScript_PowerClearSkies},
    {INFLUENCE_JIRACHI,  Saga_EventScript_PowerWish},
    {INFLUENCE_DEOXYS,   Saga_EventScript_PowerAnomaly},
};

#define AT(map) .mapGroup = MAP_GROUP(map), .mapNum = MAP_NUM(map)
#define NEEDS1(a) .needs = {INFLUENCE_##a, INFLUENCE_NONE, INFLUENCE_NONE}
#define NEEDS2(a, b) .needs = {INFLUENCE_##a, INFLUENCE_##b, INFLUENCE_NONE}
#define NEEDS3(a, b, c) .needs = {INFLUENCE_##a, INFLUENCE_##b, INFLUENCE_##c}

// The index is saved: only append.
static const struct Resonance sResonances[] =
{
    [0] = {
        AT(MAP_POWER_PLANT), NEEDS1(ZAPDOS), .needsParty = TRUE,
        .species = SPECIES_RAIKOU, .level = 50,
        .text = COMPOUND_STRING("ZAPDOS spreads its wings. One after\nanother, the dead generators wake.\p"
                                "The charge has nowhere to go…\nSomething outruns it to get here!{PAUSE_UNTIL_PRESS}"),
    },
    [1] = {
        AT(MAP_POKEMON_MANSION_B1F), NEEDS1(MOLTRES), .needsParty = TRUE,
        .species = SPECIES_ENTEI, .level = 50,
        .text = COMPOUND_STRING("MOLTRES breathes on ashes that have\nbeen cold for years.\p"
                                "They glow again. A roar shakes the\nmansion from below!{PAUSE_UNTIL_PRESS}"),
    },
    [2] = {
        AT(MAP_ROUTE25), NEEDS1(ARTICUNO), .needsParty = TRUE,
        .species = SPECIES_SUICUNE, .level = 50,
        .text = COMPOUND_STRING("ARTICUNO calls the north wind down\nto the cape. The sea goes still.\p"
                                "Someone is walking on the water…{PAUSE_UNTIL_PRESS}"),
    },
    [3] = {
        AT(MAP_SEAFOAM_ISLANDS_B4F), NEEDS3(ARTICUNO, ZAPDOS, MOLTRES),
        .species = SPECIES_LUGIA, .level = 65,
        .text = COMPOUND_STRING("Ice, lightning and fire answer the\nCOMPASS at the same time.\p"
                                "The current stops. From the deepest\nwater, their guardian rises!{PAUSE_UNTIL_PRESS}"),
    },
    [4] = {
        AT(MAP_MT_EMBER_SUMMIT), NEEDS3(RAIKOU, ENTEI, SUICUNE),
        .species = SPECIES_HO_OH, .level = 65,
        .text = COMPOUND_STRING("Thunder, fire and rain once died in\na tower, and were given new life.\p"
                                "The one who gave it has come to see\nwho found them!{PAUSE_UNTIL_PRESS}"),
    },
    [5] = {
        AT(MAP_VIRIDIAN_FOREST), NEEDS2(LUGIA, HO_OH),
        .species = SPECIES_CELEBI, .level = 60,
        .text = COMPOUND_STRING("Sea and sky in balance. The forest\nholds its breath.\p"
                                "For a moment these trees are\nsaplings… and something giggles.{PAUSE_UNTIL_PRESS}"),
    },
    [6] = {
        AT(MAP_VERMILION_CITY), NEEDS1(MEWTWO), .needsParty = TRUE,
        .species = SPECIES_MEW, .level = 60,
        .text = COMPOUND_STRING("MEWTWO stops by the harbor. It is\nlooking at nothing at all.\p"
                                "“I know you are there,” it says\nwithout a voice. “You made me.”{PAUSE_UNTIL_PRESS}"),
    },
    [7] = {
        AT(MAP_POKEMON_MANSION_1F), NEEDS1(CELEBI), .needsParty = TRUE,
        .species = SPECIES_NONE, .script = Saga_EventScript_MansionBeforeTheFire,
    },
    [8] = {
        AT(MAP_SEALED_CHAMBER_INNER_ROOM), NEEDS3(REGIROCK, REGICE, REGISTEEL),
        .species = SPECIES_REGIGIGAS, .level = 65,
        .text = COMPOUND_STRING("Rock, ice and steel. The three keys\nare finally in one place.\p"
                                "The far wall was never a wall.\nIt was a back. It turns around!{PAUSE_UNTIL_PRESS}"),
    },
    [9] = {
        AT(MAP_SKY_PILLAR_TOP), NEEDS3(GROUDON, KYOGRE, RAYQUAZA),
        .species = SPECIES_DEOXYS_NORMAL, .level = 65,
        .text = COMPOUND_STRING("Land, sea and sky at peace. For the\nfirst time, the air is silent.\p"
                                "In that silence, a falling star\nchanges its course!{PAUSE_UNTIL_PRESS}"),
    },
    [10] = {
        AT(MAP_MOSSDEEP_CITY), NEEDS2(LATIAS, LATIOS),
        .species = SPECIES_JIRACHI, .level = 60,
        .text = COMPOUND_STRING("Brother and sister sing toward the\nwhite rock.\p"
                                "A thousand years is long enough to\nsleep. Three small tags flutter.{PAUSE_UNTIL_PRESS}"),
    },
    [11] = {
        AT(MAP_POKEMON_MANSION_3F), NEEDS1(MEW), .needsParty = TRUE,
        .species = SPECIES_NONE, .script = Saga_EventScript_LastDiary,
    },
};

// The index is saved: only append.
static const struct ResearchReward sResearchRewards[] =
{
    [0]  = {.count = 1,  .item = ITEM_LUCKY_EGG,    .text = COMPOUND_STRING("Your first legend! Do you feel how\nthe world leans toward you now?")},
    [1]  = {NEEDS3(ARTICUNO, ZAPDOS, MOLTRES), .item = ITEM_MASTER_BALL, .text = COMPOUND_STRING("The three birds of KANTO… Then their\nguardian must be watching you.")},
    [2]  = {NEEDS3(RAIKOU, ENTEI, SUICUNE), .item = ITEM_SACRED_ASH, .text = COMPOUND_STRING("The beasts trusted you. Somebody\nhigh above will want to know why.")},
    [3]  = {NEEDS2(LUGIA, HO_OH), .item = ITEM_GOLD_BOTTLE_CAP, .text = COMPOUND_STRING("Sea and sky together! No record says\nthat ever happened before.")},
    [4]  = {NEEDS2(MEWTWO, MEW), .item = ITEM_ABILITY_PATCH, .text = COMPOUND_STRING("The origin and its shadow. They have\na lot to say to each other.")},
    [5]  = {NEEDS3(REGIROCK, REGICE, REGISTEEL), .item = ITEM_ASSAULT_VEST, .text = COMPOUND_STRING("Three golems, three keys. So where is\nthe one who made them?")},
    [6]  = {NEEDS2(LATIAS, LATIOS), .item = ITEM_SOUL_DEW, .text = COMPOUND_STRING("They never travel apart. Thank you\nfor keeping them together.")},
    [7]  = {NEEDS3(GROUDON, KYOGRE, RAYQUAZA), .item = ITEM_MASTER_BALL, .text = COMPOUND_STRING("Land, sea and sky… You carry a whole\nclimate in your pockets!")},
    [8]  = {.count = 5,  .item = ITEM_AMULET_COIN,  .text = COMPOUND_STRING("Five entities! My colleagues no longer\nlaugh at my theory.")},
    [9]  = {.count = 10, .item = ITEM_SHINY_CHARM,  .text = COMPOUND_STRING("Ten! Now I am sure: they choose to\nbe found by you.")},
    [10] = {.count = 20, .item = ITEM_GOLD_BOTTLE_CAP, .text = COMPOUND_STRING("Twenty. When you walk in, every\ninstrument on this ship goes wild.")},
};
