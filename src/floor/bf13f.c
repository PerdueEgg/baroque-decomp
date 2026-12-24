#include "creature.h"
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));
extern void bf13f_world_ball_place(Actor *self);

/* Only in BF13F: how the floor begins, and copies of creature functions. */

CREATURE(Thing, s32 turn_x; s32 turn_y; s32 pad60[2]; s32 from;)
#define my ((Thing *)self)

extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) u8 bf13f_things[];
extern __declspec(data) s32 *bf13f_hanged_man_scripts[];
extern __declspec(data) s32 *bf13f_sun_scripts[];
extern __declspec(data) Model bf13f_body;
extern __declspec(data) s32 *bf13f_world_scripts[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u8 g_cursebringer_called;
extern void actor_animation_start(Actor *actor);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern void scene_set_back(s32 top, s32 bottom, s32 r, s32 g, u16 b, u16 r2, u16 g2, u16 b2);
void bf13f_start(void);
void bf13f_hanged_man(Actor *self);
void bf13f_sun(Actor *self);
void bf13f_world(Actor *self);
void bf13f_world_throw(Actor *self);
void bf13f_world_end_begin(Actor *self, s32 more);
void bf13f_world_ball_place(Actor *self);
void bf13f_collect_within_32(Actor *self);
void bf13f_cursebringer_state_3(Actor *self, u16 more);
void bf13f_cursebringer_state_1(Actor *self, u16 more);
void bf13f_cursebringer_state_0(Actor *self, u16 more);
void bf13f_remove(Actor *self);

void bf13f_start(void) {
    scene_set_floor(0x20000);
    room_take(1, 0);
    rooms_add_things(bf13f_things, 5);
    scene_set_back(0x64, 0xf0, 0, 0, 0, 0x20, 0x40, 0x60);
}

void bf13f_hanged_man(Actor *self) {
    actor_run_script(self, bf13f_hanged_man_scripts);
}

void bf13f_sun(Actor *self) {
    actor_run_script(self, bf13f_sun_scripts);
}

void bf13f_world(Actor *self) {
    actor_run_script(self, bf13f_world_scripts);
}

void bf13f_world_throw(Actor *self) {
    carried_leave(self, bf13f_world_ball_place);
}

void bf13f_world_end_begin(Actor *self, s32 unused) {
    self->dy = 0x1000;
    self->dx = 0x1000;
    self->wait = 0x14;
    my->turn_x = 0x20000;
    my->turn_y = 4;
    sound_play(0xaaa0, 0, (s32)self);
}

void bf13f_world_ball_place(Actor *self) {
    s32 from;
    from = my->from;
    self->x = ((Actor *)from)->x;
    self->z = ((Actor *)from)->z;
    self->y = -0x32000;
    self->model = &bf13f_body;
    actor_animation_start(self);
}

void bf13f_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf13f_cursebringer_state_3(Actor *self, u16 unused) {
    actor_set_state(self, 3);
}

void bf13f_cursebringer_state_1(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 1);
}

void bf13f_cursebringer_state_0(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    g_cursebringer_called = 1;
    actor_set_state(self, 0);
}

void bf13f_remove(Actor *self) {
    actor_remove(self);
}

