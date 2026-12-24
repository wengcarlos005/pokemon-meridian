#ifndef GUARD_REGIONS_H
#define GUARD_REGIONS_H

#include "global.h"
#include "constants/regions.h"

enum KantoSubRegion GetKantoSubregion(u32 mapSecId);

static inline enum Region GetRegionForSectionId(u32 sectionId)
{
    if (sectionId >= MAPSEC_JOHTO_NEW_BARK_TOWN && sectionId <= MAPSEC_JOHTO_SILVER_PATH)
        return REGION_JOHTO;
    if (sectionId >= KANTO_MAPSEC_START && sectionId < MAPSEC_SPECIAL_AREA)
        return REGION_KANTO;
    return REGION_HOENN;
}

enum Region GetCurrentRegion(void);

#endif // GUARD_REGIONS_H
