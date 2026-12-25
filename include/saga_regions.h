#ifndef GUARD_SAGA_REGIONS_H
#define GUARD_SAGA_REGIONS_H

#include "constants/regions.h"

s32 Saga_GetRegionBank(enum Region region);
const u8 *Saga_GetPlaceName(u32 mapGroup, u32 mapNum);
u32 Saga_GetPlaceId(void);
void Saga_BlendPrimaryPalettes(void);

#endif // GUARD_SAGA_REGIONS_H
