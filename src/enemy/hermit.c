#include "creature.h"

/* The Hermit, number 9. It floats, comes after the player, strikes and glides back; when it loses him it runs. Two of its
 * scripts let it swell up and burst. */

CREATURE(Hermit, union { s32 glide; struct { u8 wait; u8 pad59; u16 pad5a; }; }; s32 has_hit; union { s32 unused_60; struct { u8 swell_step; u8 shaken; s16 shake; }; struct { u16 pad60; u8 hits; u8 pad63; }; }; union { struct { u16 size; s16 growth; }; struct { s16 size_s16; u16 pad66; }; };)
#define my ((Hermit *)self)

typedef struct { void (*update)(); s16 turn[4]; s32 x, y, z, dx, dy, dz, w24[3]; s32 kind; s32 w34[9]; s32 *list; s32 way, speed; } HermitRay;
extern __declspec(data) s32 hermit_colors_2[], hermit_colors_4[];
extern void *effect_add(void *owner, void *update);
void hermit_burst(Actor *self);
void hermit_chase(Actor *self);
extern __declspec(data) s32 hermit_heights[];
extern __declspec(data) u8 hermit_colors_1[];

extern __declspec(data) u8 hermit_colors_3[];
extern __declspec(data) u8 hermit_model[][0x1c];
extern __declspec(data) Model hermit_body;
extern __declspec(data) s32 *hermit_scripts[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern u8 g_light_model[];
extern s32 model_draw_near(s32 a0, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, void *colors, u16 mode);
void hermit_bob(Actor *self);
void hermit_look_out(Actor *self);
Actor *hermit_make(void);
void hermit(Actor *self);
void hermit_strike_begin(Actor *self);
void hermit_approach(Actor *self);
void hermit_strike(Actor *self);
void hermit_strike_wait(Actor *self);
void hermit_glide_back(Actor *self);
void hermit_swell(Actor *self);
void hermit_swell_begin(Actor *self, s32 more);
void hermit_piece();
void hermit_glow();

EFFECT(HermitEffect, s32 way; s32 spin; s32 rise; s32 bounces; s32 left;)
EFFECT(HermitEffectB, s32 step; s32 pad60; s32 unused_64;)

/* Up and down with its animation. */
void hermit_bob(Actor *self) {
    self->y = hermit_heights[(actor_info(self)->frame - 1)];
}

/* Until it is hit, or the player is near. */
void hermit_look_out(Actor *self) {
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if (((g_frame_count & 1) != (g_turn_count & 1)) && (actor_sees_near(self, g_actors, 0x96000, 32512) != 0)) {
        actor_next_state(self);
    }
}

Actor *hermit_make(void) {
    Actor *self = actor_add(hermit, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 9);
    actor_reset_info(self);
    self->model = &hermit_body;
    return self;
}

void hermit(Actor *self) {
    actor_run_script(self, hermit_scripts);
}

void hermit_strike_begin(Actor *self) {
    self->y = 0;
    self->wait = 0x10;
}

void hermit_chase(Actor *self) {

    if (self->flags & 0x2b000000) {
        actor_set_state(self, 1);
        return;
    }
    hermit_bob((Actor *)self);
    if (--my->wait == 0) {
        my->wait = 9;
        sound_play(0x1803, 0, (s32)self);
    }
}

void hermit_approach(Actor *self) {
    if (!(self->flags & 0x2b000000)) {
        if (distance_within(self, g_actors, 0xe6000) == 0) {
            my->wait = 1;
            actor_set_state(self, 5);
            return;
        }
        if (actor_sees_near(self, g_actors, 0x78000, 0)) {
            actor_next_state(self);
        }
    }
}

/* Strikes whoever is in front. When it has hit, it jumps back. */
void hermit_strike(Actor *self) {
    Actor *target;
    target = nearest_target(self, 0x8c000, 0x1000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[9], 0);
        actor_hit(self, target, 0x8c000, -0x1000, 0);
        my->glide = -0xa000;
        self->wait = 5;
        self->dy = 0;
        my->unused_60 = -0xccc;
        my->has_hit = 1;
        sound_play(0x12d, 0, (s32)self);
        actor_next_state(self);
        return;
    }
    sound_play(0x1802, 0, (s32)self);
    self->wait = 0x19;
    my->glide = 0;
    my->has_hit = 0;
    my->unused_60 = 0;
    actor_set_state(self, 4);
}

/* Comes up out of the ground at the last moment. */
void hermit_strike_wait(Actor *self) {
    Actor *me = self;
    u32 left;
    left = me->wait;
    left -= 1;
    me->wait = left;
    if (!(0xffff & left)) {
        me->scale_x = 0x14cc;
        me->scale_y = 0x14cc;
        me->y = 0xa000;
    } else {
        me->scale_x = 0x1000;
        me->scale_y = 0x1000;
        me->y = 0;
    }
    if (((s16)(me->wait) > 0)) {
        if (((s16)(me->wait) < 5)) {
            actor_walk_to(me, g_actors, 0x6000, 0x80);
        }
    }
}

void hermit_glide_back(Actor *self) {
    s32 y;
    u32 left;
    if ((my->glide != 0) || (self->y != 0)) {
        self->dx = fixed_mul_cos_sin(my->glide, 0, self->angle);
        self->dz = fixed_mul_cos_cos(my->glide, 0, self->angle);
        if ((my->glide != 0)) {
            if ((contact_any(self, g_actors, 0) == 0)) {
                actor_move(self);
            }
        }
        if (my->glide) {
            my->glide += 0x980;
            if (my->glide >= 0) {
                my->glide = 0;
            }
        } else {
            y = self->y;
            if (y > 0) {
                self->y = 0;
                return;
            } else {
                self->y = y + 0x1000;
            }
        }
    } else {
        left = self->wait;
        left -= 1;
        self->wait = left;
        if (!(left & 0xffff)) {
            actor_set_state(self, 1);
        }
    }
}

/* Grows by fits and starts and shakes: it stands away from its place in every other frame. */
void hermit_swell(Actor *self) {
    Vec3 size;
    s32 x, z, way;
    s16 id, row;
    x = self->x - self->dx;
    z = self->z - self->dz;
    if (x < 0) {
        x = -x;
    }
    if (z < 0) {
        z = -z;
    }
    if ((x > 0x14000) || (z > 0x14000)) {
        self->dx = self->x;
        self->dy = self->y;
        self->dz = self->z;
    }
    if (my->shaken == 0) {
        way = random_next() & 0xe00;
        self->x += fixed_mul_cos_sin((s32)my->shake, 0, (s16)way);
        self->z += fixed_mul_cos_cos((s32)my->shake, 0, (s16)way);
        self->y += my->shake;
        if (my->size_s16 >= 0x1c01) {
            my->shake -= 0xc00;
        }
    } else {
        self->x = self->dx;
        self->y = self->dy;
        self->z = self->dz;
    }
    my->shaken = (u8)(my->shaken ^ 1);
    if (!(g_player.flags & IN_LUST)) {
        id = actor_info(self)->id & 0x3ff;
        row = ((((id - 0x77) / 18)) * 8) + 0x15;
        self->y += -0x20000;
        if ((u16)my->size < 0x2800) {
            size.x = size.y = size.z = (u16)my->size;
        } else {
            size.z = size.x = size.y = 0x5000;
        }
        thing_draw(self, 0, hermit_model[my->swell_step + 0x28], &self->turn, (Vec3 *)&self->x, &size, id, row, 0, 0);
    }
    if ((u16)my->size < 0x2800) {
        my->size_s16 += my->growth;
        if (my->growth == -0x200) {
            my->growth = 0x300;
        } else {
            my->growth -= 0x100;
        }
    } else {
        actor_next_state(self);
    }
    if (--self->wait == 0) {
        if (my->swell_step != 6) {
            my->swell_step++;
        }
        self->wait = 4;
    }
    self->y = self->dy;
}

void hermit_swell_begin(Actor *self, s32 unused) {
    self->flags = (s32)(self->flags | 0x1000);
    my->swell_step = 0;
    my->shaken = 0;
    my->shake = -0x2000;
    my->size = 0x1000;
    my->growth = 0x200;
    self->wait = 4;
    self->dx = (s32)self->x;
    self->dy = (s32)self->y;
    self->dz = (s32)self->z;
    sound_play(0xaa6f, 0, (s32)self);
}

/* Its pieces fly apart and hit everybody around. */
void hermit_burst(Actor *self) {
    Actor *other;
    HermitRay *ray;
    BigEffect *big;
    u16 i;
    s32 way;
    for (i = 0; i < 8; i++) {
        big = big_effect_add(self, hermit_glow);
        if (big) {
            big->x = self->x;
            big->z = self->z;
        }
    }
    ray = effect_add(self, hermit_piece);
    if (ray) {
        ray->x = self->x;
        ray->z = self->z;
        ray->way = 0xc0000;
        ray->speed = 0x18000;
        ray->turn[2] = 0x400;
        ray->list = hermit_colors_2;
        ray->kind = 0x3800;
    }
    ray = effect_add(self, hermit_piece);
    if (ray) {
        ray->x = self->x;
        ray->z = self->z;
        ray->way = 0x40000;
        ray->speed = -0x1c000;
        ray->turn[2] = 0xc00;
        ray->list = hermit_colors_2;
        ray->kind = 0x3800;
    }
    way = 0x200;
    for (i = 0; i < 4; i++) {
        ray = effect_add(self, hermit_piece);
        if (ray) {
            ray->x = self->x;
            ray->z = self->z;
            ray->way = way;
            ray->speed = 0x18000;
            ray->turn[2] = 0x400;
            ray->list = hermit_colors_4;
            ray->kind = 0x1800;
        }
        way += 0x400;
    }
    sound_play(0x1800, 0x200, (s32)self);
    other = g_actors;
    do {
        other = first_within(self, other, 0xc8000, 0);
        if (other == 0) {
            break;
        }
        actor_set_attack(self, g_enemy_powers[10], 1);
        actor_hit(self, other, 0xc8000, -0x1000, 0);
        my->hits++;
    } while (++other != &g_actors[15]);
    actor_remove(self);
}

/* A piece of it: flies, bounces off the ground twice, slides and shrinks away. */
void hermit_piece(HermitEffect *self) {
    s32 way, v;
    if (!(self->state & STARTED)) {
        self->at.x += fixed_mul_cos_sin(0x8000, 0, (s16)((g_shake_angle + self->way) & 0xff0));
        self->at.z += fixed_mul_cos_cos(0x8000, 0, (s16)((g_shake_angle + self->way) & 0xff0));
        self->at.y = -0x1c000;
        self->left = self->size.x = self->size.y = self->size.z;
        way = (random_next() & 0x1f0) - 0x100;
        way = (self->way + way) & 0xff0;
        self->speed.x = fixed_mul_cos_sin(0x6000, 0, (s16)way);
        self->speed.z = fixed_mul_cos_cos(0x6000, 0, (s16)way);
        self->rise = self->speed.y = -0x2000 - (random_next() & 0x3000);
        self->turn.z = (self->turn.z + ((random_next() & 0x3f0) - 0x200)) & 0xff0;
        self->turn.y = g_shake_angle;
        self->bounces = 0;
        self->state |= STARTED;
    }
    if ((self->speed.x == 0) && (self->speed.z == 0)) {
        self->size.x = self->size.y = self->size.z = self->left -= 0x400;
        if (self->left == 0) {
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
        self->turn.x = (self->turn.x + self->spin) & 0xff0;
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
    if ((u32)self->owner == (u32)hermit_colors_2) {
        model_draw_near(0, self->owner, &self->turn, &self->at, &self->size, 0, 0, hermit_colors_1, 0);
    } else {
        model_draw_near(0, self->owner, &self->turn, &self->at, &self->size, 0, 0, hermit_colors_3, 0);
    }
}

/* Two lights that fly apart, each opposite the other. */
void hermit_glow(HermitEffectB *self) {
    Vec3 at, size;
    s32 up, way;
    if (!(self->state & STARTED)) {
        self->at.y = -0x2a000;
        self->step = 0;
        self->unused_64 = 0;
        way = random_next() & 0xff0;
        up = random_next() & 0xff0;
        actor_set_speed(-((random_next() & 0x7c00) + 0x4000), (s16)up, (s16)way, (Actor *)self);
        self->size.x = self->speed.x;
        self->size.y = self->speed.y;
        self->size.z = self->speed.z;
        self->speed.x *= 4;
        self->speed.y *= 4;
        self->speed.z *= 4;
        self->state |= STARTED | MAY_END;
    }
    size.x = size.y = size.z = 0x2000;
    at.x = self->at.x + self->speed.x;
    at.y = self->at.y + self->speed.y;
    at.z = self->at.z + self->speed.z;
    thing_draw(self, 0, g_light_model, &self->turn, &at, &size, (self->step + 0x17), 2, 0, 0);
    at.x = self->at.x - self->speed.x;
    at.y = self->at.y - self->speed.y;
    at.z = self->at.z - self->speed.z;
    thing_draw(self, 0, g_light_model, &self->turn, &at, &size, (self->step + 0x17), 2, 0, 0);
    self->speed.x += self->size.x;
    self->speed.y += self->size.y;
    self->speed.z += self->size.z;
    if (++self->step == 9) {
        big_effect_clear(self);
    }
}

