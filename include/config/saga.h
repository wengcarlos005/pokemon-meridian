#ifndef GUARD_CONFIG_SAGA_H
#define GUARD_CONFIG_SAGA_H

// Regions whose maps are not in the ROM yet do not take a level band, so the bands of the
// playable ones stay contiguous. Set to TRUE when the region becomes playable.
#define SAGA_JOHTO_PLAYABLE         FALSE

// Trainers follow part of the gap between their level and the player's best Pokemon.
#define SAGA_ADAPTIVE_DIVISOR       3   // 1/3 of the gap...
#define SAGA_ADAPTIVE_CAP_PERCENT   6   // ...up to 6% of the trainer's own level

#define SAGA_HARD_LEVEL_PERCENT     5   // Hard: +5%
#define SAGA_EASY_LEVEL_PERCENT     8   // Easy: -8%

#endif // GUARD_CONFIG_SAGA_H
