// Saga-only vars. Included from constants/vars.h (needs SAGA_VARS_START).

#define VAR_SAGA_CHAPTER                    (SAGA_VARS_START + 0x00) // enum SagaChapter
#define VAR_SAGA_CUP_ROUND                  (SAGA_VARS_START + 0x01)
#define VAR_SAGA_CUP_BEST                   (SAGA_VARS_START + 0x02)
#define VAR_SAGA_DIFFICULTY                 (SAGA_VARS_START + 0x03) // enum DifficultyLevel

// Kanto's rival counters VAR_STARTER_MON, so Birch's gift is kept apart from Oak's.
#define VAR_SAGA_HOENN_STARTER_MON          (SAGA_VARS_START + 0x04)

#define SAGA_VARS_COUNT                     0x20
