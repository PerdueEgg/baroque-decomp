#include "creature.h"

/* The Emperor, number 4. It strikes with a wave that runs along the ground, or breathes out clouds. */

CREATURE(Emperor, u8 step; u8 wait; u8 pause; u8 has_hit; u32 reach; u8 unused_60; u8 pad61; u16 pad62; s32 pad64; s32 from;)
#define my ((Emperor *)self)

extern __declspec(data) Model emperor_body;
extern __declspec(data) s32 emperor_heights[];
extern __declspec(data) u8 emperor_waits[];
extern __declspec(data) s32 *emperor_scripts[];
extern __declspec(data) u8 emperor_model_1[];
extern __declspec(data) s32 emperor_rises[];
extern __declspec(data) u8 emperor_colors[];
extern __declspec(data) u8 emperor_model_2[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern s32 model_draw_near(s32 a0, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, void *colors, u16 mode);
Actor *emperor_make(void);
void emperor(Actor *self);
void emperor_breath_begin(Actor *self, s32 more);
void emperor_sleep(Actor *self);
void emperor_attack_end(Actor *self);
void emperor_choose(Actor *self);
void emperor_held(Actor *self);
void emperor_strike_wait(Actor *self);
void emperor_strike(Actor *self);
void emperor_strike_begin(Actor *self);
void emperor_breath(Actor *self);
void emperor_cloud();
void emperor_wave(Actor *self);

EFFECT(EmperorEffect, s32 picture; s32 picture_wait;)

Actor *emperor_make(void) {
    Actor *self = actor_add(emperor, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 4);
    actor_reset_info(self);
    self->model = &emperor_body;
    self->done[0] = 0;
    self->done[1] = 0xc;
    return self;
}

void emperor(Actor *self) {
    actor_run_script(self, emperor_scripts);
}

void emperor_breath_begin(Actor *self, s32 unused) {
    my->step = 0;
    my->wait = 8;
    my->pause = 0x12;
    my->has_hit = 0;
    my->reach = 0xa000;
    my->unused_60 = 0x14;
    self->y = 0x2000;
    sound_play(0x1300, 0, (s32)self);
}

/* Its body goes up and down; until it is hit or sees the player. */
void emperor_sleep(Actor *self) {

    if (--my->wait == 0) {
        my->step++;
        if (my->step == 0x11) {
            my->step = 0;
        }
        self->scale_y = emperor_heights[my->step];
        my->wait = emperor_waits[my->step];
    }
    if (self->flags & 0x2100) {
        actor_next_state(self);
        self->scale_y = 0x1000;
    } else if (((g_frame_count & 1) != (g_turn_count & 1)) && (actor_sees_near(self, g_actors, 0x100000, 0x3800) != 0)) {
        actor_next_state(self);
        self->scale_y = 0x1000;
    }
}

void emperor_attack_end(Actor *self) {
    if (self->flags & HELD) {
        actor_set_state(self, 8);
        return;
    }
    self->y = 0;
    TURN_TO_PLAYER(self);
    if (actor_sees_near(self, g_actors, 0x78000, 0x1800)) {
        emperor_choose(self);
        return;
    }
    actor_set_state(self, 2);
}

void emperor_choose(Actor *self) {
    if (self->flags & HELD) {
        actor_set_state(self, 8);
        return;
    }
    if ((u32)(random_bits() & 7) < 2) {
        actor_set_state(self, 5);
        return;
    }
    my->wait = 0xa;
    actor_next_state(self);
}

void emperor_held(Actor *self) {
    if (!(self->flags & HELD)) {
        if ((u32)(random_bits() & 7) < 2) {
            actor_set_state(self, 5);
            return;
        }
        my->wait = 0xa;
        actor_set_state(self, 3);
    }
}

void emperor_strike_wait(Actor *self) {

    if (--my->wait == 0) {
        sound_play(0xaa5a, 0, (s32)self);
    }
}

void emperor_strike(Actor *self) {
    Actor *target;
    my->step++;
    target = nearest_target(self, 0xa0000, 0x2000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[4], 0);
        actor_hit(self, target, 0xa0000, -0x1000, 0);
    }
    actor_next_state(self);
}

void emperor_strike_begin(Actor *self) {
    Actor *made;
    my->step = 0;
    made = actor_add(emperor_wave, 0x49, 0);
    if (made) {
        made->own68 = (s32)self;
        made->x = self->x;
        made->z = self->z;
        made->turn.y = self->angle;
    }
}

/* One cloud after the other. The breath reaches further with every frame, until it gets to the player. */
void emperor_breath(Actor *self) {
    BigEffect *effect;
    if (my->pause) {
        if (--my->pause == 0) {
            sound_play(0x1301, 0, (s32)self);
        }
    } else {
        my->step ^= 1;
        if (my->wait) {
            effect = big_effect_add(self, emperor_cloud);
            if (effect) {
                effect->x = self->x;
                effect->z = self->z;
                ((EmperorEffect *)effect)->picture = (self->angle + 0x800) & 0xff0;
            }
            my->wait--;
        }
        if (((u32)my->reach < 1024000) && (my->has_hit == 0) && (my->wait < 6)) {
            if (actor_sees_near(self, g_actors, my->reach, 16128)) {
                actor_set_attack(self, 0, CAUSES(IN_DARKNESS));
                actor_hit(self, g_actors, 0x78000, -0x1000, 0);
                my->has_hit++;
                return;
            }
            my->reach = my->reach + 0xf000;
        }
    }
}

void emperor_cloud(EmperorEffect *self) {
    s32 way;
    if (!(self->state & STARTED)) {
        self->at.y = -0x2e000;
        way = ((random_next() & 0x3f0) - 0x200) * 2;
        way = (self->picture + way) & 0xff0;
        self->speed.x = fixed_mul_cos_sin(-0x4800, 0, (s16)way);
        self->speed.z = fixed_mul_cos_cos(-0x4800, 0, (s16)way);
        self->speed.y = emperor_rises[(random_bits() & 7)];
        self->size.x = self->size.y = self->size.z = 0x1000;
        self->picture = 5;
        self->picture_wait = 4;
        self->turn.z = random_next() & 0xf80;
        self->state |= STARTED | MAY_END;
    }
    if (self->size.z < 0xf000) {
        self->size.x = self->size.y = self->size.z += 0xb33;
    } else {
        big_effect_clear(self);
        return;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    thing_draw(self, 0, emperor_model_1, &self->turn, &self->at, &self->size, self->picture, 0, 0, 0);
    if (self->picture != 8) {
        if (--self->picture_wait == 0) {
            self->picture++;
            self->picture_wait = 4;
        }
    }
}

/* Waits, forms, and flies on once the Emperor has struck (his step is 1). */
void emperor_wave(Actor *self) {
    Vec3 off;
    if (!(self->flags & 1)) {
        self->x += fixed_mul_cos_sin(0x19000, 0, self->turn.y);
        self->z += fixed_mul_cos_cos(0x19000, 0, self->turn.y);
        vector_turn(&off, -0x8000, 0, 0, 0, 0, self->turn.y);
        self->x += off.x;
        self->z += off.z;
        my->step = 5;
        my->wait = 6;
        my->pause = 8;
        self->y = -0x21000;
        self->scale_x = self->scale_y = self->scale_z = 0xb33;
        actor_set_speed(0xc000, 0, self->turn.y, self);
        self->flags |= 1;
    }
    if (my->pause) {
        my->pause -= 1;
        return;
    }
    model_draw_near(0, emperor_model_2 + (my->wait * 0x1c), &self->turn, (Vec3 *)&self->x, &self->scale_x, 0, 0, emperor_colors, 0);
    if (my->wait) {
        my->wait -= 1;
        return;
    }
    if (((Actor *)my->from)->flags & 0x1000) {
        actor_remove(self);
        return;
    }
    if ((*(u8 *)((u8 *)my->from + 0x58)) != 0) {
        self->x += self->dx;
        self->z += self->dz;
        self->scale_z -= 0x199;
        if (--my->step == 0) {
            actor_remove(self);
        }
    }
}

