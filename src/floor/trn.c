#include "creature.h"

/* Only in TRN: how the floor begins, and a copy of the Magician's script call. */

extern __declspec(data) s32 *trn_magician_scripts[];
extern void room_take(u16 n, s32 take);
void trn_start(s32 self, s32 more);
void trn_magician(Actor *self);

void trn_start(s32 self, s32 unused) {
    room_take(11, 0);
}

void trn_magician(Actor *self) {
    actor_run_script(self, trn_magician_scripts);
}

