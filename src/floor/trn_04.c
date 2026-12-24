#include "creature.h"

/* Only in TRN_04: its own copies of a few functions of the Devil and the Hermit. */

CREATURE(Thing, s32 pad58[2]; u8 swell_step; u8 shaken; s16 shake; s16 size; s16 growth;)
#define my ((Thing *)self)

extern __declspec(data) s32 *trn_04_devil_scripts[];
extern __declspec(data) s32 *trn_04_hermit_scripts[];
void trn_04_devil(Actor *self);
void trn_04_hermit(Actor *self);
void trn_04_hermit_swell_begin(Actor *self, s32 more);

void trn_04_devil(Actor *self) {
    actor_run_script(self, trn_04_devil_scripts);
}

void trn_04_hermit(Actor *self) {
    actor_run_script(self, trn_04_hermit_scripts);
}

void trn_04_hermit_swell_begin(Actor *self, s32 unused) {
    self->flags = (s32)(self->flags | 0x1000);
    my->swell_step = 0;
    my->shaken = 0;
    my->shake = -0x2000;
    my->size = 0x1000;
    my->growth = 0x200;
    self->wait = 4;
    self->dx = (s32)self->x;
    self->dy = (s32)self->y;
    self->dz = (s32)self->z;
    sound_play(0xaa6f, 0, (s32)self);
}

