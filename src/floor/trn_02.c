#include "creature.h"

/* Only in TRN_02: a copy of the Devil's script call. */

extern __declspec(data) s32 *trn_02_devil_scripts[];
void trn_02_devil(Actor *self);

void trn_02_devil(Actor *self) {
    actor_run_script(self, trn_02_devil_scripts);
}

