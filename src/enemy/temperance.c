#include "creature.h"

/* Temperance, number 14. It walks back and forth along the corridors and turns where it can go no further. Close by it
 * strikes three times; the fourth was meant to confuse
 * (see temperance_hit). */

CREATURE(Temperance, union { struct { u8 turning; u8 wait; u8 hits_left; u8 walk_wait; }; struct { u16 pad58; s16 turn_way; }; }; u32 way_before; s32 unused_60;)
#define my ((Temperance *)self)

extern __declspec(data) Model temperance_body;
extern __declspec(data) s32 *temperance_scripts[];
extern u16 g_frame_count;
extern u16 g_turn_count;
Actor *temperance_make(void);
void temperance(Actor *self);
void temperance_approach_begin(Actor *self);
void temperance_patrol_begin(Actor *self);
void temperance_patrol(Actor *self);
void temperance_strike_begin(Actor *self);
void temperance_strike(Actor *self);
void temperance_hit(Actor *self, s32 more);
void temperance_strike_end(Actor *self);
void temperance_approach(Actor *self);

Actor *temperance_make(void) {
    Actor *self = actor_add(temperance, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 14);
    actor_reset_info(self);
    self->model = &temperance_body;
    return self;
}

void temperance(Actor *self) {
    actor_run_script(self, temperance_scripts);
}

void temperance_approach_begin(Actor *self) {
    my->unused_60 = ((random_bits() & 0x3f) * 4) + 0x9f;
}

void temperance_patrol_begin(Actor *self) {
    self->dx = fixed_mul_cos_sin(0x2800, 0, self->angle);
    self->dz = fixed_mul_cos_cos(0x2800, 0, self->angle);
    my->turning = 0;
    my->way_before = (s32)self->angle;
}

void temperance_patrol(Actor *self) {
    s32 way;
    if (my->turning == 0) {
        if (contact_any(self, g_actors, 0) == 0) {
            actor_move(self);
        } else {
            my->turning = 1;
            my->turn_way = random_bits();
        }
    } else {
        if (my->turn_way > 0) {
            self->angle = (self->angle + 0x400) & 0xff0;
            way = (my->way_before + 0x400) & 0xff0;
        } else {
            self->angle = (self->angle - 0x400) & 0xff0;
            way = (my->way_before - 0x400) & 0xff0;
        }
        if (way == self->angle) {
            temperance_patrol_begin(self);
        }
    }
    if (((g_frame_count & 1) != (g_turn_count & 1)) && ((actor_sees_near(self, g_actors, 0x3e8000, 32512) != 0) || (self->flags & 0x2100))) {
        actor_next_state(self);
    }
}

void temperance_strike_begin(Actor *self) {
    my->turning = 5;
    my->wait = 7;
    my->hits_left = 4;
    my->walk_wait = 0;
}

void temperance_strike(Actor *self) {
    u8 wait;
    if (my->hits_left) {
        wait = my->walk_wait;
        if (wait == 0) {
            actor_walk_to(self, g_actors, 0x3800, 0x400);
        } else {
            my->walk_wait--;
        }
        if (--my->wait == 0) {
            if (--my->hits_left) {
                sound_play(0xaa83, 0, (s32)self);
            } else {
                sound_play(0xaa87, 0, (s32)self);
            }
            my->wait = 0x11;
            my->walk_wait = 12;
            if (my->hits_left) {
                temperance_hit(self, 0);
                return;
            }
            temperance_hit(self, CONFUSED);
        }
    }
}

/* effects: the fourth strike comes here with CONFUSED, which is a bit of Actor.flags. actor_set_attack takes 16 bits only, where it
 * would have to be CAUSES(CONFUSED): so nothing is left of it, and it confuses nobody. A slip in the original. */
void temperance_hit(Actor *self, s32 effects) {
    Actor *target;
    if ((effects != 0) && (g_player.flags & CONFUSED)) {
        effects = 0;
    }
    target = nearest_target(self, 0x70000, 0x2000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[19], effects);
        actor_hit(self, target, 0x70000, -0x1000, 0);
    }
}

void temperance_strike_end(Actor *self) {
    if (random_bits() & 1) {
        actor_set_state(self, 5);
        return;
    }
    actor_next_state(self);
}

void temperance_approach(Actor *self) {
    if (!(self->flags & HELD) && (actor_sees_near(self, g_actors, 0x5f000, 0) != 0)) {
        actor_next_state(self);
    }
}

