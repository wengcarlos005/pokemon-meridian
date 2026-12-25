#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_util.h"
#include "data.h"
#include "difficulty.h"
#include "event_data.h"
#include "item.h"
#include "move.h"
#include "pokemon.h"
#include "regions.h"
#include "saga_challenge.h"
#include "saga_progression.h"
#include "saga_trainer_style.h"
#include "constants/battle_ai.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/trainers.h"
#include "constants/pokemon.h"

// How well a trainer plays and how well their team was raised. Everything follows one number, the
// tier, that grows with the level of the journey and with who the trainer is. docs/saga/BALANCE.md
// Nothing here is random: a trainer always shows up with the same team, so losing teaches something.

#define TIER_MAX 5

struct Training
{
    u8 iv;          // at least this in every stat
    u8 mainEv;      // in the attacking stat and in speed (or HP, for the slow ones)
    u8 itemChance;  // of holding something, in %. From tier 2 the ace always does
};

static const struct Training sTraining[TIER_MAX + 1] =
{
    { 5,   0,   0},
    {12,   0,   0},
    {20,  60,  25},
    {31, 160,  50},
    {31, 252,  85},
    {31, 252, 100},
};

u32 Saga_GetTrainerTier(u32 trainerId, u32 level)
{
    enum DifficultyLevel difficulty = GetCurrentDifficultyLevel();
    s32 tier = level < 14 ? 0 : level < 40 ? 1 : level < 100 ? 2 : level < 300 ? 3 : 4;

    tier += Saga_GetTrainerStanding(trainerId);
    if (level < 20)
        tier = min(tier, level < 16 ? 1 : 2); // the first gym is a lesson, not an exam
    if (difficulty == DIFFICULTY_HARD)
        tier++;
    else if (difficulty == DIFFICULTY_EASY)
        tier--;
    return max(0, min(tier, TIER_MAX));
}

static UNUSED u32 GetTierOfTrainer(u32 trainerId)
{
    const struct TrainerMon *party = GetTrainerPartyFromId(trainerId);

    if (party == NULL || GetTrainerPartySizeFromId(trainerId) == 0)
        return 0;
    return Saga_GetTrainerTier(trainerId, ScaleTrainerLevel(trainerId, party[GetTrainerPartySizeFromId(trainerId) - 1].lvl));
}

// ---------------------------------------------------------------- the mind

u64 Saga_GetTrainerAIFlags(u32 trainerId, u64 flags)
{
#if IS_SAGA && !TESTING
    static const u64 sMinds[TIER_MAX + 1] =
    {
        [0] = AI_FLAG_BASIC_TRAINER,
        [1] = AI_FLAG_BASIC_TRAINER | AI_FLAG_TRY_TO_2HKO | AI_FLAG_SMART_MON_CHOICES,
        [2] = AI_FLAG_BASIC_TRAINER | AI_FLAG_TRY_TO_2HKO | AI_FLAG_SMART_MON_CHOICES | AI_FLAG_ASSUME_STAB | AI_FLAG_PP_STALL_PREVENTION,
        [3] = AI_FLAG_BASIC_TRAINER | AI_FLAG_TRY_TO_2HKO | AI_FLAG_SMART_SWITCHING | AI_FLAG_ASSUMPTIONS | AI_FLAG_PP_STALL_PREVENTION | AI_FLAG_SMART_TERA,
        [4] = AI_FLAG_BASIC_TRAINER | AI_FLAG_TRY_TO_2HKO | AI_FLAG_SMART_SWITCHING | AI_FLAG_ASSUMPTIONS | AI_FLAG_PP_STALL_PREVENTION | AI_FLAG_SMART_TERA | AI_FLAG_KNOW_OPPONENT_PARTY | AI_FLAG_RANDOMIZE_SWITCHIN,
        [5] = AI_FLAG_SMART_TRAINER | AI_FLAG_TRY_TO_2HKO | AI_FLAG_PREDICTION,
    };
    u32 tier;

    if (trainerId == TRAINER_NONE || trainerId >= TRAINERS_COUNT)
        return flags;
    tier = GetTierOfTrainer(trainerId);
    flags |= sMinds[tier];
    if (tier >= 3 && Saga_GetTrainerStanding(trainerId) == STANDING_BOSS)
        flags |= AI_FLAG_ACE_POKEMON;
#endif
    return flags;
}

// The bag of a leader follows the journey too.
enum Item Saga_GetTrainerBagItem(u32 trainerId, enum Item item)
{
#if IS_SAGA && !TESTING
    if ((item == ITEM_HYPER_POTION || item == ITEM_SUPER_POTION) && trainerId != TRAINER_NONE && GetTierOfTrainer(trainerId) == TIER_MAX
     && ScaleTrainerLevel(trainerId, GetTrainerPartyFromId(trainerId)[0].lvl) >= 100)
        return ITEM_FULL_RESTORE;
#endif
    return item;
}

// ---------------------------------------------------------------- the moves

static bool32 IsReliableAttack(enum Move move, u32 maxPower)
{
    u32 i, power = GetMovePower(move);

    if (power < 20 || power > maxPower || GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS || IsExplosionMove(move))
        return FALSE;
    switch (GetMoveEffect(move))
    {
    case EFFECT_OHKO:
    case EFFECT_FOCUS_PUNCH:
    case EFFECT_DREAM_EATER:
    case EFFECT_LAST_RESORT:
    case EFFECT_SYNCHRONOISE:
    case EFFECT_BELCH:
    case EFFECT_SNORE:
    case EFFECT_SPIT_UP:
    case EFFECT_FIRST_TURN_ONLY:
    case EFFECT_TWO_TURNS_ATTACK:
    case EFFECT_SEMI_INVULNERABLE:
    case EFFECT_SOLAR_BEAM:
    case EFFECT_FUTURE_SIGHT:
    case EFFECT_STEEL_ROLLER:
    case EFFECT_POLTERGEIST:
    case EFFECT_FAIL_IF_NOT_ARG_TYPE:
    case EFFECT_HYPERSPACE_FURY:
    case EFFECT_AURA_WHEEL:
    case EFFECT_FLING:
    case EFFECT_NATURAL_GIFT:
    case EFFECT_BEAK_BLAST:
    case EFFECT_SHELL_TRAP:
    case EFFECT_SKY_DROP:
    case EFFECT_MAX_HP_50_RECOIL:
    case EFFECT_CHLOROBLAST:
    case EFFECT_FINAL_GAMBIT:
    case EFFECT_ENDEAVOR:
    case EFFECT_SUCKER_PUNCH:
    case EFFECT_UPPER_HAND:
    case EFFECT_STRUGGLE:
        return FALSE;
    default:
        break;
    }
    for (i = 0; i < GetMoveAdditionalEffectCount(move); i++)
    {
        if (GetMoveAdditionalEffectById(move, i)->moveEffect == MOVE_EFFECT_RECHARGE)
            return FALSE;
    }
    return TRUE;
}

// What a move is worth in the hands of a species: power, accuracy, own type and the better attack.
static u32 GetAttackValue(enum Species species, enum Move move)
{
    u32 accuracy = GetMoveAccuracy(move), value = GetMovePower(move);

    if (IsMultiHitMove(move))
        value *= 3;
    else if (GetMoveStrikeCount(move) > 1)
        value *= GetMoveStrikeCount(move);
    value = min(value, 150) * (accuracy == 0 ? 100 : accuracy);
    if (GetMoveType(move) == gSpeciesInfo[species].types[0] || GetMoveType(move) == gSpeciesInfo[species].types[1])
        value = value * 3 / 2;
    return value * (GetMoveCategory(move) == DAMAGE_CATEGORY_PHYSICAL ? gSpeciesInfo[species].baseAttack : gSpeciesInfo[species].baseSpAttack) / 100;
}

// How many types a new attack hits hard that the chosen ones do not.
static u32 CountNewCoverage(enum Type type, const enum Move *chosen, u32 count)
{
    u32 i, gained = 0;
    enum Type foe;

    for (foe = TYPE_NORMAL; foe < NUMBER_OF_MON_TYPES; foe++)
    {
        if (foe == TYPE_MYSTERY || foe == TYPE_STELLAR || GetTypeModifier(type, foe) <= UQ_4_12(1.0))
            continue;
        for (i = 0; i < count && GetTypeModifier(GetMoveType(chosen[i]), foe) <= UQ_4_12(1.0); i++)
            ;
        gained += i == count;
    }
    return gained;
}

static const u16 sSupportMoves[] =
{
    MOVE_SWORDS_DANCE, MOVE_DRAGON_DANCE, MOVE_BULK_UP, // the first three want a physical attacker,
    MOVE_NASTY_PLOT, MOVE_CALM_MIND, MOVE_QUIVER_DANCE, // the next three a special one
    MOVE_SHELL_SMASH, MOVE_RECOVER, MOVE_ROOST, MOVE_SLACK_OFF, MOVE_SOFT_BOILED, MOVE_SYNTHESIS, MOVE_MORNING_SUN,
    MOVE_MOONLIGHT, MOVE_SPORE, MOVE_SLEEP_POWDER, MOVE_THUNDER_WAVE, MOVE_WILL_O_WISP, MOVE_LEECH_SEED,
    MOVE_STEALTH_ROCK, MOVE_YAWN, MOVE_TOXIC, // almost everybody can be taught the last one: only for who has nothing else
};

// Calls back over what the species can know at this level: what it learns alone and, from tier 3 on, what it can be taught.
static bool32 CanKnow(enum Species species, enum Move move, u32 level, bool32 taught)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    const u16 *teachable = GetSpeciesTeachableLearnset(species);
    u32 i;

    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move && learnset[i].level <= level)
            return TRUE;
    }
    for (i = 0; taught && teachable[i] != MOVE_UNAVAILABLE; i++)
    {
        if (teachable[i] == move)
            return TRUE;
    }
    return FALSE;
}

static void ConsiderAttack(enum Species species, enum Move move, const enum Move *chosen, u32 count, u32 maxPower, enum Move *best, u32 *bestValue)
{
    u32 i, value;

    for (i = 0; i < count; i++)
    {
        if (chosen[i] == move || GetMoveType(chosen[i]) == GetMoveType(move))
            return;
    }
    if (!IsReliableAttack(move, maxPower))
        return;
    value = GetAttackValue(species, move);
    if (count != 0)
        value = value * (2 + CountNewCoverage(GetMoveType(move), chosen, count)) / 2;
    if (value > *bestValue)
    {
        *bestValue = value;
        *best = move;
    }
}

static UNUSED void ChooseMoves(struct Pokemon *mon, u32 tier, u32 hash)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 level = GetMonData(mon, MON_DATA_LEVEL), maxPower = level >= 100 ? 250 : 40 + level;
    bool32 taught = tier >= 3, physical = gSpeciesInfo[species].baseAttack >= gSpeciesInfo[species].baseSpAttack;
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    const u16 *teachable = GetSpeciesTeachableLearnset(species);
    enum Move chosen[MAX_MON_MOVES] = {MOVE_NONE};
    u32 i, count = 0, attacks = MAX_MON_MOVES;
    enum Move support = MOVE_NONE;

    if (tier >= 3)
    {
        u32 found = 0;

        for (i = 0; i < ARRAY_COUNT(sSupportMoves); i++)
        {
            if ((i < 3 && !physical) || (i >= 3 && i < 6 && physical) || (sSupportMoves[i] == MOVE_TOXIC && found != 0)
             || !CanKnow(species, sSupportMoves[i], level, TRUE))
                continue;
            found++;
            if (hash % found == 0) // every one that fits has the same chance
                support = sSupportMoves[i];
        }
        if (support != MOVE_NONE)
            attacks--;
    }
    while (count < attacks)
    {
        enum Move best = MOVE_NONE;
        u32 value = 0;

        for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            if (learnset[i].level <= level)
                ConsiderAttack(species, learnset[i].move, chosen, count, maxPower, &best, &value);
        }
        for (i = 0; taught && teachable[i] != MOVE_UNAVAILABLE; i++)
            ConsiderAttack(species, teachable[i], chosen, count, maxPower, &best, &value);
        if (best == MOVE_NONE)
            break;
        chosen[count++] = best;
    }
    if (count < 2) // Ditto, Wobbuffet, Unown...: what they learn alone is what they are
        return;
    if (support != MOVE_NONE)
        chosen[count++] = support;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 pp, old = GetMonData(mon, MON_DATA_MOVE1 + i);

        if (i >= count) // a slot left over keeps the move it had, unless it was chosen above
        {
            u32 j;

            for (j = 0; j < count && chosen[j] != old; j++)
                ;
            chosen[i] = j == count ? old : MOVE_NONE;
        }
        pp = GetMovePP(chosen[i]);
        SetMonData(mon, MON_DATA_MOVE1 + i, &chosen[i]);
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
    }
}

// ---------------------------------------------------------------- the training

// Moves written for the original games, where a leader was at level 15: Tackle means nothing at 120.
// The teams written for the saga, and the leaders of Kanto with their plans, keep theirs.
static UNUSED bool32 HasOutdatedMoves(u32 trainerId, u32 level)
{
    return level >= 60 && trainerId < SAGA_TRAINERS_START && GetTrainerClassFromId(trainerId) != TRAINER_CLASS_LEADER_FRLG;
}

// Runs when a Pokemon of a trainer is made, before its stats are worked out.
void Saga_TrainPokemon(u32 trainerId, struct Pokemon *mon, const struct TrainerMon *data)
{
#if IS_SAGA && !TESTING
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 i, level = GetMonData(mon, MON_DATA_LEVEL), tier = Saga_GetTrainerTier(trainerId, level);
    const struct SpeciesInfo *info = &gSpeciesInfo[species];
    bool32 physical = info->baseAttack >= info->baseSpAttack, slow = info->baseSpeed < 55;

    for (i = 0; i < NUM_STATS; i++)
    {
        u32 iv = max(sTraining[tier].iv, GetMonData(mon, MON_DATA_HP_IV + i));

        SetMonData(mon, MON_DATA_HP_IV + i, &iv);
    }
    if (data->ev == NULL && sTraining[tier].mainEv != 0)
    {
        u32 ev = sTraining[tier].mainEv;

        SetMonData(mon, physical ? MON_DATA_ATK_EV : MON_DATA_SPATK_EV, &ev);
        SetMonData(mon, slow ? MON_DATA_HP_EV : MON_DATA_SPEED_EV, &ev);
    }
    if (tier >= 3 && data->nature == NATURE_HARDY)
    {
        u32 nature = physical ? (slow ? NATURE_ADAMANT : NATURE_JOLLY) : (slow ? NATURE_MODEST : NATURE_TIMID);

        SetMonData(mon, MON_DATA_HIDDEN_NATURE, &nature);
    }
    if (tier >= 2 && level >= 25 && (data->moves[0] == MOVE_NONE || HasOutdatedMoves(trainerId, level)))
        ChooseMoves(mon, tier, Saga_TrainerHash(trainerId, species));
#endif
}

// ---------------------------------------------------------------- what they hold

static const u16 sTypeItems[NUMBER_OF_MON_TYPES] =
{
    [TYPE_NORMAL] = ITEM_SILK_SCARF, [TYPE_FIGHTING] = ITEM_BLACK_BELT, [TYPE_FLYING] = ITEM_SHARP_BEAK,
    [TYPE_POISON] = ITEM_POISON_BARB, [TYPE_GROUND] = ITEM_SOFT_SAND, [TYPE_ROCK] = ITEM_HARD_STONE,
    [TYPE_BUG] = ITEM_SILVER_POWDER, [TYPE_GHOST] = ITEM_SPELL_TAG, [TYPE_STEEL] = ITEM_METAL_COAT,
    [TYPE_FIRE] = ITEM_CHARCOAL, [TYPE_WATER] = ITEM_MYSTIC_WATER, [TYPE_GRASS] = ITEM_MIRACLE_SEED,
    [TYPE_ELECTRIC] = ITEM_MAGNET, [TYPE_PSYCHIC] = ITEM_TWISTED_SPOON, [TYPE_ICE] = ITEM_NEVER_MELT_ICE,
    [TYPE_DRAGON] = ITEM_DRAGON_FANG, [TYPE_DARK] = ITEM_BLACK_GLASSES, [TYPE_FAIRY] = ITEM_FAIRY_FEATHER,
};

// Gives something to hold to whoever has empty hands.
void Saga_EquipTrainerParty(u32 trainerId, struct Pokemon *party, u32 count)
{
#if IS_SAGA && !TESTING
    static const u16 sHeldItems[] = {ITEM_NONE, ITEM_LEFTOVERS, ITEM_LIFE_ORB, ITEM_FOCUS_SASH, ITEM_SITRUS_BERRY, ITEM_EXPERT_BELT, ITEM_LUM_BERRY, ITEM_ROCKY_HELMET};
    u32 i, start = Saga_TrainerHash(trainerId, 50);

    if (trainerId == TRAINER_NONE)
        return;
    for (i = 0; i < count; i++)
    {
        u32 tier = Saga_GetTrainerTier(trainerId, GetMonData(&party[i], MON_DATA_LEVEL)), chance = sTraining[tier].itemChance;
        enum Item item;

        item = GetMonData(&party[i], MON_DATA_HELD_ITEM);
        if (item != ITEM_NONE && !(item == ITEM_ORAN_BERRY && tier >= 3)) // 10 HP are nothing by then
            continue;
        if (!(tier >= 2 && i == count - 1) && Saga_TrainerHash(trainerId, 60 + i) % 100 >= chance)
            continue;
        item = tier < 3 ? ITEM_SITRUS_BERRY : sHeldItems[(start + i) % ARRAY_COUNT(sHeldItems)]; // no two alike in a team
        if (item == ITEM_NONE)
            item = sTypeItems[gSpeciesInfo[GetMonData(&party[i], MON_DATA_SPECIES)].types[0]];
        SetMonData(&party[i], MON_DATA_HELD_ITEM, &item);
    }
#endif
}

// ---------------------------------------------------------------- the size of the team

// Fully grown Pokemon of every type, to complete the teams of the later regions without leaving their theme.
static const u16 sReinforcements[NUMBER_OF_MON_TYPES][6] =
{
    [TYPE_NORMAL]   = {SPECIES_SNORLAX, SPECIES_STARAPTOR, SPECIES_URSARING, SPECIES_PORYGON_Z, SPECIES_CINCCINO, SPECIES_BLISSEY},
    [TYPE_FIGHTING] = {SPECIES_LUCARIO, SPECIES_MACHAMP, SPECIES_CONKELDURR, SPECIES_HERACROSS, SPECIES_MIENSHAO, SPECIES_BRELOOM},
    [TYPE_FLYING]   = {SPECIES_STARAPTOR, SPECIES_CORVIKNIGHT, SPECIES_GYARADOS, SPECIES_TALONFLAME, SPECIES_GLISCOR, SPECIES_TOGEKISS},
    [TYPE_POISON]   = {SPECIES_CROBAT, SPECIES_NIDOKING, SPECIES_ROSERADE, SPECIES_DRAPION, SPECIES_TOXAPEX, SPECIES_GENGAR},
    [TYPE_GROUND]   = {SPECIES_GARCHOMP, SPECIES_EXCADRILL, SPECIES_MAMOSWINE, SPECIES_HIPPOWDON, SPECIES_KROOKODILE, SPECIES_SWAMPERT},
    [TYPE_ROCK]     = {SPECIES_TYRANITAR, SPECIES_RHYPERIOR, SPECIES_GIGALITH, SPECIES_LYCANROC_MIDDAY, SPECIES_AERODACTYL, SPECIES_TYRANTRUM},
    [TYPE_BUG]      = {SPECIES_SCIZOR, SPECIES_VOLCARONA, SPECIES_GALVANTULA, SPECIES_HERACROSS, SPECIES_YANMEGA, SPECIES_GOLISOPOD},
    [TYPE_GHOST]    = {SPECIES_GENGAR, SPECIES_CHANDELURE, SPECIES_DUSKNOIR, SPECIES_GOLURK, SPECIES_MIMIKYU_DISGUISED, SPECIES_FROSLASS},
    [TYPE_STEEL]    = {SPECIES_METAGROSS, SPECIES_LUCARIO, SPECIES_EXCADRILL, SPECIES_FERROTHORN, SPECIES_CORVIKNIGHT, SPECIES_MAGNEZONE},
    [TYPE_FIRE]     = {SPECIES_ARCANINE, SPECIES_MAGMORTAR, SPECIES_CHANDELURE, SPECIES_VOLCARONA, SPECIES_TALONFLAME, SPECIES_HOUNDOOM},
    [TYPE_WATER]    = {SPECIES_GYARADOS, SPECIES_MILOTIC, SPECIES_KINGDRA, SPECIES_STARMIE, SPECIES_FLOATZEL, SPECIES_SWAMPERT},
    [TYPE_GRASS]    = {SPECIES_ROSERADE, SPECIES_BRELOOM, SPECIES_FERROTHORN, SPECIES_TANGROWTH, SPECIES_LUDICOLO, SPECIES_LEAFEON},
    [TYPE_ELECTRIC] = {SPECIES_LUXRAY, SPECIES_ELECTIVIRE, SPECIES_MAGNEZONE, SPECIES_JOLTEON, SPECIES_GALVANTULA, SPECIES_EELEKTROSS},
    [TYPE_PSYCHIC]  = {SPECIES_ALAKAZAM, SPECIES_GARDEVOIR, SPECIES_METAGROSS, SPECIES_REUNICLUS, SPECIES_ESPEON, SPECIES_GALLADE},
    [TYPE_ICE]      = {SPECIES_MAMOSWINE, SPECIES_WEAVILE, SPECIES_GLACEON, SPECIES_FROSLASS, SPECIES_ABOMASNOW, SPECIES_LAPRAS},
    [TYPE_DRAGON]   = {SPECIES_GARCHOMP, SPECIES_DRAGONITE, SPECIES_HAXORUS, SPECIES_SALAMENCE, SPECIES_FLYGON, SPECIES_GOODRA},
    [TYPE_DARK]     = {SPECIES_TYRANITAR, SPECIES_HYDREIGON, SPECIES_WEAVILE, SPECIES_KROOKODILE, SPECIES_HONCHKROW, SPECIES_BISHARP},
    [TYPE_FAIRY]    = {SPECIES_GARDEVOIR, SPECIES_TOGEKISS, SPECIES_SYLVEON, SPECIES_AZUMARILL, SPECIES_MIMIKYU_DISGUISED, SPECIES_GRANBULL},
};

static UNUSED u32 GetWantedPartySize(u32 trainerId, u32 level)
{
    enum TrainerStanding standing = Saga_GetTrainerStanding(trainerId);

    if (level < 100)
        return 0;
    if (standing == STANDING_BOSS)
        return level < 200 ? 4 : level < 400 ? 5 : 6;
    if (standing == STANDING_SKILLED)
        return level < 300 ? 3 : 4;
    return level < 300 ? 2 : 3;
}

// Fills `extra` with who comes along besides the written team, and says how many.
u32 Saga_GetReinforcements(u32 trainerId, const struct Trainer *trainer, struct TrainerMon *extra, u32 room)
{
    u32 count = 0;
#if IS_SAGA && !TESTING
    const struct TrainerMon *ace = &trainer->party[trainer->partySize - 1];
    u32 i, j, wanted, hash = Saga_TrainerHash(trainerId, 70);
    u32 types[2] = {0};
    enum Type type;

    if (trainerId == TRAINER_NONE || trainer->partySize == 0 || trainer->poolSize != 0)
        return 0;
    wanted = min(GetWantedPartySize(trainerId, ScaleTrainerLevel(trainerId, ace->lvl)), trainer->partySize + room);

    // The type most of the team shares with the ace is the theme of the trainer.
    for (i = 0; i < trainer->partySize; i++)
    {
        const struct SpeciesInfo *info = &gSpeciesInfo[trainer->party[i].species];

        for (j = 0; j < ARRAY_COUNT(types); j++)
            types[j] += info->types[0] == gSpeciesInfo[ace->species].types[j] || info->types[1] == gSpeciesInfo[ace->species].types[j];
    }
    type = gSpeciesInfo[ace->species].types[types[1] > types[0]];

    for (i = 0; i < ARRAY_COUNT(sReinforcements[0]) && trainer->partySize + count < wanted; i++)
    {
        enum Species species = sReinforcements[type][(hash + i) % ARRAY_COUNT(sReinforcements[0])];

        for (j = 0; j < trainer->partySize && trainer->party[j].species != species; j++)
            ;
        if (species == SPECIES_NONE || !IsSpeciesEnabled(species) || j != trainer->partySize)
            continue;
        extra[count] = trainer->party[0];
        extra[count].nickname = NULL;
        extra[count].ev = NULL;
        extra[count].species = species;
        extra[count].heldItem = ITEM_NONE;
        extra[count].ability = ABILITY_NONE;
        extra[count].gender = TRAINER_MON_RANDOM_GENDER;
        extra[count].nature = NATURE_HARDY;
        extra[count].isShiny = FALSE;
        extra[count].gigantamaxFactor = FALSE;
        extra[count].shouldUseDynamax = FALSE;
        extra[count].teraType = TYPE_NONE;
        for (j = 0; j < MAX_MON_MOVES; j++)
            extra[count].moves[j] = MOVE_NONE;
        count++;
    }
#endif
    return count;
}

// ---------------------------------------------------------------- the marts

// Medicine and balls cost 15% more for every hundred levels of the journey.
u32 Saga_ScaleShopPrice(enum Item item, u32 price)
{
#if IS_SAGA && !TESTING
    enum Pocket pocket = GetItemPocket(item);

    if (item == ITEM_RARE_CANDY)
        return SAGA_RARE_CANDY_PRICE;
    if (item == ITEM_SITRUS_BERRY) // a quarter of the HP at any level
        price = 800;
    if (item == ITEM_ESCAPE_ROPE) // has no price in the newer games
        price = 550;
    if ((pocket == POCKET_POKE_BALLS || (pocket == POCKET_ITEMS && GetItemBattleUsage(item) != 0)) && price != 0)
        price += price * 15 * (GetPartyReferenceLevel() / 100) / 100;
#endif
    return price;
}

// A mart that sells balls also has a shelf that grows with the badges of the region and with the journey.
const u16 *Saga_StockShop(const u16 *items)
{
#if IS_SAGA && !TESTING
    static const struct { u16 item; u8 badges; u8 hundreds; } sShelf[] =
    {
        {ITEM_RARE_CANDY, 1, 0}, {ITEM_X_ATTACK, 2, 0}, {ITEM_X_SP_ATK, 2, 0}, {ITEM_X_SPEED, 2, 0}, {ITEM_FULL_RESTORE, 5, 1}, {ITEM_MAX_REVIVE, 6, 1},
        {ITEM_PROTEIN, 3, 0}, {ITEM_CALCIUM, 3, 0}, {ITEM_CARBOS, 3, 0}, {ITEM_HP_UP, 3, 0}, {ITEM_MAX_ELIXIR, 6, 2}, {ITEM_SITRUS_BERRY, 2, 0},
        {ITEM_LEFTOVERS, 4, 1}, {ITEM_EXPERT_BELT, 5, 1}, {ITEM_FOCUS_SASH, 5, 1}, {ITEM_LIFE_ORB, 6, 1}, {ITEM_ASSAULT_VEST, 6, 2}, {ITEM_ROCKY_HELMET, 6, 2},
    };
    static EWRAM_DATA u16 sStock[48] = {0};
    u32 i, j, count, badges = CountBadgesInRegion(GetCurrentRegion()), hundreds = GetPartyReferenceLevel() / 100;
    bool32 balls = FALSE;

    for (count = 0; items[count] != ITEM_NONE; count++)
    {
        if (count >= ARRAY_COUNT(sStock) - ARRAY_COUNT(sShelf) - 1)
            return items;
        sStock[count] = items[count];
        balls |= GetItemPocket(items[count]) == POCKET_POKE_BALLS;
    }
    if (!balls)
        return items;
    for (i = 0; i < ARRAY_COUNT(sShelf); i++)
    {
        if (badges < sShelf[i].badges && hundreds <= sShelf[i].hundreds)
            continue;
        for (j = 0; j < count && sStock[j] != sShelf[i].item; j++)
            ;
        if (j == count)
            sStock[count++] = sShelf[i].item;
    }
    sStock[count] = ITEM_NONE;
    return sStock;
#else
    return items;
#endif
}

// Writes down the team of trainer VAR_0x8004 for tools/saga/teams.py.
#if IS_SAGA && !defined(NDEBUG)
struct TeamLine
{
    u16 species, level, item, moves[MAX_MON_MOVES], stats[NUM_STATS], tier;
};

EWRAM_DATA struct TeamLine gSagaTestTeam[PARTY_SIZE] = {0};

void Saga_Test_DumpTeam(void)
{
    u32 i, j;

    CreateNPCTrainerParty(gParties[B_TRAINER_OPPONENT_A], gSpecialVar_0x8004);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];

        gSagaTestTeam[i].species = GetMonData(mon, MON_DATA_SPECIES);
        gSagaTestTeam[i].level = GetMonData(mon, MON_DATA_LEVEL);
        gSagaTestTeam[i].item = GetMonData(mon, MON_DATA_HELD_ITEM);
        gSagaTestTeam[i].tier = GetTierOfTrainer(gSpecialVar_0x8004);
        for (j = 0; j < MAX_MON_MOVES; j++)
            gSagaTestTeam[i].moves[j] = GetMonData(mon, MON_DATA_MOVE1 + j);
        for (j = 0; j < NUM_STATS; j++)
            gSagaTestTeam[i].stats[j] = GetMonData(mon, MON_DATA_MAX_HP + j);
    }
}
#endif
