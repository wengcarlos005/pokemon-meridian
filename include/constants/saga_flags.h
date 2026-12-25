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
// Johto: what FLAG_BADGE01_GET..08 and FLAG_SYS_GAME_CLEAR mean while the player is there
#define FLAG_SAGA_JOHTO_BADGE01             (SAGA_STORY_FLAGS_START + 0x28) // eight in a row
#define FLAG_SAGA_JOHTO_CHAMPION            (SAGA_STORY_FLAGS_START + 0x30)

// Johto begin
#define FLAG_SAGA_JOHTO_STARTED                     (SAGA_STORY_FLAGS_START + 0x31)
#define FLAG_SAGA_JOHTO_GOT_STARTER                 (SAGA_STORY_FLAGS_START + 0x32)
#define FLAG_SAGA_JOHTO_GATE_NEWBARK_E              (SAGA_STORY_FLAGS_START + 0x33)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE29                (SAGA_STORY_FLAGS_START + 0x34)
#define FLAG_SAGA_JOHTO_SILVER_1                    (SAGA_STORY_FLAGS_START + 0x35)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE31                (SAGA_STORY_FLAGS_START + 0x36)
#define FLAG_SAGA_JOHTO_GATE_VIOLET_W               (SAGA_STORY_FLAGS_START + 0x37)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE33                (SAGA_STORY_FLAGS_START + 0x38)
#define FLAG_SAGA_JOHTO_GATE_AZALEA_W               (SAGA_STORY_FLAGS_START + 0x39)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE35                (SAGA_STORY_FLAGS_START + 0x3A)
#define FLAG_SAGA_JOHTO_HIDE_CELEBI                 (SAGA_STORY_FLAGS_START + 0x3B)
#define FLAG_SAGA_JOHTO_GATE_GOLDENROD_N            (SAGA_STORY_FLAGS_START + 0x3C)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE37                (SAGA_STORY_FLAGS_START + 0x3D)
#define FLAG_SAGA_JOHTO_GATE_ECRUTEAK_W             (SAGA_STORY_FLAGS_START + 0x3E)
#define FLAG_SAGA_JOHTO_GATE_ECRUTEAK_E             (SAGA_STORY_FLAGS_START + 0x3F)
#define FLAG_SAGA_JOHTO_SILVER_2                    (SAGA_STORY_FLAGS_START + 0x40)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE38                (SAGA_STORY_FLAGS_START + 0x41)
#define FLAG_SAGA_JOHTO_HIDE_RAIKOU                 (SAGA_STORY_FLAGS_START + 0x42)
#define FLAG_SAGA_JOHTO_HIDE_LUGIA                  (SAGA_STORY_FLAGS_START + 0x43)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE42                (SAGA_STORY_FLAGS_START + 0x44)
#define FLAG_SAGA_JOHTO_HIDE_SUICUNE                (SAGA_STORY_FLAGS_START + 0x45)
#define FLAG_SAGA_JOHTO_GATE_MAHOGANY_E             (SAGA_STORY_FLAGS_START + 0x46)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE44                (SAGA_STORY_FLAGS_START + 0x47)
#define FLAG_SAGA_JOHTO_HIDE_ENTEI                  (SAGA_STORY_FLAGS_START + 0x48)
#define FLAG_SAGA_JOHTO_ITEM_ROUTE45                (SAGA_STORY_FLAGS_START + 0x49)
#define FLAG_SAGA_JOHTO_SILVER_3                    (SAGA_STORY_FLAGS_START + 0x4A)
#define FLAG_SAGA_JOHTO_ITEM_SILVERPATH             (SAGA_STORY_FLAGS_START + 0x4B)
#define FLAG_SAGA_JOHTO_RADIO_FREED                 (SAGA_STORY_FLAGS_START + 0x4C)
#define FLAG_SAGA_JOHTO_HIDE_HO_OH                  (SAGA_STORY_FLAGS_START + 0x4D)
#define FLAG_SAGA_JOHTO_BEAT_WILL                   (SAGA_STORY_FLAGS_START + 0x4E)
#define FLAG_SAGA_JOHTO_BEAT_KOGA                   (SAGA_STORY_FLAGS_START + 0x4F)
#define FLAG_SAGA_JOHTO_BEAT_BRUNO                  (SAGA_STORY_FLAGS_START + 0x50)
#define FLAG_SAGA_JOHTO_BEAT_KAREN                  (SAGA_STORY_FLAGS_START + 0x51)
#define FLAG_SAGA_JOHTO_BEAT_LANCE                  (SAGA_STORY_FLAGS_START + 0x52)
// Johto end
#define FLAG_SAGA_HOENN_STARTER_KEPT                (SAGA_STORY_FLAGS_START + 0x53) // VAR_SAGA_HOENN_STARTER_MON is valid
#define FLAG_SAGA_GOT_Z_RING                (SAGA_STORY_FLAGS_START + 0x54)
#define FLAG_SAGA_GOT_DYNAMAX_BAND          (SAGA_STORY_FLAGS_START + 0x55) // also allows Dynamax for every trainer
#define FLAG_SAGA_GOT_TERA_ORB              (SAGA_STORY_FLAGS_START + 0x56)
#define FLAG_SAGA_TERA_ORB_CHARGED          (SAGA_STORY_FLAGS_START + 0x57)
#define FLAG_SAGA_DOUBLE_MODE               (SAGA_STORY_FLAGS_START + 0x58) // every trainer who can fights two against two
#define FLAG_SAGA_GOT_ORBS                  (SAGA_STORY_FLAGS_START + 0x59) // Mt. Pyre gave the Red and Blue Orbs
#define FLAG_SAGA_DEN_BATTLE                (SAGA_STORY_FLAGS_START + 0x5A) // set only during the battle: the wild Pokemon Dynamaxes
// Quests begin (tools/saga/quests.py): saves use these numbers
#define FLAG_SAGA_QUEST_LAMPADA                     (SAGA_STORY_FLAGS_START + 0x5B)
#define FLAG_SAGA_QUEST_FADA                        (SAGA_STORY_FLAGS_START + 0x5C)
#define FLAG_SAGA_QUEST_CARTA1                      (SAGA_STORY_FLAGS_START + 0x5D)
#define FLAG_SAGA_QUEST_CARTA2                      (SAGA_STORY_FLAGS_START + 0x5E)
#define FLAG_SAGA_QUEST_SEDE                        (SAGA_STORY_FLAGS_START + 0x5F)
#define FLAG_SAGA_QUEST_MANTO                       (SAGA_STORY_FLAGS_START + 0x60)
#define FLAG_SAGA_QUEST_DISFARCE                    (SAGA_STORY_FLAGS_START + 0x61)
#define FLAG_SAGA_QUEST_POLIGONO                    (SAGA_STORY_FLAGS_START + 0x62)
#define FLAG_SAGA_QUEST_ARMADURA                    (SAGA_STORY_FLAGS_START + 0x63)
#define FLAG_SAGA_QUEST_BROTO                       (SAGA_STORY_FLAGS_START + 0x64)
#define FLAG_SAGA_QUEST_EVOLUCAO                    (SAGA_STORY_FLAGS_START + 0x65)
#define FLAG_SAGA_QUEST_LEITE                       (SAGA_STORY_FLAGS_START + 0x66)
#define FLAG_SAGA_QUEST_CIGARRA                     (SAGA_STORY_FLAGS_START + 0x67)
#define FLAG_SAGA_QUEST_CHA                         (SAGA_STORY_FLAGS_START + 0x68)
#define FLAG_SAGA_QUEST_BARCO1                      (SAGA_STORY_FLAGS_START + 0x69)
#define FLAG_SAGA_QUEST_BARCO2                      (SAGA_STORY_FLAGS_START + 0x6A)
#define FLAG_SAGA_QUEST_DESEJO                      (SAGA_STORY_FLAGS_START + 0x6B)
// Quests end
// Regions after Johto: a bank of 256 flags each, kept in SaveBlock3 (regionFlags). See tools/saga/art/regions.py
#define SAGA_REGION_FLAGS_START             0x2000
#define SAGA_REGION_BANK_FLAGS              0x100
#define SAGA_REGION_BANKS                   8      // Sinnoh, Unova, Kalos, Alola, Galar, Paldea, Orange, Hisui
#define SAGA_REGION_FLAGS_END               (SAGA_REGION_FLAGS_START + SAGA_REGION_BANKS * SAGA_REGION_BANK_FLAGS)
#define SAGA_REGION_FLAG(bank, n)           (SAGA_REGION_FLAGS_START + (bank) * SAGA_REGION_BANK_FLAGS + (n))
#define SAGA_REGION_FLAG_TRAINERS           0x00   // one per trainer of the region
#define SAGA_REGION_FLAG_BADGE01            0x80   // what FLAG_BADGE01_GET..08 mean there
#define SAGA_REGION_FLAG_CHAMPION           0x88   // what FLAG_SYS_GAME_CLEAR means there
#include "constants/saga_region_flags.h"
#define SAGA_FLAGS_COUNT                    0x100 // keep a multiple of 8
