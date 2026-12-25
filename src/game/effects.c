#include "tables.h"
#include "effect.h"

/* Lights, blood and fire: the effects of spells, items and wounds. */

extern __declspec(data) CloudTimes g_cloud_times;
extern __declspec(data) u8 g_crumb_model[];
extern s32 g_bubble_colors, g_crumb_colors;
extern __declspec(data) u8 g_puff_model[], g_bubble_model[];
void drift();
void storm(Actor *self);
void fire_breath(Actor *self);
void explosion_spiral();
extern __declspec(data) u8 g_wave_model[], g_wave_colors[], g_hunter_model[], g_hunter_colors[], g_sparkle_model[], g_player_shield_model[], g_cross_models[][0x1c];
extern __declspec(data) u8 g_shield_models[][0x1c];
extern __declspec(data) s32 g_shield_colors[4];
extern s32 frame_bend(s32 a0, Vec3 *at, Vec3 *way);
extern s32 angle_towards(Actor *actor, s32 to, s32 step);
extern s32 direction_to(Actor *from, Actor *to);
void sparkle();

extern s32 g_death_ray_colors, g_fire_colors;
extern __declspec(data) s32 g_ring_sizes[];
extern __declspec(data) u8 g_death_beam[], g_death_glow[], g_death_flash_model[], g_streak_model[], g_light_model[], g_footprint_model[], g_feather_model[], g_shard_colors[];
extern __declspec(data) s32 g_death_colors[], g_streak_colors[], g_blade_colors[], g_death_beam_colors[];
extern __declspec(data) u8 g_howl_models[][0x1c], g_shard_models[][0x1c], g_blade_models[][0x1c], g_column_models[][0x1c], g_column_colors[][0x24];
extern __declspec(data) Vec3 g_light_places[];
extern __declspec(data) u16 g_light_pictures[], g_howl_steps[], g_shard_speeds[4];
extern __declspec(data) s32 g_light_ways[4], g_blade_turns[], g_blade_places[3], g_blade_sizes[];
extern __declspec(data) FeatherStart g_feather_starts[];
extern __declspec(data) u8 g_death_ray_model[];
extern void sound_play(s32 id, s32 a1, s32 a2);
extern s32 model_show(s32 a0, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, void *colors, u16 mode);
extern void matrix_rotation(s16 x, s16 y, s16 z, Matrix *m);
extern void CompMatrixLV(Matrix *a, Matrix *b, Matrix *out);
extern void point_transform(Vec3 *in, Matrix *m, Vec3 *out);
extern void enemy_die(Actor *actor);
void pillar();
void rising();
void fire_ring();
void footprint();
void shards();
extern u16 g_effect_next;                                  /* the slot that is next to make room */
extern __declspec(data) void *g_shot_models[4], *g_chip_models[4];
extern void matrix_rotation(s16 x, s16 y, s16 z, Matrix *m);

u32 random_bits(void) {
    return random_next() >> 4;
}

/* How high somebody's middle is. */
s32 actor_middle(Actor *actor) {
    if (actor_kind(actor) != 12) {
        Model *model = actor->model;
        if (model) {
            return ((model->box[1] << 12) * 35 << 1) / 100;
        }
        return 0;
    } else if (g_player.flags & IN_LUST) {
        Model *model = actor->model;
        if (model) {
            return ((model->box[1] << 12) * 35 << 1) / 100;
        }
        return 0;
    } else if (actor->y < -0x4f000) {
        return 0x30000;
    } else {
        Model *model = actor->model;
        if (model) {
            return ((model->box[1] << 12) * 35 << 1) / 100;
        }
        return 0;
    }
}

/* A new effect, even when all slots are taken: then the oldest of those that may end makes room. */
void *effect_add(void *owner, void *update) {
    BigEffect *effect;
    u16 n;
    if (g_effect_next >= 32) {
        g_effect_next = 0;
    }
    effect = big_effect_add(owner, update);
    if (effect) {
        effect->size_x = effect->size_y = effect->size_z = 0x1000;
        return effect;
    }
    effect = &g_big_effects[g_effect_next];
    for (n = 0; n < 32; n++) {
        if ((void *)effect != owner && (effect->flags & MAY_END)) {
            big_effect_clear(effect);
            big_effect_add(owner, update);
            if (++g_effect_next >= 32) {
                g_effect_next = 0;
            }
            effect->size_x = effect->size_y = effect->size_z = 0x1000;
            return effect;
        }
        effect++;
        if (++g_effect_next >= 32) {
            g_effect_next = 0;
            effect = g_big_effects;
        }
    }
    return 0;
}

/* Two chips of the wall that fly off. */
EFFECT(Chips, s32 look; s32 angle; s32 unused_64; s32 time; s32 unused_6c; Vec3 speed_b;)
void chips(Chips *self) {
    Vec3 way;
    Vec3 scale;
    s32 turned;
    s32 side;
    s32 up;
    if (!(self->state & STARTED)) {
        turned = self->size.x;
        self->size.x = self->at.x = self->at.x + fixed_mul_cos_sin(0x20000, 0, self->angle);
        self->size.z = self->at.z = self->at.z + fixed_mul_cos_cos(0x20000, 0, self->angle);
        self->size.y = self->at.y;
        up = self->turn.z + ((random_bits() & 0x1f0) + 0x200);
        if (turned < 0) {
            up = 0x1000 - up;
        }
        side = random_bits() & 0xf0;
        vector_turn(&way, 0, -0x7000 - (random_bits() & 0x3000), 0, up, 0, (g_shake_angle + 0x280 + side) & 0xff0);
        self->speed.x = way.x;
        self->speed.y = way.y;
        self->speed.z = way.z;
        up = self->turn.z + ((random_bits() & 0x1f0) + 0x200);
        if (turned < 0) {
            up = 0x1000 - up;
        }
        side = random_bits() & 0xf0;
        vector_turn(&way, 0, -0x7000 - (random_bits() & 0x3000), 0, up, 0, (g_shake_angle + 0x280 + side) & 0xff0);
        self->speed_b.x = way.x;
        self->speed_b.y = way.y;
        self->speed_b.z = way.z;
        self->turn.z = 0;
        self->time = 0x1800;
        self->look = random_bits() & 3;
        self->state |= STARTED | MAY_END;
    }
    scale.x = scale.y = scale.z = 0x999;
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    thing_draw(self, 0, g_chip_models[self->look], &self->turn, &self->at, &scale, 0, 0, 0, 0);
    self->size.x += self->speed_b.x;
    self->size.y += self->speed_b.y;
    self->size.z += self->speed_b.z;
    thing_draw(self, 0, g_chip_models[self->look], &self->turn, &self->size, &scale, 0, 0, 0, 0);
    self->time -= 0x4cc;
    if (self->time <= 0) {
        big_effect_clear(self);
    }
}

/* out = x, y, z turned by three angles. */
void vector_turn(Vec3 *out, s32 x, s32 y, s32 z, s16 turn_z, s16 turn_x, s16 turn_y) {
    Matrix m;
    VECTOR v;
    v.vx = x;
    v.vy = y;
    v.vz = z;
    matrix_rotation(turn_x, turn_y, turn_z, &m);
    vector_rotate(&v, &m, (VECTOR *)out);
}

/* One of the lights that rise around somebody. */
EFFECT(Light, s32 picture; s32 number; s32 way; s32 unused_68; s32 unused_6c; s32 unused_70; s32 angle;)
void light(Light *self) {
    Vec3 at;
    u16 mode;
    Vec3 *from;
    if (!(self->state & STARTED)) {
        self->size.x = 0x1000;
        self->size.y = 0x1000;
        self->size.z = 0x1000;
        self->picture = 0;
        self->way = 0;
        self->state |= STARTED | MAY_END;
    }
    from = &g_light_places[self->number];
    vector_turn(&at, from->x, from->y, from->z + self->way, 0, 0, self->angle);
    at.x += self->at.x;
    at.y += -0x2a000;
    at.z += self->at.z;
    if (*(s32 *)&self->picture == 10) {
        mode = 0x100;
    } else {
        mode = 0;
    }
    thing_draw(self, 0, g_light_model, &self->turn, &at, &self->size, g_light_pictures[self->picture] + 0x17, 2, 0, mode);
    self->way -= g_light_ways[self->number & 3];
    if (++self->picture == 9) {
        big_effect_clear(self);
    }
}

/* Follows the player and leaves bloody footprints. */
EFFECT(Follower, s32 left; s32 wait_step; s32 steps;)
void blood_follow(Follower *self) {
    Actor *player = g_actors;
    if (!(self->state & STARTED)) {
        self->at.x = player->x;
        self->at.z = player->z;
        self->left = 200;
        self->wait_step = 5;
        self->steps = 2;
        self->state |= STARTED | MAY_END;
    }
    if (--self->left == 0) {
        big_effect_clear(self);
        return;
    }
    if (--self->wait_step == 0) {
        self->wait_step = 5;
        if (actor_distance((Actor *)self, g_actors) > 0x46000) {
            big_effect_add((Actor *)self, footprint);
            self->at.x = player->x;
            self->at.z = player->z;
            if (--self->steps == 0) {
                big_effect_clear(self);
            }
        }
    }
}

/* A puddle of blood on the floor; whoever walks through it leaves traces. */
typedef struct {
    void (*update)(HitEffect *self);
    SVec3 turn;
    Vec3 at;
    s32 unused_18[3];
    Vec3 size;                  /* 0x24 */
    u8 unused_30, touched;
    u16 left;                   /* 0x32 */
    s32 grows;                  /* 0x34 */
    u16 state, look;            /* 0x38 */
} Puddle;
void blood_puddle(HitEffect *effect) {
    Puddle *self = (Puddle *)effect;
    if (!(self->state & STARTED)) {
        self->turn.z = random_bits() & 0xf80;
        self->turn.x = 0x400;
        self->grows = g_ring_sizes[self->look] / 32 >> 4;
        self->unused_30 = random_bits() & 8;
        self->touched = 0;
        self->left = 200;
        self->state |= STARTED;
    }
    if (self->left && self->touched == 0) {
        self->left--;
        if (same_room((Actor *)self, g_actors) != 0xffff && actor_distance((Actor *)self, g_actors) < 0x20000) {
            if (big_effect_add((Actor *)self, blood_follow)) {
                self->touched++;
            }
        }
    }
    if (self->size.z != g_ring_sizes[self->look] >> 4) {
        self->size.x = self->size.y = self->size.z += self->grows;
        if (self->size.x > g_ring_sizes[self->look] >> 4) {
            self->size.x = self->size.y = self->size.z = g_ring_sizes[self->look] >> 4;
        }
    }
    model_show(0, g_footprint_model, &self->turn, &self->at, &self->size, 0x28, 2, 0, 0);
}

/* A feather that sails to the ground. */
EFFECT(Feather, s32 number; s32 round; s32 way; s32 left; s32 from_x; s32 from_z; s32 radius;)
void feather(Feather *self) {
    s32 x, z;
    s32 turn;
    if (!(self->state & STARTED)) {
        self->turn.y = random_bits() & 0xff0;
        self->at.x += fixed_mul_cos_sin(g_feather_starts[self->number].from, 0, self->turn.y);
        self->at.y += g_feather_starts[self->number].up;
        self->at.z += fixed_mul_cos_cos(g_feather_starts[self->number].from, 0, self->turn.y);
        self->from_x = self->at.x;
        self->from_z = self->at.z;
        self->size.x = self->size.y = self->size.z = 0x1000;
        self->turn.z = (random_bits() & 0x3f0) - 0x200;
        if (self->turn.z > 0) {
            self->way = -0x4000;
        } else {
            self->way = 0x4000;
        }
        self->round = random_bits() & 0xff0;
        self->left = 10;
        self->radius = (random_bits() & 0x3000) * 2;
        self->state |= STARTED | MAY_END;
    }
    if (self->at.y) {
        turn = self->turn.z;
        if (turn < 0) {
            turn = -turn;
        }
        turn >>= 4;
        self->at.y += turn << 8;
        if (self->at.y > 0) {
            self->at.y = 0;
        }
        self->turn.y = (self->turn.y + 0x30) & 0xff0;
        x = fixed_mul_cos_sin(self->radius + 0x3000, 0, self->round);
        z = fixed_mul_cos_cos(self->radius + 0x3000, 0, self->round);
        self->at.x = self->from_x + x;
        self->at.z = self->from_z + z;
        self->round = (self->round + 0x60) & 0xff0;
        if (self->way < 0) {
            self->turn.z -= 0x40;
            if (self->turn.z < 0 && self->turn.z < -0x200) {
                self->way = 0x4000;
            }
        } else {
            self->turn.z += 0x40;
            if (self->turn.z > 0 && self->turn.z > 0x200) {
                self->way = -0x4000;
            }
        }
    } else {
        if (--self->left == 0) {
            big_effect_clear(self);
            return;
        }
    }
    thing_draw(self, 0, g_feather_model, &self->turn, &self->at, &self->size, 0x30, 3, 0, 0);
}

/* Rings of sound that go out from somebody. */
EFFECT(Rings, s32 step; s32 times;)
void howl_ring(Rings *self) {
    Actor *owner;
    u16 n, count, ring, picture;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x6000;
        self->step = 0;
        self->times = 3;
        self->turn.z = random_bits() & 0xff0;
        self->state |= STARTED;
    }
    owner = self->owner;
    if (owner == g_actors) {
        self->at.x = owner->x + fixed_mul_cos_sin(0x30000, 0, g_player.angle);
        self->at.z = owner->z + fixed_mul_cos_cos(0x30000, 0, g_player.angle);
        self->at.y = -0x30000;
        self->turn.y = 0x800;
    } else {
        self->at.x = owner->x;
        self->at.z = owner->z;
    }
    count = g_howl_steps[self->step];
    ring = (&g_howl_steps[1])[self->step];
    picture = (&g_howl_steps[2])[self->step];
    for (n = 0; n < count; n++) {
        thing_draw(self, 0, g_howl_models[ring], &self->turn, &self->at, &self->size, picture + 0x31, 1, 0, 0);
        ring++;
        picture++;
    }
    if (self->step == 15) {
        if (--self->times == 0) {
            big_effect_clear(self);
            return;
        }
        self->turn.z = random_bits() & 0xff0;
        self->step = 0;
        return;
    }
    self->step += 3;
}

/* A streak of blood, or two short ones. */
EFFECT(Streak, s32 time; s32 wait_first; s32 times; s32 color; Vec3 way;)
void streak(Streak *self) {
    Vec3 at;
    s32 up, way;
    Actor *owner = self->owner;
    if (!(self->state & STARTED)) {
        up = actor_middle(owner);
        way = (random_bits() & 0x3000) - 0x2000;
        self->at.y += way + up;
        way = (random_bits() & 0x3000) - 0x2000;
        self->way.x = way;
        self->way.y = 0;
        self->way.z = 0;
        self->time = 0;
        self->wait_first = random_bits() & 3;
        self->times = 2;
        self->state |= STARTED | MAY_END;
        vector_turn(&self->speed, 0, -0x8000, 0, self->turn.z, 0, 0);
    }
    if (self->wait_first) {
        self->wait_first--;
        return;
    }
    vector_turn(&at, self->way.x, self->way.y, -0x4000, 0, 0, g_shake_angle);
    at.x += self->at.x;
    at.y += self->at.y;
    at.z += self->at.z;
    thing_draw(self, 0, g_streak_model, &self->turn, &at, &self->size, 0, 0, (s32)&g_streak_colors[self->color], 0);
    self->way.x += self->speed.x;
    self->way.y += self->speed.y;
    self->size.y -= 0x500;
    self->time++;
    if (self->size.y <= 0x198) {
        if (--self->times == 0) {
            big_effect_clear(self);
            return;
        }
        self->size.y = (random_bits() & 0x3000) * 2 + 0x1a00;
        self->way.x = 0;
        self->way.y = 0;
        self->way.z = 0;
    }
}

/* A blade of ice that grows out of somebody, and then bursts. */
EFFECT(Blade, s32 angle; s32 left; s32 unused_64; s32 number; s32 up; s32 unused_70; s32 unused_74; s32 time;)
void blade(Blade *self) {
    Vec3 way;
    Actor *owner;
    Blade *new;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x300;
        self->turn.x = self->turn.y = 0;
        self->turn.z = (self->turn.z + g_blade_turns[self->left]) & 0xfff;
        self->speed.y = 0;
        self->angle = 0;
        self->time = 15 - self->left;
        self->unused_64 = 0;
        self->number = self->left;
        if (self->left >= 3) {
            self->left -= 3;
        }
        self->time = 8;
        self->state |= STARTED;
    }
    owner = self->owner;
    if (owner == g_actors) {
        self->at.x = owner->x + fixed_mul_cos_sin(0x20000, 0, g_player.angle);
        self->at.z = owner->z + fixed_mul_cos_cos(0x20000, 0, g_player.angle);
        vector_turn(&way, 0, g_blade_places[self->speed.y], 0, self->turn.z ^ 0x800, 0, g_player.angle);
        self->up = -0x30000;
    } else {
        self->at.x = owner->x + fixed_mul_cos_sin(-0x10000, 0, g_shake_angle);
        self->at.z = owner->z + fixed_mul_cos_cos(-0x10000, 0, g_shake_angle);
        vector_turn(&way, 0, g_blade_places[self->speed.y], 0, self->turn.z ^ 0x800, 0, g_shake_angle);
    }
    self->at.y = self->up;
    self->at.x += way.x;
    self->at.y += way.y;
    self->at.z += way.z;
    if (self->speed.y != 2) {
        self->speed.y++;
    }
    thing_draw(self, 0, g_blade_models[self->left], &self->turn, &self->at, &self->size, 0, 0, g_blade_colors[self->left], 0);
    if (self->size.z != g_blade_sizes[self->left]) {
        self->size.x = self->size.y = self->size.z += 0x500;
        if (self->size.x > g_blade_sizes[self->left]) {
            self->size.x = self->size.y = self->size.z = g_blade_sizes[self->left];
        }
    } else if (--self->time == 0) {
        sound_play(0x115, 0x200, (s32)self);
        self->state = 0;
        self->update = (void *)shards;
        self->angle = -0x1000;
        self->left = self->number * 2;
        self->turn.z ^= 0x800;
        new = effect_add(self, shards);
        if (new) {
            new->up = self->up;
            new->angle = -0x1000;
            new->owner = self->owner;
            new->left = self->left + 1;
            new->turn.z = self->turn.z;
        }
    }
}

/* Two shards that fly off and fall. size = the place of the second one. */
EFFECT(Shards, s32 angle; Vec3 way_b; s32 up; s32 falls; s32 falls_b; s32 time;)
void shards(Shards *self) {
    Vec3 way, scale;
    Matrix all, tilt, view, around;
    Actor *owner;
    s32 left, angle;
    u16 which;
    if (!(self->state & STARTED)) {
        owner = self->owner;
        if (owner == g_actors) {
            self->at.x = owner->x + fixed_mul_cos_sin(0x20000, 0, g_player.angle);
            self->at.z = owner->z + fixed_mul_cos_cos(0x20000, 0, g_player.angle);
        } else {
            self->at.x = owner->x + fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
            self->at.z = owner->z + fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
        }
        self->at.y = self->up;
        vector_turn(&way, 0, -((random_bits() & 0x7000) + 0x6000), 0, self->turn.z, 0, g_shake_angle);
        self->at.x += way.x;
        self->at.y += way.y;
        self->at.z += way.z;
        way.x = 0;
        way.y = -((random_bits() & 0x3000) + 0x6000);
        way.z = 0;
        matrix_rotation((random_bits() & 0xf000) + 0x10000, 0, 0, &tilt);
        if (self->angle != -0x1000) {
            angle = (random_bits() & 0x70) - 0x40;
            angle = (angle + self->angle) & 0xff0;
        } else {
            angle = (random_bits() & 0x70) - 0x40;
            angle = (angle + self->way_b.x * 0x150) & 0xff0;
        }
        matrix_rotation(0, 0, angle, &around);
        CompMatrixLV(&around, &tilt, &all);
        matrix_rotation(0, g_shake_angle, 0, &view);
        CompMatrixLV(&view, &all, &all);
        point_transform(&way, &all, &way);
        self->speed.x = way.x;
        self->speed.y = way.y;
        self->speed.z = way.z;
        self->time = 30;
        self->turn.x = (random_bits() & 0x3f0) * 8;
        self->turn.y = (random_bits() & 0x3f0) * 8;
        self->turn.z = (random_bits() & 0x3f0) * 8;
        self->up = g_shard_speeds[random_bits() & 3] << 4;
        self->falls = (random_bits() & 0x700) + 0x800;
        self->size.x = self->at.x + (random_bits() & 0x7000) - 0x4000;
        self->size.y = self->at.y + (random_bits() & 0x7000) - 0x4000;
        self->size.z = self->at.z + (random_bits() & 0x7000) - 0x4000;
        way.x = 0;
        way.y = -((random_bits() & 0x3000) + 0x6000);
        way.z = 0;
        matrix_rotation((random_bits() & 0xf0) + 0x100, 0, 0, &tilt);
        angle = random_bits() & 0xff0;
        matrix_rotation(0, 0, angle, &around);
        CompMatrixLV(&around, &tilt, &all);
        matrix_rotation(0, g_shake_angle, 0, &view);
        CompMatrixLV(&view, &all, &all);
        point_transform(&way, &all, &way);
        self->way_b.x = way.x;
        self->way_b.y = way.y;
        self->way_b.z = way.z;
        self->up |= g_shard_speeds[random_bits() & 3];
        self->falls_b = (random_bits() & 0x700) + 0x800;
        self->state |= STARTED | MAY_END;
    }
    scale.x = scale.y = scale.z = 0x1000;
    left = 0;
    if (self->at.y < 0) {
        left++;
        self->at.x += self->speed.x;
        self->at.y += self->speed.y;
        self->at.z += self->speed.z;
        self->speed.y += self->falls;
        which = self->up >> 4;
        thing_draw(self, 0, g_shard_models[which], &self->turn, &self->at, &scale, 0, 0, (s32)g_shard_colors, 0x100);
    }
    if (self->size.y < 0) {
        left++;
        self->size.x += self->way_b.x;
        self->size.y += self->way_b.y;
        self->size.z += self->way_b.z;
        self->way_b.y += self->falls_b;
        which = self->up & 0xf;
        way.x = self->size.x;
        way.y = self->size.y;
        way.z = self->size.z;
        thing_draw(self, 0, g_shard_models[which], &self->turn, &way, &scale, 0, 0, (s32)g_shard_colors, 0x100);
    }
    self->turn.x = (self->turn.x + 0xc0) & 0xff0;
    self->turn.y = (self->turn.y + 0x80) & 0xff0;
    self->turn.z = (self->turn.z + 0x60) & 0xff0;
    if (--self->time == 0 || left == 0) {
        big_effect_clear(self);
    }
}

/* Somebody dies: a flash and a pillar of light. */
EFFECT(Death, s32 scale; s32 picture; s32 left; s32 sparkle;)
void death_flash(Death *self) {
    SVec3 turn;
    Vec3 scale;
    Actor *owner = self->owner;
    u16 n;
    if (!(self->state & STARTED)) {
        self->scale = 0x1000;
        self->picture = 0;
        self->left = 5;
        self->sparkle = 1;
        self->speed.x = self->at.x;
        self->speed.z = self->at.z;
        sound_play(0x118, 0x200, (s32)owner);
        self->state |= STARTED;
        self->size.y = 0x199;
    }
    turn.y = turn.x = turn.z = 0;
    if (owner != g_actors) {
        self->at.x = self->speed.x + fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
        self->at.z = self->speed.z + fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
    } else {
        self->at.y = -0x30000;
        self->at.x = owner->x + fixed_mul_cos_sin(0x10000, 0, g_shake_angle);
        self->at.z = owner->z + fixed_mul_cos_cos(0x10000, 0, g_shake_angle);
    }
    if (self->picture != 8) {
        scale.z = scale.x = scale.y = self->scale;
        thing_draw(self, 0, g_death_flash_model, &turn, &self->at, &scale, 0, 0, g_death_colors[self->picture], 0);
        self->scale += 0x800;
        self->picture++;
    }
    if (owner == g_actors) {
        turn.z = self->turn.z;
        for (n = 0; n < 8; n++) {
            thing_draw(self, 0, g_death_glow, &turn, &self->at, &self->size, 0, 0, (s32)&g_death_beam_colors[1], 0);
            turn.z += 0x200;
        }
        self->turn.z = (self->turn.z + 0x20) & 0xff0;
        if (self->sparkle) {
            effect_add(owner, rising);
        }
        self->sparkle ^= 1;
    }
    if (self->size.y < 0x1000) {
        self->size.y += 0x147;
    } else if (self->left) {
        self->left--;
    } else {
        self->size.x -= 0x200;
        if (self->size.x == 0) {
            big_effect_clear(self);
        }
    }
}

/* Eight beams around the player that turn faster and faster. */
EFFECT(Beams, s32 color; s32 wait_first; s32 faster;)
void death_beams(Beams *self) {
    s16 angle;
    u16 n;
    if (!(self->state & STARTED)) {
        self->at.y = 0x1000;
        self->color = 0;
        self->wait_first = 5;
        self->faster = 0x40;
        self->state |= STARTED;
        self->size.y = 0x199;
        self->size.z = self->owner == g_actors ? 0x2800 : 0x800;
    }
    if (self->wait_first) {
        self->wait_first--;
        return;
    }
    angle = self->turn.y;
    if (self->owner == g_actors) {
        self->at.x = g_player.x;
        self->at.z = g_player.z;
    }
    for (n = 0; n < 8; n++) {
        thing_draw(self, 0, g_death_beam, &self->turn, &self->at, &self->size, 0, 0, (s32)&g_death_beam_colors[self->color], 0);
        self->turn.y = (self->turn.y + 0x200) & 0xff0;
    }
    if (self->size.y < 0x1000) {
        self->size.y += 0x4cc;
    } else {
        self->faster += 6;
        self->size.z += self->owner == g_actors ? 0x51 : 0x199;
        self->size.x -= 0xa3;
        if (self->size.x < 0) {
            big_effect_clear(self);
            return;
        }
    }
    self->turn.y = (angle + self->faster) & 0xff0;
}

/* Eight rays around somebody who dies, that grow and shrink. */
typedef union { s32 all; struct { u8 longest, length, unused_02, shrinks; } now; } Ray;
EFFECT(Rays, Ray rays[8];)
void death_rays(Rays *self) {
    SVec3 turn;
    Ray ray;
    u16 n;
    Actor *owner = self->owner;
    if (!(self->state & STARTED)) {
        self->speed.x = self->at.x;
        self->speed.z = self->at.z;
        sound_play(0x118, 0x200, (s32)owner);
        for (n = 0; n < 8; n++) {
            ray.now.longest = (random_bits() & 3) + 4;
            ray.now.length = 1;
            ray.now.shrinks = 0;
            self->rays[n].all = ray.all;
        }
        self->turn.z = random_bits() & 0xf0;
        self->state |= STARTED;
    }
    turn.y = turn.x = turn.z = 0;
    self->at.x = self->speed.x + fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
    self->at.z = self->speed.z + fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
    turn.z = self->turn.z;
    for (n = 0; n < 8; n++) {
        ray.all = self->rays[n].all;
        self->size.y = ray.now.length << 12;
        thing_draw(self, 0, g_death_ray_model, &turn, &self->at, &self->size, 0, 0, (s32)&g_death_ray_colors, 0x100);
        if (ray.now.shrinks == 0) {
            if (ray.now.length == ray.now.longest) {
                ray.now.shrinks |= 1;
            } else {
                ray.now.length++;
            }
        } else {
            if (ray.now.length == 1) {
                ray.now.shrinks = 0;
            } else {
                ray.now.length--;
            }
        }
        self->rays[n].all = ray.all;
        turn.z = (turn.z + 0x200) & 0xff0;
    }
    self->turn.z = (self->turn.z + 0x20) & 0xff0;
    self->size.x -= 0x100;
    if (self->size.x == 0) {
        big_effect_clear(self);
    }
}

/* Somebody dies in light. */
void death_start(Actor *actor) {
    BigEffect *new;
    s32 up = actor_middle(actor);
    actor->dx = actor->dz = 0;
    actor->dy = 0x50000;
    if (actor != g_actors) {
        new = effect_add(actor, death_rays);
        if (new) {
            new->owner = actor;
            new->y = actor->y + up;
        }
    } else {
        effect_add(actor, death_beams);
    }
    new = effect_add(actor, death_flash);
    if (new) {
        new->y = actor->y + up;
    }
    if (actor != g_actors) {
        enemy_die(actor);
    }
}

/* A column of light from the floor to the ceiling, brighter when the player is near. */
typedef struct {
    void (*update)(SmallEffect *self);
    SVec3 turn;
    Vec3 at;                    /* 0x0c */
    void *shape;
    u8 picture, unused_1d, time, dark;      /* 0x1c */
    u32 height;                 /* 0x20 */
    s32 unused_24, unused_28;
    s32 state;                  /* 0x2c */
} Column;
void column(Column *self) {
    Vec3 scale;
    if (!actor_is_near_camera((Actor *)self)) {
        return;
    }
    if (!(self->state & STARTED)) {
        self->picture = 0;
        self->unused_1d = 1;
        self->time = 3;
        self->dark = 11;
        self->height = 0x1800;
        self->state |= STARTED;
    }
    self->turn.y -= 0x20;
    if (actor_distance((Actor *)self, g_actors) < 0xc8000) {
        if (self->height != 0x400) {
            self->height -= 0x100;
        }
        if (self->dark) {
            self->dark--;
        }
    } else {
        if (self->height != 0x1800) {
            self->height += 0x100;
        }
        if (self->dark != 11) {
            self->dark++;
        }
    }
    scale.y = self->height;
    scale.x = scale.z = 0x1800;
    self->at.y = 0;
    self->turn.x = 0;
    model_show(0, g_column_models[self->picture], &self->turn, &self->at, &scale, 0, 0, g_column_colors[self->dark], 0);
    self->at.y = -0xa0000;
    self->turn.x = 0x800;
    model_show(0, g_column_models[self->picture], &self->turn, &self->at, &scale, 0, 0, g_column_colors[self->dark], 0);
    if (--self->time == 0) {
        self->time = 2;
        self->picture = (self->picture + 1) & 3;
    }
}

/* A ring of fires that spreads and turns. */
EFFECT(FireRing, s32 picture; s32 angle; s32 unused_64; s32 unused_68; s32 unused_6c; s32 unused_70; s32 unused_74; s32 count;)
void fire_ring(FireRing *self) {
    Vec3 at, way;
    s32 step, angle;
    u16 n;
    if (!(self->state & STARTED)) {
        self->picture = 0;
        self->unused_64 = 0;
        self->speed.y = 0x2000;
        self->speed.x = -0xe000;
        self->speed.z = -0x18000;
        self->size.x = self->size.y = self->size.z = 0x2800;
        self->angle = 0;
        self->state |= STARTED;
    }
    angle = self->angle;
    step = 0x1000 / self->count;
    for (n = 0; n < self->count / 2; n++) {
        vector_turn(&way, 0, 0, self->speed.z, 0, 0, angle);
        at.x = self->at.x + way.x;
        at.y = self->at.y + way.y;
        at.z = self->at.z + way.z;
        self->turn.z = random_next() & 0xf80;
        thing_draw(self, 0, g_light_model, &self->turn, &at, &self->size, self->picture + 0x17, 2, 0, 0);
        at.x = self->at.x - way.x;
        at.y = self->at.y - way.y;
        at.z = self->at.z - way.z;
        thing_draw(self, 0, g_light_model, &self->turn, &at, &self->size, self->picture + 0x17, 2, 0, 0);
        angle += step;
    }
    self->angle = (self->angle + self->speed.y) & 0xff000;
    self->speed.z += self->speed.x;
    if (self->speed.x) {
        self->speed.x += 0x666;
        if (self->speed.x > 0) {
            self->speed.x = 0;
        }
    }
    self->speed.y += 0x333;
    if (++self->picture == 9) {
        big_effect_clear(self);
    }
}

/* A pillar of fire with a ring around it. */
void fire_pillar(Actor *at) {
    FireRing *new;
    effect_add(at, pillar);
    new = effect_add(at, fire_ring);
    if (new) {
        new->at.y = -0x6000;
        new->count = 16;
    }
}

/* Eight explosions, one after the other: in a ring that stands before the player, or in a line that goes up. */
EFFECT(Burst, s32 begun; s32 kind; s32 angle; s32 unused_68; Four pictures; Four more_pictures;)
void burst(Burst *self) {
    Four pictures;
    Vec3 at;
    SVec3 turn;
    u16 n;
    u16 bit;
    u16 picture;
    s32 angle;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x2800;
        self->begun = 1;
        self->pictures.all = 0;
        self->more_pictures.all = 0;
        switch (self->kind) {
        case 0:
            self->turn.y = g_player.angle;
            self->turn.z = random_bits() & 0xff0;
            break;
        case 1:
            self->turn.y = random_bits() & 0xff0;
            actor_set_speed(0xd000, 0, self->turn.y, (Actor *)self);
            self->speed.y = -0xd000;
            break;
        }
        self->state |= STARTED;
    }
    switch (self->kind) {
    case 0:
        angle = self->turn.z;
        bit = 1;
        turn.x = turn.y = 0;
        for (n = 0; n < 8; n++) {
            if (bit & self->begun) {
                vector_turn(&at, 0, -0x1a000, 0, angle, 0, self->turn.y);
                at.x += self->at.x;
                at.y += self->at.y;
                at.z += self->at.z;
                if (n < 4) {
                    pictures.all = self->pictures.all;
                } else {
                    pictures.all = self->more_pictures.all;
                }
                picture = pictures.one[n & 3];
                if (picture != 8) {
                    turn.z = random_bits() & 0xf8000;
                    thing_draw(self, 0, g_light_model, &turn, &at, &self->size, picture + 0x17, 2, 0, 0);
                    picture++;
                    pictures.one[n & 3] = picture;
                    if (n < 4) {
                        self->pictures.all = pictures.all;
                    } else {
                        self->more_pictures.all = pictures.all;
                    }
                }
            }
            bit <<= 1;
            angle += 0x200;
        }
        if (*(s32 *)&self->begun != 0xff) {
            self->begun |= self->begun * 2;
        } else if (self->pictures.all + self->more_pictures.all == 0x10101010) {
            big_effect_clear(self);
        }
        break;
    case 1:
        turn.x = turn.y = 0;
        bit = 1;
        at.x = self->at.x;
        at.y = self->at.y;
        at.z = self->at.z;
        for (n = 0; n < 8; n++) {
            if (bit & self->begun) {
                if (n < 4) {
                    pictures.all = self->pictures.all;
                } else {
                    pictures.all = self->more_pictures.all;
                }
                picture = pictures.one[n & 3];
                if (picture != 8) {
                    turn.z = random_bits() & 0xf80;
                    thing_draw(self, 0, g_light_model, &turn, &at, &self->size, picture + 0x17, 2, 0, 0);
                    picture++;
                    pictures.one[n & 3] = picture;
                    if (n < 4) {
                        self->pictures.all = pictures.all;
                    } else {
                        self->more_pictures.all = pictures.all;
                    }
                }
            }
            at.x += self->speed.x;
            at.y += self->speed.y;
            at.z += self->speed.z;
            bit <<= 1;
        }
        if (*(s32 *)&self->begun != 0xff) {
            self->begun |= self->begun * 2;
        } else if (self->pictures.all + self->more_pictures.all == 0x10101010) {
            big_effect_clear(self);
        }
        break;
    }
}

/* Somebody explodes. */
void explode(Actor *actor) {
    Vec3 way;
    Burst *new;
    u16 n;
    s32 angle;
    if (actor == g_actors) {
        vector_turn(&way, 0, 0, 0x30000, 0, 0, actor->angle);
    }
    sound_play(0x126, 0x200, (s32)actor);
    new = (Burst *)big_effect_add(actor, burst);
    if (new) {
        new->kind = random_bits() & 1;
        new->at.y += actor_middle(actor);
        if (actor == g_actors) {
            new->at.x += way.x;
            new->at.z += way.z;
        }
    }
    angle = random_bits() & 0xf80;
    for (n = 0; n < 2; n++) {
        new = (Burst *)big_effect_add(actor, sparks);
        if (new) {
            new->at.y += actor_middle(actor);
            new->angle = angle;
            if (actor == g_actors) {
                new->at.x += way.x;
                new->at.z += way.z;
            }
        }
        angle += (random_bits() & 0xe0) + 0x100;
    }
}

/* A cloud that rises: each picture has its own time, and at the end it shrinks. */
EFFECT(Cloud, s32 picture; s32 step; s32 left; s32 unused_68;)
void cloud_rise(Cloud *self) {
    CloudTimes times = g_cloud_times;
    self->at.y -= 0x1000;
    if (*(s32 *)&self->picture < 8) {
        thing_draw(self, 0, g_light_model, &self->turn, &self->at, &self->size, self->picture + 0x17, 4, 0, 0x100);
    }
    if (--self->left == 0) {
        if (++self->picture == 8) {
            big_effect_clear(self);
            return;
        }
        self->step++;
        self->left = times.of[self->step];
    }
    if (self->step >= 6) {
        self->size.x = self->size.y -= 0x199;
    }
}

void small_cloud(Cloud *self) {
    if (!(self->state & STARTED)) {
        sound_play(0xaa0b, 0x200, (s32)self);
        self->at.y = -0x4000;
        self->size.x = self->size.y = self->size.z = 0x2800;
        self->picture = 0;
        self->step = 0;
        self->left = 1;
        self->unused_68 = 8;
        self->state |= STARTED;
    }
    cloud_rise(self);
}

void big_cloud(Cloud *self) {
    if (!(self->state & STARTED)) {
        if (self->owner == g_actors) {
            self->at.x += fixed_mul_cos_sin(0x8000, 0, g_shake_angle);
            self->at.z += fixed_mul_cos_cos(0x8000, 0, g_shake_angle);
            self->at.y += 0x8000;
        } else {
            self->at.x += fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
            self->at.z += fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
            self->at.y += -0x18000;
        }
        self->size.x = self->size.y = self->size.z = 0x6000;
        self->picture = 0;
        self->step = 0;
        self->left = 1;
        self->unused_68 = 8;
        self->state |= STARTED;
    }
    cloud_rise(self);
}

/* A spark that flies away; word 0 is first its angle, then its picture. */
void hit_flash(Light *self) {
    Vec3 way;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x2000;
        vector_turn(&way, (random_bits() & 0x7000) - 0x2000, 0, 0, 0, 0, self->picture);
        self->at.x += way.x;
        self->at.z += way.z;
        actor_set_speed((random_bits() & 0x3000) + 0xb000, 0, self->picture, (Actor *)self);
        self->turn.z = random_bits() & 0xf80;
        self->picture = 0;
        self->state |= STARTED | MAY_END;
    }
    thing_draw(self, 0, g_light_model, &self->turn, &self->at, &self->size, self->picture + 0x17, 2, 0, 0);
    actor_move((Actor *)self);
    self->picture += (random_bits() & 1) + 1;
    if (self->picture >= 8) {
        big_effect_clear(self);
    }
}

/* A piece that jumps up and falls through the floor. */
void crumb(Light *self) {
    Vec3 way;
    if (!(self->state & STARTED)) {
        vector_turn(&way, 0, 0, 0x6000, 0, 0, self->picture * 0x2a9);
        self->at.x += way.x;
        self->at.z += way.z;
        vector_turn(&way, 0, 0, ((random_bits() & 0x3000) >> 1) + 0x800, 0, 0, self->picture * 0x2a99);
        self->speed.x = way.x;
        self->speed.z = way.z;
        self->at.y = 0;
        self->speed.y = -((random_bits() & 0x3000) + 0x3333);
        self->size.x = self->size.y = self->size.z = 0x3333;
        self->picture &= 3;
        self->state |= STARTED | MAY_END;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    self->speed.y += 0x800;
    if (self->speed.y > 0 && self->at.y > 0) {
        big_effect_clear(self);
        return;
    }
    thing_draw(self, 0, g_crumb_model, &self->turn, &self->at, &self->size, self->picture + 0x23, 2, (s32)&g_crumb_colors, 0x104);
}

void crumbs(Actor *at) {
    BigEffect *new;
    u16 n;
    for (n = 0; n < 6; n++) {
        new = big_effect_add(at, crumb);
        if (new == 0) {
            break;
        }
        new->count = n;
    }
}

/* The prints of both feet; they stay for a while and then fade. */
EFFECT(Prints, s32 left;)
void footprint(Prints *self) {
    Vec3 way;
    if (!(self->state & STARTED)) {
        vector_turn(&way, 0, 0, 0x12000, 0, 0, g_player.angle - 0x200);
        self->at.x = g_player.x + way.x;
        self->at.z = g_player.z + way.z;
        self->at.y = 0;
        vector_turn(&way, 0, 0, 0x12000, 0, 0, g_player.angle + 0x600);
        self->speed.x = g_player.x + way.x;
        self->speed.z = g_player.z + way.z;
        self->speed.y = 0;
        self->size.x = 0x400;
        self->size.y = self->size.z = 0x700;
        self->turn.y = g_player.angle;
        self->turn.x = 0x400;
        self->left = 200;
        self->state |= STARTED | MAY_END;
    }
    if (self->left) {
        self->left--;
    } else {
        self->size.x -= 0x40;
        self->size.y = self->size.z -= 0x70;
        if (self->size.x < 0) {
            big_effect_clear(self);
            return;
        }
    }
    thing_draw(self, 0, g_footprint_model, &self->turn, &self->at, &self->size, 0x20, 2, 0, 0x100);
    thing_draw(self, 0, g_footprint_model, &self->turn, &self->speed, &self->size, 0x20, 2, 0, 0x100);
}

/* A puff that begins at a distance and an angle from somebody; word 0 is first the distance, then the picture. */
void ring_puff(Light *self) {
    Vec3 way;
    if (!(self->state & STARTED)) {
        vector_turn(&way, 0, 0, self->picture, 0, 0, self->number);
        self->at.x += way.x;
        self->at.y = -0x23000 - (random_bits() & 0x3000) * 2;
        self->at.z += way.z;
        self->size.x = self->size.y = self->size.z = 0x2800;
        self->picture = 0;
        self->way = 0;
        self->turn.z = random_bits() & 0xf80;
        self->state |= STARTED | MAY_END;
    }
    thing_draw(self, 0, g_light_model, &self->turn, &self->at, &self->size, g_light_pictures[self->picture] + 0x17, 2, 0, 0);
    self->at.y -= (random_bits() & 0x3000) + 0x1800;
    if (++self->picture == 9) {
        big_effect_clear(self);
    }
}

/* A wave that spreads over the floor, with puffs on its rim. */
EFFECT(Wave, s32 radius; s32 angle; s32 time;)
void wave(Wave *self) {
    Light *new;
    u16 n;
    s32 angle;
    if (!(self->state & STARTED)) {
        self->at.y = 0;
        self->radius = 0x60000;
        self->angle = random_bits() & 0xfc0;
        self->time = 1;
        self->state |= STARTED;
    }
    model_draw(0, g_wave_model, &self->turn, &self->at, &self->size, 0, 0x80000000, (s32)g_wave_colors, 0x100);
    if (--self->time == 0) {
        self->time = 2;
        angle = self->angle;
        for (n = 0; n < 6; n++) {
            new = (Light *)big_effect_add((Actor *)self, ring_puff);
            if (new == 0) {
                break;
            }
            new->at.x = self->at.x;
            new->at.z = self->at.z;
            new->number = angle;
            angle += 0x2aa;
            new->picture = self->radius;
        }
        self->angle = (self->angle + 0x200) & 0xff0;
        self->radius += 0x14000;
    }
    self->size.x = self->size.z += 0x333;
    if (self->size.x > 0x5000) {
        big_effect_clear(self);
    }
}

/* A light that flies after the player. */
EFFECT(Hunter, s32 wait_turn; s32 left; s32 heard;)
void hunter(Hunter *self) {
    if (!(self->state & STARTED)) {
        self->at.y = -0x28000;
        self->size.x = self->size.y = self->size.z = 0x800;
        actor_set_speed(0xa000, 0, self->turn.y, (Actor *)self);
        self->left = 300;
        self->heard = 0;
        self->state |= STARTED | MAY_END;
    }
    self->size.x = self->size.y = self->size.z ^= 0x200;
    self->at.x += self->speed.x;
    self->at.z += self->speed.z;
    if (actor_distance((Actor *)self, g_actors) < 0x32000) {
        big_effect_clear(self);
        return;
    }
    if (self->heard == 0 && actor_distance((Actor *)self, g_actors) < 0x100000) {
        self->heard++;
        sound_play(0xaa1f, 0x200, (s32)self);
    }
    thing_draw(self, 0, g_hunter_model, 0, &self->at, &self->size, 0, 0, (s32)g_hunter_colors, 0);
    if (self->wait_turn == 0) {
        self->wait_turn = 1;
        self->turn.y = angle_towards((Actor *)self, direction_to((Actor *)self, g_actors) * 16, 0x100);
        actor_set_speed(0xf000, 0, self->turn.y, (Actor *)self);
    } else {
        self->wait_turn--;
    }
    if (--self->left == 0) {
        big_effect_clear(self);
    }
}

/* One arm of a spiral of light that winds outwards and leaves sparkles behind. */
EFFECT(Arm, s32 radius; s32 view; s32 angle; s32 wait_new;)
void healing_arm(Arm *self) {
    Vec3 at;
    BigEffect *new;
    if (!(self->state & STARTED)) {
        self->radius = 0x2000;
        self->wait_new = (random_bits() & 3) + 1;
        self->state |= STARTED | MAY_END;
    }
    if (self->owner == g_actors) {
        self->at.x = g_player.x + fixed_mul_cos_sin(0x30000, 0, g_shake_angle);
        self->at.z = g_player.z + fixed_mul_cos_cos(0x30000, 0, g_shake_angle);
    }
    vector_turn(&at, 0, self->radius, 0, self->angle, 0, self->view);
    at.x += self->at.x;
    at.y += self->at.y;
    at.z += self->at.z;
    thing_draw(self, 0, g_sparkle_model, &self->turn, &at, &self->size, 0x43, 4, 0, 0);
    self->radius += 0x5000;
    self->angle += 0xe0;
    if (self->radius > 0x23000) {
        big_effect_clear(self);
        return;
    }
    if (--self->wait_new == 0) {
        new = big_effect_add((Actor *)self, sparkle);
        if (new) {
            new->x = at.x;
            new->y = at.y;
            new->z = at.z;
        }
        self->wait_new = (random_bits() & 3) + 1;
    }
}

/* Somebody is healed. */
void healing_lights(Actor *user) {
    Arm *new;
    s32 up = user->y + actor_middle(user);
    u16 n;
    s32 angle = random_bits() & 0xf80;
    for (n = 0; n < 4; n++) {
        new = effect_add(user, healing_arm);
        if (new == 0) {
            break;
        }
        new->angle = angle;
        angle += 0x400;
        new->view = g_player.angle;
        new->at.y = up;
    }
}

/* A sparkle that sinks and flickers. */
EFFECT(Sparkle, s32 left; s32 unused_60;)
void sparkle(Sparkle *self) {
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x1000;
        self->left = (random_bits() & 7) + 7;
        self->unused_60 = 0;
        self->state |= STARTED | MAY_END;
    }
    self->at.y += 0x1000;
    thing_draw(self, 0, g_sparkle_model, &self->turn, &self->at, &self->size, 0x43, 4, 0, 0);
    self->size.x = self->size.y ^= 0x1c00;
    if (--self->left == 0) {
        big_effect_clear(self);
    }
}

/* The shield before the player: it shrinks to its place, stays, and grows away when it is to go. An actor. */
EFFECT(ShieldActor, s32 unused_5c; s32 unused_60; u8 step; u8 wait_end; u16 unused_66; Actor *user; u16 started; u16 unused_6e; s32 unused_70; Vec3 scale;)
void player_shield(Actor *actor) {
    Vec3 way;
    ShieldActor *self = (ShieldActor *)actor;
    if (!(self->started & STARTED)) {
        sound_play(0xaab5, 0, 0);
        self->scale.x = 0x2000;
        self->scale.y = 0x1600;
        self->scale.z = 0x1000;
        self->step = 0;
        self->started |= STARTED;
    }
    self->at.y = -0x33000;
    vector_turn(&way, 0, 0, 0x10000, 0, 0, g_shake_angle);
    self->at.x = g_player.x + way.x;
    self->at.z = g_player.z + way.z;
    thing_draw(self, 0, g_player_shield_model, &self->turn, &self->at, &self->scale, 0, 0, 0, 0);
    switch (self->step) {
    case 0:
        self->scale.x -= 0x199;
        self->scale.y -= 0x119;
        if (self->scale.x <= 0x840) {
            self->step = 0xff;
        }
        break;
    case 1:
        if (self->wait_end == 0) {
            self->scale.x += 0x199;
            self->scale.y += 0x119;
            if (self->scale.x > 0x2000) {
                actor_remove(actor);
            }
        } else {
            if (--self->wait_end == 0) {
                sound_play(0xaab5, 0, 0);
            }
        }
        break;
    }
}

/* The shield before somebody else: comes nearer, opens in four pictures, stays and goes. */
EFFECT(EnemyShield, s32 away; s32 left; s32 picture; s32 unused_68; s32 unused_6c; s32 unused_70; s32 unused_74; s32 step;)
void enemy_shield(EnemyShield *self) {
    Vec3 way;
    Actor *owner;
    s32 depth;
    if (!(self->state & STARTED)) {
        self->step = 0;
        self->away = 0x800;
        self->left = 1;
        self->state |= STARTED | MAY_END;
    }
    owner = self->owner;
    self->at.x = owner->x + fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
    self->at.z = owner->z + fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
    way.x = self->away;
    way.y = way.z = 0;
    depth = frame_bend(0, &self->at, &way);
    thing_draw(self, depth, g_shield_models[self->picture], &self->turn, &self->at, &self->size, 0, 0,
        (s32)&g_shield_colors[self->picture], 0);
    switch (self->step) {
    case 0:
        if (self->away) {
            self->away -= 0x199;
            if (self->away < 0) {
                self->away = 0;
            }
        } else if (++self->picture == 4) {
            self->step++;
        }
        break;
    case 1:
        if (--self->left == 0) {
            self->step++;
        }
        break;
    case 2:
        self->away -= 0x1000;
        self->size.y -= 0x333;
        if (self->size.y < 0) {
            big_effect_clear(self);
        }
        break;
    }
}

void shield_start(Actor *user) {
    BigEffect *new;
    Actor *actor;
    if (user != g_actors) {
        new = effect_add(user, enemy_shield);
        if (new) {
            new->y = user->y + actor_middle(user);
        }
    } else {
        actor = &g_actors[65];
        do {
            if (actor->update == (void *)player_shield) {
                actor->own6c &= ~1;
                return;
            }
        } while (++actor < &g_actors[73]);
        actor = actor_add(player_shield, 65, 0);
        if (actor) {
            actor->own68 = (s32)user;
        }
    }
}

/* The player's shield goes away. */
Actor *shield_end(void) {
    Actor *actor = &g_actors[65];
    do {
        if (actor->update == (void *)player_shield) {
            ((ShieldActor *)actor)->step = 1;
            ((ShieldActor *)actor)->wait_end = 10;
            return actor;
        }
    } while (++actor < &g_actors[73]);
    return 0;
}

/* Crosses of light on somebody: one, or four at different places. speed = where he is. */
EFFECT(Crosses, s32 radius; s32 number;)
extern __declspec(data) CrossPlaces g_cross_places;
void light_crosses(Crosses *self) {
    Vec3 at;
    CrossPlaces places = g_cross_places;
    s16 angle;
    u16 n;
    if (!(self->state & STARTED)) {
        self->at.x = self->speed.x + fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
        self->at.z = self->speed.z + fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
        self->at.y = self->speed.y + places.of[self->number].up;
        vector_turn(&at, places.of[self->number].side, 0, 0, 0, 0, g_shake_angle);
        self->at.x += at.x;
        self->at.z += at.z;
        self->radius = -0x1000;
        self->state |= STARTED;
    }
    angle = self->turn.z;
    for (n = 0; n < 4; n++) {
        vector_turn(&at, 0, self->radius, 0, self->turn.z, 0, g_shake_angle);
        at.x += self->at.x;
        at.y += self->at.y;
        at.z += self->at.z;
        if (self->number == 0) {
            thing_draw(self, 0, g_cross_models[0], &self->turn, &at, &self->size, 0, 0, 0, 0);
        } else {
            thing_draw(self, 0, g_cross_models[1], &self->turn, &at, &self->size, 0, 0, 0, 0);
        }
        self->turn.z += 0x400;
    }
    self->turn.z = angle + 0x200;
    self->radius -= 0x1000;
    if (self->radius < -0x4000) {
        if (self->number == 0) {
            big_effect_clear(self);
            return;
        }
        if (++self->number != 5) {
            self->state &= ~STARTED;
            return;
        }
        big_effect_clear(self);
    }
}

/* One cross of light on an item. */
void light_cross(Actor *item) {
    Crosses *new = effect_add(item, light_crosses);
    if (new) {
        new->speed.x = item->x;
        new->speed.y = item->y + actor_middle(item);
        new->speed.z = item->z;
        new->number = 0;
    }
}

/* Sixteen clouds that drift away one after the other. */
void drifts(Actor *user) {
    Rings *new;
    u16 which = random_bits() & 15;                     /* not used for anything */
    u16 n;
    for (n = 0; n < 16; n++) {
        new = effect_add(user, drift);
        if (new) {
            ((Light *)new)->way = n / 2 + 1;
        }
        which = (which + 1) & 15;
    }
}

/* A mark that beats five times over somebody's head. */
extern __declspec(data) BeatSizes g_beat_sizes;
void beats(Rings *self) {
    Vec3 at;
    BeatSizes sizes = g_beat_sizes;
    Actor *owner = self->owner;
    if (owner->flags & 0x1000) {
        big_effect_clear(self);
        return;
    }
    if (!(self->state & STARTED)) {
        self->step = 0;
        self->times = 5;
        self->state |= STARTED;
        sound_play(0xaa23, 0x200, (s32)owner);
    }
    at.x = owner->x + fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
    at.z = owner->z + fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
    at.y = owner->y + actor_middle(owner);
    self->size.x = self->size.y = self->size.z = sizes.of[self->step];
    thing_draw(self, 0, g_puff_model, &self->turn, &at, &self->size, 0x45, 0, 0, 0);
    self->turn.z -= 0xc0;
    if (++self->step == 6) {
        self->step = 0;
        if (--self->times == 0) {
            big_effect_clear(self);
        }
    }
}

void *beats_start(Actor *actor) {
    return effect_add(actor, beats);
}

/* Four bubbles that rise from somebody, wider and flatter the higher they are, and begin again some times. */
EFFECT(Bubbles, s32 sizes[4]; s32 up[4];)
extern __declspec(data) BubblePlaces g_bubble_places;
void bubbles(Bubbles *self) {
    BubblePlaces places = g_bubble_places;
    Vec3 way;
    Four waits;
    Vec3 scale;
    Actor *owner = self->owner;
    u8 left, n, first;
    s32 speed;
    if (owner->flags & 0x1000) {
        big_effect_clear(self);
        return;
    }
    if (!(self->state & STARTED)) {
        self->sizes[0] = self->sizes[1] = self->sizes[2] = self->sizes[3] = 0x10001000;
        self->up[0] = self->up[1] = self->up[2] = self->up[3] = self->at.y;
        self->speed.x = -(random_bits() & 0xc00);
        self->speed.y = -(random_bits() & 0xc00);
        self->speed.z = -(random_bits() & 0xc00);
        self->size.x = -(random_bits() & 0xc00);
        first = random_bits() & 1;
        waits.one[0] = first;
        waits.one[1] = (first + 2) & 7;
        waits.one[2] = (first + 4) & 7;
        waits.one[3] = (first + 6) & 7;
        self->size.y = waits.all;
        self->state |= STARTED | MAY_END;
    }
    left = 0;
    waits.all = self->size.y;
    for (n = 0; n < 4; n++) {
        if (waits.one[n] == 0) {
            scale.x = (self->sizes[n] & 0xffff0000) >> 16;
            scale.y = self->sizes[n] & 0xffff;
            scale.z = 0x1000;
            vector_turn(&way, places.of[n], 0, 0, 0, 0, g_player.angle);
            self->at.x = way.x + owner->x;
            self->at.z = way.z + owner->z;
            switch (n) {
            case 0:
                speed = self->speed.x -= (random_bits() & 0x1c7) + 0x200;
                break;
            case 1:
                speed = self->speed.y -= (random_bits() & 0x1c7) + 0x200;
                break;
            case 2:
                speed = self->speed.z -= (random_bits() & 0x1c7) + 0x200;
                break;
            case 3:
                speed = self->size.x -= (random_bits() & 0x1c7) + 0x200;
                break;
            default:
                speed = 0;
                break;
            }
            if (speed > -0x3000) {
                self->at.y = self->word[n + 4] += speed;
                thing_draw(self, 0, g_bubble_model, &self->turn, &self->at, &scale, 0x44, 1, (s32)&g_bubble_colors, 4);
                left++;
                scale.x += 0x7a;
                scale.y += 0x199;
                self->sizes[n] = scale.x << 16 & 0xffff0000;
                self->sizes[n] |= scale.y & 0xffff;
            } else if (self->size.z) {
                self->size.z--;
                left++;
                switch (n) {
                case 0:
                    self->speed.x = -(random_bits() & 0xc00);
                    break;
                case 1:
                    self->speed.y = -(random_bits() & 0xc00);
                    break;
                case 2:
                    self->speed.z = -(random_bits() & 0xc00);
                    break;
                case 3:
                    self->size.x = -(random_bits() & 0xc00);
                    break;
                }
                self->sizes[n] = 0x10001000;
                self->word[n + 4] = owner->y + actor_middle(owner);
            }
        } else {
            left++;
            waits.one[n]--;
        }
    }
    self->size.y = waits.all;
    if (left == 0) {
        big_effect_clear(self);
    }
}

void bubbles_start(Actor *actor, s32 again) {
    BigEffect *new = effect_add(actor, bubbles);
    if (new) {
        new->y = actor->y + actor_middle(actor);
        if (again) {
            new->size_z = 10;
        } else {
            new->size_z = 0;
        }
    }
}

/* The bone of fire (?): the player breathes fire; when he does already, it begins again. */
void fire_breath_start(void) {
    Actor *actor = &g_actors[15];
    Actor *breath;
    ActorInfo *info;
    do {
        if (actor->update == (void *)storm) {
            actor->flags &= ~1;
            breath = (Actor *)actor->own68;
            breath->done[0] = 0;
            return;
        }
    } while (++actor < &g_actors[65]);
    breath = actor_add(fire_breath, 65, 0);
    actor = actor_add(storm, 15, 0);
    if (actor) {
        info = actor_info(actor);
        info->item.flags |= 0x80;
        actor->x = g_player.x;
        actor->z = g_player.z;
        actor->own68 = (s32)breath;
    } else {
        actor_remove(breath);
    }
}

/* A great explosion around somebody. */
void explosion_start(Actor *at) {
    FireRing *new;
    Actor *spiral = actor_add(explosion_spiral, 65, 0);
    if (spiral) {
        spiral->x = at->x;
        spiral->z = at->z;
        spiral->own58 = 0;
    }
    effect_add(at, wave);
    effect_add(at, pillar);
    new = effect_add(at, fire_ring);
    if (new) {
        new->at.y = -0x30000;
        new->count = 24;
    }
}

/* The same as model_show, unless the place is out of sight. */
s32 model_draw_near(s32 a0, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, void *colors, u16 mode) {
    if (!position_is_near_camera(pos)) {
        return 0;
    }
    return model_show(a0, model, turn, pos, scale, picture, page, colors, mode);
}

s32 actor_draw_near(Actor *actor, s32 a1, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, void *colors, u16 mode) {
    if (!actor_is_near_camera(actor)) {
        return 0;
    }
    return model_show(a1, model, turn, pos, scale, picture, page, colors, mode);
}
