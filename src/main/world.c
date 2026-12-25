#include "globals.h"

/* More about actors: things that happen to the player and the enemies. Not finished. */

typedef void (*Task)(void);
extern __declspec(data) s32 g_game_flags;
extern Actor *g_shaker;
extern s32 g_touched;
extern Actor *g_way_out_light;
extern u16 g_pad_held_before, g_pad_held;
extern __declspec(data) u8 g_brand;
extern __declspec(data) u16 g_level;
extern __declspec(data) u32 g_experience, g_next_level;
extern __declspec(data) u16 g_region;
extern __declspec(data) s16 g_player_attack, g_player_defence;    /* 0x800bfe88, 8e; which is which is not certain */
extern __declspec(data) struct { u16 flags; u8 rest[0x42]; } g_eliza_talks[];
extern __declspec(data) s32 g_map_objects[];                      /* 0x800fb050; name not certain */
extern __declspec(data) u8 g_room_map[];
extern u8 g_say_revived[], g_say_grotesque_has[], g_say_name_only[], column[];
extern void actor_restore();
extern void player_die(Actor *actor);
extern void hp_add(u16 amount);
extern void vt_add(u16 amount);
extern void death_start(Actor *actor);
extern void actor_remove_partner(Actor *actor);
extern void level_up(void);
extern void gauge_show_a_while(void);
extern void fire_breath_start(void);
extern void player_blast(Actor *self, Actor *other);
extern u16 effects_that_work(Actor *actor, u16 effects);
extern u16 player_values_update(void);
extern void *beats_start(Actor *actor);
extern s32 actor_send_to_room(Actor *actor, u16 room);

extern s16 g_turn_count;
extern u16 g_frames_to_check, g_spawn_wait;
extern void actor_update(Actor *actor);
extern void bag_update(void);
extern void gauge_update(void);
extern Actor *enemy_create(void);
extern void spawn_next_time(void);
extern s32 actor_put_anywhere(Actor *actor, u16 room);
extern Actor *contact_with_actors(Actor *actor, Actor *other, s32 how);
extern __declspec(data) s32 g_around[16];
extern __declspec(data) struct { s16 x, y, z, pad; } g_shadow_turn;
extern __declspec(data) Vec3 g_model_shadow_at, g_model_shadow_scale;
s32 map_object_at(Actor *actor);
s32 map_room_at(Actor *actor);
void enemies_come(void);
void town_place_actor(Actor *actor);

/* The end of the player or an enemy. */
void health_check(Actor *actor) {
    if (actor == &g_player) {
        actor_restore(LEFT_OUT(actor));
        g_touched = 0;
        if (actor->flags & 0x1000) {
            if (g_brand == 6) {
                actor->flags &= ~0x1000;
                g_shaker->own6c = 0;
                hp_add(999);
                vt_add(999);
                g_brand = 10;
                death_start(actor);
                message_show(g_say_revived, 0, 0);
            } else {
                player_die(actor);
                g_shaker->own6c = 0xffff;
            }
        }
    } else if ((actor->flags & 0x1000) && actor_kind(actor) < 50) {
        actor_remove_partner(actor);
        death_start(actor);
    } else {
        actor->flags &= ~0x800;
        actor_restore(actor);
    }
}

void experience_add(s32 amount) {
    s32 raised = 0;
    g_experience += amount;
    while (g_level < 99 && g_experience >= g_next_level) {
        level_up();
        gauge_show_a_while();
        raised = 1;
    }
    if (raised && g_brand == 19) {
        fire_breath_start();
    }
}

void player_blast_add(void) {
    Actor *actor = actor_add(player_blast, 15, 0);
    if (actor) {
        actor->x = g_player.x;
        actor->z = g_player.z;
    }
}

void pad_copy(s32 a0, u16 *out) {
    out[1] = g_pad_held_before & (g_pad_held ^ 0xffff);
    out[2] = g_pad_held & (g_pad_held_before ^ 0xffff);
    out[0] = g_pad_held ^ 0xffff;
}

void light_place(void) {
    Actor *actor = actor_find_free(15, 65);
    SmallEffect *effect;
    actor->model = g_player.model;
    g_way_out_light = actor;
    while (actor_send_to_room(actor, 0x40ff) == 0) {
    }
    effect = small_effect_add(column);
    ((Actor *)effect)->x = actor->x;
    ((Actor *)effect)->z = actor->z;
    g_way_out_light = (Actor *)effect;
    actor_remove(actor);
}

/* Lowers attack and defence by one, unless it fails. */
s32 status_try_stomach_ache(Actor *actor) {
    s32 result = effects_that_work(actor, CAUSES(STOMACH_ACHE));
    ActorInfo *info;
    if (result & 0x1000) {
        result <<= 16;
        actor->flags |= result;
        if (actor == &g_player) {
            sound_play(0xaa07, 0, 0);
            g_player_attack--;
            g_player_defence--;
            player_values_update();
            if (!(g_game_flags & 0x20)) {
                message_show(g_say_name_only, 0, 0x801c1082);
            }
        } else {
            sound_play(0xaa07, 0, (s32)actor);
            info = actor_info(actor);
            info->attack--;
            info->defence_more--;
            beats_start(actor);
            message_show(g_say_grotesque_has, 0, 0x801c1082);
        }
    }
    return result;
}

s32 character_met(Actor *actor, u16 what) {
    u16 n;
    if (what & 0x40) {
        n = actor_kind(actor) - 50;
        if (what & 1) {
            g_eliza_talks[n].flags &= 0x7fff;
        } else if (g_eliza_talks[n].flags & 0x8000) {
            return 1;
        }
    }
    return 0;
}

void actor_remove_partner(Actor *actor) {
    if (actor->flags & 0x40) {
        actor->flags &= ~0x40;
        actor_remove((Actor *)actor->own68);
    }
}

/* Draws an actor's model; flag 0x2000 adds a flat shadow on the ground. */
void actor_draw(Actor *actor, s32 a1, void *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 angle, s16 a7, s32 a8, u16 flags) {
    if (flags & 0x2000) {
        flags &= 0xdfff;
        g_shadow_turn.y = turn->y;
        g_shadow_turn.z = turn->z;
        g_model_shadow_at.y = -0x1000;
        if (a1 != 0) {
            g_model_shadow_at.x = actor->x + pos->x;
            g_model_shadow_at.z = actor->z + pos->z;
        } else {
            g_model_shadow_at.x = pos->x;
            g_model_shadow_at.z = pos->z;
        }
        if (scale) {
            g_model_shadow_scale.x = scale->x;
            g_model_shadow_scale.y = -(scale->y >> 2);
            g_model_shadow_scale.z = scale->z;
        } else {
            g_model_shadow_scale.x = g_model_shadow_scale.z = 0x1000;
            g_model_shadow_scale.y = -0x400;
        }
        if (actor_kind(actor) == 1) {
            g_model_shadow_scale.y = g_model_shadow_scale.y >> 1;
        }
        model_draw(0, model, &g_shadow_turn, &g_model_shadow_at, &g_model_shadow_scale, angle, 0, 0, (u16)(flags | 0x100));
    }
    model_draw(a1, model, turn, pos, scale, angle, a7 | 0x80000000, a8, flags);
}

/* Is there something on one of the eight squares around the actor? */
s32 square_is_crowded(Actor *actor, s32 special) {
    s32 x = actor->x;
    s32 y = actor->y;
    s32 z = actor->z;
    s32 found = 0;
    s32 *object;
    u16 square;
    u16 n;
    s32 k;
    for (n = 0, k = 0; n < 8; n++, k += 2) {
        actor->x = x + g_around[(u16)k];
        actor->z = z + g_around[(u16)k + 1];
        square = map_object_at(actor) & 0xff;
        object = (s32 *)1;
        if (square < 0xec) {
            object = g_floor->objects[square];
            if (object != 0 && !(*object != 0)) {
                object = 0;
            } else {
                object = object;
            }
        }
        if (special) {
            if (square != 0xff && square >= 0xec) {
                found = 1;
                break;
            }
        } else if (object) {
            found = 1;
            break;
        }
    }
    actor->x = x;
    actor->y = y;
    actor->z = z;
    return found;
}

void town_place_actor(Actor *actor) {
    actor->x = (random_next() & 0x180000) + 0x40000;
    actor->z = (random_next() & 0x180000) + 0x40000;
    if (random_range(0, 3) != 0) {
        actor->x += 0x40000;
        actor->z += 0xa80000;
    } else {
        actor->x -= 0xc40000;
        actor->z += 0x300000;
    }
    if (contact_with_actors(actor, &g_player, 0) || distance_within(&g_player, actor, 0x280000)) {
        actor_remove(actor);
    }
}

/* One frame of everything in the world. */
void world_update(void) {
    Actor *actor;
    BigEffect *big;
    HitEffect *hit;
    SmallEffect *small;
    g_turn_count = 0;
    actor = g_actors;
    actor_update(actor);
    camera_look_at(g_camera->pos.x, g_camera->pos.y, g_camera->pos.z);
    camera_turn(g_camera->angle.x, g_camera->angle.y, g_camera->angle.z);
    view_move(0, &g_camera->angle, &g_camera->pos);
    scene_begin();
    if ((g_game_flags & 0x10) && text_get_tile() == 0) {
        g_game_flags &= ~0x10;
    }
    bag_update();
    actor++;
    do {
        actor_update(actor);
    } while (++actor < &g_actors[ACTOR_COUNT]);
    big = g_big_effects;
    do {
        if (big->update) {
            big->update(big);
        }
    } while (++big < &g_big_effects[32]);
    hit = g_hit_effects;
    do {
        if (hit->update) {
            hit->update(hit);
        }
    } while (++hit < &g_hit_effects[16]);
    small = g_small_effects;
    do {
        if (small->update) {
            small->update(small);
            if (small->flags & 0x100) {
                small->flags &= ~0x100;
            }
        }
    } while (++small < &g_small_effects[30]);
    enemies_come();
    gauge_update();
    if (g_frames_to_check == 0) {
        g_frames_to_check = 20;
    }
    g_frames_to_check--;
}

/* Now and then a new enemy appears, out of the player's sight. */
void enemies_come(void) {
    Actor *actor;
    u16 room;
    if (g_floor->spawn_times != 0) {
        g_spawn_wait--;
        if (g_spawn_wait == 0) {
            if ((g_region & 0xff00) == 0) {
                actor = enemy_create();
                if (actor) {
                    town_place_actor(actor);
                }
            } else {
                room = map_room_at(&g_player);
                actor = enemy_create();
                if (actor && (!(u16)actor_put_anywhere(actor, room) || distance_within(&g_player, actor, 0x280000))) {
                    actor_remove(actor);
                }
            }
            spawn_next_time();
        }
    }
}

/* What is on the map square the actor stands on. */
s32 map_object_at(Actor *actor) {
    return g_map_objects[(((31 - (s16)(actor->z >> 19)) & 0xffff) << 6) + (((s16)(actor->x >> 19) + 32) & 0xffff)];
}

/* The same for the rooms, each eight squares wide. */
s32 map_room_at(Actor *actor) {
    return g_room_map[(((3 - (s16)(actor->z >> 22)) & 0xffff) << 3) + (((s16)(actor->x >> 22) + 4) & 0xffff)] & 0xffff;
}
