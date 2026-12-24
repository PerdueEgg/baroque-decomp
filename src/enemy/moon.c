#include "creature.h"

/* The Moon, number 18. It floats in the air and drops on the player. */

extern __declspec(data) Model moon_body;
extern __declspec(data) s32 *moon_scripts[];
extern s32 actor_is_off_map(Actor *actor);
extern __declspec(data) u16 g_region;
Actor *moon_make(void);
void moon(Actor *self);
void moon_approach(Actor *self);
void moon_look_out(Actor *self);
void moon_drop(Actor *self);
void moon_drop_begin(Actor *self);

Actor *moon_make(void) {
    Actor *self = actor_add(moon, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x12);
    actor_reset_info(self);
    self->model = &moon_body;
    self->flags |= 0x20;
    self->y = -0x14000;
    actor_restart_picture(self);
    return self;
}

void moon(Actor *self) {
    if (actor_is_off_map(self)) {
        actor_remove(self);
        return;
    }
    actor_run_script(self, moon_scripts);
}

void moon_approach(Actor *self) {
    if (!(self->flags & HELD) && (actor_sees_near(self, g_actors, 0x64000, 0) != 0)) {
        actor_next_state(self);
    }
}

void moon_look_out(Actor *self) {
    s32 seen;
    seen = 0;
    if (!(g_region & 0xff00)) {
        if (distance_within(self, g_actors, 0x80000)) {
            goto block_5;
        }
    } else if ((same_room(self, g_actors) != 0xffff) || (distance_within(self, g_actors, 0x200000) != 0)) {
block_5:
        seen = 1;
    }
    if (seen) {
        self->flags |= 0x4000;
        actor_next_state(self);
    }
}

/* wait 0: a moment, 1: up and down on him, 2: rests. */
void moon_drop(Actor *self) {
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
                    actor_set_attack(self, g_enemy_powers[25], 0);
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

void moon_drop_begin(Actor *self) {
    actor_set_speed(0x3000, 0, self->angle, self);
    self->wait = 0;
    self->step = 0;
}

