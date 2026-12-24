#include "creature.h"

/* Number 73, in the laboratory: a copy of the player. */

extern void clone_4(Actor *self);
extern __declspec(data) s32 *clone_4_scripts[];
extern __declspec(data) Model clone_1_body;
extern __declspec(data) u16 g_clone_4_talks_missed;
extern __declspec(data) u8 g_clone_1_crystal;
void clone_4(Actor *self);
Actor *clone_4_make(void);

void clone_4(Actor *self) {
    actor_run_script(self, clone_4_scripts);
}

Actor *clone_4_make(void) {
    Actor *self;
    if (g_clone_1_crystal) {
        return 0;
    }
    self = actor_add(clone_4, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x49);
    actor_reset_info(self);
    g_clone_4_talks_missed = 0;
    self->done[0] = 8;
    self->done[1] = 0x14;
    self->model = &clone_1_body;
    return self;
}

