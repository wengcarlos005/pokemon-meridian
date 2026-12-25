#include "global.h"
#include "data.h"
#include "event_data.h"
#include "saga_starters.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/saga_vars.h"
#include "constants/species.h"
#include "constants/trainers.h"
#include "constants/vars.h"

// Oak keeps the starters of three regions. The set taken (VAR_SAGA_STARTER_SET: 0 Kanto, 1 Johto,
// 2 Hoenn) decides what is inside the three balls of the lab, and which line the rival raises.

#define SET_COUNT 3
#define STAGE_COUNT 3

// In the order of VAR_STARTER_MON: Grass, Water, Fire.
static const enum Species sStarters[SET_COUNT][3][STAGE_COUNT] =
{
    {
        {SPECIES_BULBASAUR, SPECIES_IVYSAUR, SPECIES_VENUSAUR},
        {SPECIES_SQUIRTLE, SPECIES_WARTORTLE, SPECIES_BLASTOISE},
        {SPECIES_CHARMANDER, SPECIES_CHARMELEON, SPECIES_CHARIZARD},
    },
    {
        {SPECIES_CHIKORITA, SPECIES_BAYLEEF, SPECIES_MEGANIUM},
        {SPECIES_TOTODILE, SPECIES_CROCONAW, SPECIES_FERALIGATR},
        {SPECIES_CYNDAQUIL, SPECIES_QUILAVA, SPECIES_TYPHLOSION},
    },
    {
        {SPECIES_TREECKO, SPECIES_GROVYLE, SPECIES_SCEPTILE},
        {SPECIES_MUDKIP, SPECIES_MARSHTOMP, SPECIES_SWAMPERT},
        {SPECIES_TORCHIC, SPECIES_COMBUSKEN, SPECIES_BLAZIKEN},
    },
};

// What the last stage holds when the rival's data gives it a Mega Stone.
static const enum Item sStones[SET_COUNT][3] =
{
    {ITEM_VENUSAURITE, ITEM_BLASTOISINITE, ITEM_CHARIZARDITE_X},
    {ITEM_MEGANIUMITE, ITEM_FERALIGITE, ITEM_CHARCOAL},
    {ITEM_SCEPTILITE, ITEM_SWAMPERTITE, ITEM_BLAZIKENITE},
};

static u32 StarterSet(void)
{
    u32 set = VarGet(VAR_SAGA_STARTER_SET);

    return set < SET_COUNT ? set : 0;
}

// VAR_TEMP_1: which ball. Sets VAR_TEMP_2, the Pokemon inside, and VAR_TEMP_3, the one that beats it.
void Saga_LookIntoStarterBall(void)
{
    static const u8 sCounters[] = {2, 0, 1};
    u32 ball = VarGet(VAR_TEMP_1);

    if (ball >= ARRAY_COUNT(sCounters))
        ball = 0;
    VarSet(VAR_TEMP_2, sStarters[StarterSet()][ball][0]);
    VarSet(VAR_TEMP_3, sStarters[StarterSet()][sCounters[ball]][0]);
}

static bool32 IsKantoRival(u32 trainerId)
{
    switch (trainerId)
    {
    case TRAINER_CHAMPION_FIRST_SQUIRTLE:
    case TRAINER_CHAMPION_FIRST_BULBASAUR:
    case TRAINER_CHAMPION_FIRST_CHARMANDER:
    case TRAINER_CHAMPION_REMATCH_SQUIRTLE:
    case TRAINER_CHAMPION_REMATCH_BULBASAUR:
    case TRAINER_CHAMPION_REMATCH_CHARMANDER:
        return TRUE;
    default:
        return GetTrainerClassFromId(trainerId) == TRAINER_CLASS_RIVAL_EARLY_FRLG
            || GetTrainerClassFromId(trainerId) == TRAINER_CLASS_RIVAL_LATE_FRLG;
    }
}

// The rival's teams were written with the starters of Kanto: the same stage of the line that was
// left on Oak's table takes their place, with the moves of its level.
const struct TrainerMon *Saga_SwapRivalStarter(u32 trainerId, const struct TrainerMon *mon, struct TrainerMon *copy)
{
    u32 set = StarterSet(), line, stage;

    if (set == 0 || trainerId == TRAINER_NONE || !IsKantoRival(trainerId))
        return mon;
    for (line = 0; line < 3; line++)
    {
        for (stage = 0; stage < STAGE_COUNT; stage++)
        {
            if (mon->species != sStarters[0][line][stage])
                continue;
            *copy = *mon;
            copy->species = sStarters[set][line][stage];
            copy->ability = ABILITY_NONE;
            copy->gigantamaxFactor = FALSE;
            memset(copy->moves, 0, sizeof(copy->moves));
            if (copy->heldItem != ITEM_NONE && stage == STAGE_COUNT - 1)
                copy->heldItem = sStones[set][line];
            return copy;
        }
    }
    return mon;
}
