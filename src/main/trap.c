#include "globals.h"

/* Traps on the floor. Every one can be turned round (unused_6c), and then does the opposite. "self" is the trap, "user"
 * whoever stands on it. item.bonus counts how often it still works. */

extern u8 g_say_rots[], g_say_recovers[], g_say_hp_max_up[], g_say_vt_max_up[], g_say_nothing_rots[], g_say_nothing_recovers[], g_say_defence_down[];
extern u8 small_cloud[], big_cloud[], wave[];
extern __declspec(data) ItemAction g_parasite_actions[];
extern s32 g_touched;
extern s16 g_bag_place;
extern __declspec(data) s32 g_game_flags, g_events;
extern __declspec(data) u16 g_item_hit;
extern __declspec(data) Item *g_bag_candidates[];
extern __declspec(data) s16 g_hp, g_hp_max, g_vt, g_vt_max;     /* health and vitality */
extern __declspec(data) u16 g_trap_forces[];
extern __declspec(data) u16 g_trap_ways[];
extern __declspec(data) ItemAction g_trap_actions[];
extern u8 g_say_patterns_turn[], g_say_breaks[], g_say_nothing_scatters[], g_say_changes[], g_say_changes_into[], g_say_recovers_by[], g_say_gets_worse[], g_say_nothing_gets_worse[];
extern u8 g_say_nothing_recovers_too[], g_say_state_ends[], g_say_is_broken[], g_say_trodden_on[], g_say_trodden_on_by_other[];
extern void hp_add(u16 amount);
extern void vt_add(u16 amount);
extern u16 bag_count(void);
extern s32 bag_can_steal(Item *item);
extern u16 bag_take(u16 which, s32 any);
extern void item_lie(Actor *item);
extern void item_fly_start(Actor *self, Actor *other);
extern void item_make(void *item, u16 kind);
extern u16 item_pick_kind(u16 kind);
extern u16 item_pick(void);
extern Actor *contact_with_actors(Actor *actor, Actor *other, s32 how);
extern __declspec(data) u16 g_base_hp, g_base_vt;
extern __declspec(data) u8 g_brand;
extern u8 g_say_vanishes[], g_say_no_brand_vanishes[];
typedef struct { u16 *name; u16 *chances; u16 throw_power; } ItemData;
extern ItemData *item_info(u16 item);
void trap_message();
extern void item_find_player_touching();
void trap_hit_near(Actor *self, Actor *user, s32 power, s32 flags);
extern u16 player_values_update(void);
extern void *effect_add(void *owner, void *update);
extern u32 room_find_other();    /* the original was called without knowing its parameters here */
extern s32 map_room_at(Actor *actor);
extern s32 actor_put_in_room(Actor *actor, u16 room);
extern void actor_set_attack(Actor *self, s32 a1, s32 a2);
extern s32 actor_hit(Actor *self, Actor *user, s32 a2, s16 angle, s32 a4);
Item *bag_pick_unknown(s32 known);
extern s32 item_name(Item *item);         /* the name of an item, for messages */
extern void explode(Actor *self);
extern void fire_pillar(Actor *self);
void trap_hit_room(Actor *self, Actor *user, s32 a2);
extern void food_burn(Actor *user, s32 a1);
extern void health_tell(Actor *user);

void trap_lust(Actor *self, Actor *user) {
    if (self->own6c != 0) {
        if (user->flags & IN_LUST) {
            trap_message(LEFT_OUT_2(self, user));
            status_remove(user, IN_LUST);
            return;
        }
        if (!(self->flags & 0x100)) {
            item_find_player_touching(LEFT_OUT(self));
        }
        if (g_touched == 0) {
            trap_message(self, user);
        }
    } else {
        trap_message(LEFT_OUT_2(self, user));
        trap_hit_near(self, user, 0, 0x2000);
    }
}

void trap_health_and_vitality(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    if (self->own6c != 0) {
        if (user == &g_player) {
            g_base_vt += 5;
            sound_play(0xaa29, 0, 0);
            player_values_update();
            vt_add(0);
            message_show(g_say_vt_max_up, 5, 0);
        } else {
            effect_add(self, small_cloud);
        }
    } else if (user == &g_player) {
        g_base_hp += 5;
        sound_play(0xaa29, 0, 0);
        player_values_update();
        message_show(g_say_hp_max_up, 5, 0);
        hp_add(0);
    } else {
        effect_add(self, small_cloud);
    }
}

void trap_flight(Actor *self, Actor *user) {
    u16 found;
    trap_message(LEFT_OUT_2(self, user));
    found = room_find_other(user, map_room_at(user));
    if (found != 0xffff) {
        if (user != &g_player) {
            effect_add(user, big_cloud);
        }
        if (user == &g_player) {
            sound_play(0xaaa6, 0, 0);
        } else {
            sound_play(0xaaa6, 0, (s32)self);
        }
        actor_put_in_room(user, found);
        if (user == &g_player) {
            effect_add(user, big_cloud);
        }
    }
}

void trap_storms(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    if (self->own6c != 0) {
        sound_play(0xaa18, 0, (s32)self);
        actor_set_attack(self, 0, 0);
        actor_hit(self, user, 0x28000, user->angle | 0xc000, 0x8000a000);
    } else {
        sound_play(0xaa18, 0, (s32)self);
        actor_set_attack(self, 0, 0);
        actor_hit(self, user, 0x28000, (user->angle ^ 0x800) | 0xc000, 0x8000a000);
    }
}

void trap_corrosion(Actor *self, Actor *user) {
    Item *item;
    trap_message(LEFT_OUT_2(self, user));
    if (user != &g_player) {
        effect_add(self, small_cloud);
        return;
    }
    if (self->own6c != 0) {
        item = bag_pick_unknown(0x1000);
        if (item) {
            item->flags &= ~0x1000;
            message_show(g_say_recovers, 0, item_name(item));
            sound_play(0xaa0b, 0, 0);
        } else {
            message_show(g_say_nothing_recovers, 0, 0);
            effect_add(self, small_cloud);
        }
    } else {
        item = bag_pick_unknown(0);
        if (item) {
            item->flags |= 0x1000;
            message_show(g_say_rots, 0, item_name(item));
            sound_play(0xaa0b, 0, 0);
        } else {
            message_show(g_say_nothing_rots, 0, 0);
            effect_add(self, small_cloud);
        }
    }
}

void trap_stomach_ache(Actor *self, Actor *user) {
    if (self->own6c != 0) {
        if (user->flags & STOMACH_ACHE) {
            trap_message(LEFT_OUT_2(self, user));
            status_remove(user, STOMACH_ACHE);
            return;
        }
        if (!(self->flags & 0x100)) {
            item_find_player_touching(LEFT_OUT(self));
        }
        if (g_touched == 0) {
            trap_message(self, user);
        }
    } else {
        trap_message(LEFT_OUT_2(self, user));
        trap_hit_near(self, user, 0, 0x1000);
    }
}

void trap_darkness(Actor *self, Actor *user) {
    if (self->own6c != 0) {
        if (user->flags & IN_DARKNESS) {
            trap_message(LEFT_OUT_2(self, user));
            status_remove(user, IN_DARKNESS);
            return;
        }
        if (!(self->flags & 0x100)) {
            item_find_player_touching(LEFT_OUT(self));
        }
        if (g_touched == 0) {
            trap_message(self, user);
        }
    } else {
        trap_message(LEFT_OUT_2(self, user));
        trap_hit_near(self, user, 0, 0x800);
    }
}

void trap_confusion(Actor *self, Actor *user) {
    if (self->own6c != 0) {
        if (user->flags & CONFUSED) {
            trap_message(LEFT_OUT_2(self, user));
            status_remove(user, CONFUSED);
            return;
        }
        if (!(self->flags & 0x100)) {
            item_find_player_touching(LEFT_OUT(self));
        }
        if (g_touched == 0) {
            trap_message(self, user);
        }
    } else {
        trap_message(LEFT_OUT_2(self, user));
        trap_hit_near(self, user, 0, 0x200);
    }
}

void trap_lightning(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    trap_hit_near(self, user, 77, 4);
}

void trap_freezing(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    trap_hit_near(self, user, 77, 2);
}

void trap_flames(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    trap_hit_near(self, user, 77, 1);
}

void trap_big_blasts(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    explode(self);
    fire_pillar(self);
    effect_add(user, wave);
    sound_play(0x126, 0, (s32)user);
    actor_set_attack(self, 80, 1);
    trap_hit_room(self, user, 0);
    food_burn(user, 0);
}

void trap_blasts(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    fire_pillar(self);
    actor_set_attack(self, 70, 1);
    trap_hit_room(self, user, 0x180000);
    food_burn(user, 0x180000);
}

void trap_self_destruction(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    explode(self);
    actor_set_attack(self, 65, 1);
    actor_hit(self, user, 0, -0x1000, 0);
}

void parasite_identifying_hit(Actor *self, Actor *user) {
    health_tell(user);
    actor_remove(self);
}

void parasite_strike(Actor *item, Actor *user) {
    ItemAction action = g_parasite_actions[(u16)((actor_info(item)->item.id & 0xff) - 1)];
    if (action) {
        action(item, user);
    }
    actor_remove(item);
}

void box_defencelessness_hit(Actor *item, Actor *user) {
    ActorInfo *info = actor_info(user);
    sound_play(0xaa2a, 0x200, (s32)item);
    info->defence_more -= 5;
    message_show(g_say_defence_down, 5, 0);
    actor_remove(item);
}

void trap_lost_brands(Actor *self, Actor *user) {
    trap_message(LEFT_OUT_2(self, user));
    if (user == &g_player) {
        if (g_brand != 0) {
            message_show(g_say_vanishes, 0, *item_info(g_brand | 0x900)->name + 0x801c1000);
            sound_play(0xaa1f, 0, 0);
            g_brand = 0;
        } else {
            message_show(g_say_no_brand_vanishes, 0, 0);
        }
    } else {
        effect_add(self, small_cloud);
    }
}

/* Turns every trap on the floor round. */
void trap_turning_over(Actor *self, Actor *user) {
    Actor *actor;
    ActorInfo *info;
    s32 found;
    trap_message(self, user);
    sound_play(0xaa0f, 0, 0);
    actor = &g_actors[1];
    found = 0;
    do {
        info = actor_info(actor);
        if (actor->model && info->id == 0 && (info->item.id & 0xff00) == 0xb00) {
            found = 1;
            actor->own6c ^= 1;
        }
    } while (++actor < &g_actors[65]);
    if (found) {
        message_show(g_say_patterns_turn, 0, 0);
    }
}

/* Throws a few things out of the player's bag. */
void trap_scattering(Actor *self, Actor *user) {
    s32 dropped;
    u16 times;
    u16 n;
    u16 place;
    Item *item;
    Item *to;
    trap_message(self, user);
    if (user == &g_player) {
        dropped = 0;
        times = random_range(3, 5);
        do {
            place = bag_count();
            if (place == 0) {
                break;
            }
            place = random_range(0, place - 1);
            for (n = 0; n < 20; n++) {
                item = &g_bag[place];
                if (item->id != 0 && bag_can_steal(item)) {
                    user = actor_find_free(15, 65);
                    if (user) {
                        to = &actor_info(user)->item;
                        for (n = 0; n < 0x2c; n++) {
                            ((u8 *)to)[n] = ((u8 *)item)[n];
                        }
                        if (to->flags & 1) {
                            if (to->id == 0x119 || to->id == 0x30f) {
                                to->bonus = 0;
                            } else if (to->id == 0x11a || to->id == 0x312 || to->id == 0x40d) {
                                sound_play(0x11c, 0, 0);
                                message_show(g_say_breaks, 0, *item_info(to->id)->name + 0x801c1000);
                                bag_take(place, 0);
                                actor_remove(user);
                                goto next;
                            }
                        }
                        to->flags &= ~0xff;
                        to->kills = 0;
                        bag_take(place, 0);
                        user->wait = 1;
                        user->push = 2;
                        item_lie(user);
                        user->update = item_fly_start;
                        dropped = 1;
                        goto next;
                    }
                }
                place++;
                if (place >= 20) {
                    place = 0;
                }
            }
        next:;
        } while (--times);
        player_values_update();
        g_bag_place = 0;
        if (dropped) {
            sound_play(0xaa1e, 0, 0);
        } else {
            message_show(g_say_nothing_scatters, 0, 0);
        }
    } else {
        effect_add(self, small_cloud);
    }
}

/* Makes one thing in the bag into another. */
void trap_food(Actor *self, Actor *user) {
    Item *item;
    u16 kind;
    u16 n;
    u16 place;
    trap_message(self, user);
    if (user != &g_player) {
        effect_add(self, small_cloud);
        return;
    }
    if (self->own6c != 0) {
        item = g_bag;
        do {
            kind = item->id & 0xff00;
            if (kind == 0x500 || kind == 0x600) {
                message_show(g_say_changes, 0, item_name(item));
                item_make(item, item_pick());
                item->flags |= 0x8000;
                message_show(g_say_changes_into, 0, item_name(item));
                break;
            }
        } while (++item < &g_bag[20]);
        sound_play(0xaa0f, 0, 0);
        return;
    }
    place = random_range(0, 19);
    for (n = 0; n < 20; n++) {
        item = &g_bag[place];
        if (item->id != 0 && (item->id & 0xff00) != 0x500 && (item->id & 0xff00) != 0x600) {
            message_show(g_say_changes, 0, item_name(item));
            if (random_range(0, 1)) {
                kind = item_pick_kind(0x500);
            } else {
                kind = item_pick_kind(0x600);
            }
            item_make(item, kind);
            item->flags |= 0x8000;
            player_values_update();
            message_show(g_say_changes_into, 0, item_name(item));
            break;
        }
        place++;
        if (place >= 20) {
            place = 0;
        }
    }
    sound_play(0xaa0f, 0, 0);
}

/* Weakens what the player wears by one; turned round, it repairs what is below zero. */
void trap_ageing(Actor *self, Actor *user) {
    Item *item;
    u16 kind;
    u16 changed = 0;
    trap_message(self, user);
    if (user != &g_player) {
        effect_add(self, small_cloud);
        return;
    }
    item = g_bag;
    do {
        kind = item->id & 0xff00;
        if ((kind == 0x100 || kind == 0x300) && (item->flags & 1)) {
            if (self->own6c != 0) {
                if (item->bonus < 0) {
                    item->bonus++;
                    message_show(g_say_recovers_by, 1, item_name(item));
                    sound_play(0xaa0d, 0, 0);
                    changed++;
                }
            } else if (!(item->flags & 0x2000)) {
                item->bonus--;
                if (item->bonus < -99) {
                    item->bonus = -99;
                } else {
                    sound_play(0xaa10, 0, 0);
                    message_show(g_say_gets_worse, 0, item_name(item));
                    changed++;
                }
            }
        }
    } while (++item < &g_bag[20]);
    if (changed == 0) {
        if (self->own6c != 0) {
            message_show(g_say_nothing_recovers_too, 0, 0);
        } else {
            message_show(g_say_nothing_gets_worse, 0, 0);
        }
    }
}

/* Any status effect; turned round, it takes one away. */
void trap_any_status(Actor *self, Actor *user) {
    if (self->own6c != 0) {
        if ((user->flags & 0x7f000000) || (g_game_flags & 4)) {
            trap_message(self, user);
            if (user->flags & PARALYSED) {
                status_remove(user, PARALYSED);
            } else if (user->flags & CONFUSED) {
                status_remove(user, CONFUSED);
            } else if (user->flags & POISONED) {
                status_remove(user, POISONED);
            } else if (user->flags & IN_DARKNESS) {
                status_remove(user, IN_DARKNESS);
            } else if (user->flags & STOMACH_ACHE) {
                status_remove(user, STOMACH_ACHE);
            } else if (user->flags & IN_LUST) {
                status_remove(user, IN_LUST);
            } else if (user->flags & EXHAUSTED) {
                status_remove(user, EXHAUSTED);
            } else if (g_game_flags & 4) {
                message_show(g_say_state_ends, 0, 0x801c1092);
                g_game_flags &= ~4;
            }
        } else {
            if (!(self->flags & 0x100)) {
                item_find_player_touching(self, user);
            }
            if (g_touched == 0) {
                trap_message(self, user);
            }
        }
    } else {
        trap_message(self, user);
        trap_hit_near(self, user, 0, 0x7f00);
    }
}

/* Heals (health and vitality) as long as one stands on it; turned round, it drains. */
s32 trap_recovery(Actor *self, Actor *user) {
    s32 changed;
    if (self->own6c != 0) {
        if (user == &g_player) {
            changed = 0;
            if (g_hp > 1) {
                hp_add(-1);
                changed = 1;
            }
            if (g_vt > 1) {
                vt_add(-1);
                changed = 1;
            }
            if (changed) {
                if (self->wait != 0) {
                    self->wait--;
                } else {
                    sound_play(0xaa2a, 0, 0);
                    self->wait = 10;
                }
                return 1;
            }
        } else {
            heal(user, -1);
        }
    } else if (user == &g_player) {
        g_events |= 4;
        if (g_hp < g_hp_max || g_vt < g_vt_max) {
            if (self->wait != 0) {
                self->wait--;
            } else {
                sound_play(0xaa29, 0, 0);
                self->wait = 10;
            }
            hp_add(1);
            vt_add(1);
            return 1;
        }
    } else {
        heal(user, 1);
    }
    return 0;
}

/* Hits everybody else in the room (or within a2). */
void trap_hit_room(Actor *self, Actor *user, s32 a2) {
    Actor *actor = g_actors;
    u16 room = room_inside(user);
    do {
        if (actor != user && actor_is_alive(actor) && room == room_inside(actor)) {
            if (a2 == 0) {
                if (room == 0xffff) {
                    if (actor_distance(user, actor) < 0x180000) {
                        actor_hit(self, actor, 0, -0x1000, 0);
                    }
                } else {
                    actor_hit(self, actor, 0, -0x1000, 0);
                }
            } else if (actor_distance(user, actor) < a2) {
                actor_hit(self, actor, 0, -0x1000, 0);
            }
        }
    } while (++actor < &g_actors[15]);
}

/* Hits everybody near; flags 0x7f00 = any one effect. */
void trap_hit_near(Actor *self, Actor *user, s32 power, s32 flags) {
    Actor *actor = g_actors;
    if (flags != 0x7f00) {
        actor_set_attack(self, power, flags);
    }
    do {
        if (actor != user && actor_is_alive(actor) && actor_distance(user, actor) < 0x180000) {
            if (flags == 0x7f00) {
                actor_set_attack(self, power, g_trap_forces[(u16)((random_next() >> 8) & 7)]);
            }
            actor_hit(self, actor, 0, -0x1000, 0);
        }
    } while (++actor < &g_actors[15]);
}

/* A trap's turn: does somebody stand on it? */
void trap_update(Actor *self, Actor *other) {
    ActorInfo *info = actor_info(self);
    Actor *user = contact_with_actors(self, g_actors, 2);
    ItemAction action;
    Actor *before;
    if (user) {
        if (user == &g_player) {
            g_item_hit = info->item.id;
        }
        if (info->item.id == 0xb01) {
            if (trap_recovery(self, user) && !(self->flags & 0x400)) {
                self->flags |= 0x400;
                trap_message(self, user);
            }
        } else if (!(self->flags & 0x400)) {
            self->flags |= 0x400;
            before = (Actor *)g_touched;
            g_touched = 0;
            action = g_trap_actions[(u16)((info->item.id & 0xff) - 1)];
            if (action) {
                action(self, user);
            }
            if (g_touched == 0) {
                g_touched = (s32)before;
                sound_play(0xaa45, 0, (s32)user);
            }
        }
    } else if (self->flags & 0x400) {
        self->flags &= ~0x400;
        self->wait = 0;
        info->item.bonus--;
        if (info->item.bonus == 0) {
            effect_add(self, small_cloud);
            message_show(g_say_is_broken, 0, item_name(&info->item));
            actor_remove(self);
        }
    }
}

/* Says which trap went off; when it was not the player's, only if he can notice it. */
void trap_message(Actor *self, Actor *user) {
    ActorInfo *info = actor_info(self);
    s32 noticed;
    if (user == &g_player) {
        message_show(g_say_trodden_on, 0, item_name(&info->item));
        return;
    }
    switch (g_trap_ways[(info->item.id & 0xff) - 1]) {
    case 1:
        if (distance_within(self, g_actors, 0x180000)) {
            noticed = 1;
        } else {
            noticed = 0;
        }
        break;
    case 2:
        if (room_inside(self) == 0xffff) {
            if (distance_within(self, g_actors, 0x180000)) {
                noticed = 1;
            } else {
                noticed = 0;
            }
        } else if (same_room(self, g_actors) == 0xffff) {
            noticed = 0;
        } else {
            noticed = 1;
        }
        break;
    case 3:
        noticed = 1;
        break;
    default:
        noticed = 0;
        break;
    }
    if (noticed) {
        message_show(g_say_trodden_on_by_other, 0, item_name(&info->item));
    }
}

/* One of the hearts and pieces of flesh (kinds 5 and 6) in the bag, by chance; known: whether it has bit 0x1000. */
Item *bag_pick_unknown(s32 known) {
    Item *item;
    u16 count;
    u16 n;
    s16 which;
    u16 kind;
    u16 flags;
    count = 0;
    item = g_bag;
    n = 0;
    do {
        kind = item->id & 0xff00;
        flags = item->flags & 0x3000;
        if (known == 0) {
            if ((kind == 0x600 || kind == 0x500) && flags == 0 && item->id != 0x604 && item->id != 0x503) {
                g_bag_candidates[n] = item;
                n++;
                count++;
            }
        } else {
            flags &= 0x1000;
            if ((kind == 0x600 || kind == 0x500) && flags && item->id != 0x604 && item->id != 0x503) {
                g_bag_candidates[n] = item;
                n++;
                count++;
            }
        }
    } while (++item < &g_bag[20]);
    if (count == 0) {
        return 0;
    }
    if (count != 1) {
        which = (random_next() >> 8) & 0x1f;
        while (which >= 0) {
            which -= count;
        }
        which += count;
    } else {
        which = 0;
    }
    return g_bag_candidates[which];
}

extern __declspec(data) s32 g_map_objects[];
extern __declspec(data) s32 g_eighth_turns[];           /* 0x80063c60 */
extern u8 g_say_appears[], g_say_nothing_appears[];
extern void item_fly(Actor *self, Actor *other);
extern s32 fixed_mul_cos_sin(s32 length, s32 a, s16 angle);
extern s32 fixed_mul_cos_cos(s32 length, s32 a, s16 angle);

/* Takes a thing out of the bag; turned round, it throws one out, two squares or one away from the player. */
void trap_vanishing(Actor *self, Actor *user) {
    Actor *item;
    s32 old_x;
    u16 k;
    u16 n;
    s16 x;
    s32 near_z;
    s32 old_z;
    s32 near_x;
    s16 y;
    Item *thing;
    trap_message(self, user);
    if (self->own6c) {
        item = actor_add(item_lie, 15, 0);
        if (item == 0) {
            return;
        }
        old_x = self->x;
        old_z = self->z;
        for (k = 0; k < 8; k++) {
            while (1) {             /* nothing; but with it the compiler does not count this as a loop */
                break;
            }
            self->x = old_x + fixed_mul_cos_sin(0x40000, 0, g_player.angle + g_eighth_turns[k]);
            self->z = old_z + fixed_mul_cos_cos(0x40000, 0, g_player.angle + g_eighth_turns[k]);
            x = (s16)((near_x = self->x) >> 19) + 32;
            y = 31 - (s16)((near_z = self->z) >> 19);
            if (x >= 0 && y >= 0 && x < 64 && y < 64 && (g_map_objects[(y << 6) + x] & 0xff) != 0xff) {
                self->x = old_x + fixed_mul_cos_sin(0x80000, 0, g_player.angle + g_eighth_turns[k]);
                self->z = old_z + fixed_mul_cos_cos(0x80000, 0, g_player.angle + g_eighth_turns[k]);
                x = (s16)(self->x >> 19) + 32;
                y = 31 - (s16)(self->z >> 19);
                if (x >= 0 && y >= 0 && x < 64 && y < 64 && (g_map_objects[(y << 6) + x] & 0xff) != 0xff) {
                    item->x = self->x;
                    item->z = self->z;
                    item_make(item, item_pick());
                    item->flags |= 0x220;
                    item_lie(item);
                    item->update = item_fly;
                    message_show(g_say_appears, 0, item_name(&actor_info(item)->item));
                    effect_add(item, small_cloud);
                    self->x = old_x;
                    self->z = old_z;
                    return;
                }
                item->x = near_x;
                item->z = near_z;
                item_make(item, item_pick());
                item->flags |= 0x220;
                item_lie(item);
                item->update = item_fly;
                message_show(g_say_appears, 0, item_name(&actor_info(item)->item));
                effect_add(item, small_cloud);
                self->x = old_x;
                self->z = old_z;
                return;
            }
        }
        message_show(g_say_nothing_appears, 0, 0);
        actor_remove(item);
        self->x = old_x;
        self->z = old_z;
        return;
    }
    if (user == g_actors) {
        k = bag_count();
        if (k) {
            k = random_range(0, k - 1);
            for (n = 0; n < 20; n++) {
                thing = &g_state.bag[k];
                if (thing->id && bag_can_steal(thing)) {
                    message_show(g_say_vanishes, 0, item_name(thing));
                    bag_take(k, 0);
                    player_values_update();
                    break;
                }
                k++;
                if (k >= 20) {
                    k = 0;
                }
            }
            sound_play(0xaa0c, 0, 0);
            return;
        }
        effect_add(self, small_cloud);
        return;
    }
    effect_add(self, small_cloud);
}
