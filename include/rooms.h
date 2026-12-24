#ifndef ROOMS_H
#define ROOMS_H

#include "globals.h"
#include "model.h"

extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) s32 g_story_flags;

/* GAME.BIN: making a floor out of rooms.
 *
 * A floor is 64 x 64 squares (g_map_objects), or 8 x 8 pieces of 8 x 8 squares (g_room_map). Each room takes one or more
 * pieces. A square's word: bits 0-7 = the shape of a corridor or the room's own square (0xff = nothing), 8-13 = the
 * piece of wall or door, 14-15 = from the room, 16-21 = which model (0x3f = none), 0x400000 = a model that can change,
 * 0x800000 = it is changing. */

typedef struct RoomThing { u16 kind; void *data; } RoomThing;       /* 8 bytes */
typedef struct { u8 x, y, w, h; u8 squares[4]; } RoomPatch;         /* data of kinds 0, 1 and 5 */
typedef struct { s32 angle; u16 what, x, y, z; } RoomSpot;       /* kinds 2 and 3 */
typedef struct { u16 what, x, anywhere, z; } RoomFind;  /* kind 4: enemies and items; 0xffff ends it */
typedef struct { u16 story; u16 chance; RoomFind *finds; } RoomFinds;

typedef struct RoomSet {
    Room *rooms;
    u16 count;
    u32 ****colors_from;         /* 0x08: the two sets of corner colors that a floor's models change between; */
    u32 ****colors_now;          /* 0x0c: and those in use. For each model, its parts, their faces */
} RoomSet;
typedef struct { u16 room; RoomThing *things; u16 count; } MoreThings;
typedef struct { s8 x, y; } SideStep;
extern RoomSet *g_rooms;                                /* 0x8006900c */

/* The sides of a room; a door's flags & 0x300. */
#define UP 0
#define RIGHT 0x100
#define DOWN 0x200
#define LEFT 0x300

/* The ways to dig a corridor; those of the sides, turned once. */
#define GO_RIGHT 0
#define GO_DOWN 0x100
#define GO_LEFT 0x200
#define GO_UP 0x300

extern __declspec(data) SideStep g_side_steps[4];       /* 0x800f36a8 */
extern __declspec(data) s32 g_map_objects[0x1000];      /* 0x800fb050 */
extern __declspec(data) u8 g_room_map[64];              /* 0x800ff050: which room is where, 0xff = none */

u16 room_fits(Room *room, u16 x, u16 y, u16 x_max, u16 y_max);
Room *room_find_next(u16 side, u16 x, u16 y, u16 number);
Room *room_find_open(void);
Doorway *room_find_door(Room *room, u16 side);
void room_put_models(Room *room, RoomThing *thing, s32 changed);
void room_put_door_marks(Room *room, RoomThing *thing);
void door_join_same(Room *room, Doorway *door);
void door_join_near(Doorway *door, u16 dir);
void door_close(Doorway *door);
void corridor_down(Doorway *from, Doorway *to);
void corridor_right(Doorway *from, Doorway *to);
void corridor_dig(u16 what, u16 *px, u16 *py, u16 dir, Doorway *to);
void corridor_add(u16 piece, u16 x, u16 y);
void square_set(u16 x, u16 y, u16 piece);
void square_reset_colors(s32 square, s32 changed);
void rooms_use(RoomSet *set);
u16 room_number(Room *room);
u16 room_count(void);
void room_place(Room *room, u16 x, u16 y);
void rooms_clear(void);
void floor_lay_rooms(u16 count);
void floor_join_rooms(void);

#endif
