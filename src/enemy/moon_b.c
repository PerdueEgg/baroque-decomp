#include "creature.h"

/* The Moon, number 18: the kinds that come in other places. The second is small. */

extern __declspec(data) Model moon_b_body_1;
extern __declspec(data) s32 *moon_b_1_scripts[];
extern __declspec(data) Model moon_b_body_2;
extern __declspec(data) s32 *moon_b_2_scripts[];
Actor *moon_b_1_make(void);
void moon_b_1(Actor *self);
void moon_b_1_drop(Actor *self);
Actor *moon_b_2_make(void);
void moon_b_2(Actor *self);
void moon_b_2_approach(Actor *self);
void moon_b_2_drop(Actor *self);

Actor *moon_b_1_make(void) {
    Actor *self = actor_add(moon_b_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 44);
    actor_reset_info(self);
    self->model = &moon_b_body_1;
    self->flags |= 0x20;
    self->y = -0x14000;
    actor_restart_picture(self);
    return self;
}

void moon_b_1(Actor *self) {
    actor_run_script(self, moon_b_1_scripts);
}

void moon_b_1_drop(Actor *self) {
    Actor *target;
    s32 dy;
    u16 wait;
    TURN_TO_PLAYER(self);
    wait = self->wait;
    switch (wait) {
    case 1:
            actor_walk_to(self, g_actors, 0x7800, 0x80);
            dy = self->dy + 0x2800;
            self->dy = dy;
            self->y += dy;
            if (self->y >= -0x10fff) {
                sound_play(0xaa94, 0, (s32)self);
                self->y = -0x11000;
                self->wait++;
                target = nearest_target(self, 0x4b000, 0, 0);
                if (target) {
                    actor_set_attack(self, g_enemy_powers[59], 0);
                    actor_hit(self, target, 0x4b000, -0x1000, 0);
                }
            }
        break;
    case 2:
        self->step++;
        if (self->step == 0xf) {
            actor_next_state(self);
            self->step = 0;
            self->y = -0x14000;
        }
        break;
    default:
            self->step++;
            if (self->step == 5) {
                self->wait++;
                self->step = 0;
                self->dy = -0xc800;
                self->dx = self->dx / 2;
                self->dz = self->dz / 2;
            }
        break;
    }
}

Actor *moon_b_2_make(void) {
    Actor *self = actor_add(moon_b_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 26);
    actor_reset_info(self);
    self->model = &moon_b_body_2;
    self->flags |= 0x20;
    self->scale_y = self->scale_z = 0x4cc;
    self->scale_x = 0x4cc;
    self->y = -0x22000;
    actor_restart_picture(self);
    return self;
}

void moon_b_2(Actor *self) {
    actor_run_script(self, moon_b_2_scripts);
}

void moon_b_2_approach(Actor *self) {
    if (!(self->flags & HELD) && (actor_sees_near(self, g_actors, 0x3c000, 0) != 0)) {
        actor_next_state(self);
    }
}

void moon_b_2_drop(Actor *self) {
    Actor *target;
    s32 dy;
    u16 wait;
    TURN_TO_PLAYER(self);
    wait = self->wait;
    switch (wait) {
    case 1:
            dy = self->dy + 0x2800;
            self->dy = dy;
            self->y += dy;
            if (self->y >= -0x1efff) {
                sound_play(0xaa94, 0, (s32)self);
                self->scale_x = self->scale_y = self->scale_z = 0x666;
                self->y = -0x1f000;
                self->wait++;
                target = nearest_target(self, 0x4b000, 0, 0);
                if (target) {
                    actor_set_attack(self, g_enemy_powers[39], 0);
                    actor_hit(self, target, 0x4b000, -0x1000, 0);
                }
            }
            actor_walk_to(self, g_actors, 0x6000, 0x80);
        break;
    case 2:
        self->step++;
        self->scale_x = self->scale_y = self->scale_z = 0x4cc;
        if (self->step == 0x17) {
            actor_next_state(self);
            self->step = 0;
            self->y = -0x22000;
        }
        break;
    default:
            self->step++;
            if (self->step == 5) {
                self->wait++;
                self->step = 0;
                self->dy = -0x6000;
                self->dx = self->dx / 2;
                self->dz = self->dz / 2;
            }
        break;
    }
}

