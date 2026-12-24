#include "creature.h"

/* Only in TRN_03: a copy of the Devil's script call. */

extern __declspec(data) s32 *trn_03_devil_scripts[];
void trn_03_devil(Actor *self);

void trn_03_devil(Actor *self) {
    actor_run_script(self, trn_03_devil_scripts);
}

