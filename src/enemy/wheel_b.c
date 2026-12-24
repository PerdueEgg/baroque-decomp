#include "creature.h"

/* The Wheel of Fortune, number 10: the kinds that come in other places. The rest is in wheel.c. */

CREATURE(WheelB, u8 wait; u8 count;)
#define my ((WheelB *)self)

extern __declspec(data) Model wheel_b_body;
extern __declspec(data) s32 *wheel_b_scripts[];
Actor *wheel_b_make(void);
void wheel_b(Actor *self);
void wheel_b_strike(Actor *self);

/* ColielInit */
Actor *wheel_b_make(void) {
    Actor *self = actor_add(wheel_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x24);
    actor_reset_info(self);
    self->model = &wheel_b_body;
    self->start_x = (random_bits() & 0x1f) + 1;
    (*(s8 *)((u8 *)self + 0x64)) = 0;
    return self;
}

void wheel_b(Actor *self) {
    actor_run_script(self, wheel_b_scripts);
}

void wheel_b_strike(Actor *self) {
    Actor *target;
    u16 luck;
    my->count++;
    if ((my->count >= 13) && (my->count < 0x12)) {
        actor_walk_to(self, g_actors, 0x7000, 0x30);
    }
    if (--my->wait) {
        if (my->wait == 1) {
            sound_play(0x1902, 0, (s32)self);
        }
    } else {
        target = nearest_target(self, 0x82000, 0x1000, self->model->size);
        if (target) {
            luck = random_bits() & 0xf & 0xffff;
            if ((luck == 5) || (luck == 0xd)) {
                actor_set_attack(self, g_enemy_powers[49], CAUSES(POISONED));
            } else {
                actor_set_attack(self, g_enemy_powers[49], 0);
            }
            actor_hit(self, target, 0x82000, -0x1000, 0);
        }
    }
}

