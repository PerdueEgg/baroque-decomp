#include "creature.h"

/* The Magician, number 1: the kinds that come in other places. The rest is in magician.c. */

extern __declspec(data) u8 magician_b_anim_1[];
extern __declspec(data) Model magician_b_body;
extern __declspec(data) s32 *magician_b_scripts[];
extern s32 actor_animate(Actor *actor, s32 list);
Actor *magician_b_make(void);
void magician_b(Actor *self);
void magician_b_vanish_sound(s32 self, s32 more);
void magician_b_next(Actor *self);
void magician_b_hide_picture(Actor *self);
void magician_b_strike(Actor *self);

Actor *magician_b_make(void) {
    Actor *self = actor_add(magician_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 27);
    actor_reset_info(self);
    self->model = &magician_b_body;
    return self;
}

void magician_b(Actor *self) {
    actor_run_script(self, magician_b_scripts);
}

void magician_b_vanish_sound(s32 self, s32 unused) {
    sound_play(0xaa4e, 0, self);
}

void magician_b_next(Actor *self) {
    actor_next_state(self);
}

void magician_b_hide_picture(Actor *self) {
    if (!(g_player.flags & IN_LUST)) {
        self->flags |= 2;
    }
    actor_animate(self, (s32)magician_b_anim_1);
}

void magician_b_strike(Actor *self) {
    Actor *target;
    target = nearest_target(self, 0x5a000, 0x2000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[40], 2);
        actor_hit(self, target, 0x5a000, -0x1000, 0);
        sound_play(0x12f, 0, (s32)self);
    }
}

