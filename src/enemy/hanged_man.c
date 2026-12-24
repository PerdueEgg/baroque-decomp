#include "creature.h"

/* The Hanged Man, number 12. It hangs from the ceiling, swings, and lets out a bad smell; below half of its health it falls
 * down and goes on on the ground. */

CREATURE(HangedMan, union { s32 swing; struct { u8 wait; u8 step; u8 clouds_left; u8 smelled; }; }; union { u32 reach; struct { u8 pause; u8 swings_left; s8 strike_wait_s8; u8 pad5f; }; struct { u16 pad5c; u8 strike_wait; u8 pad5f_2; }; }; union { s32 pull; struct { u8 heard; u8 pad61; u16 pad62; }; }; u8 pad64; u8 falls;)
#define my ((HangedMan *)self)

void hanged_man_wake_begin(Actor *self);
extern __declspec(data) u8 hanged_man_waits[];
void hanged_man_ground_wait_begin(Actor *self);
extern __declspec(data) Model hanged_man_body;
extern __declspec(data) s32 *hanged_man_scripts[];
extern __declspec(data) u8 hanged_man_colors[];
extern __declspec(data) u8 hanged_man_model[];
extern __declspec(data) s32 hanged_man_rises[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern u16 actor_health_percent(Actor *actor);
Actor *hanged_man_make(void);
void hanged_man(Actor *self);
void hanged_man_hang(Actor *self);
void hanged_man_smell_begin(Actor *self);
void hanged_man_keep_height(Actor *self);
void hanged_man_look_out(Actor *self);
void hanged_man_strike_begin(Actor *self);
void hanged_man_swing(Actor *self);
void hanged_man_go_begin(Actor *self);
void hanged_man_go(Actor *self);
void hanged_man_choose(Actor *self);
void hanged_man_fall_begin(Actor *self);
void hanged_man_fall(Actor *self);
void hanged_man_land(Actor *self);
void hanged_man_ground_wait(Actor *self);
void hanged_man_ground_strike_begin(Actor *self);
void hanged_man_ground_strike(Actor *self);
void hanged_man_smell(Actor *self);
void hanged_man_cloud();

EFFECT(HangedManEffect, s32 picture; s32 picture_wait;)

Actor *hanged_man_make(void) {
    Actor *self = actor_add(hanged_man, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 12);
    actor_reset_info(self);
    self->model = &hanged_man_body;
    self->flags |= 0x20;
    (*(s8 *)((u8 *)self + 0x64)) = 0;
    return self;
}

void hanged_man(Actor *self) {
    actor_run_script(self, hanged_man_scripts);
}

void hanged_man_hang(Actor *self) {
    self->y = -0x70000;
}

void hanged_man_smell_begin(Actor *self) {
    my->wait = 0x1e;
    my->step = 0;
    my->clouds_left = 0xa;
    my->smelled = 0;
    my->reach = 0xa000;
    my->heard = 0;
}

/* Lower when the player is in lust: it looks different then. */
void hanged_man_keep_height(Actor *self) {

    if (g_player.flags & IN_LUST) {
        self->y = -0x38000;
    } else {
        self->y = -0x70000;
    }
}

void hanged_man_look_out(Actor *self) {
    hanged_man_keep_height(self);
    if (((g_frame_count & 1) != (g_turn_count & 1)) && ((actor_sees_near(self, g_actors, 0x8c000, 32512) != 0) || (self->flags & 0x2100))) {
        actor_next_state(self);
    }
}

void hanged_man_wake_begin(Actor *self) {
    sound_play(0xaa79, 0, (s32)self);
    self->turn.x = 0;
    my->swing = 0x2000;
    my->pull = 0x5000;
    my->pause = 0xa;
    my->swings_left = 0x14;
    my->strike_wait = 0;
}

void hanged_man_strike_begin(Actor *self) {
    self->turn.x = 0;
    my->swing = -0x4000;
    my->pull = 0x10000;
    my->pause = 0x1a;
    my->swings_left = 0xf;
    my->strike_wait_s8 = 0xf;
}

/* To and fro; in the strike it hits on the way. pull = how hard it swings: 0x10000 in the strike. */
void hanged_man_swing(Actor *self) {
    Actor *target;
    u8 left;
    hanged_man_keep_height(self);
    if (my->strike_wait == 6) {
        sound_play(0xaa7a, 0, (s32)self);
    }
    if ((left = my->strike_wait)) {
        if (left < 12) {
            actor_walk_to(self, g_actors, 0x5000, 0x80);
        }
        if (--my->strike_wait == 0) {
            target = nearest_target(self, 0x6e000, 0x2000, 0);
            if (target) {
                actor_set_attack(self, g_enemy_powers[15], 0);
                actor_hit(self, target, 0x6e000, -0x1000, 0);
                sound_play(0xaa23, 0, (s32)self);
            }
        }
    }
    if (my->pause == 0) {
        if (self->turn.x < 0) {
            my->swing += my->pull;
        } else {
            my->swing -= my->pull;
        }
        self->turn.x += (s16)my->swing;
        if (--my->swings_left == 0) {
            if (my->pull == 0x10000) {
                actor_set_state(self, 2);
            } else {
                actor_next_state(self);
            }
            self->turn.x = 0;
            TURN_TO_PLAYER(self);
        }
    } else {
        my->pause--;
    }
}

void hanged_man_go_begin(Actor *self) {
    self->turn.x = 0;
    self->turn.z = 0;
    my->swing = 0x1000;
}

void hanged_man_go(Actor *self) {

    hanged_man_keep_height(self);
    if (actor_health_percent(self) < 0x33) {
        self->turn.z = 0;
        actor_set_state(self, 6);
        return;
    }
    if (self->turn.z < 0) {
        my->swing += 0x3000;
    } else {
        my->swing -= 0x3000;
    }
    self->turn.z += (s16)my->swing;
}

void hanged_man_choose(Actor *self) {
    if (!(self->flags & HELD)) {
        if (actor_health_percent(self) < 0x33) {
            self->turn.z = 0;
            actor_set_state(self, 6);
            return;
        }
        my->wait = 0xa;
        self->turn.z = 0;
        if ((u32)(random_bits() & 0xf) < 4) {
            actor_set_state(self, 4);
            my->step = 0xf;
            return;
        }
        actor_next_state(self);
    }
}

void hanged_man_fall_begin(Actor *self) {
    self->turn.z = 0;
    self->turn.x = 0;
    self->dy = 0;
    hanged_man_keep_height((Actor *)self);
    my->wait = 0x16;
    my->falls = 1;
}

void hanged_man_fall(Actor *self) {

    if (my->wait == 0) {
        self->dy += 0x999;
        self->y += self->dy;
        if (g_player.flags & IN_LUST) {
            if (self->y >= -0x7fff) {
                self->y = 0;
                actor_next_state(self);
            }
        } else if (self->y >= -0x43fff) {
            actor_next_state(self);
        }
    } else {
        my->wait--;
    }
}

void hanged_man_land(Actor *self) {
    if (my->falls == 0) {
        actor_set_state(self, 2);
        return;
    }
    sound_play(0x1b01, 0, (s32)self);
    self->scale_y = 0x999;
    my->wait = 0;
    my->step = 0;
    self->y = 0;
    actor_next_state(self);
}

typedef struct Waits { u16 n[13]; } Waits;

void hanged_man_ground_wait_begin(Actor *self) {
    Waits waits = *(Waits *)hanged_man_waits;
    my->wait = waits.n[my->step];
}

void hanged_man_ground_wait(Actor *self) {

    if (self->scale_y != 0x1000) {
        self->scale_y += 0x333;
        if (self->scale_y >= 0x1001) {
            self->scale_y = 0x1000;
        }
    } else {
        TURN_TO_PLAYER(self);
        if (!(self->flags & HELD)) {
            if (--my->wait == 0) {
                actor_next_state(self);
            }
        }
    }
}

void hanged_man_ground_strike_begin(Actor *self) {
    my->wait = 5;
}

void hanged_man_ground_strike(Actor *self) {
    u32 before;
    Actor *target;
    s32 next;
    if (--my->wait == 0) {
        self->turn.x = 0;
        target = nearest_target(self, 0x6e000, 0x2800, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[16], 0);
            actor_hit(self, target, 0x6e000, -0x1000, 0);
            sound_play(0xaa91, 0, (s32)self);
        } else {
            sound_play(0x1b02, 0, (s32)self);
        }
        before = my->step;
        next = before + 1;
        my->step = next;
        if ((u32)(0xff & next) >= 13) {
            my->step = 0;
        }
    } else {
        self->turn.x = 0;
    }
}

/* One cloud after the other. The smell reaches further with every frame, until it gets to the player. */
void hanged_man_smell(Actor *self) {
    BigEffect *effect;
    hanged_man_keep_height(self);
    if (my->clouds_left == 0) {
        if (--my->wait == 0) {
            actor_next_state(self);
        }
    } else {
        if (--my->wait == 0) {
            if (my->heard == 0) {
                sound_play(0x1b03, 0, (s32)self);
                my->heard++;
            }
            my->wait = 3;
            if (--my->clouds_left == 0) {
                my->wait = 0xf;
            }
            effect = big_effect_add(self, hanged_man_cloud);
            if (effect) {
                effect->x = self->x;
                effect->y = self->y + 0x20000;
                effect->z = self->z;
                ((HangedManEffect *)effect)->picture = (self->angle + 0x800) & 0xff0;
                ((HangedManEffect *)effect)->picture_wait = (s32)my->step;
                my->step ^= 1;
            }
        }
        if (((u32)my->reach < 983040) && (my->smelled == 0) && (my->clouds_left < 9)) {
            if (actor_sees_near(self, g_actors, my->reach, 0x2000)) {
                actor_set_attack(self, 0, CAUSES(PARALYSED));
                actor_hit(self, g_actors, 0x82000, -0x1000, 0);
                my->smelled++;
                return;
            }
            my->reach = my->reach + 0xf000;
        }
    }
}

void hanged_man_cloud(HangedManEffect *self) {
    s32 way;
    s32 side;
    if (!(self->state & STARTED)) {
        self->at.y = -0x40000;
        way = ((random_next() & 0x1f0) - 0x100) * 2;
        way = (self->picture + way) & 0xff0;
        self->speed.x = fixed_mul_cos_sin(-0x4000, 0, (s16)way);
        self->speed.z = fixed_mul_cos_cos(-0x4000, 0, (s16)way);
        self->speed.y = hanged_man_rises[(random_bits() & 7)];
        if (self->picture_wait == 0) {
            side = 0xc000;
        } else {
            side = -0xc000;
        }
        self->at.x += fixed_mul_cos_sin(side, 0, (s16)(self->picture + 0x400));
        self->at.z += fixed_mul_cos_cos(side, 0, (s16)(self->picture + 0x400));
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
    thing_draw(self, 0, hanged_man_model, &self->turn, &self->at, &self->size, self->picture, 0, (s32)hanged_man_colors, 0);
    if (self->picture != 8) {
        if (--self->picture_wait == 0) {
            self->picture++;
            self->picture_wait = 4;
        }
    }
}

