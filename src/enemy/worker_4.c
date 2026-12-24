#include "creature.h"

/* Number 69: 作業天使, a working angel. Made from the drafts: most names and all "unk" words are still to be worked out. */

extern void character_stand(Actor *self);
extern __declspec(data) Model worker_4_body;
extern __declspec(data) u8 g_worker_3_offer;
Actor *worker_4_make(void);

Actor *worker_4_make(void) {
    Actor *self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x45);
    actor_reset_info(self);
    g_worker_3_offer = 0;
    self->model = &worker_4_body;
    return self;
}

