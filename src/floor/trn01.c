#include "creature.h"

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u16 h00; u16 h02; u16 h04; };
    struct { s32 w00; };
} Own;

/* The second training floors, like trn00.c. */

extern void training_update(Actor *self);
extern __declspec(data) s32 trn01_places[];
extern __declspec(data) s32 *trn01_empress_scripts[];
extern __declspec(data) s32 trn01_events;
extern __declspec(data) u16 trn01_goal_room;
extern __declspec(data) u16 trn01_wait;
extern __declspec(data) u16 trn01_time;
extern Actor *g_way_out_light;
extern s32 g_trn01_events;
typedef struct { u8 has, wears; } Gear;
extern Gear g_trn01_gear;                                 /* bits: 1 sword, 2 coat, 4 wing */
extern u16 g_trn01_tries;
extern u8 column[];
extern void quake_stop(void);
extern __declspec(data) u16 g_region;
Actor *trn01_teacher_make(void);
void trn01_empress(Actor *self);
void trn01_empress_strike_end(Actor *self, u16 more);
s32 trn01_note_4(s32 self, s32 more);
s32 trn01_note_1(s32 self, s32 more);
s32 trn01_note_3(s32 self, s32 more);
s32 trn01_all_worn(void);
s32 trn01_note_8(s32 self, s32 more);
s32 trn01_note_10(s32 self, s32 more);
s32 trn01_count_talks(s32 self, s32 more);
s32 trn01_not_all_worn(void);
s32 trn01_note_event_2(s32 self, s32 more);
void trn01_look_in_bag(void);
void trn01_place_things(void);

Actor *trn01_teacher_make(void) {
    Actor *self = actor_add(training_update, 1, 0);
    if (self == 0) {
        return 0;
    }
    if (g_region == 0x201) {
        g_trn01_events = 0;
    }
    trn01_events = 0;
    trn01_goal_room = 0;
    trn01_wait = 0;
    trn01_time = 0xe10;
    g_trn01_tries = 0;
    self->done[0] = 5;
    quake_stop();
    return self;
}

void trn01_empress(Actor *self) {
    actor_run_script(self, trn01_empress_scripts);
}

void trn01_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

s32 trn01_note_4(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn01_events |= 4;
    }
}

s32 trn01_note_1(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn01_events |= 1;
    }
}

s32 trn01_note_3(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn01_events |= 3;
    }
}

s32 trn01_all_worn(void) {
    if ((g_trn01_gear.has != 0) && (g_trn01_gear.has != g_trn01_gear.wears)) {
        return 0;
    }
    return 1;
}

s32 trn01_note_8(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn01_events |= 8;
    }
}

s32 trn01_note_10(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn01_events |= 0x10;
    }
}

s32 trn01_count_talks(s32 self, s32 how) {
    if (!(how & 4)) {
        g_trn01_tries++;
    }
}

s32 trn01_not_all_worn(void) {
    if (g_trn01_gear.has == g_trn01_gear.wears) {
        return 0;
    }
    return 1;
}

s32 trn01_note_event_2(s32 self, s32 how) {
    if (!(how & 4)) {
        trn01_events |= 2;
    }
}

void trn01_look_in_bag(void) {
    Item *item, *end;
    u16 kind;
    g_trn01_gear.has = 0;
    g_trn01_gear.wears = 0;
    item = g_bag;
    end = item + 20;
    do {
        kind = item->id & 0xff00;
        switch (kind) {
        case 0x100:
            g_trn01_gear.has |= 1;
            if (item->flags & 1) {
                g_trn01_gear.wears |= 1;
            }
            break;
        case 0x300:
            g_trn01_gear.has |= 2;
            if (item->flags & 1) {
                g_trn01_gear.wears |= 2;
            }
            break;
        case 0x400:
            g_trn01_gear.has |= 4;
            if (item->flags & 1) {
                g_trn01_gear.wears |= 4;
            }
            break;
        }
    } while (++item < end);
}

void trn01_place_things(void) {
    u16 *list;
    SmallEffect *made;
    Actor *other;
    Actor * w9;
    ActorInfo *info;
    u16 place;
    u16 x;
    u16 z;
    u16 first;
    place = (g_region & 0xff) - 1;
    list = (u16 *)trn01_places[place];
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
    place = g_region & 0xff;
    if (place == 1) {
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
    }
    if ((place == 2) || (place == 3)) {
        first = (place == 2) ? 0 : 1;
        w9 = &g_actors[15];
        do {
            if ((w9->update != 0) && (actor_info(w9)->item.id == 0xb01)) {
                w9->own6c = first;
                if (first == 0) {
                    break;
                }
                first = 0;
            }
        } while (++w9 < &g_actors[65]);
    }
}

