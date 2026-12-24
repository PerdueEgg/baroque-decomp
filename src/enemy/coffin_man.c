#include "creature.h"

/* Number 60: カンオケ男, the Coffin Man. Made from the drafts: most names and all "unk" words are still to be worked out. */

CREATURE(CoffinMan, u8 wait;)
#define my ((CoffinMan *)self)

extern __declspec(data) Model coffin_man_body;
extern __declspec(data) s32 *coffin_man_scripts[];
extern __declspec(data) u16 g_coffin_man_talks;
extern __declspec(data) u8 g_coffin_man_lesson;
extern __declspec(data) u8 g_coffin_man_gift;
extern void character_greet(Actor *actor);
Actor *coffin_man_make(void);
void coffin_man(Actor *self);

Actor *coffin_man_make(void) {
    Actor *self = actor_add(coffin_man, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 60);
    actor_reset_info(self);
    g_coffin_man_lesson = 0;
    g_coffin_man_gift = 0;
    g_coffin_man_talks = 0;
    self->model = &coffin_man_body;
    return self;
}

void coffin_man(Actor *self) {
    character_greet(self);
    actor_run_script(self, coffin_man_scripts);
    if (!(g_coffin_man_gift & 0x80) && (g_coffin_man_gift & 1)) {
        if (!(g_coffin_man_gift & 2)) {
            my->wait = 5;
            g_coffin_man_gift |= 6;
        }
        self->x += -0x10000;
        my->wait--;
        if (my->wait == 0) {
            g_coffin_man_gift |= 0x80;
        }
    }
}

