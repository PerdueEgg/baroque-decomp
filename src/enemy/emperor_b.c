#include "creature.h"

/* The Emperor, number 4: the kinds that come in other places. The rest is in emperor.c. */

CREATURE(EmperorB, u8 step; u8 wait; u8 pause; u8 has_hit; s32 reach; u8 unused_60;)
#define my ((EmperorB *)self)

extern __declspec(data) Model emperor_b_body;
extern __declspec(data) s32 *emperor_b_scripts[];
Actor *emperor_b_make(void);
void emperor_b(Actor *self);
void emperor_b_breath_begin(Actor *self, s32 more);
void emperor_b_strike(Actor *self);

Actor *emperor_b_make(void) {
    Actor *self = actor_add(emperor_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 30);
    actor_reset_info(self);
    self->model = &emperor_b_body;
    self->done[0] = 0;
    self->done[1] = 0xc;
    return self;
}

void emperor_b(Actor *self) {
    actor_run_script(self, emperor_b_scripts);
}

void emperor_b_breath_begin(Actor *self, s32 unused) {
    my->step = 0;
    my->wait = 8;
    my->pause = 0x12;
    my->has_hit = 0;
    my->reach = 0xa000;
    my->unused_60 = 0x14;
    self->y = 0x2000;
    sound_play(0x1300, 0, (s32)self);
}

void emperor_b_strike(Actor *self) {
    Actor *target;
    my->step++;
    target = nearest_target(self, 0xa0000, 0x2000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[43], 0);
        actor_hit(self, target, 0xa0000, -0x1000, 0);
    }
    actor_next_state(self);
}

