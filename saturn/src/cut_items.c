#include "saturn.h"
/* Five items that the PlayStation version leaves out: a wing, a torturer, two bones and a parasite (../../docs/saturn.md). Here is what the first four do. On the
 * Saturn they are complete, but nothing ever gives them: every chance to find one is 0.
 *
 * The treasure bone stands beside the bones that did stay, because it is made of the same pieces. */

typedef struct {
    u32 flags;
    u16 id;
    s16 bonus;
} Item;
typedef struct {
    u16 id;                     /* 0x00: 0 = an item */
    s16 unused_02[31];
    u16 item;                   /* 0x40 */
} ActorInfo;
typedef struct {
    void *text, *chances;
    s32 throw_power;
    void *bonuses;
    u32 *values;                /* 0x10 */
} ItemInfo;
typedef struct { u16 power, critical, effects, protects, attack, defence, hp, vt, critical_more; } ItemPower;
typedef struct {
    s32 unused_0000[1071];
    s32 weapon_and_coat;        /* 0x10bc: two halves */
    u16 wing;                   /* 0x10c0 */
} State;

extern State g_state;
extern s16 g_region;
extern Actor *g_way_out_light;
extern s32 g_say_no_effect[], g_say_moved[];
extern void hunger_restore(s32 amount), health_restore(s32 amount);
extern void message_show(void *text, s32 a, s32 b);
extern void actor_remove(Actor *actor);
extern ActorInfo *actor_info(Actor *actor);
extern u16 actor_kind(Actor *actor);
extern u16 actor_put_in_room(Actor *actor, s32 room);
extern u16 actor_put_elsewhere(Actor *actor, u16 room);
extern u16 room_find_other(Actor *actor, s32 how);
extern u16 room_is_allowed(Actor *actor, s32 how, void *room);
extern u16 map_room_at(Actor *actor);
extern u16 room_inside(Actor *actor);
extern void *room_get(s32 number);
extern void effect_add(void *owner, void *update);
extern void big_cloud();
extern Item *bag_find(u16 id, s32 worn);
extern ItemInfo *item_info(u16 id);

#define useless_item_sound(user)                                                                                \
    if ((user) == &g_player) {                                                                                  \
        sound_play(0x10f, 0, 0);                                                                                \
    } else {                                                                                                    \
        sound_play(0x130, 0, 0);                                                                                \
    }

void bone_restore_a_little(u16 which) {
    if (which & 1) {
        hunger_restore(10);
    }
    if (which & 2) {
        health_restore(10);
    }
}

void go_to_the_light(Actor *item, Actor *user) {
    s32 room = -0x100 & g_region;
    if (room == 0 || room == 0x300) {
        useless_item_sound(user)
        message_show(g_say_no_effect, 0, 0);
        actor_remove(item);
        return;
    }
    if (g_way_out_light) {
        room = map_room_at(g_way_out_light);
        if (room_inside(user) == room) {
            useless_item_sound(user)
            message_show(g_say_no_effect, 0, 0);
        } else {
            sound_play(0xaaa6, 0, 0);
            actor_put_in_room(user, room);
            message_show(g_say_moved, 0, 0);
        }
    }
    actor_remove(item);
}

/* The first bone that was cut: to the way down. */
void bone_stairs_hit(Actor *item, Actor *user) {
    if (user == &g_player) {
        bone_restore_a_little(3);
    }
    go_to_the_light(item, user);
}

/* To another room. */
void bone_faster_steps_hit(Actor *item, Actor *user) {
    s32 room;
    if (user == &g_player) {
        bone_restore_a_little(3);
    }
    room = -0x100 & g_region;
    if (room == 0 || room == 0x300) {
        useless_item_sound(user)
        message_show(g_say_no_effect, 0, 0);
        actor_remove(item);
        return;
    }
    if (g_way_out_light) {
        room = map_room_at(g_way_out_light);
        if (room_inside(user) == room) {
            useless_item_sound(user)
            message_show(g_say_no_effect, 0, 0);
            actor_remove(item);
            return;
        }
    }
    sound_play(0xaaa6, 0, 0);
    room = room_find_other(user, 0x80ff);
    if (room != 0xffff && actor_put_in_room(user, room)) {
        message_show(g_say_moved, 0, 0);
        actor_remove(item);
        return;
    }
    go_to_the_light(item, user);
}

/* The second one: to the first item that lies in a room one may go to. */
void bone_treasure_hit(Actor *item, Actor *user) {
    s32 room;
    Actor *other;
    ActorInfo *info;
    if (user == &g_player) {
        bone_restore_a_little(3);
    }
    room = -0x100 & g_region;
    if (room == 0 || room == 0x300) {
        actor_remove(item);
        return;
    }
    other = &g_actors[1];
    do {
        info = actor_info(other);
        if (item != other && other->model && info->id == 0 && info->item) {
            room = map_room_at(other);
            if (map_room_at(user) == room) {
                useless_item_sound(user)
                message_show(g_say_no_effect, 0, 0);
                actor_remove(item);
                return;
            }
            if (room != 0xff && room_is_allowed(other, 0xff, room_get(room)) && actor_put_in_room(user, room)) {
                sound_play(0xaaa6, 0, 0);
                message_show(g_say_moved, 0, 0);
                actor_remove(item);
                return;
            }
        }
    } while (++other < &g_actors[65]);
    go_to_the_light(item, user);
}

/* The torturer that was cut: everybody but its user is somewhere else afterwards. */
void torturer_shuffle(Actor *item, Actor *user) {
    Actor *actor;
    u16 n, room;
    sound_play(0xaa1c, 0, 0);
    actor = g_actors;
    n = 0;
    do {
        if (actor->model && actor != user && !(actor->flags & 0x1000) && actor_kind(actor) < 27) {
            room = room_inside(actor);
            if (actor != &g_player) {
                effect_add(actor, big_cloud);
            }
            actor_put_elsewhere(actor, room);
            if (actor == &g_player) {
                effect_add(actor, big_cloud);
            }
        }
        actor++;
    } while (++n < 15);
    actor_remove(item);
}

/* What the wing adds. 14 is the one that was cut: 2 more of everything, and 4 with the sword and the coat of the three elements. */
void player_wing_power(ItemPower *out) {
    Item *item;
    ItemInfo *info;
    u16 more;
    out->power = 0;
    out->critical = 0;
    out->effects = 0;
    out->protects = 0;
    out->attack = 0;
    out->defence = 0;
    out->hp = 0;
    out->vt = 0;
    out->critical_more = 0;
    if (g_state.wing == 0) {
        return;
    }
    item = bag_find(g_state.wing | 0x400, 1);
    info = item_info(g_state.wing | 0x400);
    if (g_state.wing != 14) {
        out->protects |= *info->values >> 16;
    }
    switch (g_state.wing) {
    case 2:
        out->attack += item->bonus;
        break;
    case 3:
        out->defence += item->bonus;
        break;
    case 4:
        out->critical_more += item->bonus;
        break;
    case 5:
        out->hp += item->bonus;
        out->vt += item->bonus;
        out->attack += item->bonus;
        out->defence += item->bonus;
        break;
    case 14:
        more = ((u16 *)info->values)[1];
        if (g_state.weapon_and_coat == 0x1d0013 && g_state.wing == 14) {
            more *= 2;
        }
        out->hp += more;
        out->vt += more;
        out->attack += more;
        out->defence += more;
        out->critical_more += more;
        break;
    }
}
