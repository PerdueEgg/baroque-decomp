#include "creature.h"
extern __declspec(data) u8 g_clone_1_dead;

/* Number 65: 研究天使, a research angel. Made from the drafts: most names and all "unk" words are still to be worked out. */

extern __declspec(data) Model researcher_body;
extern __declspec(data) s32 *researcher_scripts[];
extern __declspec(data) u16 g_researcher_talks;
extern __declspec(data) u8 g_researcher_state;
extern __declspec(data) u8 g_researcher_state_before;
extern __declspec(data) u8 g_clone_1_dead_which;
extern __declspec(data) u8 g_clone_1_crystal;
extern __declspec(data) u8 g_clone_1_dead_before;
extern __declspec(data) u8 g_clone_1_dead_which_before;
extern void character_greet(Actor *actor);
Actor *researcher_make(void);
void researcher(Actor *self);

Actor *researcher_make(void) {
    Actor *self;
    if ((g_clone_1_dead != 0) && (g_clone_1_crystal == 0)) {
        g_clone_1_dead = 0;
        g_clone_1_dead_before = 0;
        g_clone_1_dead_which = 0;
        g_clone_1_dead_which_before = 0;
        g_researcher_state = 0;
        g_researcher_state_before = 0;
        g_researcher_talks = 0;
    }
    if (g_researcher_state & 1) {
        return 0;
    }
    self = actor_add(researcher, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x41);
    actor_reset_info(self);
    (*(s8 *)((u8 *)self + 0x60)) = 5;
    self->model = &researcher_body;
    return self;
}

void researcher(Actor *self) {
    s32 z;
    if (!(g_researcher_state & 1)) {
        character_greet(self);
    }
    actor_run_script(self, researcher_scripts);
    if (g_researcher_state & 1) {
        z = self->z;
        if (z >= 0xbe0001) {
            self->z = z - 0x8000;
        }
    }
}

