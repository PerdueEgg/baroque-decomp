#include "creature.h"

/* The Devil, number 15: the kinds that come in other places. The rest is in devil.c. */

extern void devil_leap(Actor *self);
extern __declspec(data) u8 devil_b_anim_7[];
extern __declspec(data) Model devil_b_body;
extern __declspec(data) s32 *devil_b_scripts[];
extern s32 actor_animate(Actor *actor, s32 list);
Actor *devil_b_make(void);
void devil_b(Actor *self);
void devil_b_strike(Actor *self);

/* DevilInit */
Actor *devil_b_make(void) {
    Actor *self = actor_add(devil_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x29);
    actor_reset_info(self);
    self->model = &devil_b_body;
    self->wait = ((u32)(random_next() & 0x30000) >> 0x10) + 1;
    return self;
}

void devil_b(Actor *self) {
    actor_run_script(self, devil_b_scripts);
}

/* AttackDevil */
/* AttackDevil */
void devil_b_strike(Actor *self) {
    Actor *target;
    if (self->own6c == 0) {
        if (actor_animate(self, (s32)devil_b_anim_7) == 0xffff) {
            self->own6c = 1;
        }
        target = nearest_target(self, 0x6e000, 0x2000, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[56], 0);
            actor_hit(self, target, 0x6e000, -0x1000, 0);
            sound_play(0x12e, 0, (s32)self);
            self->own6c = 1;
        } else if (self->own6c) {
            sound_play(0xaa89, 0, (s32)self);
        }
        devil_leap(self);
        devil_leap(self);
        return;
    }
    actor_animate(self, (s32)devil_b_anim_7);
    self->own6c++;
    if ((u16)self->own6c >= 11) {
        self->own6c = 0;
        actor_next_state(self);
    }
}

