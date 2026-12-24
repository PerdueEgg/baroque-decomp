#include "creature.h"

/* Only in BF18_0: copies of creature functions. */

CREATURE(Thing, u8 count;)
#define my ((Thing *)self)

extern __declspec(data) s32 *bf18_0_fool_scripts[];
extern __declspec(data) s32 *bf18_0_priestess_scripts[];
extern __declspec(data) s32 *bf18_0_moon_scripts[];
void bf18_0_fool(Actor *self);
void bf18_0_fool_wake(Actor *self, s32 more);
void bf18_0_fool_throw_sound(s32 self, s32 more);
void bf18_0_priestess(Actor *self);
void bf18_0_moon(Actor *self);

void bf18_0_fool(Actor *self) {
    actor_run_script(self, bf18_0_fool_scripts);
}

void bf18_0_fool_wake(Actor *self, s32 unused) {
    my->count++;
    sound_play(0xaa4a, 0, (s32)self);
}

void bf18_0_fool_throw_sound(s32 self, s32 unused) {
    sound_play(0xaa4a, 0, self);
}

void bf18_0_priestess(Actor *self) {
    actor_run_script(self, bf18_0_priestess_scripts);
}

void bf18_0_moon(Actor *self) {
    actor_run_script(self, bf18_0_moon_scripts);
}

