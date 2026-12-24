#include "creature.h"

/* Number 75: 作業天使, a working angel. Made from the drafts: most names and all "unk" words are still to be worked out. */

extern void character_stand_twin_();
extern __declspec(data) Model worker_5_body;
extern __declspec(data) u8 g_worker_5_offer;
Actor *worker_5_make(void);

Actor *worker_5_make(void) {
    Actor *self = actor_add(character_stand_twin_, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 75);
    actor_reset_info(self);
    g_worker_5_offer = 0;
    self->model = &worker_5_body;
    return self;
}

