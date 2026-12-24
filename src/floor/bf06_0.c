#include "creature.h"

/* Only in BF06_0: how the floor begins, and copies of creature functions; the angel that guides goes away when he is hit or
 * given something. */

extern Actor *archangel_1_make(void);
extern __declspec(data) s32 *bf06_0_wheel_scripts[];
extern __declspec(data) s32 *bf06_0_hopper_scripts[];
extern __declspec(data) s32 *bf06_0_empress_scripts[];
extern __declspec(data) s32 *bf06_0_empress_b_1_scripts[];
extern __declspec(data) s32 *bf06_0_star_scripts[];
extern __declspec(data) u8 g_angelicus_has_given;
extern void room_take(u16 n, s32 take);
void bf06_0_start(void);
void bf06_0_wheel(Actor *self);
void bf06_0_hopper(Actor *self);
void bf06_0_empress(Actor *self);
void bf06_0_empress_strike_end(Actor *self, u16 more);
void bf06_0_empress_b_1(Actor *self);
void bf06_0_star(Actor *self);
void bf06_0_vanish(Actor *self, u16 more);
void bf06_0_vanish_if_hurt(Actor *self);

void bf06_0_start(void) {
    room_take(0, 0);
    room_take(1, 0);
    archangel_1_make();
}

void bf06_0_wheel(Actor *self) {
    actor_run_script(self, bf06_0_wheel_scripts);
}

void bf06_0_hopper(Actor *self) {
    actor_run_script(self, bf06_0_hopper_scripts);
}

void bf06_0_empress(Actor *self) {
    actor_run_script(self, bf06_0_empress_scripts);
}

void bf06_0_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void bf06_0_empress_b_1(Actor *self) {
    actor_run_script(self, bf06_0_empress_b_1_scripts);
}

void bf06_0_star(Actor *self) {
    actor_run_script(self, bf06_0_star_scripts);
}

void bf06_0_vanish(Actor *self, u16 unused) {
    self->flags |= 0x1000;
    actor_set_state(self, 1);
}

void bf06_0_vanish_if_hurt(Actor *self) {
    u32 flags;
    g_angelicus_has_given = 0;
    flags = self->flags;
    if (flags & 0x500) {
        self->flags = flags | 0x1000;
        actor_set_state(self, 1);
    }
}

