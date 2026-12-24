#ifndef SAVES_H
#define SAVES_H
#include "globals.h"

/* The list of best scores and the saved game, as they lie in memory and on the memory card. */

typedef struct {
    u8 name[6];
    u16 level;
    u32 experience;             /* 0x08 */
    u16 region;
    u32 time;                   /* 0x10 */
    u16 tries;                  /* 0x14 */
    u16 fate;                   /* 0x16: 0 = at the end, 1 = dead, 2 = still at it, 0xff = the place is empty */
} Score;                        /* 0x18 bytes */

typedef struct {
    u8 title[0x200];            /* what the console's own memory card screen shows */
    s32 checksum;               /* 0x200 */
    u16 version, remember_place;
    u16 mono, music_volume, effects_volume, unused_20e;
    s16 last_ending;
    u16 buttons_kind;
    u16 buttons[5];
    u8 unused_21e[6];
    u16 last_place;             /* 0x224: the last game's place in the list; 0 = none */
    u16 motor_off;
    Score scores[50];           /* 0x228 */
    u8 cards_seen[0x20];        /* 0x6d8: a bit for each */
    u16 marks[0x450];           /* 0x6f8 */
    u8 things_seen[0x24];       /* 0xf98: a bit for each */
    u16 unused_fbc;                 /* 0xfc0 */
} ScoreFile;

typedef struct {
    u8 title[0x200];
    s32 checksum;               /* 0x200 */
    u16 outcome;                /* 0x204: 0x800 = goes back to the game with it */
    u16 unused_206, size;
    u8 name[6];                 /* 0x20a */
    u32 time;                   /* 0x210 */
    s16 light;                  /* 0x214 */
    u16 unused_216, after_ending;
    u16 place;                  /* 0x21a */
    u8 unused_21c[8];
    GameState state;            /* 0x224 */
} SaveFile;

/* what the programs leave for each other: 0x8010b800 to 0x8010db00 */
#define SHARED ((void *)0x8010b800)
#define SCORES_AT 0x10
#define SAVE_AT 0xfd4
#define g_mode (*(volatile u16 *)0x8010b802)            /* names not certain */
#define g_place (*(volatile s32 *)0x8010b804)
#define g_flags_c7d0 (*(volatile u16 *)0x8010c7d0)
#define g_save_outcome (*(volatile u16 *)0x8010c9d8)
#define g_after_ending (*(volatile u16 *)0x8010c9ec)
#define g_scores_state (*(volatile u16 *)0x8010b80c)  /* 1 = the scores file has been read, 2 = something in it has changed */
#define SCORES ((ScoreFile *)0x8010b810)
#define SAVE ((SaveFile *)0x8010c7d4)

/* Both programs reach the two files from the start of what they share, in two steps (SHARED first,
   then SCORES_AT or SAVE_AT further on): the pointer then stays in a register. Set up at once, as
   SCORES or SAVE, the compiler works out every single address instead. */

#endif
