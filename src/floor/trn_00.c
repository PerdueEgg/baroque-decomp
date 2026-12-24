#include "creature.h"

/* Only in TRN_00: a copy of the Moon's script call. */

extern __declspec(data) s32 *trn_00_moon_scripts[];
void trn_00_moon(Actor *self);

void trn_00_moon(Actor *self) {
    actor_run_script(self, trn_00_moon_scripts);
}

