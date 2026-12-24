#include "creature.h"

/* Only in TRN_01: copies of functions of the Empress, the hopper and the Wheel. */

extern __declspec(data) s32 *trn_01_empress_scripts[];
extern __declspec(data) s32 *trn_01_hopper_scripts[];
extern __declspec(data) s32 *trn_01_wheel_scripts[];
void trn_01_empress(Actor *self);
void trn_01_empress_strike_end(Actor *self, u16 more);
void trn_01_hopper(Actor *self);
void trn_01_wheel(Actor *self);

void trn_01_empress(Actor *self) {
    actor_run_script(self, trn_01_empress_scripts);
}

void trn_01_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void trn_01_hopper(Actor *self) {
    actor_run_script(self, trn_01_hopper_scripts);
}

void trn_01_wheel(Actor *self) {
    actor_run_script(self, trn_01_wheel_scripts);
}

