// Saga-only flags. Included from constants/flags.h (needs SAGA_FLAGS_START).
// Vanilla banks belong to upstream; every NEW flag of the project goes here.

#define SAGA_TRAINER_FLAGS_START            (SAGA_FLAGS_START + 0x00) // one per saga trainer
#define MAX_SAGA_TRAINERS_COUNT             0x80

#define SAGA_STORY_FLAGS_START              (SAGA_FLAGS_START + 0x80)
// Story - set once, never cleared
#define FLAG_SAGA_MET_LINDEN                (SAGA_STORY_FLAGS_START + 0x00) // Pewter
#define FLAG_SAGA_VESPER_MT_MOON            (SAGA_STORY_FLAGS_START + 0x01)
#define FLAG_SAGA_VESPER_VERMILION          (SAGA_STORY_FLAGS_START + 0x02)
#define FLAG_SAGA_SHIP_UNLOCKED             (SAGA_STORY_FLAGS_START + 0x03) // may board the S.S. Meridian
#define FLAG_SAGA_HOENN_UNLOCKED            (SAGA_STORY_FLAGS_START + 0x04)
#define FLAG_SAGA_HOENN_STARTED             (SAGA_STORY_FLAGS_START + 0x05) // Hoenn bank initialised
#define FLAG_SAGA_KANTO_ANCHOR              (SAGA_STORY_FLAGS_START + 0x06)
// Services
#define FLAG_SAGA_GOT_TRAVEL_KIT            (SAGA_STORY_FLAGS_START + 0x10)
#define FLAG_SAGA_CUP_BRONZE                (SAGA_STORY_FLAGS_START + 0x11)
#define FLAG_SAGA_CUP_SILVER                (SAGA_STORY_FLAGS_START + 0x12)
#define FLAG_SAGA_CUP_GOLD                  (SAGA_STORY_FLAGS_START + 0x13)
// Object visibility
#define FLAG_SAGA_HIDE_LINDEN_PEWTER        (SAGA_STORY_FLAGS_START + 0x20)
#define FLAG_SAGA_HIDE_VESPER_MT_MOON       (SAGA_STORY_FLAGS_START + 0x21)
#define FLAG_SAGA_HIDE_VESPER_VERMILION     (SAGA_STORY_FLAGS_START + 0x22)
#define FLAG_SAGA_HIDE_LINDEN_VERMILION     (SAGA_STORY_FLAGS_START + 0x23)
#define FLAG_SAGA_HIDE_MERIDIAN_SAILOR      (SAGA_STORY_FLAGS_START + 0x24)
#define FLAG_SAGA_HIDE_VESPER_SHIP          (SAGA_STORY_FLAGS_START + 0x25)
#define FLAG_SAGA_HIDE_PILGRIM              (SAGA_STORY_FLAGS_START + 0x26)
#define FLAG_SAGA_GOT_MEGA_RING             (SAGA_STORY_FLAGS_START + 0x27)

#define SAGA_FLAGS_COUNT                    0x100 // keep a multiple of 8
