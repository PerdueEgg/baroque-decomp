#ifndef TABLES_H
#define TABLES_H

#include "actor.h"

/* The shapes of tables in data_menus.c, data_items.c and data_models.c. */

typedef struct { s8 x, y; u16 turn; } NearPlace;
typedef struct { u16 id; void (*update)(Item *item); } ItemHabit;
typedef struct { s32 size; s16 *box; u8 unused_08[12]; } ItemShape;
typedef struct { s32 from, up; } FeatherStart;
typedef struct { u16 of[9]; } CloudTimes;
typedef struct { struct { s32 side, up; } of[5]; } CrossPlaces;
typedef struct { s32 of[6]; } BeatSizes;
typedef struct { s32 of[4]; } BubblePlaces;

#endif
