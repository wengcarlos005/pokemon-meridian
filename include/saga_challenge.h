#ifndef GUARD_SAGA_CHALLENGE_H
#define GUARD_SAGA_CHALLENGE_H

struct Trainer;
struct TrainerMon;

void CreateNPCTrainerParty(struct Pokemon *party, u16 trainerNum); // src/battle_setup.c
u32 Saga_GetTrainerTier(u32 trainerId, u32 level);
u64 Saga_GetTrainerAIFlags(u32 trainerId, u64 flags);
enum Item Saga_GetTrainerBagItem(u32 trainerId, enum Item item);
void Saga_TrainPokemon(u32 trainerId, struct Pokemon *mon, const struct TrainerMon *data);
void Saga_EquipTrainerParty(u32 trainerId, struct Pokemon *party, u32 count);
u32 Saga_GetReinforcements(u32 trainerId, const struct Trainer *trainer, struct TrainerMon *extra, u32 room);
u32 Saga_ScaleShopPrice(enum Item item, u32 price);
const u16 *Saga_StockShop(const u16 *items);

#endif // GUARD_SAGA_CHALLENGE_H
