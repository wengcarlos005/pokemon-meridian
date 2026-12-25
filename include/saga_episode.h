#ifndef GUARD_SAGA_EPISODE_H
#define GUARD_SAGA_EPISODE_H

#include "config/saga.h"
#include "constants/regions.h"

#define SAGA_SAVE_MAGIC     0x3144494D // "MID1"
#define SAGA_SAVE_FORMAT    1          // raise it whenever the save layout or the ids stored in it change

// Lives in SaveBlock3. The only description of past regions that later episodes can read:
// their flag banks are recycled by the regions of the new cartridge.
struct SagaEpisodeSave
{
    u32 magic;
    u8 format;
    u8 episode;          // cartridge that wrote the save
    u16 championOf;      // one bit per enum Region
    u8 badges[12];       // indexed by enum Region
    u8 mapRevision;      // maps the save was made with; see SAGA_MAP_REVISION
    u8 clock[10];        // struct SiiRtcInfo of the journey, as bytes: see src/fake_rtc.c
    u8 reserved[1];
};

enum SagaSaveStatus
{
    SAGA_SAVE_CURRENT,    // belongs to this episode
    SAGA_SAVE_TRANSFER,   // finished save of the previous episode
    SAGA_SAVE_UNFINISHED, // earlier episode, not ready to move on
    SAGA_SAVE_NEWER,      // written by a later episode or an unknown format
};

bool32 SagaEpisode_AreMapsOutdated(void);
void SagaEpisode_UpdateSavedPlaces(void);
void SagaEpisode_MakePartyStarterShiny(void);
void SagaEpisode_MakeStarterShiny(void);
void SagaEpisode_SplitStarters(void);
void SagaEpisode_StampSave(u32 episode);
u32 SagaEpisode_CountAllBadges(u32 episode);
bool32 SagaEpisode_IsFinished(u32 episode);
bool32 SagaEpisode_WasChampionOf(enum Region region);
enum SagaSaveStatus SagaEpisode_GetSaveStatus(u32 episode);
void SagaEpisode_CarryOver(u32 episode);
void SagaEpisode_StartTransferredGame(void);

extern const u8 Saga_EventScript_StartEpisode[];

#endif // GUARD_SAGA_EPISODE_H
