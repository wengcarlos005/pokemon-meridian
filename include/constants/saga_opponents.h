// Saga-only trainers. Included from constants/opponents.h (needs SAGA_TRAINERS_START).
// Parties: src/data/trainers_saga.party. At most MAX_SAGA_TRAINERS_COUNT.

#define TRAINER_VESPER_MT_MOON              (SAGA_TRAINERS_START + 0)
#define TRAINER_VESPER_VERMILION            (SAGA_TRAINERS_START + 1)
#define TRAINER_MERIDIAN_CUP_1              (SAGA_TRAINERS_START + 2)
#define TRAINER_MERIDIAN_CUP_2              (SAGA_TRAINERS_START + 3)
#define TRAINER_MERIDIAN_CUP_3              (SAGA_TRAINERS_START + 4)
#define SAGA_TRAINERS_COUNT                 5

#ifndef MAX_SAGA_TRAINERS_COUNT
#define MAX_SAGA_TRAINERS_COUNT             0x80 // mirrors constants/saga_flags.h
#endif
