#include "globals.h"

/* What happens when an item hits, or is used on, somebody. "item" is the item's actor, "user" whoever it is for.
 * The items themselves have not been matched to these functions yet. */

extern __declspec(data) ItemAction g_sword_actions[], g_bone_actions[], g_fluid_actions[], g_torturer_actions[];
extern __declspec(data) u8 g_torturer_choices[];
extern u8 g_say_excited[], g_say_hp_all[], g_say_attack_up[], g_say_defence_up[], g_say_attack_down[], g_say_defence_down[], g_say_damage[];
extern __declspec(data) s32 g_game_flags;
extern u16 contact_standing(Actor *actor);
extern void health_tell(Actor *user);
u16 flesh_pick(void);
void actor_become_item(Actor *actor, u16 id, s32 flags);
extern void hp_add(u16 amount);
extern void vt_add(u16 amount);
extern void healing_lights(Actor *user);
extern s32 actor_hit(Actor *from, Actor *to, s32 reach, s16 angle, s32 speed);
extern void room_hit(Actor *item, Actor *user, u16 a2, s32 flags);
extern s32 item_strike_room(Actor *item, Actor *user);
extern void torturer_storms_go_on(Actor *self, Actor *other);
extern void sword_second_cut(Actor *self, Actor *other);
void sword_three_waves(Actor *self, Actor *other);
void torturer_strike(Actor *item, Actor *user);
extern s32 actor_send_to_room(Actor *actor, u16 room);
Actor *actor_next_reached(Actor *user, Actor *actor, u16 room, s32 all);
extern Actor *g_way_out_light;
extern u8 g_say_no_effect[], g_say_grotesque_has[], g_say_moved[], death_beams[], wave[];
extern Actor *g_touched;
extern u16 g_turn_count;
extern void (*g_box_actions[])(Actor *item, Actor *user);
extern u8 g_say_hp_halved[], g_say_hp_recovers[];
extern void item_make(void *place, u16 id);
extern void item_lie(Actor *actor);
extern void item_fly(Actor *self, Actor *other);
extern u16 item_can_rot(Item *item);
extern void status_update(Actor *actor);
extern __declspec(data) VECTOR g_player_flat, g_item_flat;
extern __declspec(data) u16 g_region, g_overcharged;
extern __declspec(data) s16 g_hp;
extern __declspec(data) s32 g_copy_places[];
extern __declspec(data) s16 g_power_blasts, g_power_big_blasts, g_power_flames, g_power_freezing, g_power_lightning, g_power_drain, g_power_healing;
typedef struct { u16 *name; u16 *chances; u16 throw_power; } ItemData;
extern ItemData *item_info(u16 item);
extern u16 item_level(void);
extern void explode(Actor *actor);
extern void fire_pillar(Actor *actor);
extern void actor_set_attack(Actor *item, u16 power, s32 a2);
extern void item_hit(Actor *self, Actor *other);
extern void *effect_add(void *owner, void *update);
extern void vt_change(s16 amount);
extern void hp_take(u16 a0);
extern void hunter(BigEffect *self);
extern void shield_start(Actor *actor);
void food_burn(Actor *user, s32 reach);
extern void item_show(Actor *actor);
extern void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor);
extern void death_start(Actor *actor);
extern s32 room_is_allowed(Actor *actor, u16 a1, Room *room);
extern s32 square_is_free(Actor *actor, s32 square, void *map);
extern void actor_put_on_square(Actor *actor, s32 square);
extern __declspec(data) Actor *g_room_enemies[];
extern u8 big_cloud[], fires[];
extern __declspec(data) s32 g_map_objects[];
extern u32 room_find_other(Actor *actor, u16 room);
extern s32 actor_put_in_room(Actor *user, u16 room);
extern Actor *contact_with_actors(Actor *actor, Actor *other, s32 how);
extern s32 map_object_at(Actor *actor);
extern s32 map_room_at(Actor *actor);
extern void go_to_the_light(Actor *item, Actor *user);

void item_find_player_touching(Actor *item);
void sword_repeated_hit(Actor *item, Actor *user) {
    sound_play(0xaa23, 0, 0);
    message_show(g_say_damage, actor_hit(item, user, 0, -0x1000, 0), 0);
    item->wait = 2;
    item->update = sword_second_cut;
    item->own68 = (s32)user;
}

void sword_storms_hit(Actor *item, Actor *user) {
    sound_play(0xaa18, 0, 0);
    message_show(g_say_damage, actor_hit(item, user, 0, item->angle, 0x80c0), 0);
    actor_remove(item);
}

void sword_strike(Actor *item, Actor *user) {
    ItemAction action = g_sword_actions[(actor_info(item)->item.id & 0xff) - 1];
    if (action) {
        action(item, user);
    }
}

void bone_identifying_hit(Actor *item, Actor *user) {
    health_tell(user);
    actor_remove(item);
}

void bone_body_fluid_hit(Actor *item, Actor *user) {
    sound_play(0x127, 0, 0);
    item->y = -0x1000;
    item->dy = 0x8000;
    if (contact_standing(item)) {
        hit_effect_add(user);
    }
    actor_remove(item);
}

void bone_rotten_flesh_hit(Actor *item, Actor *user) {
    sound_play(0xaa0f, 0, 0);
    actor_become_item(user, flesh_pick(), 0x1000);
    actor_remove(item);
}

void bone_exhaustion_hit(Actor *item, Actor *user) {
    status_add(user, EXHAUSTED);
    actor_remove(item);
}

void bone_lust_hit(Actor *item, Actor *user) {
    status_add(user, IN_LUST);
    actor_remove(item);
}

void bone_stomach_ache_hit(Actor *item, Actor *user) {
    status_add(user, STOMACH_ACHE);
    actor_remove(item);
}

void bone_darkness_hit(Actor *item, Actor *user) {
    status_add(user, IN_DARKNESS);
    actor_remove(item);
}

void bone_poison_hit(Actor *item, Actor *user) {
    status_add(user, POISONED);
    actor_remove(item);
}

void bone_confusion_hit(Actor *item, Actor *user) {
    status_add(user, CONFUSED);
    actor_remove(item);
}

void bone_paralysis_hit(Actor *item, Actor *user) {
    status_add(user, PARALYSED);
    actor_remove(item);
}

void bone_arrow_hit(Actor *item, Actor *user) {
    if ((s32)user != item->own68) {
        item->own68 = (s32)user;
        sound_play(0x130, 0, 0);
        message_show(g_say_damage, actor_hit(item, user, 0, -0x1000, 0), 0);
    }
}

void bone_restore_a_little(u16 which) {
    if (which & 1) {
        hp_add(10);
    }
    if (which & 2) {
        vt_add(10);
    }
}

void bone_strike(Actor *item, Actor *user) {
    ItemAction action = g_bone_actions[(actor_info(item)->item.id & 0xff) - 1];
    if (action) {
        action(item, user);
    }
}

void fluid_waste_hit(Actor *item, Actor *user) {
    healing_lights(user);
    actor_info(user)->attack += 3;
    message_show(g_say_attack_up, 3, 0);
    sound_play(0xaa29, 0, (s32)user);
}

void fluid_revolution_hit(Actor *item, Actor *user) {
    heal(user, -0x7fff);
    sound_play(0xaa1b, 0, (s32)user);
}

void fluid_hope_hit(Actor *item, Actor *user) {
    healing_lights(user);
    heal(user, 999);
    message_show(g_say_excited, 0, 0);
    sound_play(0xaa29, 0, (s32)user);
}

void fluid_eyeball_hit(Actor *item, Actor *user) {
    if (random_range(0, 1)) {
        status_add(user, IN_DARKNESS);
    } else {
        status_add(user, IN_LUST);
    }
}

void fluid_antidote_hit(Actor *item, Actor *user) {
    if (random_range(0, 1)) {
        status_add(user, POISONED);
    } else {
        status_add(user, PARALYSED);
    }
}

void fluid_calming_hit(Actor *item, Actor *user) {
    if (random_range(0, 1)) {
        status_add(user, CONFUSED);
    } else {
        status_add(user, IN_LUST);
    }
}

void fluid_recovery_dx_hit(Actor *item, Actor *user) {
    ActorInfo *info;
    healing_lights(user);
    info = actor_info(user);
    info->attack += 2;
    info->defence_more += 2;
    message_show(g_say_attack_up, 2, 0);
    message_show(g_say_defence_up, 2, 0);
    sound_play(0xaa29, 0, (s32)user);
}

void fluid_recovery_ad_hit(Actor *item, Actor *user) {
    ActorInfo *info;
    healing_lights(user);
    info = actor_info(user);
    info->attack++;
    info->defence_more++;
    message_show(g_say_attack_up, 1, 0);
    message_show(g_say_defence_up, 1, 0);
    sound_play(0xaa29, 0, (s32)user);
}

void fluid_recovery_d_hit(Actor *item, Actor *user) {
    ActorInfo *info;
    healing_lights(user);
    info = actor_info(user);
    info->defence_more++;
    message_show(g_say_defence_up, 1, 0);
    sound_play(0xaa29, 0, (s32)user);
}

void fluid_recovery_a_hit(Actor *item, Actor *user) {
    ActorInfo *info;
    healing_lights(user);
    info = actor_info(user);
    info->attack++;
    message_show(g_say_attack_up, 1, 0);
    sound_play(0xaa29, 0, (s32)user);
}

void fluid_degeneration_hit(Actor *item, Actor *user) {
    ActorInfo *info;
    info = actor_info(user);
    info->attack--;
    info->defence_more--;
    message_show(g_say_attack_down, 1, 0);
    message_show(g_say_defence_down, 1, 0);
    sound_play(0xaa2a, 0, (s32)user);
}

void fluid_evolution_hit(Actor *item, Actor *user) {
    ActorInfo *info;
    healing_lights(user);
    info = actor_info(user);
    info->attack++;
    info->defence_more++;
    message_show(g_say_attack_up, 1, 0);
    message_show(g_say_defence_up, 1, 0);
    sound_play(0xaa29, 0, (s32)user);
}

void fluid_armour_hit(Actor *item, Actor *user) {
    ActorInfo *info = actor_info(item);
    actor_info(user)->defence_more += info->item.bonus;
    if (info->item.bonus < 0) {
        message_show(g_say_defence_down, 1, 0);
        sound_play(0xaa2a, 0, (s32)user);
    } else {
        healing_lights(user);
        message_show(g_say_defence_up, 1, 0);
        sound_play(0xaa29, 0, (s32)user);
    }
}

void fluid_attack_hit(Actor *item, Actor *user) {
    ActorInfo *info = actor_info(item);
    actor_info(user)->attack += info->item.bonus;
    if (info->item.bonus < 0) {
        message_show(g_say_attack_down, 1, 0);
        sound_play(0xaa2a, 0, (s32)user);
    } else {
        healing_lights(user);
        message_show(g_say_attack_up, 1, 0);
        sound_play(0xaa29, 0, (s32)user);
    }
}

void fluid_attack_and_defence_hit(Actor *item, Actor *user) {
    ActorInfo *info;
    ActorInfo *target;
    healing_lights(user);
    info = actor_info(item);
    target = actor_info(user);
    target->attack += info->item.bonus;
    target->defence_more += info->item.bonus;
    message_show(g_say_attack_up, 1, 0);
    message_show(g_say_defence_up, 1, 0);
    sound_play(0xaa29, 0, (s32)user);
}

void fluid_nourishing_hit(Actor *item, Actor *user) {
    healing_lights(user);
    heal(user, 999);
    message_show(g_say_hp_all, 0, 0);
    status_remove(user, EXHAUSTED);
    sound_play(0xaa11, 0, (s32)user);
}

void fluid_strike(Actor *item, Actor *user) {
    ItemAction action = g_fluid_actions[(actor_info(item)->item.id & 0xff) - 1];
    if (action) {
        action(item, user);
    }
    actor_remove(item);
}

/* One of eight effects by chance. */
void torturer_nameless(Actor *item, Actor *user) {
    ItemAction action = g_torturer_actions[g_torturer_choices[random_next() & 7]];
    if (action) {
        action(item, user);
    }
    actor_remove(item);
}

void torturer_bent_back(Actor *item, Actor *user) {
    sound_play(0x120, 0, 0);
    g_game_flags |= 8;
    actor_remove(item);
}

void torturer_storms(Actor *item, Actor *user) {
    item->update = torturer_storms_go_on;
    item->own68 = (s32)user;
    item->hits_left = 4;
    sound_play(0xaa18, 0, 0);
    if (item_strike_room(item, user) == 0) {
        actor_remove(item);
    }
}

void torturer_exhaustion(Actor *item, Actor *user) {
    room_hit(item, user, 0, 0x4000);
    actor_remove(item);
}

void torturer_lust(Actor *item, Actor *user) {
    room_hit(item, user, 0, 0x2000);
    actor_remove(item);
}

void torturer_stomach_ache(Actor *item, Actor *user) {
    room_hit(item, user, 0, 0x1000);
    actor_remove(item);
}

void torturer_darkness(Actor *item, Actor *user) {
    room_hit(item, user, 0, 0x800);
    actor_remove(item);
}

void torturer_poison(Actor *item, Actor *user) {
    room_hit(item, user, 0, 0x400);
    actor_remove(item);
}

void torturer_confusion(Actor *item, Actor *user) {
    room_hit(item, user, 0, 0x200);
    actor_remove(item);
}

void torturer_paralysis(Actor *item, Actor *user) {
    room_hit(item, user, 0, 0x100);
    actor_remove(item);
}

void sword_three_points_hit(Actor *item, Actor *user) {
    sound_play(0xaa23, 0, 0);
    message_show(g_say_damage, actor_hit(item, user, 0, -0x1000, 0), 0);
    item->own68 = (s32)user;
    item->push = 0;
    item->own58 = 0;
    item->update = sword_three_waves;
}

void sword_waves_hit(Actor *item, Actor *user) {
    if ((s32)user != item->own68) {
        item->own68 = (s32)user;
        sound_play(0xaa23, 0, 0);
        message_show(g_say_damage, actor_hit(item, user, 0, -0x1000, 0), 0);
    }
}

static inline void useless_item_sound(Actor *user) {
    if (user == &g_player) {
        sound_play(0x10f, 0, 0);
    } else {
        sound_play(0x130, 0, 0);
    }
}

/* Reacts to the room where g_way_out_light is, if that is another one than the user's. */
void bone_same_floor_hit(Actor *item, Actor *user) {
    u16 room;
    if (user == &g_player) {
        bone_restore_a_little(3);
    }
    if (g_way_out_light == 0) {
        useless_item_sound(user);
        message_show(g_say_no_effect, 0, 0);
        actor_remove(item);
        return;
    }
    room = map_room_at(g_way_out_light);
    if (room == room_inside(user)) {
        useless_item_sound(user);
        message_show(g_say_no_effect, 0, 0);
        actor_remove(item);
        return;
    }
    if (room_get(room)->flags & 0x4000) {
        sound_play(0xaaa6, 0, 0);
        go_to_the_light(item, user);
    } else {
        message_show(g_say_no_effect, 0, 0);
        actor_remove(item);
        useless_item_sound(user);
    }
}

/* ---- */

/* Hits every enemy near the one it was used on. */
void sword_explosions_hit(Actor *item, Actor *user) {
    VECTOR from, to;
    Actor *actor;
    s32 reach;
    explode(user);
    item->x = user->x;
    item->z = user->z;
    item->y = 0;
    actor_set_attack(item, item->power, 1);
    to.vy = 0;
    from.vy = 0;
    from.vx = item->x;
    from.vz = item->z;
    actor = &g_actors[1];
    do {
        if (actor->model && !(actor->flags & 0x1000)) {
            to.vx = actor->x;
            to.vz = actor->z;
            reach = actor->model->box[0] + 0x80000;
            if (vector_distance(&from, &to) - reach <= 0) {
                message_show(g_say_damage, actor_hit(item, actor, 0, -0x1000, 0), 0);
            }
        }
    } while (++actor < &g_actors[15]);
    actor_remove(item);
}

void sword_second_cut(Actor *self, Actor *other) {
    Actor *target;
    self->wait--;
    if (self->wait == 0) {
        target = (Actor *)self->own68;
        if (target->update && !(target->flags & 0x1000)) {
            item_hit(self, target);
        } else {
            actor_remove(self);
        }
    }
}

/* Leaves one point of health. */
void bone_dead_hit(Actor *item, Actor *user) {
    s16 hp;
    ActorInfo *info;
    sound_play(0x130, 0, 0);
    info = actor_info(user);
    hp = info->hp;
    if (info->hp > 1) {
        heal(user, (s16)((info->hp - 1) * -1));
    }
    actor_remove(item);
}

void bone_invincibility_hit(Actor *item, Actor *user) {
    ActorInfo *info;
    message_show(g_say_grotesque_has, 0, 0x801c152c);
    sound_play(0xaa29, 0x200, (s32)item);
    info = actor_info(user);
    info->shield_time = 300;
    actor_remove(item);
}

u16 flesh_pick(void) {
    u16 kind = item_level();
    u16 left = random_range(0, 255);
    u16 n;
    ItemData *data;
    for (n = 1; (s32)n < 4; n++) {
        data = item_info(n + 0x600);
        if (left < data->chances[kind]) {
            return n + 0x600;
        }
        left -= data->chances[kind];
    }
    return 0x601;
}

/* Sends the user to another room. */
void bone_faster_steps_hit(Actor *item, Actor *user) {
    u16 room;
    if (user == &g_player) {
        bone_restore_a_little(3);
    }
    room = g_region & 0xff00;
    if (room == 0 || room == 0x300) {
        useless_item_sound(user);
        message_show(g_say_no_effect, 0, 0);
        actor_remove(item);
        return;
    }
    if (g_way_out_light) {
        room = map_room_at(g_way_out_light);
        if (room == room_inside(user)) {
            useless_item_sound(user);
            message_show(g_say_no_effect, 0, 0);
            actor_remove(item);
            return;
        }
    }
    sound_play(0xaaa6, 0, 0);
    room = room_find_other(user, 0x80ff);
    if (room != 0xffff) {
        if (actor_put_in_room(user, room)) {
            message_show(g_say_moved, 0, 0);
            actor_remove(item);
        } else {
            go_to_the_light(item, user);
        }
    } else {
        go_to_the_light(item, user);
    }
}

/* Sends the user to the room where g_way_out_light is. */
void go_to_the_light(Actor *item, Actor *user) {
    u16 room = g_region & 0xff00;
    if (room == 0 || room == 0x300) {
        useless_item_sound(user);
        message_show(g_say_no_effect, 0, 0);
        actor_remove(item);
        return;
    }
    if (g_way_out_light) {
        room = map_room_at(g_way_out_light);
        if (room == room_inside(user)) {
            useless_item_sound(user);
            message_show(g_say_no_effect, 0, 0);
        } else {
            sound_play(0xaaa6, 0, 0);
            actor_put_in_room(user, room);
            message_show(g_say_moved, 0, 0);
        }
    }
    actor_remove(item);
}

void bone_blasting_hit(Actor *item, Actor *user) {
    Actor *actor;
    u16 cost;
    explode(user);
    if (user == &g_player) {
        bone_restore_a_little(2);
        if (g_overcharged == 0) {
            if (g_hp > 20) {
                cost = 20;
            } else {
                cost = g_hp - 1;
            }
            hp_take(cost);
            actor_set_attack(item, 0, 1);
            actor_hit(item, user, 0, -0x3000, 0);
        }
        item->power = item_info(actor_info(item)->item.id)->throw_power;
    }
    item->forces = 1;
    actor = &g_actors[1];
    do {
        if (actor->model && !(actor->flags & 0x1000) && actor_distance(user, actor) < 0x82000) {
            message_show(g_say_damage, actor_hit(item, actor, 0, -0x1000, 0), 0);
        }
    } while (++actor < &g_actors[15]);
    actor_remove(item);
}

/* Makes another enemy of the same kind next to it. */
void fluid_culture_hit(Actor *item, Actor *user) {
    SpawnEntry *entry;
    Actor *copy;
    s32 x, z;
    s32 *object;
    u16 n;
    u16 what;
    u16 kind = actor_kind(user);        /* later: one of the 24 places around */
    if (kind < 50) {
        n = 0;
        while (1) {
            if (kind == g_floor->spawns[n].kind) {
                break;
            }
            n++;
        }
        copy = ENTRY(SpawnEntry, g_floor->spawns, n, 4)->create();
        if (copy) {
            x = (user->x & 0xfff80000) + 0x40000;
            z = (user->z & 0xfff80000) + 0x40000;
            kind = random_range(0, 23);
            for (n = 0; n < 24; n++) {
                copy->x = x + g_copy_places[kind * 2];
                copy->z = z + g_copy_places[kind * 2 + 1];
                what = map_object_at(copy) & 0xff;
                if (what < 0xec) {
                    object = g_floor->objects[what];
                    if ((object == 0 || *object == 0) && contact_with_actors(copy, g_actors, 0) == 0) {
                        sound_play(0xaa0c, 0, 0);
                        return;
                    }
                } else if (what != 0xff && contact_with_actors(copy, g_actors, 0) == 0) {
                    sound_play(0xaa0c, 0, 0);
                    return;
                }
                kind++;
                if (kind >= 24) {
                    kind = 0;
                }
            }
            actor_remove(copy);
        }
    }
}

/* Kills everybody in the room (or near, outside the rooms). */
void torturer_revolution(Actor *item, Actor *user) {
    Actor *actor;
    u16 room;
    effect_add(user, death_beams);
    sound_play(0xaa19, 0, 0);
    room = room_inside(user);
    if (room == 0xffff) {
        actor = g_actors;
        if (actor->model && !(actor->flags & 0x1000) && actor_distance(user, actor) < 0x280000) {
            heal(g_actors, -0x7fff);
            vt_change(-0x7fff);
            hp_add(0);
            vt_add(0);
        }
        actor = &g_actors[1];
        do {
            if (actor->model && !(actor->flags & 0x1000) && actor_kind(actor) < 50 && actor_distance(user, actor) < 0x280000) {
                heal(actor, -0x7fff);
            }
        } while (++actor < &g_actors[15]);
    } else {
        /* "user" is the one looked at from here on */
        user = g_actors;
        if (user->model && !(user->flags & 0x1000) && room == room_inside(user)) {
            heal(g_actors, -0x7fff);
            vt_change(-0x7fff);
            hp_add(0);
            vt_add(0);
        }
        user = &g_actors[1];
        do {
            if (user->model && !(user->flags & 0x1000) && actor_kind(user) < 50 && room == room_inside(user)) {
                heal(user, -0x7fff);
            }
        } while (++user < &g_actors[15]);
    }
    actor_remove(item);
}

/* Heals everybody in the room, enemies too. */
void torturer_recovery(Actor *item, Actor *user) {
    Actor *actor;
    u16 room;
    u16 n;
    sound_play(0xaa2b, 0, 0);
    actor = g_actors;
    room = room_inside(actor);
    for (n = 0; n < 15; actor++, n++) {
        if (actor->model && !(actor->flags & 0x1000) && actor_kind(actor) < 50) {
            if (room == 0xffff) {
                if (actor_distance(user, actor) < 0x280000) {
                    heal(actor, g_power_healing);
                    healing_lights(actor);
                }
            } else if (room == room_inside(actor)) {
                heal(actor, g_power_healing);
                healing_lights(actor);
            }
        }
    }
    hp_add(0);
    actor_remove(item);
}

/* Takes health from every enemy in the room and gives it to the player. */
void torturer_absorption(Actor *item, Actor *user) {
    Actor *actor;
    BigEffect *effect;
    u16 total;
    u16 room;
    u16 n;
    u16 hit;
    ActorInfo *info;
    if (user != &g_player) {
        sound_play(0x130, 0x200, (s32)user);
    }
    actor_set_attack(item, 0, 0);
    actor = &g_actors[1];
    total = 0;
    room = room_inside(g_actors);
    for (n = 1; n < 15; actor++, n++) {
        if (actor->model && !(actor->flags & 0x1000) && actor_kind(actor) < 50) {
            hit = 0;
            if (room == 0xffff) {
                if (actor_distance(user, actor) < 0x280000) {
                    hit++;
                }
            } else if (room == room_inside(actor)) {
                hit++;
            }
            if (hit) {
                info = actor_info(actor);
                if ((s16)(info->hp - g_power_drain) < 0) {
                    total += info->hp;
                } else {
                    total += g_power_drain;
                }
                heal(actor, (s16)(g_power_drain * -1));
                actor_hit(item, actor, 0, -0x3000, 0);
                if ((effect = big_effect_add(actor, hunter)) != 0) {
                    effect->count = n & 1;
                    ((s16 *)effect)[3] = actor->angle;
                }
            }
        }
    }
    hp_add(total);
    actor_remove(item);
}

/* Changes everybody in the room into item 0x501? */
void torturer_hearts(Actor *item, Actor *user) {
    Actor *actor;
    ActorInfo *info;
    u16 room;
    sound_play(0xaa0f, 0, 0);
    room = room_inside(user);
    if (room == 0xffff) {
        actor = &g_actors[1];
        do {
            if (actor->model && actor_kind(actor) < 50 && actor_distance(user, actor) < 0x280000) {
                info = actor_info(actor);
                if (info->shield_time == 0) {
                    if (actor_kind(actor) == 9) {
                        if (info->hp != 0) {
                            actor_become_item(actor, 0x501, 0);
                        }
                    } else if (!(actor->flags & 0x1000)) {
                        actor_become_item(actor, 0x501, 0);
                    }
                } else {
                    shield_start(actor);
                }
            }
        } while (++actor < &g_actors[15]);
    } else {
        /* "user" is the one looked at from here on */
        user = &g_actors[1];
        do {
            if (user->model && actor_kind(user) < 50 && room == room_inside(user)) {
                info = actor_info(user);
                if (info->shield_time == 0) {
                    if (actor_kind(user) == 9) {
                        if (info->hp != 0) {
                            actor_become_item(user, 0x501, 0);
                        }
                    } else if (!(user->flags & 0x1000)) {
                        actor_become_item(user, 0x501, 0);
                    }
                } else {
                    shield_start(user);
                }
            }
        } while (++user < &g_actors[15]);
    }
    actor_remove(item);
}

void torturer_lightning(Actor *item, Actor *user) {
    room_hit(item, user, g_power_lightning, 4);
    actor_remove(item);
}

void torturer_freezing(Actor *item, Actor *user) {
    room_hit(item, user, g_power_freezing, 2);
    actor_remove(item);
}

void torturer_flames(Actor *item, Actor *user) {
    room_hit(item, user, g_power_flames, 1);
    food_burn(user, 0);
    actor_remove(item);
}

void torturer_big_blasts(Actor *item, Actor *user) {
    explode(user);
    fire_pillar(user);
    effect_add(user, wave);
    sound_play(0x126, 0x200, (s32)user);
    room_hit(item, user, g_power_big_blasts, 1);
    food_burn(user, 0);
    actor_remove(item);
}

void torturer_blasts(Actor *item, Actor *user) {
    VECTOR from, to;
    Actor *actor;
    s32 reach;
    fire_pillar(user);
    actor_set_attack(item, g_power_blasts, 1);
    to.vy = 0;
    from.vy = 0;
    from.vx = item->x;
    from.vz = item->z;
    actor = &g_actors[1];
    do {
        if (actor_is_alive(actor) && actor_kind(actor) < 50) {
            to.vx = actor->x;
            to.vz = actor->z;
            reach = actor->model->box[0] + 0x280000;
            if (vector_distance(&from, &to) - reach <= 0) {
                actor_hit(item, actor, 0, -0x1000, 0);
            }
        }
    } while (++actor < &g_actors[15]);
    food_burn(user, 0x280000);
    actor_remove(item);
}

/* Puts effects (or damage) on every enemy in the user's room, or near him if he is in none. */
void room_hit(Actor *item, Actor *user, u16 power, s32 flags) {
    Actor *actor = &g_actors[1];
    ActorInfo *info;
    u16 room = room_inside(user);
    actor_set_attack(item, power, flags);
    do {
        if (actor_is_alive(actor) && actor_kind(actor) < 50) {
            info = actor_info(actor);
            if ((actor->model == 0 || info->id != 0 || info->item.id == 0) && !(actor->flags & 0x1000)) {
                if (room == 0xffff) {
                    if (actor_distance(user, actor) < 0x280000) {
                        actor_hit(item, actor, 0, -0x1000, 0);
                    }
                } else if (room == room_inside(actor)) {
                    actor_hit(item, actor, 0, -0x1000, 0);
                }
            }
        }
    } while (++actor < &g_actors[15]);
}

void item_try(Actor *item, Actor *user, u16 chance, u16 power);

void box_wonderful_hit(Actor *item, Actor *user) {
    item_try(item, user, 10, 80);
}

void box_hungry_hit(Actor *item, Actor *user) {
    item_try(item, user, 10, 75);
}

/* Puts status effect 0x10000000 on the user. */
void box_stomach_ache_hit(Actor *item, Actor *user) {
    status_add(user, STOMACH_ACHE);
    actor_remove(item);
}

/* Halves the user's health. */
void box_double_edged_hit(Actor *item, Actor *user) {
    sound_play(0xaa2a, 0x200, (s32)item);
    heal(user, (s16)((u16)(actor_info(user)->hp / 2) * -1));
    message_show(g_say_hp_halved, 0, 0);
    actor_hit(item, user, 0, -0x3000, 0);
    actor_remove(item);
}

void box_glass_c_hit(Actor *item, Actor *user) {
    item_try(item, user, 10, 80);
}

void box_glass_b_hit(Actor *item, Actor *user) {
    item_try(item, user, 10, 80);
}

void box_glass_a_hit(Actor *item, Actor *user) {
    item_try(item, user, 10, 80);
}

void box_revolution_hit(Actor *item, Actor *user) {
    item_try(item, user, 6, 75);
}

void box_boxes_hit(Actor *item, Actor *user) {
    item_try(item, user, 4, 70);
}

void box_flesh_hit(Actor *item, Actor *user) {
    item_try(item, user, 6, 70);
}

void box_uncertainty_hit(Actor *item, Actor *user) {
    item_try(item, user, 2, 70);
}

/* What an item of kind 0xb does. */
void box_strike(Actor *item, Actor *user) {
    void (*use)(Actor *, Actor *) = g_box_actions[(actor_info(item)->item.id & 0xff) - 1];
    if (use) {
        use(item, user);
    }
}

/* Works "chance" times in sixteen; otherwise nothing happens. */
void item_try(Actor *item, Actor *user, u16 chance, u16 power) {
    if (random_range(0, 15) < chance) {
        explode(item);
        actor_set_attack(item, power, 1);
        message_show(g_say_damage, actor_hit(item, user, 0, -0x1000, 0), 0);
        actor_remove(item);
    } else {
        item_hit(item, user);
    }
}

void item_heal(Actor *item, Actor *user) {
    if (item->forces & 0x1000) {
        item_hit(item, user);
        return;
    }
    healing_lights(user);
    sound_play(0xaa29, 0, 0);
    heal(user, item->power);
    if (item->power < 999) {
        message_show(g_say_hp_recovers, (u16)item->power, 0);
    } else {
        message_show(g_say_hp_all, 0, 0);
    }
    actor_remove(item);
}

/* The next one, from "actor" on, that an effect on the room (all = 1) or outside it (all = 0) reaches. */
Actor *actor_next_reached(Actor *user, Actor *actor, u16 room, s32 all) {
    ActorInfo *info;
    u16 hit;
    do {
        while (1) {                     /* once; it keeps the compiler from rearranging the outer loop */
            if (actor->model && actor_kind(actor) < 50) {
                hit = 0;
                switch (all) {
                case 0:
                    if (room != room_inside(actor)) {
                        hit++;
                    }
                    break;
                case 1:
                    if (room == 0xffff) {
                        if (actor_distance(user, actor) < 0x280000) {
                            hit++;
                        }
                    } else if (room == room_inside(actor)) {
                        hit++;
                    }
                    break;
                }
                if (hit) {
                    if (actor >= &g_actors[15]) {
                        if ((actor_info(actor)->item.id & 0xff00) != 0xe00) {
                            return actor;
                        }
                    } else {
                        if (actor == g_actors) {
                            return actor;
                        }
                        info = actor_info(actor);
                        if (actor->model && info->id == 0 && info->item.id != 0) {
                            return actor;
                        }
                        if (!(actor->flags & 0x1000)) {
                            return actor;
                        }
                        if (actor_kind(actor) == 9) {
                            return actor;
                        }
                    }
                }
            }
            break;
        }
    } while (++actor < &g_actors[65]);
    return 0;
}

void actor_become_item(Actor *actor, u16 id, s32 flags) {
    s32 x = actor->x;
    s32 y = actor->y + ((s32)((actor->model->box[1] >> 1) << 16) >> 4);
    s32 z = actor->z;
    ActorInfo *info;
    actor_remove(actor);
    actor->x = x;
    actor->y = y;
    actor->z = z;
    item_make(actor, id);
    item_lie(actor);
    actor->update = item_fly;
    actor->flags |= 0x220;
    info = actor_info(actor);
    if (!item_can_rot(&info->item)) {
        flags &= ~0x1000;
    }
    info->item.flags |= flags;
}

/* One turn of an actor. */
void actor_update(Actor *actor) {
    u32 before;
    if (actor->update && actor->update != (void (*)(Actor *, Actor *))0x8000) {
        before = actor->flags;
        ((void (*)(Actor *))actor->update)(actor);
        if (actor < &g_actors[15] && !(actor->flags & 0x1000) && (actor->flags & 0x700) && !(before & 0x10) && !(actor->flags & 0x10)) {
            actor->flags &= 0xfff8f8ff;
        }
        if (actor < &g_actors[15] && (actor->flags & 0x2000)) {
            actor->flags &= ~0x2000;
        }
        if (actor->model) {
            actor_update_box(actor);
        }
        status_update(actor);
    }
    g_turn_count++;
}

/* A wave that spreads out in three directions; each stops at the first enemy it meets. */
void sword_three_waves(Actor *self, Actor *other) {
    s32 x = self->x, y = self->y, z = self->z;
    s32 dx = self->dx, dy = self->dy, dz = self->dz;
    Actor *hit;
    if (!self->done[0]) {
        actor_set_speed(self->push, 0, self->angle, self);
        actor_move(self);
        item_show(self);
        hit = contact_with_actors(self, &g_actors[1], 0);
        if (hit && hit != (Actor *)self->own68) {
            sound_play(0xaa23, 0, 0);
            actor_hit(self, hit, 0, -0x1000, 0);
            self->done[0] = 1;
        }
        self->x = x;
        self->y = y;
        self->z = z;
        self->dx = dx;
        self->dy = dy;
        self->dz = dz;
    }
    if (!self->done[1]) {
        actor_set_speed(self->push, 0, (self->angle - 0x200) & 0xff0, self);
        actor_move(self);
        item_show(self);
        hit = contact_with_actors(self, &g_actors[1], 0);
        if (hit && hit != (Actor *)self->own68) {
            sound_play(0xaa23, 0, 0);
            actor_hit(self, hit, 0, -0x1000, 0);
            self->done[1] = 1;
        }
        self->x = x;
        self->y = y;
        self->z = z;
        self->dx = dx;
        self->dy = dy;
        self->dz = dz;
    }
    if (!self->done[2]) {
        actor_set_speed(self->push, 0, (self->angle + 0x200) & 0xff0, self);
        actor_move(self);
        item_show(self);
        hit = contact_with_actors(self, &g_actors[1], 0);
        if (hit && hit != (Actor *)self->own68) {
            sound_play(0xaa23, 0, 0);
            actor_hit(self, hit, 0, -0x1000, 0);
            self->done[2] = 1;
        }
        self->x = x;
        self->y = y;
        self->z = z;
        self->dx = dx;
        self->dy = dy;
        self->dz = dz;
    }
    self->push += 0x10000;
    if (self->push > 0x40000) {
        actor_remove(self);
    }
}

/* Gives the user one of the seven status effects. */
void fluid_special_hit(Actor *item, Actor *user) {
    switch (random_range(0, 6)) {
    case 0: status_add(user, PARALYSED); break;
    case 1: status_add(user, CONFUSED); break;
    case 2: status_add(user, POISONED); break;
    case 3: status_add(user, IN_DARKNESS); break;
    case 4: status_add(user, STOMACH_ACHE); break;
    case 5: status_add(user, IN_LUST); break;
    case 6: status_add(user, EXHAUSTED); break;
    }
}

/* Destroys every second enemy in the room. */
void torturer_halving(Actor *item, Actor *user) {
    u16 count, i, first;
    u16 room;
    Actor *actor;
    ActorInfo *info;
    for (i = 0; i < 14; i++) {
        g_room_enemies[i] = 0;
    }
    room = room_inside(g_actors);
    actor = &g_actors[1];
    count = 0;
    for (i = 1; i < 15; i++) {
        if (actor->model && !(actor->flags & 0x1000) && actor_kind(actor) < 50) {
            if (room == 0xffff) {
                if (actor_distance(user, actor) < 0x280000) {
                    info = actor_info(actor);
                    if (!(actor->model && info->id == 0 && info->item.id != 0)) {
                        g_room_enemies[count] = actor;
                    count++;
                    }
                }
            } else if (room == room_inside(actor)) {
                info = actor_info(actor);
                if (!(actor->model && info->id == 0 && info->item.id != 0)) {
                    g_room_enemies[count] = actor;
                    count++;
                }
            }
        }
        actor++;
    }
    if (count & 1) {
        count = count / 2 + 1;
        first = 0;
    } else {
        count = (u32)count >> 1;
        first = 1;
    }
    for (i = 0; i < count; i++) {
        actor = g_room_enemies[first];
        actor->flags |= 0x1000;
        death_start(actor);
        first += 2;
    }
    actor_remove(item);
}

/* Turns every enemy in the room into food, and marks the food in the bag. */
void torturer_rotten_flesh(Actor *item, Actor *user) {
    Actor *actor;
    Item *own;
    ActorInfo *info;
    u16 room;
    sound_play(0xaa0f, 0, 0);
    room = room_inside(user);
    if (room == 0xffff) {
        actor = &g_actors[1];
        do {
            if (actor->model && actor_kind(actor) < 50 && actor_distance(user, actor) < 0x280000) {
                info = actor_info(actor);
                if (info->shield_time == 0) {
                    if (actor_kind(actor) == 9) {
                        if (info->hp != 0) {
                            actor_become_item(actor, 0x601, 0x1000);
                        }
                    } else if (!(actor->flags & 0x1000)) {
                        actor_become_item(actor, 0x601, 0x1000);
                    }
                } else {
                    shield_start(actor);
                }
            }
        } while (++actor < &g_actors[15]);
    } else {
        user = &g_actors[1];
        do {
            if (user->model && actor_kind(user) < 50 && room == room_inside(user)) {
                info = actor_info(user);
                if (info->shield_time == 0) {
                    if (actor_kind(user) == 9) {
                        info = actor_info(user);
                        if (info->hp != 0) {
                            actor_become_item(user, 0x601, 0x1000);
                        }
                    } else if (!(user->flags & 0x1000)) {
                        actor_become_item(user, 0x601, 0x1000);
                    }
                } else {
                    shield_start(user);
                }
            }
        } while (++user < &g_actors[15]);
    }
    own = g_bag;
    do {
        if ((own->id & 0xff00) == 0x600 && item_can_rot(own)) {
            own->flags |= 0x1000;
        }
    } while (++own < &g_bag[20]);
    actor_remove(item);
}

/* Brings everybody from elsewhere on the floor to the user. */
void torturer_gathering(Actor *item, Actor *user) {
    u16 room;
    Room *here;
    Actor *actor;
    ActorInfo *info;
    s16 x;
    s16 y;
    s16 left;
    s16 columns;
    s16 rows;
    s32 line;                   /* the row's first square */
    Actor *few;
    Actor *end;
    s32 square;
    long there;
    u32 what;
    sound_play(0xaaa6, 0, 0);
    room = room_inside(user);
    if (room != 0xffff) {
        here = room_get(room);
        if ((here->flags & 0x2000) && !room_is_allowed(item, 0xff, here)) {
            actor_remove(item);
            return;
        }
    }
    actor = &g_actors[1];
    if (room == 0xffff) {
        x = (s16)(user->x >> 19) + 0x20;
        y = 0x1f - (s16)(user->z >> 19);
        left = x = x - 6;
        y = y - 6;
        rows = columns = 13;
        few = &g_actors[15];       /* the 14 enemies come first */
        line = y << 6;
        end = &g_actors[65];
        while (1) {
            if (x >= 0 && y >= 0 && x < 64 && y < 64) {
                square = line + x;
                if ((what = g_map_objects[square] & 0xff) != 0xff && what >= 0xec) {
                    there = square;
                    actor_put_on_square(item, square);
                    if (square_is_free(item, line + x, g_map_objects)) {
                        if ((actor = actor_next_reached(user, actor, room, 0)) == 0) {
                            break;
                        }
                        actor_put_on_square(actor, there);
                        if (actor >= few) {
                            actor->y = 0;
                        } else {
                            info = actor_info(actor);
                            if (actor->model && info->id == 0 && info->item.id != 0) {
                                actor->y = 0;
                            }
                        }
                        effect_add(actor, big_cloud);
                        if (++actor == end) {
                            break;
                        }
                    }
                }
            }
            x++;
            if (--columns == 0) {
                columns = 13;
                x = left;
                y++;
                line += 64;
                if (--rows == 0) {
                    break;
                }
            }
        }
        actor_remove(item);
        return;
    } else {
        do {
            if ((actor = actor_next_reached(user, actor, room, 0)) == 0) {
                break;
            }
            if (actor_put_in_room(actor, room)) {
                if (actor >= &g_actors[15]) {
                    actor->y = 0;
                } else {
                    info = actor_info(actor);
                    if (actor->model && info->id == 0 && info->item.id != 0) {
                        actor->y = 0;
                    }
                }
                effect_add(actor, big_cloud);
            }
        } while (++actor < &g_actors[65]);
    }
    actor_remove(item);
}

void item_find_player_touching(Actor *item) {
    s32 reach;
    Actor *player;
    if (item->model) {
        actor_update_box(item);
        g_item_flat.vy = g_player_flat.vy = 0;
        g_item_flat.vx = item->x;
        g_item_flat.vz = item->z;
        player = g_actors;
        if (player->model && !(player->flags & 0x1000) && item->z_max >= player->z_min && item->z_min <= player->z_max
            && item->x_min <= player->x_max && item->x_max >= player->x_min && item->y_bottom <= player->y_top
            && item->y_top >= player->y_bottom) {
            g_player_flat.vx = player->x;
            g_player_flat.vz = player->z;
            reach = (item->model->box[0] + player->model->box[0]) << 12;
            if (vector_distance(&g_item_flat, &g_player_flat) - reach <= 0) {
                if (g_touched == 0 || (actor_info(g_touched)->item.id & 0xff00) != 0xe00) {
                    g_touched = item;
                }
            }
        }
    }
}

void torturer_use(Actor *item) {
    torturer_strike(item, g_actors);
}

/* What an item of the kind in g_torturer_actions does. */
void torturer_strike(Actor *item, Actor *user) {
    void (*use)(Actor *, Actor *) = g_torturer_actions[(actor_info(item)->item.id & 0xff) - 1];
    if (use) {
        use(item, user);
    }
}

/* Changes the flesh (kind 6) and hearts (kind 5) lying around the user. */
void food_burn(Actor *user, s32 reach) {
    Actor *actor = &g_actors[1];
    u16 room = room_inside(user);
    ActorInfo *info;
    u16 kind;
    do {
        if (actor->model && actor_kind(actor) < 50) {
            if (room == 0xffff) {
                if (actor_distance(user, actor) < 0x280000) {
                    if (actor >= &g_actors[15]) {
                        info = actor_info(actor);
                        kind = info->item.id & 0xff00;
                        if (kind == 0x600 || kind == 0x500) {
                            if (kind == 0x600) {
                            info->item.id = 0x604;
                        } else {
                            info->item.id = 0x503;
                        }
                            info->item.flags &= ~0x1000;
                            big_effect_add(actor, fires);
                        }
                    } else {
                        info = actor_info(actor);
                        kind = info->item.id & 0xff00;
                        if (actor->model && info->id == 0 && (kind == 0x600 || kind == 0x500)) {
                            if (kind == 0x600) {
                            info->item.id = 0x604;
                        } else {
                            info->item.id = 0x503;
                        }
                            info->item.flags &= ~0x1000;
                            big_effect_add(actor, fires);
                        }
                    }
                }
            } else if ((reach == 0 || actor_distance(user, actor) <= reach) && room == room_inside(actor)) {
                if (actor >= &g_actors[15]) {
                    info = actor_info(actor);
                    kind = info->item.id & 0xff00;
                    if (kind == 0x600 || kind == 0x500) {
                        if (kind == 0x600) {
                            info->item.id = 0x604;
                        } else {
                            info->item.id = 0x503;
                        }
                        info->item.flags &= ~0x1000;
                        big_effect_add(actor, fires);
                    }
                } else {
                    info = actor_info(actor);
                    kind = info->item.id & 0xff00;
                    if (actor->model && info->id == 0 && (kind == 0x600 || kind == 0x500)) {
                        if (kind == 0x600) {
                            info->item.id = 0x604;
                        } else {
                            info->item.id = 0x503;
                        }
                        info->item.flags &= ~0x1000;
                        big_effect_add(actor, fires);
                    }
                }
            }
        }
    } while (++actor < &g_actors[65]);
}

/* A gamble: nothing (4 in 16), hits the user (3), those near (5) or the whole room (4). */
void box_blasting_hit(Actor *item, Actor *user) {
    u16 luck = random_range(0, 15);
    Actor *actor;
    u16 room;
    item->forces = 1;
    if (luck < 3) {
        item->power = 100;
        explode(item);
        message_show(g_say_damage, actor_hit(item, user, 0, -0x1000, 0), 0);
        actor_remove(item);
    } else if (luck < 8) {
        item->power = 100;
        fire_pillar(item);
        actor = &g_actors[1];
        do {
            if (actor->update && !(actor->flags & 0x1000) && actor_distance(item, actor) < 0x82000) {
                actor_hit(item, user, 0, -0x1000, 0);
            }
        } while (++actor < &g_actors[15]);
        actor_remove(item);
    } else if (luck < 12) {
        item->power = 100;
        explode(item);
        fire_pillar(item);
        effect_add(user, wave);
        sound_play(0x126, 0, (s32)user);
        actor = &g_actors[1];
        room = map_room_at(item);
        if (room != 0xff) {
            do {
                if (actor->update && !(actor->flags & 0x1000) && room == map_room_at(actor)) {
                    actor_hit(item, actor, 0, -0x1000, 0);
                }
            } while (++actor < &g_actors[15]);
        } else {
            do {
                if (actor->update && !(actor->flags & 0x1000) && map_room_at(actor) == 0xff && actor_distance(item, actor) < 0x82000) {
                    actor_hit(item, actor, 0, -0x1000, 0);
                }
            } while (++actor < &g_actors[15]);
        }
        actor_remove(item);
    } else {
        item_hit(item, user);
    }
}

extern __declspec(data) s16 g_power_decay;

/* Shows what two kinds of things in the bag really are. */
void torturer_decay(Actor *item, Actor *user) {
    Item *thing;
    drifts(user);
    sound_play(0xaa0b, 0, 0);
    room_hit(item, user, g_power_decay, 0x1000);
    thing = g_state.bag;
    do {
        if (!(thing->flags & 0x2000) && ((thing->id & 0xff00) == 0x600 || (thing->id & 0xff00) == 0x500) && item_can_rot(thing)) {
            thing->flags |= 0x1000;
        }
    } while (++thing < &g_state.bag[20]);
    actor_remove(item);
}

/* Something falls on everybody in the room, or, out in the corridors, on everybody near. */
void torturer_flight(Actor *self, Actor *user) {
    Actor *actor;
    u16 room;
    sound_play(0xaaa6, 0, 0);
    actor = g_actors;
    room = room_inside(user);
    do {
        if ((actor = actor_next_reached(user, actor, room, 1)) == 0) {
            break;
        }
        if (actor != user || user != g_actors) {
            if (room == 0xffff) {
                if (actor_distance(user, actor) < 0x280000) {
                    if (actor != g_actors) {
                        effect_add(actor, big_cloud);
                    }
                    actor_send_to_room(actor, 0xff);
                    if (actor == g_actors) {
                        effect_add(actor, big_cloud);
                    }
                    if (actor >= &g_actors[15]) {
                        actor->y = 0;
                    } else if (actor != g_actors) {
                        ActorInfo *info = actor_info(actor);
                        if (actor->model && info->id == 0 && info->item.id) {
                            actor->y = 0;
                        }
                    }
                }
            } else {
                if (actor != g_actors) {
                    effect_add(actor, big_cloud);
                }
                actor_send_to_room(actor, room);
                if (actor == g_actors) {
                    effect_add(actor, big_cloud);
                }
                if (actor >= &g_actors[15]) {
                    actor->y = 0;
                } else if (actor != g_actors) {
                    ActorInfo *info = actor_info(actor);
                    if (actor->model && info->id == 0 && info->item.id) {
                        actor->y = 0;
                    }
                }
            }
        }
    } while (++actor < &g_actors[65]);
    actor_remove(self);
}

typedef struct { Actor *actor; s32 distance; } Struck;
extern __declspec(data) Struck g_struck[];      /* 0x800bf4a8 */
extern s32 direction_to(Actor *from, Actor *to);

/* Hits everybody in the room (or near), the farthest first, each a little less hard. */
s32 item_strike_room(Actor *item, Actor *user) {
    u16 count = 0;
    Struck *struck = g_struck;
    Actor *actor = g_actors;
    s32 speed;
    u16 n;
    u16 k = room_inside(user);                          /* the room, later a number */
    do {
        if (actor->model && !(actor->flags & 0x1000) && actor_kind(actor) < 50 && (actor != user || user != g_actors)) {
            if (k == 0xffff) {
                if (actor_distance(user, actor) < 0x280000) {
                    struck->actor = actor;
                    struck->distance = actor_distance(item, actor);
                    struck++;
                    count++;
                }
            } else if (k == room_inside(actor)) {
                struck->actor = actor;
                struck->distance = actor_distance(item, actor);
                struck++;
                count++;
            }
        }
    } while (++actor < &g_actors[15]);
    if (count == 0) {
        return 0;
    }
    for (n = 0; n < count - 1; n++) {
        for (k = n + 1; k < count; k++) {
            if (g_struck[n].distance < g_struck[k].distance) {
                s32 distance = g_struck[n].distance;
                g_struck[n].distance = g_struck[k].distance;
                g_struck[k].distance = distance;
                actor = g_struck[n].actor;
                g_struck[n].actor = g_struck[k].actor;
                g_struck[k].actor = actor;
            }
        }
    }
    actor_set_attack(item, 0, 0);
    speed = 0x10000;
    struck = g_struck;
    for (k = 0; k < count; k++) {
        actor = struck->actor;
        actor_hit(item, actor, 0x28000, (s16)((user == actor ? direction_to(g_actors, actor) << 4 : direction_to(user, actor) << 4) | 0xc000), speed | 0x80000000);
        speed -= 0x800;
        struck++;
    }
    return 1;
}
