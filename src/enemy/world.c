#include "creature.h"

/* The World, number 21. It throws balls of lightning; below half of its health it surrounds itself with one, and below a
 * quarter it blows itself up. */

CREATURE(World, union { u32 turn_a; s32 way; struct { s16 calm_s16; u16 pad5a; }; struct { u16 calm; u16 pad5a_2; }; struct { u8 rest; u8 pad59; u16 pad5a_3; }; }; union { u32 turn_b; struct { u8 steer; u8 puff_wait; u8 puffs_left; u8 flash_wait; }; }; union { s32 unused_60; struct { s8 hit_wait; s8 spark_wait; u8 has_hit; u8 pad63; }; struct { u8 near_heard; u8 spark_wait_u8; u16 pad62; }; }; s32 pad64; s32 from;)
#define my ((World *)self)

extern s32 player_in_way(Actor *self);
extern __declspec(data) s32 world_carried[];
extern __declspec(data) u8 world_colors_3[];
extern __declspec(data) u8 world_model_8[];
extern __declspec(data) s32 world_sizes;
extern __declspec(data) s16 g_contact_angle;
extern __declspec(data) u8 world_anim[];
extern s32 actor_is_off_map(Actor *actor);
extern s32 angle_towards(Actor *actor, s32 to, s32 step);
extern void world_ball_on_wall(Actor *self);
void world_ball(Actor *self);
extern __declspec(data) u8 world_colors_1[];
extern __declspec(data) u8 world_model_1[];
extern __declspec(data) u8 world_colors_2[];
extern __declspec(data) s32 world_model_2[];
extern __declspec(data) Model world_body_1;
extern __declspec(data) Model world_body_2;
extern __declspec(data) s32 *world_scripts[];
extern __declspec(data) s32 world_model_3[];
extern __declspec(data) u16 world_model_4[];
extern __declspec(data) s32 world_rises[];
extern __declspec(data) u16 world_ring_counts[];
extern __declspec(data) u16 world_model_5[];
extern __declspec(data) u16 world_ring_steps[];
extern __declspec(data) u8 world_model_6[][0x1c];
extern __declspec(data) u8 world_model_7[][0x1c];
extern __declspec(data) u16 world_ring_b_counts[];
extern __declspec(data) u16 world_model_9[];
extern __declspec(data) u16 world_ring_b_steps[];
extern __declspec(data) u16 world_turns[];
extern s32 actor_animate_model(Actor *actor, void *list);
extern u16 actor_health_percent(Actor *actor);
extern Actor *carried_add(Actor *owner, void *part, void *update);
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));
extern void fire_ring();
extern void actor_animation_start(Actor *actor);
extern s32 world_ball_make(Actor *self);
extern __declspec(data) u8 g_howl_models[][0x1c];
extern s32 model_draw_near(s32 a0, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, void *colors, u16 mode);
Actor *world_make(void);
void world(Actor *self);
void world_wait_for_player(Actor *self);
void world_choose(Actor *self);
Actor *world_shield_make(Actor *self);
void world_calm(Actor *self);
void world_shield_release(Actor *self);
void world_ball_release(Actor *self);
void world_end(Actor *self);
void world_end_begin(Actor *self, s32 more);
void world_blast(Actor *self);
void world_spark_on();
void world_ball_place(Actor *self);
void world_spark();
BigEffect *world_blast_show(Actor *self);
void world_piece();
void world_blast_ring();
void world_spark_on_wall();
void world_shield(Actor *self);

EFFECT(WorldEffect, s32 step; s32 rounds;)
EFFECT(WorldEffectB, s32 step; s32 rounds; s32 once;)
EFFECT(WorldEffectC, s32 way; s32 pad60; s32 rise; s32 bounces; s32 left; s32 pad70[2]; s32 kind;)
EFFECT(WorldEffectD, s32 step; s32 unused_60;)
EFFECT(WorldEffectE, s32 step; s32 rounds; s32 other_side;)

Actor *world_make(void) {
    Actor *self = actor_add(world, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x15);
    actor_reset_info(self);
    self->model = &world_body_1;
    self->flags |= 0x20;
    self->y = 0;
    actor_restart_picture(self);
    return self;
}

void world(Actor *self) {
    actor_run_script(self, world_scripts);
}

void world_wait_for_player(Actor *self) {
    if (distance_within(self, g_actors, 0x280000)) {
        actor_next_state(self);
    }
}

/* Blows itself up, puts a ball around itself, or throws one. */
void world_choose(Actor *self) {

    if (actor_health_percent(self) < 0x33) {
        if (actor_health_percent(self) < 26) {
            actor_set_state(self, 7);
            return;
        }
        if (world_shield_make(self)) {
            my->calm_s16 = 0x258;
            actor_set_state(self, 5);
            return;
        }
        goto block_5;
    }
block_5:
    if (actor_distance(self, g_actors) < 0xdc000) {
        if (self->flags & (CONFUSED | IN_DARKNESS)) {
            if ((self->flags & CONFUSED) && ((random_bits() & 0x1f) == 9) && (world_ball_make(self) != 0)) {

            }
        } else {
            world_ball_make(self);
        }
    }
}

typedef struct WorldG { u8 pad00[0x60]; u8 b60, b61; } WorldG;

/* Four sparks and a ball that will circle around it. */
Actor *world_shield_make(Actor *self) {
    Actor *made = carried_add(self, world_carried, world_shield);
    if (made) {
        carried_leave(self, world_ball_place);
        actor_animation_start(made);
        made->own58 = made->own5c = ((WorldG *)made)->b60 = 4;
        ((WorldG *)made)->b61 = 1;
        made->model = 0;
        my->from = (s32)made;
        sound_play(0xaa9f, 0, (s32)self);
        big_effect_add(self, world_spark_on);
        big_effect_add(self, world_spark_on);
        big_effect_add(self, world_spark_on);
        big_effect_add(self, world_spark_on);
        return made;
    }
    return 0;
}

s32 world_ball_make(Actor *self) {
    Actor *made;
    if (player_in_way(self)) {
        return 0;
    }
    if (self->flags & HELD) {
        return 0;
    }
    made = carried_add(self, world_carried, world_ball);
    if (made) {
    made->angle = self->angle;
    actor_next_state(self);
    my->rest = 38;
    sound_play(0xaa9f, 0, (s32)self);
    big_effect_add(self, world_spark_on);
    big_effect_add(self, world_spark_on);
    big_effect_add(self, world_spark_on);
    big_effect_add(self, world_spark_on);
    return 1;
    }
    return 0;
}

/* Goes about for ten seconds with its ball, or until it is nearly dead. */
void world_calm(Actor *self) {
    u16 kept;
    Actor *me = self;
    u32 left = my->calm;
    left -= 1;
    kept = left;
    my->calm = kept;
    if (!(0xffff & left) || (actor_health_percent(me) < 26)) {
        actor_next_state(me);
    }
}

/* The ball gets its size and begins to circle. */
void world_shield_release(Actor *self) {
    (*(s32 **)((u8 *)my->from + 0x30)) = (void *)(&world_body_2);
}

void world_ball_release(Actor *self) {
    carried_leave(self, world_ball_place);
}

/* Becomes thinner and taller, then is gone with a bang. */
void world_end(Actor *self) {
    ActorInfo *info;
    BigEffect *effect;
    s32 id;
    s32 step;
    info = actor_info(self);
    if (self->dx) {
        self->dx -= 0x200;
        if (self->dx == 0) {
            sound_play(0xaaa1, 0x200, (s32)self);
        }
        self->dy += 0x100;
        self->scale_x = self->dx;
        self->scale_y = self->dy;
        step = (u32)info->turn_goal + 1;
        info->turn_goal = step;
        if ((u32)(step & 0xffff) >= 3) {
            info->turn_goal = 0;
        }
        id = info->id & 0x3ff;
        thing_draw((void *)(self), 0, (void *)(world_model_3[info->turn_goal]), (void *)(&self->turn), (void *)(&self->x), (void *)(&self->scale_x), (id + 2), (((((id - 0x77) / 18)) * 8) + 0x17), 0, 0);
        self->scale_y = 0x1000;
        self->scale_x = 0x1000;
        goto block_8;
    }
    if (!(--self->wait)) {
        actor_next_state(self);
        world_blast_show(self);
        self->dz = 0;
        self->model = 0;
        self->flags |= 0x1000;
        sound_play(0x2400, 0, (s32)self);
        return;
    }
block_8:
    if (--my->turn_b == 0) {
        my->turn_b = (random_bits() & 3) + 1;
        effect = big_effect_add(self, world_spark);
        if (effect) {
            ((WorldEffectB *)effect)->once = 0;
        }
    }
}

void world_end_begin(Actor *self, s32 unused) {
    self->dy = 0x1000;
    self->dx = 0x1000;
    self->wait = 0x14;
    my->turn_a = 0x20000;
    my->turn_b = 4;
    sound_play(0xaaa0, 0, (s32)self);
}

/* Hits everybody around, once. */
void world_blast(Actor *self) {
    Actor *hit;
    Actor *next;
    BigEffect *effect;
    if (my->turn_a == 0x80000) {
        actor_remove(self);
        return;
    }
    my->turn_a += 0x10000;
    if (--my->turn_b == 0) {
        my->turn_b = (random_bits() & 3) + 1;
        effect = big_effect_add(self, world_spark);
        if (effect) {
            ((WorldEffectB *)effect)->once = 0;
        }
    }
    if (my->has_hit == 0) {
        actor_set_attack(self, g_enemy_powers[32], 4);
        hit = g_actors;
loop_7:
        hit = first_within(self, hit, 0xa6666, 0);
        if (hit) {
            actor_hit(self, hit, 0xa6666, -0x1000, 0);
            my->has_hit++;
            next = hit + 1;
            hit = next;
            if (next != &g_actors[15]) {
                goto loop_7;
            }
        }
        my->has_hit = 1;
    }
}

/* Lightning that stays on somebody, for two rounds. */
void world_spark_on(WorldEffect *self) {
    Actor *owner;
    u16 n, count, model, step;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x3000;
        self->step = 0;
        self->rounds = 2;
        self->turn.z = random_next() & 0xff0;
        self->turn.x = 0x400;
        self->at.y = 0;
        self->state |= STARTED;
    }
    owner = self->owner;
    if (owner->flags & 0x1000) {
        big_effect_clear(self);
        return;
    }
    self->at.x = owner->x;
    self->at.z = owner->z;
    count = world_ring_counts[self->step];
    model = world_model_5[self->step];
    step = world_ring_steps[self->step];
    for (n = 0; n < count; n++) {
        thing_draw(self, 0, g_howl_models[model], &self->turn, &self->at, &self->size, step + 0x31, 1, 0, 0x100);
        model++;
        step++;
    }
    if (self->step == 0xf) {
        if (--self->rounds == 0) {
            big_effect_clear(self);
            return;
        }
        self->turn.z = random_next() & 0xff0;
        self->turn.x = 0;
        self->at.y = ((random_bits() & 7) * -0x9000) - 0xe000;
        self->step = 0;
    } else {
        self->step += 3;
    }
}

/* The ball that has been thrown. It steers a little; at a wall it runs along it as sparks. */
void world_ball(Actor *self) {
    Actor *hit;
    s32 way;
    s32 from;
    u32 flags;
    from = my->from;
    if (self->model == 0) {
        if (((Actor *)from)->flags & 0x1000) {
            actor_remove(self);
        }
    } else {
        if (actor_is_off_map(self)) {
            actor_remove(self);
            return;
        }
        if (actor_distance(self, g_actors) >= 0x500001) {
            actor_remove(self);
            return;
        }
        flags = self->flags;
        if (!(flags & 1)) {
            self->flags = flags | 1;
            my->near_heard = 0;
            if (((Actor *)from)->flags & CONFUSED) {
                self->angle = random_next() & 0xfc0;
            } else {
                TURN_TO_PLAYER(self);
            }
            actor_set_speed(0xc000, 0, self->angle, self);
            my->steer = 1;
            sound_play(0x2402, 0x200, (s32)self);
        }
        self->x += self->dx;
        self->y += self->dy;
        self->z += self->dz;
        if ((my->near_heard == 0) && (actor_distance(self, g_actors) < 0x80000)) {
            my->near_heard++;
            sound_play(0xaa9e, 0, (s32)self);
        }
        hit = contact_any(self, g_actors, 1);
        if (((u32)hit != 0) && ((u32)hit != my->from)) {
            if (hit == (Actor *)1) {
                actor_set_speed(g_contact_distance, 0, self->angle, self);
                self->update = (void *)world_ball_on_wall;
                if (g_contact_angle < 0) {
                    my->way = ((self->angle << 4) - g_contact_angle) & 0xff0;
                } else {
                    my->way = ((self->angle << 4) + g_contact_angle) & 0xff0;
                }
                self->x += fixed_mul_cos_sin(0x2000, 0, (s16)my->way);
                self->z += fixed_mul_cos_cos(0x2000, 0, (s16)my->way);
                my->steer = (u8)(random_bits() & 7);
                my->puff_wait = 1;
                my->puffs_left = 8;
                my->flash_wait = 1;
                sound_play(0xaaa1, 0x200, (s32)self);
                return;
            }
            if (!(hit->flags & 0x1000)) {
                actor_set_attack(self, g_enemy_powers[31], 4);
                actor_hit(self, hit, 0, (s32)self->angle, 0xa000);
                actor_remove(self);
                return;
            }
            goto block_24;
        }
block_24:
        if (my->steer) {
            my->steer--;
            way = direction_to(self, g_actors) << 4;
            self->turn.y = self->angle;
            self->angle = angle_towards(self, way, 0x100);
            self->turn.y = 0;
            actor_set_speed(0xc000, 0, self->angle, self);
        }
        actor_animate_model(self, world_anim);
    }
}

/* Where a ball is when it leaves the hand. */
void world_ball_place(Actor *self) {
    s32 from;
    from = my->from;
    self->x = ((Actor *)from)->x;
    self->z = ((Actor *)from)->z;
    self->y = -0x32000;
    self->model = &world_body_2;
    actor_animation_start(self);
}

typedef struct Sizes { s32 n[4]; } Sizes;

void world_ball_on_wall(Actor *self) {
    Vec3 size;
    SVec3 turn;
    Sizes sizes = *(Sizes *)&world_sizes;
    BigEffect *new;
    if (--my->puff_wait == 0) {
        my->puff_wait = (random_bits() & 3) + 1;
        new = big_effect_add(self, world_spark_on_wall);
        if (new) {
            new->x = self->x;
            new->z = self->z;
            new->count = my->way;
            new->owner = self;
            (*(s32 *)((u8 *)new + 0x60)) = (s32)my->steer;
            my->steer = (my->steer + 1) & 7;
            if (--my->puffs_left == 0) {
                actor_remove(self);
                return;
            }
        }
    }
    if (--my->flash_wait == 0) {
        my->flash_wait = (random_bits() & 3) + 1;
        size.x = size.y = size.z = sizes.n[random_bits() & 3];
        self->y = -0x32000;
        turn.x = turn.z = 0;
        turn.y = my->way;
        model_draw_near(0, world_model_8, &turn, (Vec3 *)&self->x, &size, 0, 0, world_colors_3, 0);
    }
}

/* Lightning in a place of its own; once = one round only. */
void world_spark(WorldEffectB *self) {
    u16 n, count, model, step;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x2800;
        self->step = 0;
        self->rounds = 2;
        self->speed.x = self->at.x;
        self->speed.z = self->at.z;
        self->turn.z = random_next() & 0xff0;
        self->at.y = ((random_bits() & 7) * -0x9000) - 0xe000;
        self->state |= STARTED;
    }
    if (self->once == 0) {
        self->at.x = self->speed.x;
        self->at.z = self->speed.z;
    }
    count = world_ring_counts[self->step];
    model = world_model_5[self->step];
    step = world_ring_steps[self->step];
    for (n = 0; n < count; n++) {
        thing_draw(self, 0, g_howl_models[model], &self->turn, &self->at, &self->size, step + 0x31, 1, 0, 0x100);
        model++;
        step++;
    }
    if (self->step == 0xf) {
        if ((--self->rounds == 0) || (self->once != 0)) {
            big_effect_clear(self);
            return;
        }
        self->turn.z = random_next() & 0xff0;
        self->at.y = ((random_bits() & 7) * -0x9000) - 0xe000;
        self->step = 0;
    } else {
        self->step += 3;
    }
}

BigEffect *world_blast_show(Actor *self) {
    BigEffect *effect;
    s32 way;
    u16 n;
    way = 0;
    effect = big_effect_add(self, world_blast_ring);
    if (effect) {
        effect->x = self->x;
        effect->z = self->z;
    }
    effect = big_effect_add(self, fire_ring);
    if (effect) {
        effect->x = self->x;
        effect->z = self->z;
        (*(s32 *)((u8 *)effect + 0x78)) = 0x10;
    }
    for (n = 0; n < 8; n++) {
        effect = big_effect_add(self, world_piece);
        if (effect) {
            effect->x = self->x;
            effect->z = self->z;
            ((WorldEffectC *)effect)->way = way;
            ((WorldEffectC *)effect)->kind = n;
            way += 0x200;
        }
    }
    my->unused_60 = 0;
    return effect;
}

/* A piece of it: flies, bounces off the ground twice, slides and shrinks away. */
void world_piece(WorldEffectC *self) {
    s32 way, v;
    if (!(self->state & STARTED)) {
        self->at.x += fixed_mul_cos_sin(0x8000, 0, (s16)((g_shake_angle + self->way) & 0xff0));
        self->at.z += fixed_mul_cos_cos(0x8000, 0, (s16)((g_shake_angle + self->way) & 0xff0));
        self->at.y = world_rises[self->kind];
        self->size.x = self->size.y = self->size.z = 0x1333;
        self->left = 0x1333;
        way = (random_next() & 0x1f0) - 0x100;
        way = (self->way + way) & 0xff0;
        self->speed.x = fixed_mul_cos_sin(0x6000, 0, (s16)way);
        self->speed.z = fixed_mul_cos_cos(0x6000, 0, (s16)way);
        self->rise = self->speed.y = -0x4000 - (random_next() & 0x3000);
        self->at.x += self->speed.x;
        self->at.z += self->speed.z;
        self->turn.z = (self->turn.z + ((random_next() & 0x3f0) - 0x200)) & 0xff0;
        self->turn.x = random_next() & 0xff0;
        self->turn.y = random_next() & 0xff0;
        self->bounces = 0;
        self->kind &= 3;
        self->state |= STARTED;
    }
    if ((self->speed.x == 0) && (self->speed.z == 0)) {
        self->size.x = self->size.y = self->size.z = self->left -= 4;
        if (self->left < 0) {
            big_effect_clear(self);
            return;
        }
    } else {
        self->at.x += self->speed.x;
        self->at.z += self->speed.z;
    }
    if (self->bounces != 2) {
        self->at.y += self->speed.y;
        self->speed.y += 0x999;
        self->turn.x = (self->turn.x + 0x80) & 0xff0;
        self->turn.y = (self->turn.y + 0xc0) & 0xff0;
    } else {
        v = self->speed.x += -(self->speed.x / 7);
        if (v < 0) {
            v = -v;
        }
        if (v < 0x333) {
            self->speed.x = 0;
        }
        v = self->speed.z += -(self->speed.z / 7);
        if (v < 0) {
            v = -v;
        }
        if (v < 0x333) {
            self->speed.z = 0;
        }
    }
    if (self->at.y > 0) {
        if (self->bounces) {
            self->at.y = 0;
            self->bounces++;
        } else {
            self->at.y = 0;
            self->speed.y = self->rise / 2;
            self->bounces++;
        }
    }
    model_draw_near(0, (void *)world_model_2[self->kind], &self->turn, &self->at, &self->size, 0, 0, (void *)world_colors_2, 0);
}

void world_blast_ring(WorldEffectD *self) {
    if (!(self->state & STARTED)) {
        self->at.y = 0;
        self->step = 0;
        self->unused_60 = 0xa;
        self->size.z = 0x2000;
        self->size.x = 0x2000;
        self->size.y = 0x1000;
        self->state |= STARTED;
        sound_play(0x2400, 0x200, (s32)self);
    }
    model_draw_near(0, world_model_1 + (world_model_4[self->step] * 0x1c), &self->turn, &self->at, &self->size, 0, 0, world_colors_1, 0x100);
    self->step++;
    self->turn.y = (self->turn.y + 0x100) & 0xff0;
    if (self->step == 5) {
        big_effect_clear(self);
    }
}

void world_spark_on_wall(WorldEffectE *self) {
    u16 n, count, model, step;
    if (!(self->state & STARTED)) {
        self->at.x += fixed_mul_cos_sin(0x2000, 0, (s16)self->step);
        self->at.z += fixed_mul_cos_cos(0x2000, 0, (s16)self->step);
        self->turn.y = (s16)self->step;
        self->size.x = self->size.y = self->size.z = 0x1000;
        self->turn.z = world_turns[self->rounds] * 0x10;
        self->at.y = -0x32000;
        self->step = 0;
        self->rounds = 2;
        self->other_side = random_bits() & 1;
        self->state |= STARTED | MAY_END;
    }
    count = world_ring_b_counts[self->step];
    model = world_model_9[self->step];
    step = world_ring_b_steps[self->step];
    for (n = 0; n < count; n++) {
        if (self->other_side) {
            model_draw_near(0, world_model_6[model], &self->turn, &self->at, &self->size, step + 0x31, 1, 0, 0);
        } else {
            model_draw_near(0, world_model_7[model], &self->turn, &self->at, &self->size, step + 0x31, 1, 0, 0);
        }
        model++;
        step++;
    }
    if (self->step == 0xf) {
        if (--self->rounds == 0) {
            big_effect_clear(self);
            return;
        }
        self->other_side ^= 1;
        self->step = 0;
    } else {
        self->step += 3;
    }
}

/* The ball that circles around it. Hits who comes near, and strikes sparks at walls. */
void world_shield(Actor *self) {
    Vec3 at;
    Actor *other;
    BigEffect *new;
    s32 way;
    u16 n;
    other = (Actor *)my->from;
    if ((other->flags & 0x1000) || (actor_distance(self, g_actors) > 0x500000)) {
        actor_remove(self);
        return;
    }
    if (self->model) {
        vector_turn(&at, 0, -0x30000, 0, my->turn_a, my->turn_b, 0);
        other = (Actor *)my->from;
        if (other->flags & 0x1000) {
            actor_remove(self);
            return;
        }
        self->x = at.x + other->x;
        self->y = at.y - 0x32000;
        self->z = at.z + other->z;
        actor_animate_model(self, world_anim);
        my->turn_a += 0x100;
        my->turn_b += 0x80;
        if (--my->near_heard == 0) {
            my->hit_wait = 2;
            other = g_actors;
            do {
                other = first_within(self, other, 0x30000, 0);
                if (other == 0) {
                    break;
                }
                if (other != (Actor *)my->from) {
                    my->hit_wait = 4;
                    actor_set_attack(self, g_enemy_powers[31], 4);
                    actor_hit(self, other, 0x8000, -0x1000, 0);
                }
            } while (++other != &g_actors[15]);
        }
        if (my->spark_wait_u8 == 0) {
            for (n = 8, way = 0; n; n--) {
                vector_turn(&at, 0, 0, -0x30000, 0, 0, (s16)way);
                self->dx = at.x;
                self->dz = at.z;
                if (contact_room_level(self)) {
                    new = big_effect_add(self, world_spark);
                    if (new) {
                        ((WorldEffectB *)new)->once = 1;
                        my->spark_wait = 1;
                        return;
                    }
                }
                way += 0x200;
            }
            return;
        }
        my->spark_wait_u8--;
    }
}

