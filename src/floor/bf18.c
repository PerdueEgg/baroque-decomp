#include "creature.h"

/* Only in BF18: how the floor begins, a plate that goes up when the player steps on it, and copies of creature functions. */

CREATURE(Thing, u8 count;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 has_been_trodden_on; };
} Own;
#define own ((Own *)self)

extern void square_draw_near(Actor *self);
extern __declspec(data) u8 bf18_things[];
extern __declspec(data) s32 *bf18_fool_scripts[];
extern __declspec(data) s32 *bf18_priestess_scripts[];
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf18_start(void);
void bf18_plate_update(Actor *self);
void bf18_fool(Actor *self);
void bf18_fool_wake(Actor *self, s32 more);
void bf18_fool_throw_sound(s32 self, s32 more);
void bf18_priestess(Actor *self);

void bf18_start(void) {
    room_take(0, 0);
    room_take(1, 0);
    rooms_add_things(bf18_things, 3);
}

void bf18_plate_update(Actor *self) {
    s32 p_right;
    s32 front;
    s32 back;
    s32 left;
    s32 right;
    s32 x;
    s32 z;
    s32 p_front;
    s32 p_back;
    s32 p_left;
    Actor *player;
    front = self->z + 0x20000;
    back = self->z - 0x20000;
    left = self->x - 0x20000;
    right = self->x + 0x20000;
    player = g_actors;
    if ((g_actors->update != 0) && !(player->flags & 0x20)) {
        p_front = player->z;
        p_back = player->z;
        p_right = player->x + 0x20000;
        p_left = player->x - 0x20000;
        if ((p_left < right) && (left < p_right) && (back < p_front) && (p_back < front)) {
            ((u16 *)self)[25] = 1;
            if (own->has_been_trodden_on == 0) {
                own->has_been_trodden_on = 1;
                sound_play(0xaa3d, 0, 0);
            }
        }
    }
    if (((u16 *)self)[25]) {
        if (self->y > -0x80000) {
            self->y -= 0x14cc;
        }
    }
    square_draw_near(self);
}

void bf18_fool(Actor *self) {
    actor_run_script(self, bf18_fool_scripts);
}

void bf18_fool_wake(Actor *self, s32 unused) {
    my->count++;
    sound_play(0xaa4a, 0, (s32)self);
}

void bf18_fool_throw_sound(s32 self, s32 unused) {
    sound_play(0xaa4a, 0, self);
}

void bf18_priestess(Actor *self) {
    actor_run_script(self, bf18_priestess_scripts);
}

