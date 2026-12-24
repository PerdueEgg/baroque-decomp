#include "creature.h"

/* Only in TRN_06: a copy of the Devil's script call. */

extern __declspec(data) s32 *trn_06_devil_scripts[];
void trn_06_devil(Actor *self);

void trn_06_devil(Actor *self) {
    actor_run_script(self, trn_06_devil_scripts);
}

