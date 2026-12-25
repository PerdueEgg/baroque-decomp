#include "creature.h"
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));
extern void bf13_world_ball_place(Actor *self);
#include "model.h"

/* Only in BF13: how the floor begins, squares that tremble, spin and sway, and copies of creature functions. */

CREATURE(Thing, s32 turn_x; s32 turn_y; s32 pad60[2]; s32 from;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 turn_step; };
    struct { u8 padw00[0x2c]; s32 what; };
} Own;
#define own ((Own *)self)

extern void square_draw_scaled(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors, s32 x, s32 y, s32 z);
extern void square_draw_near();
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) u8 bf13_things[];
extern __declspec(data) s32 *bf13_hanged_man_scripts[];
extern __declspec(data) Model bf13_body;
extern __declspec(data) s32 *bf13_world_scripts[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u8 g_cursebringer_called;
extern void actor_animation_start(Actor *actor);
extern void bf13_square_draw_near(Actor *self);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf13_start(void);
void bf13_square_tremble(Actor *self);
void bf13_square_spin(Actor *self);
void bf13_square_sway(Actor *self);
void bf13_hanged_man(Actor *self);
void bf13_world(Actor *self);
void bf13_world_throw(Actor *self);
void bf13_world_end_begin(Actor *self, s32 more);
void bf13_world_ball_place(Actor *self);
void bf13_collect_within_32(Actor *self);
void bf13_cursebringer_state_3(Actor *self, u16 more);
void bf13_cursebringer_state_1(Actor *self, u16 more);
void bf13_cursebringer_state_0(Actor *self, u16 more);
void bf13_remove(Actor *self);

void bf13_start(void) {
    scene_set_floor(0x20000);
    room_take(1, 0);
    rooms_add_things(bf13_things, 5);
}

void bf13_square_draw_near(Actor *self) {
    s32 what;
    s32 far_x;
    s32 far_z;
    far_x = (u32)(self->x & -0x800000) - (g_player.x & -0x800000);
    far_z = (u32)(self->z & -0x800000) - (g_player.z & -0x800000);
    if (((far_x >= -0x80000) && (far_x < 0x80001) && (far_z >= -0x80000) && (far_z < 0x80001)) || (actor_is_near_camera(self) != 0)) {
        what = *(s32 *)&self->pushed_way;
        square_draw_scaled((void *)&g_floor->models_b[what & 0xff], &self->turn, (Vec3 *)&self->x, what & 0xc000, 0, 0x1000, 0x1000, 0x1000);
    }
}

void bf13_square_tremble(Actor *self) {
    u8 step;
    step = own->turn_step;
    switch (step) {                              /* irregular */
    case 0:
        self->turn.x += 0x800;
        self->turn.y += 0x800;
        self->turn.z += 0x800;
        break;
    case 1:
        self->turn.x -= 0x1000;
        self->turn.y -= 0x1000;
        self->turn.z -= 0x1000;
        break;
    case 2:
        self->turn.x += 0x1000;
        self->turn.y += 0x1000;
        self->turn.z += 0x1000;
        own->turn_step = 0;
        break;
    }
    own->turn_step++;
    square_draw_near(LEFT_OUT(self));
}

void bf13_square_spin(Actor *self) {
    self->turn.z -= 0x6000;
    square_draw_near(self);
}

void bf13_square_sway(Actor *self) {
    u8 step;
    step = own->turn_step;
    switch (step) {                              /* irregular */
    case 1:
        self->turn.y += 0x1000;
        break;
    case 2:
        self->turn.y -= 0x1000;
        break;
    case 3:
        self->turn.y -= 0x1000;
        break;
    case 4:
        self->turn.y += 0x1000;
        own->turn_step = 0;
        break;
    }
    own->turn_step++;
    bf13_square_draw_near(self);
}

void bf13_hanged_man(Actor *self) {
    actor_run_script(self, bf13_hanged_man_scripts);
}

void bf13_world(Actor *self) {
    actor_run_script(self, bf13_world_scripts);
}

void bf13_world_throw(Actor *self) {
    carried_leave(self, bf13_world_ball_place);
}

void bf13_world_end_begin(Actor *self, s32 unused) {
    self->dy = 0x1000;
    self->dx = 0x1000;
    self->wait = 0x14;
    my->turn_x = 0x20000;
    my->turn_y = 4;
    sound_play(0xaaa0, 0, (s32)self);
}

void bf13_world_ball_place(Actor *self) {
    s32 from;
    from = my->from;
    self->x = ((Actor *)from)->x;
    self->z = ((Actor *)from)->z;
    self->y = -0x32000;
    self->model = &bf13_body;
    actor_animation_start(self);
}

void bf13_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf13_cursebringer_state_3(Actor *self, u16 unused) {
    actor_set_state(self, 3);
}

void bf13_cursebringer_state_1(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 1);
}

void bf13_cursebringer_state_0(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    g_cursebringer_called = 1;
    actor_set_state(self, 0);
}

void bf13_remove(Actor *self) {
    actor_remove(self);
}

