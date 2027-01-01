#include "creature.h"
#include "story.h"
#include "rooms.h"

/* The third training floors, like trn00.c: poisoned, exhausted, half dead. */

CREATURE(Thing, u8 wait; u8 lust_given;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u16 h00; u16 h02; u16 h04; };
    struct { s32 w00; };
} Own;

typedef struct { u16 room, count; RoomThing *things; } ThingsOf;
extern __declspec(data) u16 *trn02_lists[];
extern __declspec(data) ThingsOf *trn02_more[];
extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_story_flags;
extern void room_take(u16 n, s32 take);
void trn02_start(void);
extern __declspec(data) s32 trn02_places[];
extern __declspec(data) u8 trn02_scripts[];
extern __declspec(data) s32 trn02_events;
extern __declspec(data) u16 trn02_room_now;
extern __declspec(data) u16 trn02_room_before;
extern __declspec(data) u16 trn02_goal_room;
extern __declspec(data) u16 trn02_wait;
extern __declspec(data) u16 trn02_time;
extern __declspec(data) s32 trn02_player_x;
extern __declspec(data) s32 trn02_player_y;
extern __declspec(data) s32 trn02_player_z;
extern __declspec(data) s32 trn02_player_x_before;
extern __declspec(data) s32 trn02_player_y_before;
extern __declspec(data) s32 trn02_player_z_before;
extern Actor *g_way_out_light;
extern s32 g_trn02_events;
typedef struct { u8 has, wears; } Gear;
extern Gear g_trn02_gear;                                 /* bits: 1 sword, 2 coat, 4 wing */
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u8 g_cursebringer_called;
extern u8 column[];
extern void quake_stop(void);
extern void hp_take(s32 amount);
Actor *trn02_teacher_make(void);
void trn02_cursebringer_state_3(Actor *self, u16 more);
void trn02_cursebringer_state_1(Actor *self, u16 more);
void trn02_cursebringer_state_0(Actor *self, u16 more);
s32 trn02_note_4(s32 self, s32 more);
s32 trn02_note_1(s32 self, s32 more);
s32 trn02_note_3(s32 self, s32 more);
s32 trn02_note_20(s32 self, s32 more);
s32 trn02_not_all_worn(void);
s32 trn02_all_worn(void);
s32 trn02_note_8(s32 self, s32 more);
s32 trn02_note_10(s32 self, s32 more);
void trn02_teacher(Actor *self);
void trn02_look_in_bag(void);
void trn02_place_things(void);

Actor *trn02_teacher_make(void) {
    Actor *self = actor_add(trn02_teacher, 1, 0);
    if (self == 0) {
        return 0;
    }
    if (g_region == 0x201) {
        g_trn02_events = 0;
    }
    trn02_events = 0;
    trn02_goal_room = 0;
    trn02_wait = 0;
    trn02_time = 0xe10;
    self->done[0] = 5;
    self->done[1] = 0;
    quake_stop();
    return self;
}

void trn02_cursebringer_state_3(Actor *self, u16 unused) {
    actor_set_state(self, 3);
}

void trn02_cursebringer_state_1(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 1);
}

void trn02_cursebringer_state_0(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    g_cursebringer_called = 1;
    actor_set_state(self, 0);
}

s32 trn02_note_4(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn02_events |= 4;
    }
}

s32 trn02_note_1(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn02_events |= 1;
    }
}

s32 trn02_note_3(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn02_events |= 3;
    }
}

s32 trn02_note_20(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn02_events |= 0x20;
    }
}

s32 trn02_not_all_worn(void) {
    if (g_trn02_gear.has == 0) {
        return 0;
    }
    if (g_trn02_gear.has != g_trn02_gear.wears) {
        return 0;
    }
    return 1;
}

s32 trn02_all_worn(void) {
    if ((g_trn02_gear.has != 0) && (g_trn02_gear.has != g_trn02_gear.wears)) {
        return 0;
    }
    return 1;
}

s32 trn02_note_8(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn02_events |= 8;
    }
}

s32 trn02_note_10(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn02_events |= 0x10;
    }
}

void trn02_teacher(Actor *self) {

    trn02_room_before = trn02_room_now;
    trn02_room_now = room_inside(g_actors);
    trn02_player_x_before = trn02_player_x;
    trn02_player_y_before = trn02_player_y;
    trn02_player_z_before = trn02_player_z;
    trn02_player_x = g_player.x;
    trn02_player_y = g_player.y;
    trn02_player_z = g_player.z;
    trn02_look_in_bag();
    if (my->wait) {
        my->wait--;
        return;
    }
    if (trn02_wait) {
        trn02_wait--;
    }
    if (trn02_time) {
        trn02_time--;
    }
    actor_run_script((void *)(self), (void *)(trn02_scripts + ((((g_region & 0xff) - 1) & 0xffff) * 4)));
    quake_stop();
    if (((g_region & 0xff) == 3) && (my->lust_given == 0) && !(g_player.flags & EXHAUSTED)) {
        status_add(g_actors, IN_LUST);
        my->lust_given = 1;
    }
}

void trn02_look_in_bag(void) {
    Item *item, *end;
    u16 kind;
    g_trn02_gear.has = 0;
    g_trn02_gear.wears = 0;
    item = g_bag;
    end = item + 20;
    do {
        kind = item->id & 0xff00;
        switch (kind) {
        case 0x100:
            g_trn02_gear.has |= 1;
            if (item->flags & 1) {
                g_trn02_gear.wears |= 1;
            }
            break;
        case 0x300:
            g_trn02_gear.has |= 2;
            if (item->flags & 1) {
                g_trn02_gear.wears |= 2;
            }
            break;
        case 0x400:
            g_trn02_gear.has |= 4;
            if (item->flags & 1) {
                g_trn02_gear.wears |= 4;
            }
            break;
        }
    } while (++item < end);
}

void trn02_place_things(void) {
    u16 *list;
    SmallEffect *made;
    Actor *other;
    ActorInfo *info;
    u16 place, x, z;
    place = (g_region & 0xff) - 1;
    list = (u16 *)trn02_places[place];
    for (;;) {
        place = *list++;
        if (place == 0xffff) {
            break;
        }
        place = *room_get(place)->place;
        x = (place & 7) << 3;
        z = place & 0xf8;
        x += *list++;
        z += *list++;
        place = *list++;
        if (place != 0xffff) {
            g_player.x = ((x - 0x20) << 0x13) + 0x40000;
            g_player.z = ((0x1f - z) << 0x13) + 0x40000;
            g_shake_angle = place << 4;
        } else {
            made = small_effect_add(column);
            made->x = ((x - 0x20) << 0x13) + 0x40000;
            made->z = ((0x1f - z) << 0x13) + 0x40000;
            g_way_out_light = (void *)made;
            break;
        }
    }
    switch (g_region & 0xff) {
    case 1:
        other = &g_actors[15];
        do {
            if (other->update) {
                info = actor_info(other);
                if (info->item.id == 0x601) {
                    info->item.flags &= ~0x1000;
                    break;
                }
            }
        } while (++other < &g_actors[65]);
        break;
    case 2:
        status_add(g_actors, POISONED);
        break;
    case 3:
        status_add(g_actors, EXHAUSTED);
        break;
    case 4:
        hp_take(g_hp >> 1);
        other = &g_actors[15];
        do {
            if (other->update) {
                info = actor_info(other);
                if (info->item.id == 0x601) {
                    info->item.flags |= 0x1000;
                    break;
                }
            }
        } while (++other < &g_actors[65]);
        break;
    }
}

void trn02_start(void) {
    Room *room;
    u16 *list;
    u16 n;
    ThingsOf *more;
    scene_set_floor(0);
    if (!(g_story_flags & STORY_FLOOR_GOAL)) {
        room = room_get(0);
        for (n = 0; n < 12; n++) {
            room->flags = 0;
            room->things = 0;
            room->thing_count = 0;
            room++;
        }
        n = (g_region & 0xff) - 1;
        room_take(11, 0);
        list = trn02_lists[n];
        more = 0;                           /* counts the rooms first */
        while (*list != 0xffff) {
            room_take(*list, 1);
            if (more) {
                room_get(*list)->flags &= 0xff8f;
            }
            list++;
            more = (ThingsOf *)(u16)((u32)more + 1);
        }
        more = trn02_more[n];
        if (more) {
            while (more->things) {
                room = room_get(more->room);
                room->things = more->things;
                room->thing_count = more->count;
                more++;
            }
        }
    }
    trn02_teacher_make();
}
