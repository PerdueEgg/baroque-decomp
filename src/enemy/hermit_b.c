#include "creature.h"

/* The Hermit, number 9: the kinds that come in other places. The first blows itself up below half of its health; the second
 * swells first, as the big one does. */

CREATURE(HermitB, union { s32 speed; struct { u8 unused_58; u8 unused_59; u16 pad5a; }; }; s32 has_hit; union { s32 slow_down; struct { u8 swell_step; u8 swell_count; s16 swell_speed; }; struct { u16 pad60; u8 count; u8 pad63; }; }; s16 swell_size; s16 swell_more;)
#define my ((HermitB *)self)

typedef struct { void (*update)(); s16 turn[4]; s32 x, y, z, dx, dy, dz, w24[3]; s32 kind; s32 w34[9]; s32 *list; s32 way, speed; } HermitRay;
extern __declspec(data) s32 hermit_b_colors_1[], hermit_b_colors_2[];
extern void hermit_piece(Effect *self), hermit_glow(Effect *self);
extern void *effect_add(void *owner, void *update);
void hermit_b_2_blow_up(Actor *self);
extern __declspec(data) Model hermit_b_body_1;
extern __declspec(data) s32 *hermit_b_1_scripts[];
extern __declspec(data) Model hermit_b_body_2;
extern __declspec(data) s32 *hermit_b_2_scripts[];
extern u16 actor_health_percent(Actor *actor);
extern u8 g_light_model[];
Actor *hermit_b_1_make(void);
void hermit_b_1(Actor *self);
void hermit_b_1_strike_begin(Actor *self);
void hermit_b_1_health_check(Actor *self);
void hermit_b_1_strike_end(Actor *self);
void hermit_b_1_strike(Actor *self);
void hermit_b_1_glide_back(Actor *self);
void hermit_b_1_jump_about(Actor *self);
void hermit_b_1_blow_up(Actor *self);
void hermit_b_1_fuse_begin(Actor *self, s32 more);
void hermit_b_1_flash();
Actor *hermit_b_2_make(void);
void hermit_b_2(Actor *self);
void hermit_b_2_strike_end(Actor *self);
void hermit_b_2_swell_begin(Actor *self, s32 more);

EFFECT(HermitB1Effect, s32 picture; s32 pad60; s32 unused_64;)

Actor *hermit_b_1_make(void) {
    Actor *self = actor_add(hermit_b_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x19);
    actor_reset_info(self);
    self->scale_y = self->scale_z = 0x800;
    self->scale_x = 0x800;
    self->model = &hermit_b_body_1;
    return self;
}

void hermit_b_1(Actor *self) {
    actor_run_script(self, hermit_b_1_scripts);
}

void hermit_b_1_strike_begin(Actor *self) {
    self->flags |= 0x20;
    self->y = 0;
    self->dy = -0x8000;
    self->wait = 0x10;
}

void hermit_b_1_health_check(Actor *self) {
    if (actor_health_percent(self) < 0x33) {
        actor_set_state(self, 6);
    }
}

void hermit_b_1_strike_end(Actor *self) {
    Actor *target;
    target = nearest_target(self, 0x8c000, 0x1000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[37], 0);
        actor_hit(self, target, 0x8c000, -0x1000, 0);
        my->speed = -0xa000;
        self->wait = 0xf;
        self->dy = -0x2000;
        my->slow_down = -0xccc;
        my->has_hit = 1;
        sound_play(0x12d, 0, (s32)self);
        actor_next_state(self);
        return;
    }
    sound_play(0x1802, 0, (s32)self);
    self->wait = 0xf;
    my->speed = 0;
    my->has_hit = 0;
    my->slow_down = 0;
    actor_set_state(self, 4);
}

void hermit_b_1_strike(Actor *self) {
    if (--self->wait == 0) {
        self->scale_y = self->scale_x = 0xb33;
    } else {
        self->scale_y = self->scale_x = 0x800;
    }
    self->y += self->dy;
    self->dy += 0xccc;
    if ((u16)self->wait >= 6) {
        actor_walk_to(self, g_actors, 0x6000, 0x80);
    }
}

void hermit_b_1_glide_back(Actor *self) {
    u32 wait;
    if ((my->speed != 0) || (self->y != 0)) {
        self->dx = (fixed_mul_cos_sin(my->speed, 0, self->angle));
        self->dz = fixed_mul_cos_cos(my->speed, 0, self->angle);
        if ((my->speed != 0) && (contact_any(self, g_actors, 0) == 0)) {
            actor_move(self);
        }
        if (my->speed) {
            my->speed += 0x980;
            if (my->speed >= 0) {
                my->speed = 0;
            }
        }
        self->y += self->dy;
        self->dy += 0x999;
        if (self->y > 0) {
            self->y = 0;
            self->flags &= ~0x20;
        }
    } else {
        wait = self->wait;
        wait -= 1;
        self->wait = wait;
        if (!(wait & 0xffff)) {
            actor_set_state(self, 1);
        }
    }
}

void hermit_b_1_jump_about(Actor *self) {
    self->y += self->dy;
    self->dy += 0x999;
    if (self->y > 0) {
        self->y = 0;
        self->dy = -0x7000;
    }
}

/* Hits everybody near it. */
void hermit_b_1_blow_up(Actor *self) {
    Actor *next;
    Actor *other;
    BigEffect *effect;
    u16 n;
    for (n = 0; n < 8; n++) {
        effect = big_effect_add(self, hermit_b_1_flash);
        if (effect) {
            effect->x = self->x;
            effect->z = self->z;
        }
    }
    sound_play(0x1800, 0x200, (s32)self);
    actor_set_attack(self, g_enemy_powers[38], 1);
    other = g_actors;
    do {
        if ((self != other) && (other->model != 0) && !(other->flags & 0x1000) && (actor_distance(self, other) < 0x64000)) {
            actor_hit(self, other, 0, -0x1000, 0);
        }
        next = other + 1;
        other = next;
    } while ((u32)next < (u32)&g_actors[15]);
    actor_remove(self);
}

void hermit_b_1_fuse_begin(Actor *self, s32 unused) {
    my->swell_step = 0;
    my->unused_58 = 3;
    my->unused_59 = 0;
    self->dy = 0;
    sound_play(0xaa6f, 0x200, (s32)self);
}

/* Two lights that fly apart from the middle. */
void hermit_b_1_flash(HermitB1Effect *self) {
    Vec3 at, size;
    s32 up, way;
    if (!(self->state & STARTED)) {
        self->picture = 0;
        self->unused_64 = 0;
        way = random_next() & 0xff0;
        up = random_next() & 0xff0;
        actor_set_speed(-((random_next() & 0x3c000) + 0x2000), (s16)up, (s16)way, (Actor *)self);
        self->size.x = self->speed.x;
        self->size.y = self->speed.y;
        self->size.z = self->speed.z;
        self->speed.x *= 2;
        self->speed.y *= 2;
        self->speed.z *= 2;
        self->state |= STARTED | MAY_END;
    }
    size.x = size.y = size.z = 0x1000;
    at.x = self->at.x + self->speed.x;
    at.y = self->at.y + self->speed.y;
    at.z = self->at.z + self->speed.z;
    thing_draw(self, 0, g_light_model, &self->turn, &at, &size, (self->picture + 0x17), 2, 0, 0);
    at.x = self->at.x - self->speed.x;
    at.y = self->at.y - self->speed.y;
    at.z = self->at.z - self->speed.z;
    thing_draw(self, 0, g_light_model, &self->turn, &at, &size, (self->picture + 0x17), 2, 0, 0);
    self->speed.x += self->size.x;
    self->speed.y += self->size.y;
    self->speed.z += self->size.z;
    if (++self->picture == 9) {
        big_effect_clear(self);
    }
}

Actor *hermit_b_2_make(void) {
    Actor *self = actor_add(hermit_b_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x23);
    actor_reset_info(self);
    self->model = &hermit_b_body_2;
    return self;
}

void hermit_b_2(Actor *self) {
    actor_run_script(self, hermit_b_2_scripts);
}

void hermit_b_2_strike_end(Actor *self) {
    Actor *target;
    target = nearest_target(self, 0x8c000, 0x1000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[47], 0);
        actor_hit(self, target, 0x8c000, -0x1000, 0);
        my->speed = -0xa000;
        self->wait = 5;
        self->dy = 0;
        my->slow_down = -0xccc;
        my->has_hit = 1;
        sound_play(0x12d, 0, (s32)self);
        actor_next_state(self);
        return;
    }
    sound_play(0x1802, 0, (s32)self);
    self->wait = 0x19;
    my->speed = 0;
    my->has_hit = 0;
    my->slow_down = 0;
    actor_set_state(self, 4);
}

void hermit_b_2_swell_begin(Actor *self, s32 unused) {
    self->flags = (s32)(self->flags | 0x1000);
    my->swell_step = 0;
    my->swell_count = 0;
    my->swell_speed = -0x2000;
    my->swell_size = 0x1000;
    my->swell_more = 0x200;
    self->wait = 4;
    self->dx = (s32)self->x;
    self->dy = (s32)self->y;
    self->dz = (s32)self->z;
    sound_play(0xaa6f, 0, (s32)self);
}

void hermit_b_1_bob(Actor *self) {
    hermit_bob(LEFT_OUT(self));
}

/* Six pieces and eight glows; hits everybody near it. */
void hermit_b_2_blow_up(Actor *self) {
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
        ray->list = hermit_b_colors_1;
        ray->kind = 0x3800;
    }
    ray = effect_add(self, hermit_piece);
    if (ray) {
        ray->x = self->x;
        ray->z = self->z;
        ray->way = 0x40000;
        ray->speed = -0x1c000;
        ray->turn[2] = 0xc00;
        ray->list = hermit_b_colors_1;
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
            ray->list = hermit_b_colors_2;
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
        actor_set_attack(self, g_enemy_powers[48], 1);
        actor_hit(self, other, 0xc8000, -0x1000, 0);
        my->count++;
    } while (++other != &g_actors[15]);
    actor_remove(self);
}
