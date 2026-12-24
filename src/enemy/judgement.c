#include "creature.h"

/* Judgement, number 20. It holds the player in its light and takes vitality from him; when it is in lust it gives him some.
 * */

CREATURE(Judgement, union { struct { u8 shines; u8 pad59; u16 taken; }; struct { u16 pad58; s16 taken_s16; }; }; u32 flicker; s32 wait; u32 light_y;)
#define my ((Judgement *)self)

extern __declspec(data) Model judgement_body;
extern __declspec(data) s32 *judgement_scripts[];
extern __declspec(data) u8 judgement_model[];
extern void vt_tell(void);
extern __declspec(data) u16 g_overcharged;
extern __declspec(data) s16 g_vt;
extern void vt_add(u16 amount);
extern void vt_take(u16 amount);
Actor *judgement_make(void);
void judgement(Actor *self);
void judgement_light_begin(Actor *self);
void judgement_approach(Actor *self);
void judgement_light_on(Actor *self);
void judgement_light(Actor *self);
void judgement_shrink(Actor *self);
void judgement_drop();

EFFECT(JudgementEffect, s32 far_out; s32 rise; s32 way; s32 y; s32 roll; s32 gives;)

Actor *judgement_make(void) {
    Actor *self = actor_add(judgement, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x14);
    actor_reset_info(self);
    self->model = &judgement_body;
    return self;
}

void judgement(Actor *self) {
    actor_run_script(self, judgement_scripts);
}

void judgement_light_begin(Actor *self) {
    my->shines = 0;
    my->taken_s16 = 0;
    my->flicker = 0;
}

void judgement_approach(Actor *self) {
    if (!(self->flags & PARALYSED) && (actor_sees_near(self, g_actors, 0x78000, 0) != 0)) {
        actor_next_state(self);
    }
}

void judgement_light_on(Actor *self) {
    TURN_TO_PLAYER(self);
    if (actor_sees_near(self, g_actors, 0x78000, 0x1000)) {
        my->shines = 1;
        my->flicker = 0x400;
        my->wait = 0x78;
        my->light_y = 0;
        self->dy = 0x1000;
        self->dx = 0x1000;
        sound_play(0xaa62, 0, (s32)self);
        actor_next_state(self);
        return;
    }
    actor_set_state(self, 4);
}

/* A drop flies in every frame, from the player to it or the other way. */
void judgement_light(Actor *self) {
    BigEffect *effect;
    if ((--*(u32 *)&my->wait == 0) || (actor_sees_near(self, g_actors, 0xb4000, 0x2800) == 0)) {
        sound_play(0xaa62, 0x100, 0);
        actor_next_state(self);
        return;
    }
    if (my->shines) {
        self->scale_x = self->dx;
        self->scale_y = self->dy;
        if (self->flags & IN_LUST) {
            if (self->scale_x >= 0x801) {
                self->scale_x -= 0x18;
                self->scale_y -= 0xc;
                self->dx = self->scale_x;
                self->dy = self->scale_y;
                my->light_y += 0x140;
            }
        } else {
            if (self->scale_x < 0x1800) {
                self->scale_x += 0x18;
                self->scale_y += 0xc;
                self->dx = self->scale_x;
                self->dy = self->scale_y;
                my->light_y -= 0x100;
            }
        }
        self->scale_x += my->flicker;
        self->scale_y += my->flicker;
        my->flicker ^= 0x40;
        effect = big_effect_add(self, judgement_drop);
        if (effect) {
            effect->x = self->x;
            effect->z = self->z;
            ((JudgementEffect *)effect)->way = (s32)self->angle;
            ((JudgementEffect *)effect)->y = (s32)my->light_y;
            if (self->flags & IN_LUST) {
                effect->dz = 0x2000;
            } else {
                effect->dz = -0x2000;
            }
        }
    }
    if ((my->taken += g_enemy_powers[29]) >= 0x100) {
        my->taken &= 0xff;
        if (self->flags & IN_LUST) {
            vt_add(1);
            return;
        }
        if ((g_vt != 0) && (g_overcharged == 0)) {
            vt_take(1);
            vt_tell();
        }
    }
}

/* Back to its own size. */
void judgement_shrink(Actor *self) {
    if (self->scale_x != 0x1000) {
        if (self->scale_x > 0x1000) {
            self->scale_x -= 0x100;
            self->scale_y -= 0x80;
            if (self->scale_x < 0x1000) {
                self->scale_y = self->scale_x = 0x1000;
            }
        } else {
            self->scale_x += 0x100;
            self->scale_y += 0x80;
            if (self->scale_x >= 0x1001) {
                self->scale_y = self->scale_x = 0x1000;
            }
        }
    }
}

void judgement_drop(JudgementEffect *self) {
    Vec3 at;
    Vec3 off;
    s32 speed;
    if (!(self->state & STARTED)) {
        self->y += -0x28000;
        self->roll = random_next() & 0xff0;
        if (self->speed.z > 0) {
            self->gives = 1;
            self->far_out = 0x12000;
            self->rise = -0x2000;
        } else {
            self->gives = 0;
            self->far_out = 0x50000;
            self->rise = -0x20000;
        }
        self->size.x = self->size.y = self->size.z = 0x1000;
        self->state |= STARTED;
    }
    at.x = self->at.x + fixed_mul_cos_sin(self->far_out, 0, (s16)self->way);
    at.z = self->at.z + fixed_mul_cos_cos(self->far_out, 0, (s16)self->way);
    at.y = self->y;
    vector_turn(&off, 0, self->rise, 0, self->roll, 0, self->way);
    at.x += off.x;
    at.y += off.y;
    at.z += off.z;
    thing_draw(self, 0, judgement_model + (self->gives * 0x1c), &self->turn, &at, &self->size, 0, 0, 0, 0);
    self->turn.z = (self->turn.z + 0x200) & 0xff0;
    self->far_out += self->speed.z;
    speed = self->speed.z;
    if (speed > 0) {
        self->speed.z = speed + 0x3000;
        self->rise += (self->rise >> 1);
        if ((self->rise < -0x20000) || (self->far_out >= 0x50001)) {
            big_effect_clear(self);
        }
    } else {
        self->speed.z = speed - 0x3000;
        self->rise *= 2;
        self->rise = self->rise / 3;
        if ((self->rise > 0) || (self->far_out < 0x12000)) {
            big_effect_clear(self);
        }
    }
}

