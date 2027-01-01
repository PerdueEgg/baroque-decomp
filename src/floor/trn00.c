#include "creature.h"

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padh00[0x4]; u16 h04; };
    struct { s32 w00; };
} Own;

/* The first training floors: what the lessons' scripts ask and note, where the player and the light at the way out are. */

extern __declspec(data) s32 trn00_places[];
extern __declspec(data) s32 trn00_events;
extern __declspec(data) u16 trn00_room_before;
extern __declspec(data) u16 trn00_goal_room;
extern __declspec(data) u16 trn00_wait;
extern __declspec(data) u16 trn00_time;
extern Actor *g_way_out_light;
extern s32 g_trn00_events;
typedef struct { u8 has, wears; } Gear;
extern Gear g_trn00_gear;                                 /* bits: 1 sword, 2 coat, 4 wing */
extern u16 g_trn00_tries;
extern u8 column[];
extern void quake_stop(void);
extern void training_update(Actor *self);
extern __declspec(data) u16 g_region;
Actor *trn00_teacher_make(void);
s32 trn00_note_1(s32 self, s32 more);
s32 trn00_note_3(s32 self, s32 more);
s32 trn00_all_worn(void);
s32 trn00_note_4(s32 self, s32 more);
s32 trn00_note_8(s32 self, s32 more);
s32 trn00_note_10(s32 self, s32 more);
s32 trn00_room_without_items(void);
s32 trn00_not_all_worn(void);
s32 trn00_count_talks(s32 self, s32 more);
void trn00_look_in_bag(void);
void trn00_place_things(void);

Actor *trn00_teacher_make(void) {
    Actor *self = actor_add(training_update, 1, 0);
    if (self == 0) {
        return 0;
    }
    if (g_region == 0x201) {
        g_trn00_events = 0;
    }
    trn00_events = 0;
    trn00_goal_room = 0;
    trn00_wait = 0;
    trn00_time = 0xe10;
    g_trn00_tries = 0;
    self->done[0] = 5;
    quake_stop();
    return self;
}

s32 trn00_note_1(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn00_events |= 1;
    }
}

s32 trn00_note_3(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn00_events |= 3;
    }
}

/* 0 = has a sword, coat or wing that he does not wear. */
s32 trn00_all_worn(void) {
    if ((g_trn00_gear.has != 0) && (g_trn00_gear.has != g_trn00_gear.wears)) {
        return 0;
    }
    return 1;
}

s32 trn00_note_4(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn00_events |= 4;
    }
}

s32 trn00_note_8(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn00_events |= 8;
    }
}

s32 trn00_note_10(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn00_events |= 0x10;
    }
}

s32 trn00_room_without_items(void) {
    Actor *next;
    Actor *item;
    item = &g_actors[15];
loop_1:
    if (item->update) {
        if (trn00_room_before == room_inside(item)) {
            return 0;
        }
    }
    next = item + 1;
    item = next;
    if ((u32)next >= (u32)&g_actors[65]) {
        return 1;
    }
    goto loop_1;
}

/* 0 = wears one of each kind that he has. */
s32 trn00_not_all_worn(void) {
    if ((g_trn00_gear.has != 0) && (g_trn00_gear.has == g_trn00_gear.wears)) {
        return 0;
    }
    return 1;
}

s32 trn00_count_talks(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn00_tries++;
    }
}

/* Bits: 1 sword, 2 coat, 4 wing. */
void trn00_look_in_bag(void) {
    Item *item, *end;
    u16 kind;
    g_trn00_gear.has = 0;
    g_trn00_gear.wears = 0;
    item = g_bag;
    end = item + 20;
    do {
        kind = item->id & 0xff00;
        switch (kind) {
        case 0x100:
            g_trn00_gear.has |= 1;
            if (item->flags & 1) {
                g_trn00_gear.wears |= 1;
            }
            break;
        case 0x300:
            g_trn00_gear.has |= 2;
            if (item->flags & 1) {
                g_trn00_gear.wears |= 2;
            }
            break;
        case 0x400:
            g_trn00_gear.has |= 4;
            if (item->flags & 1) {
                g_trn00_gear.wears |= 4;
            }
            break;
        }
    } while (++item < end);
}

/* A list for each lesson: room, x, z, and which way the player looks; without a way it is the light. */
void trn00_place_things(void) {
    u16 *list;
    SmallEffect *made;
    Actor *other;
    ActorInfo *info;
    u16 place, x, z;
    place = (g_region & 0xff) - 1;
    list = (u16 *)trn00_places[place];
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
    if ((u16)(g_region & 0xff) == 4) {
        other = &g_actors[15];
        do {
            if (other->update) {
                info = actor_info(other);
                if (info->item.id == 0x501) {
                    info->item.flags &= ~0x1000;
                    return;
                }
            }
        } while (++other < &g_actors[65]);
    }
}

