#ifndef FLOOR_TABLES_H
#define FLOOR_TABLES_H

#include "rooms.h"

/* The words of src/floor_data: what a floor is made of. */

/* What can be in a room. */
enum {
    MODELS,                     /* numbers of models for a patch of squares: x, y, width, height, then the squares */
    MODELS_THAT_CHANGE,         /* the same, with colors that change between two sets */
    CREATURE,                   /* one from the list of the floor (spawns), at a place */
    EFFECT,                     /* one from the list of the floor (effects), at a place */
    FINDS,                      /* items and enemies: one of several lists, by chance */
    DOOR_MARKS                  /* like MODELS, but pieces of walls and doors */
};

#define __ 255                  /* nothing on this square */

/* RoomShape: x, y, width, height; then the number of the model for each square.
 * RoomSpot: turned by (in 256; 255 = any quarter), which, x, height, z; 128 = one square.
 * RoomFind: what (0xf00 = any item, 0xk00 = any of kind k, 0xff = any enemy, below = one from the floor's list), x, 1 = anywhere
 * in the room, z. */

typedef struct { u16 room, count; RoomThing *things; } ThingsOf;

#endif
