#ifndef GUARD_SAGA_INFLUENCE_H
#define GUARD_SAGA_INFLUENCE_H

#include "constants/field_move.h"
#include "constants/saga_influences.h"

// Lives in SaveBlock3. Everything the world remembers about legendary Pokemon.
struct SagaInfluenceSave
{
    u32 caught[4];         // one bit per INFLUENCE_*, never cleared
    u32 announced[4];      // already presented to the player
    u32 events[2];         // one bit per finished resonance (INFLUENCE_EVENT_*)
    u32 rewards;           // one bit per research reward already received
    u16 lastWishDay;       // Jirachi
    u16 lastBerryDay;      // Celebi
    u8 stepCounter;        // Suicune and Ho-Oh
    u8 barrier:1;          // Mewtwo
    u8 anomaly:1;          // Deoxys
    u8 unused:6;
    u8 reserved[18];
};

u32 SpeciesToInfluence(enum Species species);
bool32 IsInfluenceOwned(u32 influence);
bool32 IsInfluenceInParty(u32 influence);
bool32 IsInfluenceActive(u32 influence); // coded, and its requirement is met right now
u32 CountInfluencesOwned(void);
void SagaInfluence_RegisterCaught(enum Species species);

// Hooks called by the engine
u32 SagaInfluence_GetFieldMoveUser(enum FieldMove fieldMove);
bool32 SagaInfluence_CanUseFieldMove(enum FieldMove fieldMove);
bool32 SagaInfluence_BlocksWildEncounter(void);
bool32 SagaInfluence_TakeRarestEncounter(void);
bool32 SagaInfluence_IgnoresForcedMovement(u8 metatileBehavior);
const u8 *SagaInfluence_OnStep(void); // script to run, or NULL

extern const u8 Saga_EventScript_Compass[];

#endif // GUARD_SAGA_INFLUENCE_H
