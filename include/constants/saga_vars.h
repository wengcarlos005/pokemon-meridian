// Saga-only vars. Included from constants/vars.h (needs SAGA_VARS_START).

#define VAR_SAGA_CHAPTER                    (SAGA_VARS_START + 0x00) // enum SagaChapter
#define VAR_SAGA_CUP_ROUND                  (SAGA_VARS_START + 0x01)
#define VAR_SAGA_CUP_BEST                   (SAGA_VARS_START + 0x02)
#define VAR_SAGA_DIFFICULTY                 (SAGA_VARS_START + 0x03) // enum DifficultyLevel

// Kanto's rival counters VAR_STARTER_MON, so Birch's gift is kept apart from Oak's.
#define VAR_SAGA_HOENN_STARTER_MON          (SAGA_VARS_START + 0x04)

// Rewards of the journey already given, see src/saga_progression.c
#define VAR_SAGA_CATCH_REWARDS              (SAGA_VARS_START + 0x05)
#define VAR_SAGA_BATTLE_REWARDS             (SAGA_VARS_START + 0x06)

// Whose starters Oak put on the table: 0 Kanto, 1 Johto, 2 Hoenn. See src/saga_starters.c
#define VAR_SAGA_STARTER_SET                (SAGA_VARS_START + 0x07)

// Dens of Galar, see src/saga_dens.c
#define VAR_SAGA_DEN_DAY                    (SAGA_VARS_START + 0x08) // the day the dens were last filled, plus one
#define VAR_SAGA_DENS_DONE                  (SAGA_VARS_START + 0x09) // one bit per den

// Towns already visited, one bit per town and one var per region: Johto, then the banks of
// Saga_GetRegionBank in order. Kanto and Hoenn have flags of their own. See src/saga_map.c
#define VAR_SAGA_VISITED_FIRST              (SAGA_VARS_START + 0x0A)
#define VAR_SAGA_VISITED_LAST               (SAGA_VARS_START + 0x12)

#define SAGA_VARS_COUNT                     0x20
