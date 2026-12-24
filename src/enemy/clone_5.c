#include "creature.h"

/* Number 74, in the laboratory: a copy of the player. */

extern __declspec(data) Model clone_1_body;
extern __declspec(data) s32 *clone_5_scripts[];
extern __declspec(data) u16 g_clone_5_talks_missed;
extern __declspec(data) u8 g_clone_1_crystal;
Actor *clone_5_make(void);
void clone_5(Actor *self);

Actor *clone_5_make(void) {
    Actor *self;
    if (g_clone_1_crystal) {
        return 0;
    }
    self = actor_add(clone_5, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 74);
    g_clone_5_talks_missed = 0;
    actor_reset_info(self);
    self->done[0] = 0x10;
    self->done[1] = 8;
    self->model = &clone_1_body;
    return self;
}

void clone_5(Actor *self) {
    actor_run_script(self, clone_5_scripts);
}

