#include "creature.h"

/* Number 71, in the laboratory: a copy of the player. */

extern __declspec(data) Model clone_1_body;
extern __declspec(data) s32 *clone_2_scripts[];
extern __declspec(data) u16 g_clone_2_talks_missed;
extern __declspec(data) u8 g_clone_1_crystal;
Actor *clone_2_make(void);
void clone_2(Actor *self);

Actor *clone_2_make(void) {
    Actor *self;
    if (g_clone_1_crystal) {
        return 0;
    }
    self = actor_add(clone_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x47);
    actor_reset_info(self);
    g_clone_2_talks_missed = 0;
    self->done[0] = 2;
    self->done[1] = 5;
    self->model = &clone_1_body;
    return self;
}

void clone_2(Actor *self) {
    actor_run_script(self, clone_2_scripts);
}

