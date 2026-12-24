#include "creature.h"
#include "palette.h"

/* Only in BF07_2: how the floor begins, and its own copies of a few functions of the Hermit, Justice and the Devil. */

CREATURE(Thing, u8 unused_58; u8 unused_59; u16 pad5a; s32 pad5c; u8 unused_60;)
#define my ((Thing *)self)

extern __declspec(data) u8 bf07_2_things[];
extern __declspec(data) u8 bf07_2_colors_to[];
extern __declspec(data) s32 *bf07_2_hermit_b_1_scripts[];
extern __declspec(data) s32 *bf07_2_justice_scripts[];
extern __declspec(data) s32 *bf07_2_devil_scripts[];
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf07_2_start(void);
void bf07_2_hermit_b_1(Actor *self);
void bf07_2_hermit_b_1_fuse_begin(Actor *self, s32 more);
void bf07_2_justice(Actor *self);
void bf07_2_devil(Actor *self);

void bf07_2_start(void) {
    ClutFade fade;
    room_take(1, 1);
    room_take(0, 0);
    room_take(2, 0);
    room_take(3, 0);
    room_take(4, 0);
    room_take(5, 0);
    room_take(6, 0);
    room_take(7, 0);
    rooms_add_things(bf07_2_things, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(bf07_2_colors_to);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

void bf07_2_hermit_b_1(Actor *self) {
    actor_run_script(self, bf07_2_hermit_b_1_scripts);
}

void bf07_2_hermit_b_1_fuse_begin(Actor *self, s32 unused) {
    my->unused_60 = 0;
    my->unused_58 = 3;
    my->unused_59 = 0;
    self->dy = 0;
    sound_play(0xaa6f, 0x200, (s32)self);
}

void bf07_2_justice(Actor *self) {
    actor_run_script(self, bf07_2_justice_scripts);
}

void bf07_2_devil(Actor *self) {
    actor_run_script(self, bf07_2_devil_scripts);
}

