#include "creature.h"
#include "palette.h"

/* Only in BF16_0: how the floor begins, and its own copies of a few functions of the Hermit, the Emperor and the Magician. */

CREATURE(Thing, u8 step; u8 wait; u8 pause; u8 has_hit; s32 reach; u8 swell_step; u8 shaken; s16 shake; s16 size; s16 growth;)
#define my ((Thing *)self)

extern __declspec(data) u8 bf16_0_things[];
extern __declspec(data) u8 bf16_0_colors_to[];
extern __declspec(data) s32 *bf16_0_hermit_scripts[];
extern __declspec(data) s32 *bf16_0_emperor_scripts[];
extern __declspec(data) u8 bf16_0_magician_anim_1[];
extern __declspec(data) s32 *bf16_0_magician_scripts[];
extern s32 actor_animate(Actor *actor, s32 list);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf16_0_start(void);
void bf16_0_hermit(Actor *self);
void bf16_0_hermit_swell_begin(Actor *self, s32 more);
void bf16_0_emperor(Actor *self);
void bf16_0_emperor_breath_begin(Actor *self, s32 more);
void bf16_0_magician(Actor *self);
void bf16_0_magician_vanish_sound(s32 self, s32 more);
void bf16_0_magician_next(Actor *self);
void bf16_0_magician_hide_picture(Actor *self);

void bf16_0_start(void) {
    ClutFade fade;
    room_take(4, 1);
    room_take(0, 0);
    room_take(1, 0);
    room_take(2, 0);
    room_take(3, 0);
    room_take(5, 0);
    room_take(6, 0);
    room_take(7, 0);
    rooms_add_things(bf16_0_things, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(bf16_0_colors_to);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

void bf16_0_hermit(Actor *self) {
    actor_run_script(self, bf16_0_hermit_scripts);
}

void bf16_0_hermit_swell_begin(Actor *self, s32 unused) {
    self->flags = (s32)(self->flags | 0x1000);
    my->swell_step = 0;
    my->shaken = 0;
    my->shake = -0x2000;
    my->size = 0x1000;
    my->growth = 0x200;
    self->wait = 4;
    self->dx = (s32)self->x;
    self->dy = (s32)self->y;
    self->dz = (s32)self->z;
    sound_play(0xaa6f, 0, (s32)self);
}

void bf16_0_emperor(Actor *self) {
    actor_run_script(self, bf16_0_emperor_scripts);
}

void bf16_0_emperor_breath_begin(Actor *self, s32 unused) {
    my->step = 0;
    my->wait = 8;
    my->pause = 0x12;
    my->has_hit = 0;
    my->reach = 0xa000;
    my->swell_step = 0x14;
    self->y = 0x2000;
    sound_play(0x1300, 0, (s32)self);
}

void bf16_0_magician(Actor *self) {
    actor_run_script(self, bf16_0_magician_scripts);
}

void bf16_0_magician_vanish_sound(s32 self, s32 unused) {
    sound_play(0xaa4e, 0, self);
}

void bf16_0_magician_next(Actor *self) {
    actor_next_state(self);
}

void bf16_0_magician_hide_picture(Actor *self) {
    if (!(g_player.flags & IN_LUST)) {
        self->flags |= 2;
    }
    actor_animate(self, (s32)bf16_0_magician_anim_1);
}

