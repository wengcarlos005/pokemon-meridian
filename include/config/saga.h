#ifndef GUARD_CONFIG_SAGA_H
#define GUARD_CONFIG_SAGA_H

// Which cartridge is being built: `make` or `make EPISODE=2`. docs/saga/EPISODIOS.md
#ifndef SAGA_EPISODE
#define SAGA_EPISODE                1
// Shown in the main menu. Raise it with every ROM handed out.
#define SAGA_VERSION                "v1.5"
#endif
#define SAGA_EPISODE_COUNT          4

// Raise it in every release that changes the shape of a map. A save made with other maps opens at
// the last place that healed the player, never inside a wall. Everything else in it is kept.
#define SAGA_MAP_REVISION           5

// Extra chances of a shiny, wild or gift: 40 makes it 41 in 8192, one in 200.
#define SAGA_SHINY_ROLLS            40

// Experience in percent of what the formula gives: against trainers and in the wild.
#define SAGA_EXP_PERCENT            220
#define SAGA_WILD_EXP_PERCENT       200

// Two against two: one in this many of the trainers on the road (bosses keep their own way).
#define SAGA_DOUBLE_SKILLED_ONE_IN  2
#define SAGA_DOUBLE_COMMON_ONE_IN   3

// The trainer appears on the screen to call Mega Evolution, Dynamax and Z-Moves.
#ifndef SAGA_TRAINER_CALL
#define SAGA_TRAINER_CALL           TRUE
#endif

// Save layout shared by every episode; checked in src/saga_episode.c.
#define SAGA_SIZE_SAVEBLOCK1        14408
#define SAGA_SIZE_SAVEBLOCK2        3780
#define SAGA_SIZE_SAVEBLOCK3        360
#define SAGA_SIZE_STORAGE           34160
#define SAGA_PINNED_FLAGS_START     0x1260
#define SAGA_PINNED_VARS_START      0x4200

// Trainers follow part of the gap between their level and the player's best Pokemon.
#define SAGA_ADAPTIVE_DIVISOR       2   // 1/2 of the gap...
#define SAGA_ADAPTIVE_CAP_PERCENT   40  // ...up to 40% of the trainer's own level
// Leaders, champions and rivals close this much of the gap, with no limit. Not in the first gym.
#define SAGA_BOSS_ADAPTIVE_PERCENT  90
#define SAGA_BOSS_ADAPTIVE_MIN_LEVEL 16

// The strong ones are ahead of the road: leaders, champions and rivals 3% more in the first region
// and 1.5% more in each of the next ones; veterans half of that.
#define SAGA_BOSS_LEVEL_PERCENT     3
#define SAGA_BOSS_LEVEL_CAP         16

// Leveling with money: about two or three battles a level.
#define SAGA_RARE_CANDY_PRICE       4000

#define SAGA_HARD_LEVEL_PERCENT     5   // Hard: +5%
#define SAGA_EASY_LEVEL_PERCENT     8   // Easy: -8%

#endif // GUARD_CONFIG_SAGA_H
