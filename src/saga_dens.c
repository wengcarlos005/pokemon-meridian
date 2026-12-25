#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "pokemon.h"
#include "rtc.h"
#include "saga_progression.h"
#include "script_pokemon_util.h"
#include "constants/items.h"
#include "constants/saga_flags.h"
#include "constants/saga_vars.h"
#include "constants/species.h"
#include "constants/vars.h"

// Dens of Galar: once a day each one shelters a wild Pokemon that can Gigantamax, and does.
// The scripts are in data/scripts/saga_dens.inc; VAR_0x8004 holds the number of the den.

static const u16 sDenSpecies[] =
{
    SPECIES_CORVIKNIGHT, SPECIES_ORBEETLE, SPECIES_DREDNAW, SPECIES_COALOSSAL, SPECIES_FLAPPLE,
    SPECIES_APPLETUN, SPECIES_SANDACONDA, SPECIES_TOXTRICITY_AMPED, SPECIES_CENTISKORCH,
    SPECIES_HATTERENE, SPECIES_GRIMMSNARL, SPECIES_ALCREMIE_STRAWBERRY_VANILLA_CREAM,
    SPECIES_COPPERAJAH, SPECIES_DURALUDON,
};

static enum Species DenSpecies(u32 den)
{
    u32 mix = gLocalTime.days * 7 + den * 5 + gSaveBlock2Ptr->playerTrainerId[0];

    return sDenSpecies[mix % ARRAY_COUNT(sDenSpecies)];
}

// VAR_RESULT: whether something is inside. VAR_0x8005: what.
void Saga_LookIntoDen(void)
{
    RtcCalcLocalTime();
    if (VarGet(VAR_SAGA_DEN_DAY) != (u16)(gLocalTime.days + 1))
    {
        VarSet(VAR_SAGA_DEN_DAY, gLocalTime.days + 1);
        VarSet(VAR_SAGA_DENS_DONE, 0);
    }
    gSpecialVar_0x8005 = DenSpecies(gSpecialVar_0x8004);
    gSpecialVar_Result = !(VarGet(VAR_SAGA_DENS_DONE) & (1 << gSpecialVar_0x8004));
}

void Saga_MakeDenMon(void)
{
    static const u16 sBadges[] = {FLAG_BADGE01_GET, FLAG_BADGE02_GET, FLAG_BADGE03_GET, FLAG_BADGE04_GET, FLAG_BADGE05_GET, FLAG_BADGE06_GET, FLAG_BADGE07_GET, FLAG_BADGE08_GET};
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 i, badges = 0, level;
    bool32 yes = TRUE;

    for (i = 0; i < ARRAY_COUNT(sBadges); i++)
        badges += FlagGet(sBadges[i]);
    CreateScriptedWildMon(gSpecialVar_0x8005, ScaleWildLevel(18 + badges * 5), ITEM_NONE);
    level = MAX_DYNAMAX_LEVEL;
    SetMonData(mon, MON_DATA_DYNAMAX_LEVEL, &level);
    SetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR, &yes);
    CalculateMonStats(mon);
    FlagSet(FLAG_SAGA_DEN_BATTLE);
}

void Saga_CloseDen(void)
{
    VarSet(VAR_SAGA_DENS_DONE, VarGet(VAR_SAGA_DENS_DONE) | (1 << gSpecialVar_0x8004));
}
