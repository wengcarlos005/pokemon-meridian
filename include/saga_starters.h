#ifndef GUARD_SAGA_STARTERS_H
#define GUARD_SAGA_STARTERS_H

struct TrainerMon;

void Saga_LookIntoStarterBall(void);
const struct TrainerMon *Saga_SwapRivalStarter(u32 trainerId, const struct TrainerMon *mon, struct TrainerMon *copy);

#endif // GUARD_SAGA_STARTERS_H
