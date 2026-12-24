#include "creature.h"

/* Number 56: 作業天使, a working angel. Made from the drafts: most names and all "unk" words are still to be worked out. */

extern void character_stand(Actor *self);
extern __declspec(data) Model worker_body;
extern __declspec(data) u8 g_worker_offer;
Actor *worker_make(void);

Actor *worker_make(void) {
    Actor *self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x38);
    actor_reset_info(self);
    g_worker_offer = 0;
    self->model = &worker_body;
    return self;
}

