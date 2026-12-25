#ifndef GUARD_SAGA_TRAINER_STYLE_H
#define GUARD_SAGA_TRAINER_STYLE_H

enum TrainerStanding
{
    STANDING_COMMON,
    STANDING_SKILLED,
    STANDING_BOSS,
};

u32 Saga_TrainerHash(u32 trainerId, u32 salt);
enum TrainerStanding Saga_GetTrainerStanding(u32 trainerId);
bool32 Saga_IsDoubleTrainerBattle(u32 trainerId);
bool32 Saga_IsTrainerMonShiny(u32 trainerId, u32 slot, bool32 isAce);
void Saga_DressTrainerParty(u32 trainerId, struct Pokemon *party, u32 count);

#endif // GUARD_SAGA_TRAINER_STYLE_H
