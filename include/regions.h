#ifndef GUARD_REGIONS_H
#define GUARD_REGIONS_H

#include "global.h"
#include "constants/regions.h"

enum KantoSubRegion GetKantoSubregion(u32 mapSecId);

static inline enum Region GetRegionForSectionId(u32 sectionId)
{
    if (sectionId >= MAPSEC_JOHTO_NEW_BARK_TOWN && sectionId <= MAPSEC_JOHTO_SILVER_PATH)
        return REGION_JOHTO;
    if (sectionId == MAPSEC_SAGA_ORANGE)
        return REGION_ORANGE;
    if (sectionId == MAPSEC_SAGA_HISUI)
        return REGION_HISUI;
    if (sectionId >= MAPSEC_SAGA_SINNOH && sectionId <= MAPSEC_SAGA_PALDEA)
        return sectionId == MAPSEC_SAGA_PALDEA ? REGION_PALDEA : REGION_SINNOH + (sectionId - MAPSEC_SAGA_SINNOH);
    if (sectionId >= KANTO_MAPSEC_START && sectionId < MAPSEC_SPECIAL_AREA)
        return REGION_KANTO;
    return REGION_HOENN;
}

enum Region GetCurrentRegion(void);

static inline bool32 RegionHasTownMap(enum Region region)
{
    return region == REGION_KANTO || region == REGION_HOENN;
}

#endif // GUARD_REGIONS_H
