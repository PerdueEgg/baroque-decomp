#include "creature.h"

/* Only in BF17_0: its own copies of a few functions of the Fool, the Emperor and the Magician. */

CREATURE(Thing, u8 step; u8 wait; u8 pause; u8 has_hit; s32 reach; u8 unused_60;)
#define my ((Thing *)self)

extern __declspec(data) s32 *bf17_0_fool_scripts[];
extern __declspec(data) s32 *bf17_0_emperor_scripts[];
extern __declspec(data) u8 bf17_0_magician_anim_1[];
extern __declspec(data) s32 *bf17_0_magician_scripts[];
extern s32 actor_animate(Actor *actor, s32 list);
void bf17_0_fool(Actor *self);
void bf17_0_fool_wake(Actor *self, s32 more);
void bf17_0_fool_throw_sound(s32 self, s32 more);
void bf17_0_emperor(Actor *self);
void bf17_0_emperor_breath_begin(Actor *self, s32 more);
void bf17_0_magician(Actor *self);
void bf17_0_magician_vanish_sound(s32 self, s32 more);
void bf17_0_magician_next(Actor *self);
void bf17_0_magician_hide_picture(Actor *self);

void bf17_0_fool(Actor *self) {
    actor_run_script(self, bf17_0_fool_scripts);
}

void bf17_0_fool_wake(Actor *self, s32 unused) {
    my->step++;
    sound_play(0xaa4a, 0, (s32)self);
}

void bf17_0_fool_throw_sound(s32 self, s32 unused) {
    sound_play(0xaa4a, 0, self);
}

void bf17_0_emperor(Actor *self) {
    actor_run_script(self, bf17_0_emperor_scripts);
}

void bf17_0_emperor_breath_begin(Actor *self, s32 unused) {
    my->step = 0;
    my->wait = 8;
    my->pause = 0x12;
    my->has_hit = 0;
    my->reach = 0xa000;
    my->unused_60 = 0x14;
    self->y = 0x2000;
    sound_play(0x1300, 0, (s32)self);
}

void bf17_0_magician(Actor *self) {
    actor_run_script(self, bf17_0_magician_scripts);
}

void bf17_0_magician_vanish_sound(s32 self, s32 unused) {
    sound_play(0xaa4e, 0, self);
}

void bf17_0_magician_next(Actor *self) {
    actor_next_state(self);
}

void bf17_0_magician_hide_picture(Actor *self) {
    if (!(g_player.flags & IN_LUST)) {
        self->flags |= 2;
    }
    actor_animate(self, (s32)bf17_0_magician_anim_1);
}

