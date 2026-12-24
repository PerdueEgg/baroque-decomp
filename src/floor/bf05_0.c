#include "creature.h"
#include "palette.h"

/* Only in BF05_0: how the floor begins, and copies of creature functions. */

extern __declspec(data) u8 bf05_0_things[];
extern __declspec(data) u8 bf05_0_colors_to[];
extern __declspec(data) s32 *bf05_0_empress_b_1_scripts[];
extern __declspec(data) s32 *bf05_0_wheel_scripts[];
extern __declspec(data) s32 *bf05_0_hopper_scripts[];
extern __declspec(data) s32 *bf05_0_devil_scripts[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u8 g_cursebringer_called;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf05_0_start(void);
void bf05_0_empress_strike_end(Actor *self, u16 more);
void bf05_0_empress_b_1(Actor *self);
void bf05_0_wheel(Actor *self);
void bf05_0_hopper(Actor *self);
void bf05_0_devil(Actor *self);
void bf05_0_cursebringer_state_3(Actor *self, u16 more);
void bf05_0_cursebringer_state_1(Actor *self, u16 more);
void bf05_0_cursebringer_state_0(Actor *self, u16 more);

void bf05_0_start(void) {
    ClutFade fade;
    scene_set_floor(-0x20000);
    room_take(0, 0);
    room_take(1, 0);
    room_take(2, 1);
    room_take(3, 0);
    room_take(4, 0);
    room_take(5, 0);
    room_take(6, 0);
    room_take(7, 0);
    rooms_add_things(bf05_0_things, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(bf05_0_colors_to);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

void bf05_0_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void bf05_0_empress_b_1(Actor *self) {
    actor_run_script(self, bf05_0_empress_b_1_scripts);
}

void bf05_0_wheel(Actor *self) {
    actor_run_script(self, bf05_0_wheel_scripts);
}

void bf05_0_hopper(Actor *self) {
    actor_run_script(self, bf05_0_hopper_scripts);
}

void bf05_0_devil(Actor *self) {
    actor_run_script(self, bf05_0_devil_scripts);
}

void bf05_0_cursebringer_state_3(Actor *self, u16 unused) {
    actor_set_state(self, 3);
}

void bf05_0_cursebringer_state_1(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 1);
}

void bf05_0_cursebringer_state_0(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    g_cursebringer_called = 1;
    actor_set_state(self, 0);
}

