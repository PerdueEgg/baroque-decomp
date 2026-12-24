#include "creature.h"

/* The Star, number 17. It rushes along the corridor and pushes over whom it meets; close by it strikes, in front or with its
 * tail. */

CREATURE(Star, union { struct { u8 wait; u8 second; u16 steps; }; struct { s8 patience; u8 pad59; s16 steps_s16; }; struct { u16 pad58; u8 walk_wait; u8 pad5b; }; }; s32 speed;)
#define my ((Star *)self)

extern __declspec(data) Model star_body;
extern __declspec(data) s32 *star_scripts[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern u16 g_quake_time;
extern Actor *g_quake_actor;
Actor *star_make(void);
void star(Actor *self);
void star_strike_begin(Actor *self);
void star_look_out(Actor *self);
void star_rush_begin(Actor *self);
void star_rush(Actor *self);
void star_slow_down(Actor *self);
void star_approach(Actor *self);
void star_turn_away_begin(Actor *self);
void star_turn_away(Actor *self);
void star_strike(Actor *self);

Actor *star_make(void) {
    Actor *self = actor_add(star, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x11);
    actor_reset_info(self);
    self->model = &star_body;
    return self;
}

void star(Actor *self) {
    actor_run_script(self, star_scripts);
}

void star_strike_begin(Actor *self) {
    my->wait = 6;
    my->walk_wait = 6;
}

void star_look_out(Actor *self) {

    if (self->flags & 0x2100) {
        actor_set_state(self, 3);
        return;
    }
    if ((g_frame_count & 1) == (g_turn_count & 1)) {
        if ((g_quake_time != 0) && (distance_within(self, g_quake_actor, 0xc8000) != 0)) {
            actor_next_state(self);
        }
    } else if (!(self->flags & IN_DARKNESS) && (actor_sees_near(self, g_actors, 0x190000, 0x4800) != 0)) {
        actor_next_state(self);
    }
}

void star_rush_begin(Actor *self) {
    s32 way;
    if (self->flags & CONFUSED) {
        way = (s16)(self->angle = random_next() & 0xf80);
    } else {
        way = (s16)(self->angle = direction_to(self, g_actors) << 4);
    }
    if (self->flags & EXHAUSTED) {
        self->dx = fixed_mul_cos_sin(0x3000, 0, (s16)way);
        self->dz = fixed_mul_cos_cos(0x3000, 0, (s16)way);
    } else {
        self->dx = fixed_mul_cos_sin(0xa000, 0, (s16)way);
        self->dz = fixed_mul_cos_cos(0xa000, 0, (s16)way);
    }
    my->wait = 0xf;
    my->second = 0;
    my->steps_s16 = 0;
}

/* After four steps or more it throws over whom it meets. */
void star_rush(Actor *self) {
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
        actor_set_attack(self, g_enemy_powers[23], 0);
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

void star_slow_down(Actor *self) {

    if (my->speed) {
        self->dx = fixed_mul_cos_sin(my->speed, 0, self->angle);
        self->dz = fixed_mul_cos_cos(my->speed, 0, self->angle);
        if (contact_any(self, g_actors, 0) == 0) {
            actor_move(self);
        }
        my->speed -= 0xccc;
        if (my->speed <= 0) {
            my->speed = 0;
        }
    } else {
        if (--my->wait == 0) {
            if ((u16)my->steps >= 11) {
                my->steps = 0;
            } else {
                my->steps = 0x78;
            }
            actor_next_state(self);
        }
    }
}

/* Strikes in front (second = 0) or behind it (1), or rushes again after a while. */
void star_approach(Actor *self) {
    s16 angle;
    s32 way;
    if (!(self->flags & HELD) && (distance_within(self, g_actors, 0x190000) != 0)) {
        angle = self->angle;
        way = angle;
        way ^= 0x800;
        self->angle = way;
        if ((actor_sees_near(self, g_actors, 0x78000, 0x1800) != 0) && (player_in_way(self) == 0)) {
            actor_next_state(self);
            my->second = 1;
            self->angle = angle;
            return;
        }
        self->angle = angle;
        if ((actor_sees_near(self, g_actors, 0x78000, 0x1800) != 0) && (player_in_way(self) == 0)) {
            actor_next_state(self);
            my->second = 0;
            return;
        }
        if (my->steps) {
            my->steps--;
            return;
        }
        if ((actor_sees_near(self, g_actors, 0x190000, 0x1000) != 0) && (player_in_way(self) == 0)) {
            actor_set_state(self, 1);
        }
    }
}

void star_turn_away_begin(Actor *self) {
    self->dx = fixed_mul_cos_sin(0x2800, 0, (s16)(self->angle ^ 0x800));
    self->dz = fixed_mul_cos_cos(0x2800, 0, (s16)(self->angle ^ 0x800));
    self->angle ^= 0x800;
    my->wait = 0xf;
}

/* Goes backwards until the player is near enough for the tail. */
void star_turn_away(Actor *self) {
    if (contact_any(self, g_actors, 0) == 0) {
        actor_move(self);
    } else {
        my->patience = (s8) my->patience - 1;
    }
    if (actor_sees_near(self, g_actors, 0x78000, 0x2000)) {
        self->angle ^= 0x800;
        my->second = 1;
        actor_next_state(self);
        return;
    }
    if (actor_sees_near(self, g_actors, 0x8c000, 0x2000) == 0) {
        my->patience = (s8) my->patience - 1;
    }
    if ((s8) my->patience < 0) {
        self->angle ^= 0x800;
        actor_set_state(self, 3);
    }
}

void star_strike(Actor *self) {
    Actor *target;
    Actor *other;
    s16 angle;
    if (--my->wait == 0) {
        angle = self->angle;
        if (my->second) {
            self->angle ^= 0x800;
            target = nearest_target(self, 0x78000, 0x3000, 0);
            if (target) {
                actor_set_attack(self, g_enemy_powers[24], 0);
                actor_hit(self, target, 0x10000, (s32)self->angle, 0xe000);
                sound_play(0xaa91, 0, (s32)self);
            }
        } else {
            other = nearest_target(self, 0x78000, 0x2000, 0);
            if (other) {
                actor_set_attack(self, g_enemy_powers[23], 0);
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

