#include "creature.h"

/* The High Priestess, number 2. It rushes at the player with its fan, or sings: who hears it gets confused, unless the
 * bone "ears" is at work. When it is hit while singing it pushes everybody away, climbs up and comes back in another room. */

CREATURE(Priestess, union { struct { u8 step; u8 count; u8 rush_left; u8 hit_singing; }; s32 speed; }; union { u32 shiver; struct { u8 away; u8 end5d; u16 end5e; }; }; u8 pause; u8 wait; u8 heard; u8 rise_left; u8 has_sung;)
#define my ((Priestess *)self)

void priestess_vanish_begin(Actor *self);
extern __declspec(data) Model priestess_body;
extern __declspec(data) s32 *priestess_scripts[];
extern __declspec(data) s32 priestess_pictures[];
extern __declspec(data) u16 g_ears_time;
extern s32 actor_put_in_room(Actor *actor, u16 room);
extern u8 g_light_model[];
extern u32 room_find_other(Actor *actor, u16 room);
Actor *priestess_make(void);
void priestess(Actor *self);
void priestess_wait_for_hit(Actor *self);
void priestess_float(Actor *self);
void priestess_choose_begin(Actor *self);
void priestess_choose(Actor *self);
void priestess_rush(Actor *self);
void priestess_rush_end(Actor *self);
void priestess_glide_back_begin(Actor *self);
void priestess_glide_back(Actor *self);
void priestess_sing_begin(Actor *self);
void priestess_sing(Actor *self);
void priestess_sing_end(Actor *self);
void priestess_push_ring();
void priestess_spark();
void priestess_vanish(Actor *self);
void priestess_approach(Actor *self);

EFFECT(PriestessEffect, s32 step; s32 pad60; s32 step_wait;)
EFFECT(PriestessEffectB, s32 step; s32 unused_60; s32 landed;)

Actor *priestess_make(void) {
    Actor *self = actor_add(priestess, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 2);
    actor_reset_info(self);
    self->model = &priestess_body;
    self->flags |= 0x20;
    (*(s8 *)((u8 *)self + 0x64)) = 0;
    self->y = -0xa000;
    return self;
}

void priestess(Actor *self) {
    actor_run_script(self, priestess_scripts);
}

void priestess_wait_for_hit(Actor *self) {
    if (self->flags & 0x2100) {
        actor_next_state(self);
    }
}

void priestess_float(Actor *self) {

    if (self->y >= -0x5fff) {
        self->dy -= 0x11e;
    } else {
        self->dy += 0x11e;
    }
    self->y += self->dy;
}

void priestess_choose_begin(Actor *self) {
    my->count = 5;
    my->rush_left = 8;
}

/* After a moment: sings, but never twice in a row, or rushes. */
void priestess_choose(Actor *self) {

    if (my->hit_singing) {
        actor_set_state(self, 7);
        return;
    }
    if (--my->count == 0) {
        if ((my->has_sung == 0) && !(g_player.flags & CONFUSED)) {
            if ((u32)(random_bits() & 0xff) >= 0x56) {
                my->has_sung = 0;
                actor_next_state(self);
                sound_play(0x1101, 0, (s32)self);
                return;
            }
            my->has_sung = 1;
            actor_set_state(self, 6);
            return;
        }
        my->step = 5;
        my->has_sung = 0;
        actor_next_state(self);
        sound_play(0x1101, 0, (s32)self);
    }
}

/* Fan_m2 */
/* Fan_m2 */
void priestess_rush(Actor *self) {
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
            actor_set_attack(self, g_enemy_powers[2], 0);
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

/* FanInit_m5 */
/* FanInit_m5 */
void priestess_rush_end(Actor *self) {

    if (--my->shiver == 0) {
        actor_set_state(self, 1);
    }
}

void priestess_glide_back_begin(Actor *self) {
    my->speed = -0x2000;
    my->shiver = 5;
}

void priestess_glide_back(Actor *self) {
    s32 dy;
    u32 speed;
    self->dx = fixed_mul_cos_sin(my->speed, 0, self->angle);
    self->dz = fixed_mul_cos_cos(my->speed, 0, self->angle);
    dy = self->dy;
    self->dy = 0;
    if (contact_any(self, g_actors, 0) == 0) {
        actor_move(self);
    }
    self->dy = dy;
    speed = my->speed;
    if (speed) {
        my->speed = speed + 0x100;
        return;
    }
    if (--my->shiver == 0) {
        actor_set_state(self, 1);
    }
}

void priestess_sing_begin(Actor *self) {
    self->dx = (s32)self->y;
    self->dz = 0;
    my->step = 0;
    my->count = 0;
    my->hit_singing = 0;
    my->shiver = 0;
    my->pause = 0x20;
    my->wait = 0x1e;
    my->heard = 0;
    my->rise_left = 0x19;
}

/* Trembles up and down; everybody who hears it is hit once. */
void priestess_sing(Actor *self) {
    Actor *other;
    if (my->count == 0) {
        my->shiver += 0x80;
        if ((u32)my->shiver >= 0x1801) {
            my->count++;
        }
    } else {
        if (my->shiver) {
            my->shiver -= 0x80;
        }
    }
    switch (my->step) {
    case 0:
        self->y = self->dx + self->dz;
        break;
    case 1:
        self->y = self->dx - self->dz;
        if (my->rise_left) {
            self->dz += 0x100;
            my->rise_left--;
        } else {
            self->dz -= 0x100;
            if (self->dz < 0) {
                self->dz = 0;
            }
        }
        break;
    }
    my->step ^= 1;
    if (self->flags & 0x100) {
        my->hit_singing = 1;
    }
    if ((my->pause == 0) && (my->wait == 0)) {
        if (my->heard == 0) {
            other = g_actors;
            do {
                other = first_within(self, other, 0xdc000, 0);
                if (other == 0) {
                    break;
                }
                if (g_ears_time) {
                    actor_set_attack(self, 0, 0);
                } else {
                    actor_set_attack(self, 0, CAUSES(CONFUSED));
                }
                actor_hit(self, other, 0xdc000, -0x1000, 0);
                my->heard++;
            } while (++other != &g_actors[15]);
        }
    } else if (my->pause) {
        if (--my->pause == 0) {
            sound_play(0x1100, 0, (s32)self);
        }
    } else {
        my->wait--;
    }
}

void priestess_sing_end(Actor *self) {
    self->y = self->dx;
    TURN_TO_PLAYER(self);
    actor_set_state(self, 1);
}

/* A ring of sixteen lights that opens. */
void priestess_push_ring(PriestessEffect *self) {
    Vec3 at, to, size;
    s32 way;
    u16 n;
    s32 v;
    if (!(self->state & STARTED)) {
        self->at.y = -0x6000;
        self->step = 5;
        self->step_wait = 3;
        self->speed.x = 0;
        self->speed.y = 0;
        self->speed.z = -0xc000;
        self->size.x = self->speed.x;
        self->size.y = self->speed.y;
        self->size.z = self->speed.z;
        self->speed.x *= 2;
        self->speed.y *= 2;
        self->speed.z *= 2;
        self->state |= STARTED | MAY_END;
        sound_play(0x126, 0, (s32)self);
    }
    size.x = size.y = size.z = 0x2800;
    way = 0;
    for (n = 0; n < 8; n++) {
        vector_turn(&to, 0, 0, self->speed.z, 0, 0, (s16)way);
        at.x = self->at.x + to.x;
        at.y = self->at.y + to.y;
        at.z = self->at.z + to.z;
        thing_draw(self, 0, g_light_model, &self->turn, &at, &size, (self->step + 0x17), 2, 0, 0);
        at.x = self->at.x - to.x;
        at.y = self->at.y - to.y;
        at.z = self->at.z - to.z;
        thing_draw(self, 0, g_light_model, &self->turn, &at, &size, (self->step + 0x17), 2, 0, 0);
        way += 0x100;
    }
    self->speed.x += self->size.x;
    self->speed.y += self->size.y;
    self->speed.z += self->size.z;
    v = self->size.x += -(self->size.x / 6);
    if (v < 0) {
        v = -v;
    }
    if (v < 0x199) {
        self->size.x = 0;
    }
    v = self->size.z += -(self->size.z / 6);
    if (v < 0) {
        v = -v;
    }
    if (v < 0x199) {
        self->size.z = 0;
    }
    if (--self->step_wait == 0) {
        self->step_wait = 3;
        if (++self->step == 9) {
            big_effect_clear(self);
        }
    }
}

/* Pushes everybody away. */
void priestess_vanish_begin(Actor *self) {
    Actor *other;
    s32 way;
    priestess_sing_begin((Actor *)self);
    my->rush_left = 0xa;
    my->away = 0;
    self->dx = self->x;
    self->dz = self->z;
    big_effect_add(self, priestess_push_ring);
    other = g_actors;
    actor_set_attack(self, g_enemy_powers[2], 1);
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

/* Falls down from it, and runs along the ground. */
void priestess_spark(PriestessEffectB *self) {
    s32 way;
    s32 way_b;
    if (!(self->state & STARTED)) {
        way = random_bits() & 0xff0;
        self->at.x += fixed_mul_cos_sin(-0x2000, 0, way);
        self->at.z += fixed_mul_cos_cos(-0x2000, 0, way);
        self->at.y -= 0x8000;
        self->speed.y = (random_next() & 0x3000) + 0x5000;
        self->speed.x = 0;
        self->speed.z = 0;
        self->size.x = self->size.y = self->size.z = 0x1800;
        self->step = 0;
        self->unused_60 = 2;
        self->landed = 0;
        self->state |= STARTED | MAY_END;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    if (self->at.y >= -0x3fff) {
        if (self->landed == 0) {
            self->landed += 1;
            self->at.y = -0x4000;
            self->speed.y = 0;
            way_b = random_bits() & 0xff0;
            self->speed.x = fixed_mul_cos_sin(-0x4000, 0, way_b);
            self->speed.z = fixed_mul_cos_cos(-0x4000, 0, way_b);
        }
    }
    if (self->speed.y) {
        self->speed.y -= 0x4cc;
        if (self->speed.y < 0) {
            self->speed.y = 0;
        }
    }
    thing_draw(self, 0, g_light_model, &self->turn, &self->at, &self->size, (priestess_pictures[self->step] + 0x17), 2, 0, 0);
    if (self->step != 6) {
        self->step += 1;
        return;
    }
    big_effect_clear(self);
}

/* Trembles, climbs out of sight, and comes down again in another room. */
void priestess_vanish(Actor *self) {
    BigEffect *new;
    s32 x, z, way;
    u16 room, other, n;
    if (my->away) {
        if (--my->away == 0) {
            room = map_room_at(self);
            for (n = 0; n < 10; n++) {
                other = room_find_other(self, 255);
                if (room != other) {
                    break;
                }
            }
            actor_put_in_room(self, other);
            self->y = -0xa000;
            self->dy = 0;
            actor_set_state(self, 0);
            self->flags &= ~0x1000;
        }
    } else if (my->rush_left) {
        if (--my->rush_left == 0) {
            sound_play(0xaa50, 0, (s32)self);
        }
    } else {
        x = self->x - self->dx;
        z = self->z - self->dz;
        if (x < 0) {
            x = -x;
        }
        if (z < 0) {
            z = -z;
        }
        if ((x > 0x3000) || (z > 0x3000)) {
            self->dx = self->x;
            self->dz = self->z;
        }
        if (my->step) {
            self->x = self->dx;
            self->z = self->dz;
        } else {
            way = random_bits() & 0xff0;
            self->x = self->dx + fixed_mul_cos_sin(0x1000, 0, (s16)way);
            self->z = self->dz + fixed_mul_cos_cos(0x1000, 0, (s16)way);
        }
        my->step ^= 1;
        if (my->count == 0x1e) {
            self->y -= my->shiver;
            if ((u32)my->shiver < 0x3000) {
                my->shiver += 0x200;
            }
        } else {
            my->count++;
        }
        for (n = 0; n < 2; n++) {
            new = big_effect_add(self, priestess_spark);
            if (new) {
                new->x = self->x + fixed_mul_cos_sin(-0x10000, 0, (s16)((self->angle + 0x400) & 0xff0));
                new->y = self->y;
                new->z = self->z + fixed_mul_cos_cos(-0x10000, 0, (s16)((self->angle + 0x400) & 0xff0));
            }
            new = big_effect_add(self, priestess_spark);
            if (new) {
                new->x = self->x + fixed_mul_cos_sin(-0x10000, 0, (s16)((self->angle + 0xc00) & 0xff0));
                new->y = self->y;
                new->z = self->z + fixed_mul_cos_cos(-0x10000, 0, (s16)((self->angle + 0xc00) & 0xff0));
            }
        }
        if (self->y < -0x50000) {
            self->flags |= 0x1000;
        }
        if (self->y < -0x96000) {
            my->away = 0x32;
            actor_next_state(self);
        }
    }
}

void priestess_approach(Actor *self) {
    if (!(self->flags & HELD) && (actor_sees_near(self, g_actors, 0x96000, 0) != 0)) {
        actor_next_state(self);
    }
}

