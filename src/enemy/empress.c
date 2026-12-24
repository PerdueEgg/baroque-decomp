#include "creature.h"

/* The Empress, number 3. It hops along like something soft, strikes, and lets out clouds while it backs off; always when it
 * has a stomach ache. */

CREATURE(Empress, u8 wait; u8 clouds_left; u8 pause; u8 has_hit; u32 reach; union { s32 strikes_again; struct { s16 from_x; s16 from_z; }; }; s32 speed;)
#define my ((Empress *)self)

extern __declspec(data) Model empress_body;
extern __declspec(data) s32 *empress_scripts[];
extern __declspec(data) u8 empress_model[];
extern __declspec(data) s32 empress_rises[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern u16 actor_health_percent(Actor *actor);
Actor *empress_make(void);
void empress(Actor *self);
void empress_look_out(Actor *self);
void empress_sleep_begin(Actor *self);
void empress_sleep(Actor *self);
void empress_wobble(Actor *self);
void empress_strike_begin(Actor *self);
void empress_strike(Actor *self);
void empress_strike_end(Actor *self, u16 more);
void empress_clouds_begin(Actor *self);
void empress_cloud();
void empress_clouds(Actor *self);
void empress_flee_begin(Actor *self);
void empress_flee(Actor *self);
void empress_choose(Actor *self);

EFFECT(EmpressEffect, s32 picture; s32 picture_wait;)

Actor *empress_make(void) {
    Actor *self = actor_add(empress, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 3);
    actor_reset_info(self);
    self->model = &empress_body;
    self->flags |= 0x20;
    return self;
}

void empress(Actor *self) {
    actor_run_script(self, empress_scripts);
}

void empress_look_out(Actor *self) {
    s32 room;
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if (((g_frame_count & 1) != (g_turn_count & 1)) && ((room = map_room_at(self) & 0xffff, (room == map_room_at(g_actors))) || (actor_sees_near(self, g_actors, 0x140000, 0x4800) != 0))) {
        actor_next_state(self);
    }
}

void empress_sleep_begin(Actor *self) {
    self->y = -0x5000;
}

/* Up and down a little, flatter and wider at the bottom. */
void empress_sleep(Actor *self) {
    s32 y;
    s32 y_too;
    if (self->y >= -0x27ff) {
        my->speed -= 0x7a;
    } else {
        my->speed += 0x7a;
    }
    self->y += my->speed;
    y = self->y;
    self->scale_x = ((y + 0x2800) / 70) + 0x1000;
    y_too = self->y;
    self->scale_y = 0x1000 - (((y_too + 0x2800) / 90));
}

/* The same, but more. */
void empress_wobble(Actor *self) {
    s32 y;
    s32 y_too;
    if (self->y >= -0x27ff) {
        my->speed -= 0x7a;
    } else {
        my->speed += 0x7a;
    }
    self->y += my->speed;
    y = self->y;
    self->scale_x = ((y + 0x2800) / 30) + 0x1000;
    y_too = self->y;
    self->scale_y = 0x1000 - (((y_too + 0x2800) / 40));
}

void empress_strike_begin(Actor *self) {
    if ((my->strikes_again == 0) || (actor_sees_near(self, g_actors, 0x5a000, 0x3000) != 0)) {
        my->wait = 0xa;
        my->strikes_again = 1;
        return;
    }
    my->strikes_again = 0;
    actor_set_state(self, 1);
}

void empress_strike(Actor *self) {
    Actor *target;
    empress_wobble(self);
    if (--my->wait) {
        if (my->wait < 7) {
            actor_walk_to(self, g_actors, 0x6800, 0x80);
        }
    } else {
        target = nearest_target(self, 0x6e000, 0x3000, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[3], 0);
            actor_hit(self, target, 0x6e000, -0x1000, 0);
            sound_play(0xaa57, 0, (s32)self);
            return;
        }
        sound_play(0x1202, 0, (s32)self);
    }
}

void empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void empress_clouds_begin(Actor *self) {
    long back;
    my->wait = 0;
    my->clouds_left = 8;
    my->pause = 0xe;
    my->has_hit = 0;
    my->reach = 0xa000;
    my->from_x = (s16)((s32)self->x >> 0xc);
    my->from_z = (s16)((s32)self->z >> 0xc);
    back = (self->angle + 0x800) & 0xff0;
    self->dx = fixed_mul_cos_sin(0x7000, 0, back);
    self->dz = fixed_mul_cos_cos(0x7000, 0, back);
    self->dy = 0;
}

void empress_cloud(EmpressEffect *self) {
    s32 way;
    if (!(self->state & STARTED)) {
        way = ((random_next() & 0x3f0) - 0x200) * 2;
        way = (self->picture + way) & 0xff0;
        self->speed.x = fixed_mul_cos_sin(-0x4800, 0, (s16)way);
        self->speed.z = fixed_mul_cos_cos(-0x4800, 0, (s16)way);
        self->speed.y = empress_rises[(random_bits() & 7)];
        self->size.x = self->size.y = self->size.z = 0x1000;
        self->picture = 5;
        self->picture_wait = 4;
        self->turn.z = random_next() & 0xf80;
        self->state |= STARTED | MAY_END;
    }
    if (self->size.z < 0xf000) {
        self->size.x = self->size.y = self->size.z += 0xb33;
    } else {
        big_effect_clear(self);
        return;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    thing_draw(self, 0, empress_model, &self->turn, &self->at, &self->size, self->picture, 0, 0, 0);
    if (self->picture != 8) {
        if (--self->picture_wait == 0) {
            self->picture++;
            self->picture_wait = 4;
        }
    }
}

/* The clouds reach further with every frame, until they get to the player; counted from where it began. */
void empress_clouds(Actor *self) {
    BigEffect *effect;
    s32 x;
    s32 z;
    empress_wobble(self);
    if (my->pause) {
        if (--my->pause == 0) {
            sound_play(0x1200, 0, (s32)self);
        }
    } else {
        if (contact_any(self, g_actors, 0) == 0) {
            actor_move(self);
        }
        if (my->clouds_left) {
            effect = big_effect_add(self, empress_cloud);
            if (effect) {
                effect->x = self->x;
                effect->y = (self->y - 0x7001) - 0x7fff;
                effect->z = self->z;
                ((EmpressEffect *)effect)->picture = (self->angle + 0x800) & 0xff0;
            }
            my->clouds_left--;
        }
        x = self->x;
        z = self->z;
        self->x = my->from_x << 0xc;
        self->z = my->from_z << 0xc;
        if (((u32)my->reach < 778240) && (my->has_hit == 0) && (my->clouds_left < 6)) {
            if (actor_sees_near(self, g_actors, my->reach, 0x3000)) {
                actor_set_attack(self, 0, CAUSES(IN_DARKNESS));
                actor_hit(self, g_actors, 0x78000, -0x1000, 0);
                my->has_hit++;
            } else {
                my->reach = my->reach + 1 + 0x7fff;
            }
        }
        self->x = x;
        self->z = z;
    }
}

void empress_flee_begin(Actor *self) {
    self->angle ^= 0x800;
}

void empress_flee(Actor *self) {
    empress_wobble(self);
    actor_flee(self, g_actors, 0x2000, 0x80);
    if (distance_within(self, g_actors, 0x100000) == 0) {
        actor_set_state(self, 1);
        return;
    }
    if (distance_within(self, g_actors, 0x78000)) {
        actor_set_state(self, 2);
    }
}

/* Below half of its health it does something else once: it flees or lets out clouds. */
void empress_choose(Actor *self) {

    if (self->flags & HELD) {
        actor_set_state(self, 1);
        return;
    }
    if (self->flags & STOMACH_ACHE) {
        actor_set_state(self, 3);
        return;
    }
    if ((actor_health_percent(self) < 0x33) && !(self->flags & 0x80000)) {
        if (!(random_bits() & 3)) {
            self->flags |= 0x80000;
            actor_set_state(self, 3);
            return;
        }
        self->flags |= 0x80000;
        actor_next_state(self);
        return;
    }
    actor_next_state(self);
}

