#include "creature.h"

/* Only in BF17: how the floor begins, a press as wide as a room, and its own copies of functions of the Emperor and the angel
 * of curses. */

CREATURE(Thing, u8 step; u8 wait; u8 pause; u8 has_hit; s32 reach; u8 unused_60;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 is_set; u8 press_step; u8 press_wait; u8 swing; };
    struct { u8 padh00[0x32]; u16 side; };
    struct { u8 padw00[0x24]; s32 height; s32 width; s32 what; u8 padw30[0x28]; s32 w58; u8 padw5c[0x4]; s32 w60; };
} Own;
#define own ((Own *)self)

extern void square_draw_near_too(Actor *self);
extern void enemy_flatten(Actor *self);
extern __declspec(data) s32 bf17_falls[];
void wide_press_update(Actor *self);
extern __declspec(data) u8 bf17_things[];
extern __declspec(data) s32 *bf17_emperor_scripts[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u8 g_cursebringer_called;
extern void rooms_add_things(void *more, u16 count);
void bf17_start(s32 self, u16 more);
void bf17_emperor(Actor *self);
void bf17_emperor_breath_begin(Actor *self, s32 more);
void bf17_cursebringer_state_3(Actor *self, u16 more);
void bf17_cursebringer_state_1(Actor *self, u16 more);
void bf17_cursebringer_state_0(Actor *self, u16 more);

void bf17_start(s32 self, u16 unused) {
    rooms_add_things(bf17_things, 3);
}

/* Two plates side by side. press_step: 0 = waits for the player, 1 = goes up, 2 = waits until nobody stands below, 3 = comes down
 * and flattens the creatures there, 4 and 5 = it bounces, 6 = lies there; a blow makes it swing (swing). */
void wide_press_update(Actor *self) {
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
            self->z -= bf17_falls[own->swing] << 0xc;
            self->turn.x -= (s16)(bf17_falls[own->swing] << 4);
        } else {
            self->z += bf17_falls[own->swing] << 0xc;
            self->turn.x += (s16)(bf17_falls[own->swing] << 4);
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

void bf17_emperor(Actor *self) {
    actor_run_script(self, bf17_emperor_scripts);
}

void bf17_emperor_breath_begin(Actor *self, s32 unused) {
    my->step = 0;
    my->wait = 8;
    my->pause = 0x12;
    my->has_hit = 0;
    my->reach = 0xa000;
    my->unused_60 = 0x14;
    self->y = 0x2000;
    sound_play(0x1300, 0, (s32)self);
}

void bf17_cursebringer_state_3(Actor *self, u16 unused) {
    actor_set_state(self, 3);
}

void bf17_cursebringer_state_1(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 1);
}

void bf17_cursebringer_state_0(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    g_cursebringer_called = 1;
    actor_set_state(self, 0);
}

