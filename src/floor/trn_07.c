#include "creature.h"

/* Only in TRN_07: its own copies of a few functions of the Emperor and the Fool. */

CREATURE(Thing, u8 step; u8 wait; u8 pause; u8 has_hit; s32 reach; u8 unused_60;)
#define my ((Thing *)self)

extern __declspec(data) s32 *trn_07_emperor_scripts[];
extern __declspec(data) s32 *trn_07_fool_scripts[];
void trn_07_emperor(Actor *self);
void trn_07_emperor_breath_begin(Actor *self, s32 more);
void trn_07_fool(Actor *self);
void trn_07_fool_wake(Actor *self, s32 more);
void trn_07_fool_throw_sound(s32 self, s32 more);

void trn_07_emperor(Actor *self) {
    actor_run_script(self, trn_07_emperor_scripts);
}

void trn_07_emperor_breath_begin(Actor *self, s32 unused) {
    my->step = 0;
    my->wait = 8;
    my->pause = 0x12;
    my->has_hit = 0;
    my->reach = 0xa000;
    my->unused_60 = 0x14;
    self->y = 0x2000;
    sound_play(0x1300, 0, (s32)self);
}

void trn_07_fool(Actor *self) {
    actor_run_script(self, trn_07_fool_scripts);
}

void trn_07_fool_wake(Actor *self, s32 unused) {
    my->step++;
    sound_play(0xaa4a, 0, (s32)self);
}

void trn_07_fool_throw_sound(s32 self, s32 unused) {
    sound_play(0xaa4a, 0, self);
}

