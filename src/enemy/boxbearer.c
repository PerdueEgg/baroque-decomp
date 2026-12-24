#include "creature.h"

/* Number 61: 箱の者, the Boxbearer. Made from the drafts: most names and all "unk" words are still to be worked out. */

extern __declspec(data) Model boxbearer_body;
extern __declspec(data) Model bf05_body_2;
extern __declspec(data) s32 *boxbearer_scripts[];
extern __declspec(data) u16 g_boxbearer_talks_missed;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_boxbearer_offer;
extern __declspec(data) u8 g_boxbearer_state_before;
extern void character_greet(Actor *actor);
extern void item_make(void *item, u16 id);
extern void item_show(Actor *actor);
Actor *boxbearer_make(void);
void boxbearer(Actor *self);
void boxbearer_part(Actor *self);

Actor *boxbearer_make(void) {
    Actor *self = actor_add(boxbearer, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 61);
    actor_reset_info(self);
    g_boxbearer_talks_missed = 0;
    self->model = &boxbearer_body;
    g_boxbearer_offer = 0;
    return self;
}

void boxbearer(Actor *self) {
    Actor *made;
    if (g_tries == 0) {
        actor_remove(self);
        return;
    }
    if (!(g_boxbearer_state_before & 4)) {
        character_greet(self);
        actor_run_script(self, boxbearer_scripts);
        return;
    }
    made = actor_add(boxbearer_part, 0xf, 0);
    if (made) {
        item_make(made, 3591);
        actor_info(made);
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
    }
    actor_remove(self);
}

void boxbearer_part(Actor *self) {

    self->model = &bf05_body_2;
    if (self->y >= -0x27fff) {
        self->dy -= 0x333;
    } else {
        self->dy += 0x333;
    }
    self->y += self->dy;
    item_show(self);
}

