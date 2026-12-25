#include "saturn.h"
/* Squares of the floor BF13 that tremble, spin and sway. The PlayStation version has them too (../../src/floor/bf13.c), but there every step is a whole turn,
 * so that nothing moves: see docs/saturn.md. */

typedef struct Square {
    void (*update)(struct Square *self);
    Vec3 turn;                  /* 0x04 */
    Vec3 at;                    /* 0x10 */
    s32 unused_1c;
    u8 step;                    /* 0x20 */
    u8 unused_21[15];
    s32 what;                   /* 0x30: which model of the floor, and which way it lies */
} Square;

typedef struct { u8 unused_00[0x14]; u8 (*models)[8]; } Floor;
extern Floor *g_floor;
extern u16 square_is_near_camera(Square *self);
extern Square *small_effect_add(void *update);
extern void square_draw_parts(void *model, Vec3 *turn, Vec3 *at, s32 way, void *colors);
extern void square_draw_scaled(void *model, Vec3 *turn, Vec3 *at, s32 way, void *colors, s32 x, s32 y, s32 z);

void bf13_square_draw(Square *self) {
    s32 what, far_x, far_z;
    far_x = (self->at.x & -0x800000) - (g_player.x & -0x800000);
    far_z = (self->at.z & -0x800000) - (g_player.z & -0x800000);
    if ((far_x >= -0x800000 && far_x <= 0x800000 && far_z >= -0x800000 && far_z <= 0x800000) || square_is_near_camera(self)) {
        what = self->what;
        square_draw_parts(g_floor->models[what & 0xff], &self->turn, &self->at, what & 0xc000, 0);
    }
}

void bf13_square_draw_near(Square *self) {
    s32 what, far_x, far_z;
    far_x = (self->at.x & -0x800000) - (g_player.x & -0x800000);
    far_z = (self->at.z & -0x800000) - (g_player.z & -0x800000);
    if ((far_x >= -0x800000 && far_x <= 0x800000 && far_z >= -0x800000 && far_z <= 0x800000) || square_is_near_camera(self)) {
        what = self->what;
        square_draw_scaled(g_floor->models[what & 0xff], &self->turn, &self->at, what & 0xc000, 0, 0x10000, 0x10000, 0x10000);
    }
}

void bf13_square_tremble(Square *self) {
    switch (self->step) {
    case 0:
        self->turn.x += 0x8000;
        self->turn.y += 0x8000;
        self->turn.z += 0x8000;
        break;
    case 1:
        self->turn.x -= 0x10000;
        self->turn.y -= 0x10000;
        self->turn.z -= 0x10000;
        break;
    case 2:
        self->turn.x += 0x10000;
        self->turn.y += 0x10000;
        self->turn.z += 0x10000;
        self->step = 0;
        break;
    }
    self->step++;
    bf13_square_draw(self);
}

Square *bf13_square_tremble_make(void) {
    Square *self = small_effect_add(bf13_square_tremble);
    if (self) {
        return self;
    }
    return 0;
}

void bf13_square_spin(Square *self) {
    self->turn.z += 0xa0000;
    bf13_square_draw(self);
}

Square *bf13_square_spin_make(void) {
    Square *self = small_effect_add(bf13_square_spin);
    if (self) {
        return self;
    }
    return 0;
}
