#ifndef GUARD_SAGA_PROGRESSION_H
#define GUARD_SAGA_PROGRESSION_H

#include "constants/regions.h"

// How every region of the saga maps the levels written in its data files
// (always the original 1-100 scale) to the levels seen in game.
struct SagaRegionProfile
{
    u16 minLevel;      // level at the start of the region
    u16 maxLevel;      // level of its hardest post-game battle
    u8 championLevel;  // level of the Champion's ace in the original data
};

const struct SagaRegionProfile *GetSagaRegionProfile(enum Region region);
u32 RegionScaleLevel(enum Region region, u32 dataLevel);
u32 GetTrainerRegion(u32 trainerId);
u32 ScaleTrainerLevel(u32 trainerId, u32 dataLevel);
enum Species GetSpeciesForScaledLevel(enum Species species, u32 level);
u32 ScaleWildLevel(u32 dataLevel);
u32 GetPartyReferenceLevel(void);
u32 CountBadgesInRegion(enum Region region);

u32 GetSagaMapWeather(void);
const u8 *SagaProgression_TryReward(void);

extern const u8 Saga_EventScript_CatchReward[];
extern const u8 Saga_EventScript_BattleReward[];

#endif // GUARD_SAGA_PROGRESSION_H
