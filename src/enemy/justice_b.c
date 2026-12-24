#include "creature.h"

/* Justice, number 11: the kinds that come in other places. They whirl about and throw something that bursts; the rest is in
 * justice.c. */

CREATURE(JusticeB, u8 picture; u8 step; u16 pad5a; union { struct { s8 walk_wait_s8; u8 time_left; u8 hit_wait; u8 hits_left; }; struct { u8 walk_wait; u8 pad5d; u16 pad5e; }; }; s32 pad60[2]; s32 from;)
#define my ((JusticeB *)self)

extern void justice_puffs_ring();
extern void justice_puffs_column();
extern __declspec(data) Model justice_b_body_1;
extern __declspec(data) Model justice_b_body_2;
extern __declspec(data) s32 *justice_b_scripts[];
extern s32 actor_is_off_map(Actor *actor);
extern __declspec(data) u8 g_puff_model[];
Actor *justice_b_make(void);
void justice_b(Actor *self);
void justice_b_whirl(Actor *self);
void justice_b_shot(Actor *self);

Actor *justice_b_make(void) {
    Actor *self = actor_add(justice_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x25);
    actor_reset_info(self);
    self->model = &justice_b_body_1;
    (*(s8 *)((u8 *)self + 0x67)) = 0;
    return self;
}

void justice_b(Actor *self) {
    actor_run_script(self, justice_b_scripts);
}

void justice_b_whirl(Actor *self) {
    Actor *other;
    u16 hits;
    if (!(self->flags & PARALYSED)) {
        if (my->walk_wait == 0) {
            actor_walk_to(self, g_actors, 0x7800, 0x40);
        } else {
            my->walk_wait--;
        }
        if ((my->hits_left != 0) && !(self->flags & IN_LUST) && (my->time_left != 0)) {
            if (my->hit_wait == 0) {
                my->time_left--;
                other = g_actors;
                hits = 0;
                do {
                    other = first_within(self, other, 0x50000, 0);
                    if ((other == 0) || (other->flags & 0x100)) {
                        break;
                    }
                    actor_set_attack(self, g_enemy_powers[51], 0);
                    actor_hit(self, other, 0x50000, -0x1000, 0);
                    hits++;
                } while (++other != &g_actors[15]);
                if (hits) {
                    sound_play(0x12d, 0, (s32)self);
                    my->hit_wait = 10;
                    my->walk_wait = 9;
                    my->hits_left--;
                }
            } else {
                my->hit_wait--;
            }
        }
    }
}

/* step 0: flies; 1: a moment after the burst everybody near is hit, but not who threw it. */
void justice_b_shot(Actor *self) {
    Actor *hit;
    u32 flags;
    u8 *made;
    flags = self->flags;
    if (!(flags & 1)) {
        self->flags = flags | 1;
        self->model = &justice_b_body_2;
        self->scale_x = self->scale_y = self->scale_z = 0x1000;
        TURN_TO_PLAYER(self);
        actor_set_speed((random_next() & 0x3000) + 0x6800, 0, self->angle, self);
        my->time_left = 0;
        my->walk_wait_s8 = 0;
        self->dy = -0x4800;
    }
    if (actor_is_off_map(self)) {
        actor_remove(self);
        return;
    }
    switch (my->step) {
    case 0:
        self->x += self->dx;
        self->z += self->dz;
        self->y += self->dy;
        self->dy += 0x1333;
        thing_draw(self, 0, g_puff_model, &self->turn, (Vec3 *)&self->x, &self->scale_x, (my->picture + 0x38), 0, 0, 0);
        my->picture = (my->picture + 1) & 3;
        hit = contact_any(self, g_actors, 1);
        if ((u32)hit == my->from) {
            hit = 0;
        }
        if ((self->y > 0) || (hit != 0)) {
            effect_add(self, justice_puffs_column);
            made = effect_add(self, justice_puffs_ring);
            if (made) {
                ((Actor *)made)->y = 0xa000;
            }
            made = effect_add(self, justice_puffs_ring);
            if (made) {
                ((Actor *)made)->y = 0x20000;
            }
            my->step++;
            self->wait = 5;
            sound_play(0x11d, 0x200, (s32)self);
        }
        break;
    case 1:
        if (--self->wait == 0) {
            actor_set_attack(self, g_enemy_powers[52], 1);
            hit = g_actors;
            do {
                hit = first_within(self, hit, 0x40000, 0);
                if ((hit == 0) || (hit->flags & 0x100) || ((u32)hit == my->from)) {
                    break;
                }
                actor_hit(self, hit, 0x40000, -0x1000, 0);
            } while (++hit != &g_actors[15]);
            actor_remove(self);
        }
        break;
    }
}

