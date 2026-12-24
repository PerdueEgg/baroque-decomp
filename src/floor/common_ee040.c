#include "creature.h"
#include "story.h"
#include "rooms.h"

/* What the training floors share (TRN): which rooms there are goes by the lesson, and a script for each lesson watches what
 * the player does. */

CREATURE(Thing, u8 wait;)
#define my ((Thing *)self)

typedef struct { u16 room, count; RoomThing *things; } ThingsOf;
extern __declspec(data) u16 *training_rooms[];
extern __declspec(data) ThingsOf *training_things[];
extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_story_flags;
extern void room_take(u16 n, s32 take);
extern Actor *trn00_teacher_make(void);
void trn00_start(void);
extern __declspec(data) u8 common_ee040_scripts[];
extern __declspec(data) s32 trn00_events;
extern __declspec(data) u16 trn00_room_now;
extern __declspec(data) u16 trn00_room_before;
extern __declspec(data) u16 trn00_wait;
extern __declspec(data) u16 trn00_time;
extern __declspec(data) s32 trn00_player_x;
extern __declspec(data) s32 trn00_player_y;
extern __declspec(data) s32 trn00_player_z;
extern __declspec(data) s32 trn00_player_x_before;
extern __declspec(data) s32 trn00_player_y_before;
extern __declspec(data) s32 trn00_player_z_before;
extern Actor *g_way_out_light;
extern void quake_stop(void);
extern void trn00_look_in_bag(void);
extern __declspec(data) u8 g_room_map[64];
void training_note_bit31(s32 self, s32 more);
s32 training_note_1(s32 self, s32 more);
s32 light_not_reached(void);
s32 training_pause(s32 self, s32 more);
void training_update(Actor *self);

void training_note_bit31(s32 self, s32 how) {
    if (!(how & 4)) {
        trn00_events |= 0x80000000;
    }
}

s32 training_note_1(s32 self, s32 how) {
    if (!(how & 4)) {
        trn00_events |= 1;
    }
}

/* 0 = the player is in the room with the light that shows the way out. */
s32 light_not_reached(void) {
    Actor *who = (Actor *)g_way_out_light;
    u16 row, column, here;
    row = 3 - (s16)(who->z >> 0x16);
    column = (s16)(who->x >> 0x16) + 4;
    here = g_room_map[(row << 3) + column];
    if ((here & 0xffff) == trn00_room_now) {
        return 0;
    }
    return 1;
}

s32 training_pause(s32 self, s32 how) {
    if (!(how & 4)) {
        trn00_wait = 0xc8;
    }
}

/* Remembers where the player was, looks at his bag, and runs the lesson's script. */
void training_update(Actor *self) {

    trn00_room_before = trn00_room_now;
    trn00_room_now = room_inside(g_actors);
    trn00_player_x_before = trn00_player_x;
    trn00_player_y_before = trn00_player_y;
    trn00_player_z_before = trn00_player_z;
    trn00_player_x = g_player.x;
    trn00_player_y = g_player.y;
    trn00_player_z = g_player.z;
    trn00_look_in_bag();
    if (my->wait) {
        my->wait--;
        return;
    }
    if (trn00_wait) {
        trn00_wait--;
    }
    if (trn00_time) {
        trn00_time--;
    }
    actor_run_script((void *)(self), (void *)(common_ee040_scripts + ((((g_region & 0xff) - 1) & 0xffff) * 4)));
    quake_stop();
}

void trn00_start(void) {
    Room *room;
    u16 *n;
    ThingsOf *more;
    u16 i, part;
    scene_set_floor(0);
    if (!(g_story_flags & STORY_FLOOR_GOAL)) {
        room = room_get(0);
        for (i = 0; i < 12; i++) {
            room->flags = 0;
            room->things = 0;
            room->thing_count = 0;
            room++;
        }
        part = (g_region & 0xff) - 1;
        room_take(11, 0);
        n = training_rooms[part];
        while (*n != 0xffff) {
            room_take(*n, 1);
            n++;
        }
        more = training_things[part];
        if (more) {
            while (more->things) {
                room = room_get(more->room);
                room->things = more->things;
                room->thing_count = more->count;
                more++;
            }
        }
    }
    trn00_teacher_make();
}
