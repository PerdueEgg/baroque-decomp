#include "creature.h"
#include "model.h"

/* Only in BF15_0: how the floor begins, a press as wide as a room (the same as in bf17.c), and the Hermit's own copy of a
 * function. */

CREATURE(Thing, s32 pad58[2]; u8 swell_step; u8 shaken; s16 shake; s16 size; s16 growth;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 is_set; u8 press_step; u8 press_wait; u8 swing; };
    struct { u8 padh00[0x32]; u16 side; };
    struct { u8 padw00[0x24]; s32 height; s32 width; s32 what; u8 padw30[0x28]; s32 w58; u8 padw5c[0x4]; s32 w60; };
} Own;
#define own ((Own *)self)

extern void enemy_flatten(Actor *self);
extern __declspec(data) s32 bf15_0_falls[];
void bf15_0_wide_press_update(Actor *self);
extern void square_draw_scaled(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors, s32 x, s32 y, s32 z);
void square_draw_near_too(Actor *self);
extern __declspec(data) u8 bf15_0_things[];
extern __declspec(data) s32 *bf15_0_hermit_scripts[];
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf15_0_start(void);
void bf15_0_hermit(Actor *self);
void bf15_0_hermit_swell_begin(Actor *self, s32 more);

void bf15_0_start(void) {
    room_take(2, 0);
    room_take(5, 0);
    rooms_add_things(bf15_0_things, 5);
}

void square_draw_near_too(Actor *self) {
    s32 which;
    s32 far_x;
    s32 far_z;
    far_x = (u32)(self->x & -0x800000) - (g_player.x & -0x800000);
    far_z = (u32)(self->z & -0x800000) - (g_player.z & -0x800000);
    if (((far_x >= -0x80000) && (far_x < 0x80001) && (far_z >= -0x80000) && (far_z < 0x80001)) || (actor_is_near_camera(self) != 0)) {
        which = *(s32 *)&self->pushed_way;
        square_draw_scaled((void *)&g_floor->models_b[which & 0xff], &self->turn, (Vec3 *)&self->x, which & 0xc000, 0, self->dz, (s32)self->flags, *(s32 *)&self->look);
    }
}

void bf15_0_wide_press_update(Actor *self) {
    Actor *other;
    s32 x, z;
    s32 front, back, left, right;
    s32 o_front, o_back, px, px2;
    x = self->x;
    z = self->z;
    self->x += 0x40000;
    front = self->z + 0x20000;
    back = self->z - 0x20000;
    left = self->x - 0x80000;
    right = self->x + 0x80000;
    o_front = g_player.z + 0x20000;
    o_back = g_player.z - 0x20000;
    px = g_player.x;
    px2 = g_player.x;
    if (own->is_set == 0) {
        own->width = own->height = 0x1000;
        own->is_set = 1;
    }
    if ((own->press_step == 0) && (px < right) && (left < px2) && (back < o_front) && (o_back < front)) {
        own->press_step = 1;
    }
    if (own->press_step == 1) {
        if (own->press_wait >= 7) {
            sound_play(0xaa43, 0, (s32)self);
            own->press_wait = 0;
        } else {
            own->press_wait++;
        }
        if (own->height >= 0x333) {
            own->height -= 0x7a;
            self->y -= 0x1000;
        } else {
            own->press_step = 2;
            own->press_wait = 0;
            self->dx = 0;
        }
    }
    if (own->press_step == 2) {
        if (own->press_wait >= 60) {
            if (!((back < o_front) && (o_back < front))) {
                self->dx = (s32)g_floor->shapes[own->what & 0xff];
                own->press_step = 3;
                own->press_wait = 0;
                sound_play(0xaaad, 0, (s32)self);
            }
        } else {
            own->press_wait++;
        }
    }
    if (own->press_step == 3) {
        if (own->height <= 0x1800) {
            own->height += 0x199;
            self->y += 0x4000;
            if (own->height >= 0xccc) {
                other = &g_actors[1];
                do {
                    s32 p_right, p_left;
                    o_front = other->z + 0x10000;
                    o_back = other->z - 0x10000;
                    p_right = other->x;
                    p_left = other->x;
                    if ((p_left < right) && (left < p_right) && (back < o_front) && (o_back < front)) {
                        if (!(other->flags & 0x1000)) {
                            other->flags |= 0x1000;
                            ((Own *)other)->w58 = ((Own *)other)->w60 = 0x1000;
                            other->update = (void *)enemy_flatten;
                        }
                    }
                } while (++other < &g_actors[15]);
            }
        } else {
            own->press_step = 4;
            sound_play(0xaa91, 0, (s32)self);
        }
    }
    if (own->press_step == 4) {
        if (own->height >= 0x17ae) {
            own->height -= 0x66;
            self->y -= 0xe66;
        } else {
            own->press_step = 5;
        }
    }
    if (own->press_step == 5) {
        if (own->height < 0x199a) {
            own->height += 0x66;
            self->y += 0xe66;
        } else {
            own->press_step = 6;
        }
    }
    if (own->what & 0x100) {
        if (own->press_step == 6) {
            own->press_step = 7;
        }
        sound_play(0xaa41, 0, 0);
        own->swing = 3;
    }
    if (own->swing) {
        if (own->swing & 1) {
            self->z -= bf15_0_falls[own->swing] << 0xc;
            self->turn.x -= (s16)(bf15_0_falls[own->swing] << 4);
        } else {
            self->z += bf15_0_falls[own->swing] << 0x10;
            self->turn.x += (s16)(bf15_0_falls[own->swing] << 4);
        }
        own->swing--;
    }
    switch (own->side) {
    case 0:
        self->dz = 0xf85;
        self->x -= 0x42000;
        break;
    case 1:
        self->dz = 0xb85;
        self->x -= 0x32000;
        break;
    case 2:
        self->dz = 0xf85;
        self->x -= 0x3a000;
        break;
    case 3:
        self->dz = 0xf85;
        self->x -= 0x3a000;
        break;
    }
    square_draw_near_too(self);
    switch (own->side) {
    case 0:
        self->dz = 0xf85;
        self->x += 0x7c000;
        break;
    case 1:
        self->dz = 0xf85;
        self->x += 0x6c000;
        break;
    case 2:
        self->dz = 0xf85;
        self->x += 0x7c000;
        break;
    case 3:
        self->dz = 0xb85;
        self->x += 0x6c000;
        break;
    }
    square_draw_near_too(self);
    self->x = x;
    self->z = z;
    self->turn.x = 0;
}

void bf15_0_hermit(Actor *self) {
    actor_run_script(self, bf15_0_hermit_scripts);
}

void bf15_0_hermit_swell_begin(Actor *self, s32 unused) {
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

