#include "global.h"
#include "data.h"
#include "event_data.h"
#include "item.h"
#include "move.h"
#include "pokemon.h"
#include "saga_challenge.h"
#include "saga_trainer_style.h"
#include "config/battle.h"
#include "config/saga.h"
#include "constants/form_change_types.h"
#include "constants/hold_effects.h"
#include "constants/items.h"
#include "constants/saga_flags.h"
#include "constants/trainers.h"

// Trainers met on the road may bring a shiny Pokemon, a Mega Stone, a Z-Crystal or a Pokemon that
// can Gigantamax. Nothing here is random: a trainer always shows up with the same team.

#define SHOWY_LEVEL 60 // before this the player has no answer to a Mega Evolution

u32 Saga_TrainerHash(u32 trainerId, u32 salt)
{
    u32 h = (trainerId + 1) * 0x9E3779B1 + salt * 0x85EBCA77;

    h ^= h >> 15;
    h *= 0xC2B2AE3D;
    return h ^ (h >> 13);
}

enum TrainerStanding Saga_GetTrainerStanding(u32 trainerId)
{
    switch (GetTrainerClassFromId(trainerId))
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_CHAMPION_FRLG:
    case TRAINER_CLASS_RIVAL:
    case TRAINER_CLASS_RIVAL_LATE_FRLG:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_BOSS_FRLG:
        return STANDING_BOSS;
    case TRAINER_CLASS_COOLTRAINER:
    case TRAINER_CLASS_COOLTRAINER_2:
    case TRAINER_CLASS_COOLTRAINER_FRLG:
    case TRAINER_CLASS_EXPERT:
    case TRAINER_CLASS_DRAGON_TAMER:
    case TRAINER_CLASS_PKMN_RANGER:
    case TRAINER_CLASS_PKMN_RANGER_FRLG:
    case TRAINER_CLASS_BLACK_BELT:
    case TRAINER_CLASS_BLACK_BELT_FRLG:
    case TRAINER_CLASS_PSYCHIC:
    case TRAINER_CLASS_PSYCHIC_FRLG:
    case TRAINER_CLASS_GENTLEMAN:
    case TRAINER_CLASS_GENTLEMAN_FRLG:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_MAGMA_ADMIN:
        return STANDING_SKILLED;
    default:
        return STANDING_COMMON;
    }
}

bool32 Saga_IsTrainerMonShiny(u32 trainerId, u32 slot, bool32 isAce)
{
    enum TrainerStanding standing = Saga_GetTrainerStanding(trainerId);

    if (isAce && standing == STANDING_BOSS)
        return Saga_TrainerHash(trainerId, slot + 1) % 6 == 0;
    if (isAce && standing == STANDING_SKILLED)
        return Saga_TrainerHash(trainerId, slot + 1) % 12 == 0;
    return Saga_TrainerHash(trainerId, slot + 1) % 40 == 0;
}

// How many Pokemon the trainer really brings, with the company that joins it at high levels.
static u32 GetTeamSize(u32 trainerId)
{
    struct TrainerMon extra[1];
    u32 size = GetTrainerPartySizeFromId(trainerId);

    return size < 2 ? size + Saga_GetReinforcements(trainerId, GetTrainerStructFromId(trainerId), extra, 1) : size;
}

// Two against two: trainers written that way, everybody when the player asked for it on the ANCHOR
// COMPASS, and now and then somebody on the road. The player needs two Pokemon able to battle.
bool32 Saga_IsDoubleTrainerBattle(u32 trainerId)
{
    enum TrainerStanding standing;

    if (GetTrainerBattleType(trainerId) == TRAINER_BATTLE_TYPE_DOUBLES)
        return GetMonsStateToDoubles() == PLAYER_HAS_TWO_USABLE_MONS;
    if (TESTING || GetTeamSize(trainerId) < 2 || GetMonsStateToDoubles() != PLAYER_HAS_TWO_USABLE_MONS)
        return FALSE;
    if (FlagGet(FLAG_SAGA_DOUBLE_MODE))
        return TRUE;
    standing = Saga_GetTrainerStanding(trainerId);
    if (standing == STANDING_BOSS)
        return FALSE;
    return Saga_TrainerHash(trainerId, 99) % (standing == STANDING_SKILLED ? SAGA_DOUBLE_SKILLED_ONE_IN : SAGA_DOUBLE_COMMON_ONE_IN) == 0;
}

static enum Item GetMegaStoneFor(enum Species species, u32 hash)
{
    const struct FormChange *formChanges = GetSpeciesFormChanges(species);
    enum Item stones[2] = {ITEM_NONE, ITEM_NONE};
    u32 i, count = 0;

    for (i = 0; formChanges != NULL && formChanges[i].method != FORM_CHANGE_TERMINATOR; i++)
    {
        if (formChanges[i].method == FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM && count < ARRAY_COUNT(stones))
            stones[count++] = formChanges[i].param1;
    }
    return count == 0 ? ITEM_NONE : stones[hash % count];
}

// The crystal of the strongest move the Pokemon knows.
static enum Item GetZCrystalFor(struct Pokemon *mon)
{
    static const u16 sCrystals[NUMBER_OF_MON_TYPES] =
    {
        [TYPE_NORMAL] = ITEM_NORMALIUM_Z, [TYPE_FIGHTING] = ITEM_FIGHTINIUM_Z, [TYPE_FLYING] = ITEM_FLYINIUM_Z,
        [TYPE_POISON] = ITEM_POISONIUM_Z, [TYPE_GROUND] = ITEM_GROUNDIUM_Z, [TYPE_ROCK] = ITEM_ROCKIUM_Z,
        [TYPE_BUG] = ITEM_BUGINIUM_Z, [TYPE_GHOST] = ITEM_GHOSTIUM_Z, [TYPE_STEEL] = ITEM_STEELIUM_Z,
        [TYPE_FIRE] = ITEM_FIRIUM_Z, [TYPE_WATER] = ITEM_WATERIUM_Z, [TYPE_GRASS] = ITEM_GRASSIUM_Z,
        [TYPE_ELECTRIC] = ITEM_ELECTRIUM_Z, [TYPE_PSYCHIC] = ITEM_PSYCHIUM_Z, [TYPE_ICE] = ITEM_ICIUM_Z,
        [TYPE_DRAGON] = ITEM_DRAGONIUM_Z, [TYPE_DARK] = ITEM_DARKINIUM_Z, [TYPE_FAIRY] = ITEM_FAIRIUM_Z,
    };
    u32 i, power = 0;
    enum Item crystal = ITEM_NONE;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);

        if (move == MOVE_NONE || GetMovePower(move) <= power || sCrystals[GetMoveType(move)] == ITEM_NONE)
            continue;
        power = GetMovePower(move);
        crystal = sCrystals[GetMoveType(move)];
    }
    return crystal;
}

static bool32 HasShowOfItsOwn(struct Pokemon *mon)
{
    enum HoldEffect effect = GetItemHoldEffect(GetMonData(mon, MON_DATA_HELD_ITEM));

    return effect == HOLD_EFFECT_MEGA_STONE || effect == HOLD_EFFECT_Z_CRYSTAL
        || GetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR)
        || GetMonData(mon, MON_DATA_TERA_TYPE) != TYPE_MYSTERY;
}

// Runs over a trainer's team once it is made.
void Saga_DressTrainerParty(u32 trainerId, struct Pokemon *party, u32 count)
{
    u32 i, chance, options = 0, hash = Saga_TrainerHash(trainerId, 0);
    enum Item stone, crystal;
    struct Pokemon *ace;
    bool32 yes = TRUE, canGigantamax;

    if (trainerId == TRAINER_NONE || count == 0)
        return;
    ace = &party[count - 1];
    for (i = 0; i < count; i++)
    {
        if (Saga_IsTrainerMonShiny(trainerId, i, i == count - 1))
            SetMonData(&party[i], MON_DATA_IS_SHINY, &yes);
    }

    if (GetMonData(ace, MON_DATA_LEVEL) < SHOWY_LEVEL || GetMonData(ace, MON_DATA_HELD_ITEM) != ITEM_NONE)
        return;
    for (i = 0; i < count; i++)
    {
        if (HasShowOfItsOwn(&party[i]))
            return;
    }
    switch (Saga_GetTrainerStanding(trainerId))
    {
    case STANDING_BOSS:    chance = 100; break;
    case STANDING_SKILLED: chance = 45;  break;
    default:               chance = 12;  break;
    }
    if (hash % 100 >= chance)
        return;

    hash >>= 8;
    stone = GetMegaStoneFor(GetMonData(ace, MON_DATA_SPECIES), hash);
    crystal = GetZCrystalFor(ace);
    canGigantamax = FlagGet(B_FLAG_DYNAMAX_BATTLE) && GetGMaxTargetSpecies(GetMonData(ace, MON_DATA_SPECIES)) != GetMonData(ace, MON_DATA_SPECIES);
    options = (stone != ITEM_NONE) + canGigantamax;
    // A Mega Evolution or a Gigantamax, when the Pokemon has one, comes before a Z-Move.
    if (options == 0 || hash % 4 == 0)
    {
        if (crystal != ITEM_NONE)
        {
            SetMonData(ace, MON_DATA_HELD_ITEM, &crystal);
            return;
        }
        if (options == 0)
            return;
    }
    if (stone != ITEM_NONE && (!canGigantamax || (hash & 4)))
    {
        SetMonData(ace, MON_DATA_HELD_ITEM, &stone);
    }
    else
    {
        u32 level = MAX_DYNAMAX_LEVEL;

        SetMonData(ace, MON_DATA_DYNAMAX_LEVEL, &level);
        SetMonData(ace, MON_DATA_GIGANTAMAX_FACTOR, &yes);
        CalculateMonStats(ace);
    }
}
