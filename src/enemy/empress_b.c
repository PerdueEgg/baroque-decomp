#include "creature.h"

/* The Empress, number 3: the kinds that come in other places. The first is small and jumps along the ground, a cloud behind
 * it each time; the second is like empress.c. */

CREATURE(EmpressB, union { struct { s8 wait_s8; s8 walk_left_s8; u8 has_hit; u8 pad5b; }; struct { u8 wait; u8 walk_left; u16 pad5a; }; };)
#define my ((EmpressB *)self)

extern void empress_wobble();
extern __declspec(data) Model empress_b_body_1;
extern __declspec(data) s32 *empress_b_1_scripts[];
extern __declspec(data) u8 empress_b_model[];
extern __declspec(data) Model empress_b_body_2;
extern __declspec(data) s32 *empress_b_2_scripts[];
extern u16 g_frame_count;
extern u16 g_turn_count;
Actor *empress_b_1_make(void);
void empress_b_1(Actor *self);
void empress_b_1_cloud();
void empress_b_1_hop_begin(Actor *self);
void empress_b_1_hop(Actor *self);
void empress_b_1_look_out(Actor *self);
void empress_b_1_leap_begin(Actor *self);
void empress_b_1_leap(Actor *self);
void empress_b_1_rest_begin(Actor *self);
void empress_b_1_rest(Actor *self);
Actor *empress_b_2_make(void);
void empress_b_2(Actor *self);
void empress_b_2_strike(Actor *self);
void empress_b_2_strike_end(Actor *self, u16 more);

EFFECT(EmpressB1Effect, s32 picture; s32 picture_wait;)

Actor *empress_b_1_make(void) {
    Actor *self = actor_add(empress_b_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x18);
    actor_reset_info(self);
    self->model = &empress_b_body_1;
    self->scale_y = self->scale_z = 0x999;
    self->scale_x = 0x999;
    self->y = 0x4000;
    return self;
}

void empress_b_1(Actor *self) {
    actor_run_script(self, empress_b_1_scripts);
}

void empress_b_1_cloud(EmpressB1Effect *self) {
    Actor *owner;
    if (!(self->state & STARTED)) {
        owner = self->owner;
        self->at.x += fixed_mul_cos_sin(-0xa000, 0, owner->angle);
        self->at.z += fixed_mul_cos_cos(-0xa000, 0, owner->angle);
        self->at.y = -0xc000;
        self->speed.x = fixed_mul_cos_sin(-0x2666, 0, owner->angle);
        self->speed.z = fixed_mul_cos_cos(-0x2666, 0, owner->angle);
        self->size.x = self->size.y = self->size.z = 0x1000;
        self->picture = 5;
        self->picture_wait = 2;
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
    self->at.z += self->speed.z;
    thing_draw(self, 0, empress_b_model, &self->turn, &self->at, &self->size, self->picture, 0, 0, 0);
    if (self->picture != 8) {
        if (--self->picture_wait == 0) {
            self->picture++;
            self->picture_wait = 2;
        }
    }
}

void empress_b_1_hop_begin(Actor *self) {
    self->dy = -0x2800;
    big_effect_add(self, empress_b_1_cloud);
    self->flags |= 0x20;
    sound_play(0xaa54, 0, (s32)self);
}

void empress_b_1_hop(Actor *self) {
    self->flags |= 0x20;
    self->y += self->dy;
    self->dy += 0x333;
    if ((self->dy > 0) && (self->y >= 0x4001)) {
        self->y = 0x4000;
        self->flags &= ~0x20;
        if (!(self->flags & HELD) && (actor_sees_near(self, g_actors, 0x100000, 0x800) != 0)) {
            actor_next_state(self);
            return;
        }
        self->dy = -0x2800;
        sound_play(0xaa54, 0, (s32)self);
        big_effect_add(self, empress_b_1_cloud);
    }
    self->scale_x = self->y / 80 + 0x999;
    self->scale_y = 0x999 - self->y / 80;
}

void empress_b_1_look_out(Actor *self) {
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if (((g_frame_count & 1) != (g_turn_count & 1)) && (actor_sees_near(self, g_actors, 0x180000, 0x3800) != 0)) {
        actor_next_state(self);
    }
}

void empress_b_1_leap_begin(Actor *self) {
    my->wait_s8 = 0xa;
    my->walk_left_s8 = 0xd;
    my->has_hit = 0;
}

void empress_b_1_leap(Actor *self) {
    Actor *target;
    s32 dy;
    if (my->wait) {
        if (--my->wait == 0) {
            self->dy = -0x7000;
            self->flags |= 0x20;
            sound_play(0xaa5a, 0, (s32)self);
        }
    } else {
        if (my->walk_left) {
            my->walk_left--;
            if (my->walk_left >= 8) {
                actor_walk_to(self, g_actors, 0x9800, 0x30);
            } else {
                dy = self->dy;
                actor_set_speed(0x9800, 0, self->angle, self);
                self->dy = dy;
                if (contact_any(self, g_actors, 0) == 0) {
                    self->x += self->dx;
                    self->z += self->dz;
                }
            }
            if (my->has_hit == 0) {
                target = nearest_target(self, 0x50000, 0x1000, 0);
                if (target) {
                    my->has_hit++;
                    actor_set_attack(self, g_enemy_powers[35], 0);
                    actor_hit(self, target, 0x50000, -0x1000, 0);
                    sound_play(0xaa57, 0, (s32)self);
                }
            }
        }
        self->y += self->dy;
        self->dy += 0x1000;
        if (self->y >= 0x4001) {
            self->y = 0x4000;
            self->flags &= ~0x20;
        }
    }
}

void empress_b_1_rest_begin(Actor *self) {
    self->wait = 0xf;
}

void empress_b_1_rest(Actor *self) {
    u32 wait = self->wait;
    wait -= 1;
    self->wait = ((wait));
    if (!(0xffff & wait)) {
        actor_next_state(self);
    }
}

Actor *empress_b_2_make(void) {
    Actor *self = actor_add(empress_b_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 29);
    actor_reset_info(self);
    self->model = &empress_b_body_2;
    self->flags |= 0x20;
    return self;
}

void empress_b_2(Actor *self) {
    actor_run_script(self, empress_b_2_scripts);
}

void empress_b_2_strike(Actor *self) {
    Actor *target;
    empress_wobble(LEFT_OUT(self));
    if (--my->wait) {
        if (my->wait < 7) {
            actor_walk_to(self, g_actors, 0x6800, 0x80);
        }
    } else {
        target = nearest_target(self, 0x6e000, 0x3000, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[42], 0);
            actor_hit(self, target, 0x6e000, -0x1000, 0);
            sound_play(0xaa57, 0, (s32)self);
            return;
        }
        sound_play(0x1202, 0, (s32)self);
    }
}

void empress_b_2_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

