#include "creature.h"

/* Only in TRN_08: copies of three functions of the Magician. */

extern __declspec(data) u8 trn_magician_anim_1[];
extern s32 actor_animate(Actor *actor, s32 list);
void trn_08_magician_vanish_sound(s32 self, s32 more);
void trn_08_magician_next(Actor *self);
void trn_08_magician_hide_picture(Actor *self);

void trn_08_magician_vanish_sound(s32 self, s32 unused) {
    sound_play(0xaa4e, 0, self);
}

void trn_08_magician_next(Actor *self) {
    actor_next_state(self);
}

void trn_08_magician_hide_picture(Actor *self) {
    if (!(g_player.flags & IN_LUST)) {
        self->flags |= 2;
    }
    actor_animate(self, (s32)trn_magician_anim_1);
}

