#include "creature.h"

/* The Star, number 17: the kinds that come in other places. The same as star.c with powers of their own. */

CREATURE(StarB, union { struct { u8 wait; u8 second; u16 steps; }; struct { u16 pad58; u8 walk_wait; u8 end5b; }; }; s32 speed;)
#define my ((StarB *)self)

extern __declspec(data) Model star_b_body;
extern __declspec(data) s32 *star_b_scripts[];
Actor *star_b_make(void);
void star_b(Actor *self);
void star_b_rush(Actor *self);
void star_b_strike(Actor *self);

Actor *star_b_make(void) {
    Actor *self = actor_add(star_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 43);
    actor_reset_info(self);
    self->model = &star_b_body;
    return self;
}

void star_b(Actor *self) {
    actor_run_script(self, star_b_scripts);
}

void star_b_rush(Actor *self) {
    Actor *found;
    if (my->wait) {
        if (--my->wait == 0) {
            TURN_TO_PLAYER(self);
        }
        return;
    }
    if ((self->flags & HELD) || !actor_sees_near(self, g_actors, 0x190000, 0x3000)) {
        actor_next_state(self);
        my->wait = 1;
        if (self->flags & EXHAUSTED) {
            my->speed = 0x3000;
        } else {
            my->speed = 0xa000;
        }
        return;
    }
    if (((u16)my->steps < 2) && actor_sees_near(self, g_actors, 0x78000, 0x2000)) {
        actor_set_state(self, 4);
        my->second = 0;
        TURN_TO_PLAYER(self);
        return;
    }
    if (contact_any(self, g_actors, 0) == 0) {
        if (self->flags & EXHAUSTED) {
            self->dx = fixed_mul_cos_sin(0x3000, 0, self->angle);
            self->dz = fixed_mul_cos_cos(0x3000, 0, self->angle);
        }
        actor_move(self);
        if (my->second) {
            sound_play(0xaa8d, 0, (s32)self);
        }
        my->second ^= 1;
        my->steps++;
        return;
    }
    found = nearest_target(self, 0x78000, 0x3800, 0);
    if (found && !player_in_way(self)) {
        actor_set_attack(self, g_enemy_powers[57], 0);
        if ((u16)my->steps < 4) {
            actor_hit(self, found, 0x78000, -0x1000, 0);
        } else {
            actor_hit(self, found, 0x10000, (s32)self->angle, 0xe000);
        }
        sound_play(0x12d, 0, (s32)self);
        my->wait = 0x14;
    } else {
        my->wait = 1;
    }
    my->speed = 0;
    actor_next_state(self);
}

void star_b_strike(Actor *self) {
    Actor *target;
    Actor *other;
    s16 angle;
    if (--my->wait == 0) {
        angle = self->angle;
        if (my->second) {
            self->angle ^= 0x800;
            target = nearest_target(self, 0x78000, 0x3000, 0);
            if (target) {
                actor_set_attack(self, g_enemy_powers[58], 0);
                actor_hit(self, target, 0x10000, (s32)self->angle, 0xe000);
                sound_play(0xaa91, 0, (s32)self);
            }
        } else {
            other = nearest_target(self, 0x78000, 0x2000, 0);
            if (other) {
                actor_set_attack(self, g_enemy_powers[57], 0);
                actor_hit(self, other, 0x78000, -0x1000, 0);
                sound_play(0xaa92, 0, (s32)self);
            }
        }
        self->angle = angle;
    }
    if (my->walk_wait) {
        if (my->second == 0) {
            if (--my->walk_wait < 5) {
                actor_walk_to(self, g_actors, 0x6000, 0x20);
            }
        } else {
            if ((--my->walk_wait < 5) && (contact_any(self, g_actors, 0) == 0)) {
                self->dx = fixed_mul_cos_sin(0x6000, 0, (s16)(self->angle ^ 0x800));
                self->dz = fixed_mul_cos_cos(0x6000, 0, (s16)(self->angle ^ 0x800));
                actor_move(self);
            }
        }
    }
}

