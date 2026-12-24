#include "creature.h"

/* The High Priestess, number 2: the kinds that come in other places. The rest is in priestess.c. */

CREATURE(PriestessB, u8 step; u8 pad59; u8 rush_left; u8 pad5b; union { s32 shiver; struct { u8 away; u8 end5d; u16 end5e; }; }; u16 pad60; u8 heard;)
#define my ((PriestessB *)self)

extern void priestess_sing_begin(Actor *self);
extern void priestess_push_ring();
extern __declspec(data) Model priestess_b_body;
extern __declspec(data) s32 *priestess_b_scripts[];
Actor *priestess_b_make(void);
void priestess_b(Actor *self);
void priestess_b_rush(Actor *self);
void priestess_b_vanish_begin(Actor *self);

Actor *priestess_b_make(void) {
    Actor *self = actor_add(priestess_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 28);
    actor_reset_info(self);
    self->model = &priestess_b_body;
    self->flags |= 0x20;
    (*(s8 *)((u8 *)self + 0x64)) = 0;
    self->y = -0xa000;
    return self;
}

void priestess_b(Actor *self) {
    actor_run_script(self, priestess_b_scripts);
}

/* Fan_m2 */
/* Fan_m2 */
void priestess_b_rush(Actor *self) {
    Actor *other;
    s32 dy;
    if (my->step) {
        my->step--;
        actor_walk_to(self, g_actors, 0x12000, 0x80);
    }
    if (my->rush_left) {
        my->rush_left--;
        self->dx = fixed_mul_cos_sin(0x12000, 0, self->angle);
        self->dz = fixed_mul_cos_cos(0x12000, 0, self->angle);
        other = nearest_target(self, 0x64000, 0x2000, 0);
        if (other) {
            actor_set_attack(self, g_enemy_powers[41], 0);
            actor_hit(self, other, 0x46000, -0x1000, 0);
            sound_play(0xaa91, 0, (s32)self);
            actor_set_state(self, 5);
            return;
        }
        dy = self->dy;
        self->dy = 0;
        if (contact_any(self, g_actors, 0) == 0) {
            actor_move(self);
        } else {
            my->shiver = 0xa;
            actor_next_state(self);
            return;
        }
        self->dy = dy;
    } else {
        my->shiver = 0xa;
        actor_next_state(self);
    }
}

void priestess_b_vanish_begin(Actor *self) {
    Actor *other;
    s32 way;
    priestess_sing_begin((Actor *)self);
    my->rush_left = 0xa;
    my->away = 0;
    self->dx = self->x;
    self->dz = self->z;
    big_effect_add(self, priestess_push_ring);
    other = g_actors;
    actor_set_attack(self, g_enemy_powers[41], 1);
    do {
        other = first_within(self, other, 0x96000, 0);
        if (other == 0) {
            break;
        }
        way = direction_to(self, other) << 4;
        actor_hit(self, other, 0x10000, (s16)way, 0x19000);
        my->heard++;
    } while (++other != &g_actors[15]);
}

