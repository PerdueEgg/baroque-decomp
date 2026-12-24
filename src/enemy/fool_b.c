#include "creature.h"

/* The Fool, number 22: the kinds that come in other places. The rest is in fool.c. */

CREATURE(FoolB, u8 count; u8 pad59; u16 pad5a; s32 pad5c[3]; s32 from;)
#define my ((FoolB *)self)

extern __declspec(data) u8 fool_b_model[];
extern __declspec(data) Model fool_b_body;
extern __declspec(data) s32 *fool_b_scripts[];
extern void light_cross(Actor *item);
Actor *fool_b_make(void);
void fool_b(Actor *self);
void fool_b_wake(Actor *self, s32 more);
void fool_b_throw_sound(s32 self, s32 more);
void fool_b_ball(Actor *self);

Actor *fool_b_make(void) {
    Actor *self = actor_add(fool_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x30);
    actor_reset_info(self);
    self->y = -0xc000;
    self->own60 = 0;
    self->own5c = 0;
    self->own58 = 0;
    (*(s16 *)((u8 *)self + 0x64)) = 0x100;
    (*(s16 *)((u8 *)self + 0x66)) = 0x100;
    self->model = &fool_b_body;
    self->flags |= 0x1020;
    (*(s8 *)((u8 *)self + 0x5f)) = (s8) (((random_bits() & 0x1f) * 2) + 0x3c);
    return self;
}

void fool_b(Actor *self) {
    actor_run_script(self, fool_b_scripts);
}

void fool_b_wake(Actor *self, s32 unused) {
    my->count++;
    sound_play(0xaa4a, 0, (s32)self);
}

void fool_b_throw_sound(s32 self, s32 unused) {
    sound_play(0xaa4a, 0, self);
}

/* Bounces; flatter or longer as it goes up and down. One hit in eight is poison. */
void fool_b_ball(Actor *self) {
    Actor *other = (Actor *)my->from;
    if (self->model == 0) {
        if (other->flags & 0x1000) {
            actor_remove(self);
        }
    } else {
        if (actor_distance(self, g_actors) >= 0x500001) {
            actor_remove(self);
            return;
        }
        other = contact_any(self, g_actors, 1);
        if (((u32)other != 0) && ((u32)other != my->from)) {
            if (other == (Actor *)1) {
                if (contact_room_level(self)) {
                    self->flags |= 0x1000;
                    light_cross(self);
                    actor_remove(self);
                    return;
                }
                goto block_15;
            }
            if (!(other->flags & 0x1000)) {
                self->flags |= 0x1000;
                actor_set_speed(g_contact_distance, 0, self->angle, self);
                sound_play(0x12e, 0x200, (s32)self);
                if (!(random_bits() & 7)) {
                    actor_set_attack(self, g_enemy_powers[63], CAUSES(POISONED));
                } else {
                    actor_set_attack(self, g_enemy_powers[63], 0);
                }
                actor_hit(self, other, 0, (s32)self->angle, 0xa000);
                light_cross(self);
                actor_remove(self);
                return;
            }
            goto block_15;
        }
block_15:
        self->dy += 0x1666;
        actor_move(self);
        actor_info(self);
        self->pushed_way = 0;
        if ((self->dy > 0) && (self->y >= -0xefff)) {
            self->scale_x = 0x1800;
            self->scale_y = 0x2800;
            self->pushed_way = 1;
        }
        if ((self->dy < 0) && (self->y >= -0xbfff)) {
            sound_play(0xf02, 0, (s32)self);
            self->scale_x = 0x2800;
            self->scale_y = 0x1800;
            self->pushed_way = 1;
        }
        if (self->pushed_way == 0) {
            self->scale_x = 0x2000;
            self->scale_y = 0x2000;
        }
        if (self->y > 0) {
            self->y = 0;
            self->dy = -0xb333;
            self->scale_x = 0x3000;
            self->scale_y = 0x1000;
        }
        thing_draw(self, 0, fool_b_model, &self->turn, (Vec3 *)&self->x, &self->scale_x, (self->own6c & 0x3ff), ((s32)self->own6c >> 0xa), 0, 0);
    }
}

