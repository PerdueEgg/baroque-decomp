#include "creature.h"

/* Justice, number 11. It hops closer, whirls about itself, or throws a ball: one kind lets an item in the player's bag rot or
 * get worse, the other bursts. */

CREATURE(Justice, union { s32 hop_speed; struct { u8 picture; u8 ball_step; s8 unused_5a; u8 pad5b; }; struct { u16 pad58; u8 ball_wait; u8 pad5b_2; }; }; union { s32 hop; struct { s8 pause; u8 whirls_left; u8 whirl_wait; u8 hits_left; }; struct { u8 pause_u8; u8 pad5d; u16 pad5e; }; }; s32 pad60; u8 whirls; u8 pad65; u16 pad66; s32 from;)
#define my ((Justice *)self)

extern u8 g_say_gets_worse[], g_say_rots[];
extern s32 item_name(Item *item);
extern __declspec(data) u8 g_puff_model[];
extern __declspec(data) Model justice_body_1;
extern __declspec(data) Model justice_body_2;
extern __declspec(data) s32 *justice_scripts[];
extern __declspec(data) u8 justice_model[];
extern __declspec(data) s32 justice_ways[];
extern s32 actor_is_off_map(Actor *actor);
extern void justice_spoil(void);
void justice_puffs_ring();
void justice_puffs_column();
Actor *justice_make(void);
void justice(Actor *self);
void justice_whirl_begin(Actor *self);
void justice_throw_begin(s32 self);
void justice_hop_begin(Actor *self);
void justice_hop(Actor *self);
void justice_stand(Actor *self);
void justice_look_out(Actor *self);
void justice_choose(Actor *self);
void justice_attack_end(Actor *self);
void justice_held(Actor *self);
void justice_whirl(Actor *self);
void justice_throw(Actor *self);
void justice_curse(Actor *self);
void justice_bomb(Actor *self);
void justice_splash();

EFFECT(JusticeEffect, s32 n; s32 way; s32 lands;)

EFFECT(JusticeEffectB, s32 lit; s32 pad60[3]; s32 steps_a; s32 steps_b;)

EFFECT(JusticeEffectC, s32 lit; s32 pad60[3]; s32 steps_a; s32 steps_b;)

Actor *justice_make(void) {
    Actor *self = actor_add(justice, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 11);
    actor_reset_info(self);
    self->model = &justice_body_1;
    (*(s8 *)((u8 *)self + 0x67)) = 0;
    return self;
}

void justice(Actor *self) {
    actor_run_script(self, justice_scripts);
}

void justice_whirl_begin(Actor *self) {
    my->pause = (u16)0;
    my->whirls_left = 0x28;
    my->whirl_wait = 0;
    my->hits_left = 4;
    TURN_TO_PLAYER(self);
}

void justice_throw_begin(s32 self) {
    sound_play(0x1a00, 0, self);
    my->pause = 0xf;
}

void justice_hop_begin(Actor *self) {
    my->hop_speed = -0x6000;
    my->hop = 0;
}

void justice_hop(Actor *self) {
    my->hop += my->hop_speed;
    if (my->hop > 0) {
        sound_play(0xaa73, 0, (s32)self);
        my->hop = 0;
        actor_next_state(self);
    } else {
        my->hop_speed += 0x1333;
    }
    self->y = my->hop;
}

void justice_stand(Actor *self) {
    self->y = 0;
}

void justice_look_out(Actor *self) {
    if (!(self->flags & PARALYSED)) {
        if ((distance_within(self, g_actors, 0x100000) != 0) && !(self->flags & (CONFUSED | IN_DARKNESS))) {
            actor_next_state(self);
            return;
        }
        actor_set_state(self, 0);
    }
}

/* Comes nearer, whirls, or throws: after four whirls it always throws. */
void justice_choose(Actor *self) {
    if (!(self->flags & PARALYSED)) {
        if (distance_within(self, g_actors, 0x200000) == 0) {
            actor_set_state(self, 0);
            return;
        }
        if (self->flags & HELD) {
            actor_set_state(self, 2);
            return;
        }
        if (distance_within(self, g_actors, 0x96000)) {
            if ((actor_sees_near(self, g_actors, 0x96000, 0x1800) != 0) && !(self->flags & HELD) && (!(random_bits() & 3) || (my->whirls == 4))) {
                actor_set_state(self, 8);
                if (random_bits() & 1) {
                    self->scale_x = -0x1000;
                }
                my->whirls = 0;
                return;
            }
            actor_set_state(self, 4);
            my->whirls++;
            return;
        }
        actor_set_state(self, 2);
    }
}

void justice_attack_end(Actor *self) {
    self->scale_x = 0x1000;
    self->angle = direction_to(self, g_actors) << 0x10;
    if (!(self->flags & PARALYSED)) {
        justice_choose(self);
        return;
    }
    actor_next_state(self);
}

/* Until it can move again. */
void justice_held(Actor *self) {
    if (!(self->flags & PARALYSED)) {
        actor_set_state(self, 2);
    }
}

void justice_whirl(Actor *self) {
    Actor *other;
    u16 hits;
    if (!(self->flags & PARALYSED)) {
        if (my->pause_u8 == 0) {
            actor_walk_to(self, g_actors, 0x7800, 0x40);
        } else {
            my->pause_u8--;
        }
        if ((my->hits_left != 0) && !(self->flags & IN_LUST) && (my->whirls_left != 0)) {
            if (my->whirl_wait == 0) {
                my->whirls_left--;
                other = g_actors;
                hits = 0;
                do {
                    other = first_within(self, other, 0x50000, 0);
                    if ((other == 0) || (other->flags & 0x100)) {
                        break;
                    }
                    actor_set_attack(self, g_enemy_powers[13], 0);
                    actor_hit(self, other, 0x50000, -0x1000, 0);
                    hits++;
                } while (++other != &g_actors[15]);
                if (hits) {
                    sound_play(0x12d, 0, (s32)self);
                    my->whirl_wait = 10;
                    my->pause_u8 = 9;
                    my->hits_left--;
                }
            } else {
                my->whirl_wait--;
            }
        }
    }
}

/* Which of the two balls it is depends on the hand. */
void justice_throw(Actor *self) {
    Actor *made;
    if (--my->pause_u8 == 0) {
        sound_play(0x1a01, 0, (s32)self);
        if (self->scale_x < 0) {
            made = actor_add(justice_bomb, 0x49, 0);
            if (made) {
                made->own68 = (s32)self;
                made->x = self->x;
                made->y = -0x28000;
                made->z = self->z;
            }
        } else {
            made = actor_add(justice_curse, 0x49, 0);
            if (made) {
                made->own6c = self->own6c;
                made->model = self->model;
                made->own68 = (s32)self;
                made->x = self->x;
                made->y = -0x28000;
                made->z = self->z;
            }
        }
    }
}

/* The ball that spoils an item. pause: 0 = flies, 1 = stands in front of the player, 2 = goes over him, 3 = lies on the
 * ground. */
void justice_curse(Actor *self) {
    Vec3 off;
    Actor *hit;
    BigEffect *effect;
    u32 flags;
    u16 n;
    u16 m;
    flags = self->flags;
    if (!(flags & 1)) {
        self->flags = flags | 1;
        self->model = &justice_body_2;
        self->scale_x = self->scale_y = self->scale_z = 0x1800;
        TURN_TO_PLAYER(self);
        actor_set_speed((random_next() & 0x3000) + 0x6800, 0, self->angle, self);
        my->pause = 0;
        my->whirls_left = (u8)((random_bits() & 1) + 6);
        self->dy = -0x4800;
        self->turn.x = 0xc40;
    }
    if (actor_is_off_map(self)) {
        actor_remove(self);
        return;
    }
    switch (my->pause_u8) {
    case 0:
        self->x += self->dx;
        self->z += self->dz;
        self->y += self->dy;
        self->dy += 0x1333;
        self->turn.x = (self->turn.x + 0x20) & 0xff0;
        if (self->y > 0) {
            for (n = 0; n < 6; n++) {
                effect = big_effect_add(self, justice_splash);
                if (effect) {
                    effect->y = -0x1000;
                    ((JusticeEffect *)effect)->n = (s32)n;
                    ((JusticeEffect *)effect)->way = (s32)self->angle;
                    ((JusticeEffect *)effect)->lands = 6;
                }
            }
            my->ball_wait = 6;
            my->pause = 3;
            self->scale_x = self->scale_y = self->scale_z = 0x1333;
            self->turn.x = 0xc00;
            self->y = -0x1000;
            sound_play(0x111, 0, (s32)self);
        }
        if (self->y < -0x14000) {
            hit = contact_any(self, g_actors, 1);
            if (((u32)hit != 0) && ((u32)hit != my->from)) {
                if (hit != (Actor *)1) {
                    actor_hit(self, hit, 0xa000, -0x1000, 0);
                    sound_play(0x1a02, 0x200, (s32)self);
                    if (hit == g_actors) {
                        justice_spoil();
                        my->ball_wait = 6;
                        my->pause = 1;
                        self->turn.x = 0;
                        self->scale_x = 0x1333;
                        self->scale_x = 0x1ccc;
                        vector_turn(&off, self->x - hit->x, 0, self->z - hit->z, 0, 0, (-hit->angle & 0xff0));
                        self->dx = off.x;
                        self->dz = off.y;
                        break;
                    }
                    actor_remove(self);
                    return;
                }
                for (m = 0; m < 6; m++) {
                    effect = big_effect_add(self, justice_splash);
                    if (effect) {
                        ((JusticeEffect *)effect)->n = (s32)m;
                        ((JusticeEffect *)effect)->way = (s32)self->angle;
                        ((JusticeEffect *)effect)->lands = 0;
                    }
                }
                sound_play(0x111, 0, (s32)effect);
                actor_remove(self);
                return;
            }
        }
        break;
    case 1:
        self->x = g_player.x + fixed_mul_cos_sin(0x8000, 0, g_player.angle);
        self->z = g_player.z + fixed_mul_cos_cos(0x8000, 0, g_player.angle);
        self->scale_x = 0x1800;
        vector_turn(&off, self->dx, 0, self->dz, 0, 0, g_player.angle);
        self->x += off.x;
        self->z += off.z;
        self->scale_y = 0x2199;
        if (--my->ball_wait == 0) {
            my->pause = 2;
        }
        break;
    case 2:
        self->x = g_player.x + fixed_mul_cos_sin(0x8000, 0, g_player.angle);
        self->z = g_player.z + fixed_mul_cos_cos(0x8000, 0, g_player.angle);
        vector_turn(&off, self->dx, 0, self->dz, 0, 0, g_player.angle);
        self->x += off.x;
        self->z += off.z;
        self->y += 0x4800;
        self->scale_y += 0x4cc;
        if (self->y >= -0x1dfff) {
            actor_remove(self);
            return;
        }
        break;
    case 3:
        if (--my->ball_wait == 0) {
            my->ball_wait++;
            self->scale_x = self->scale_y = self->scale_z -= 0x199;
            if (self->scale_z <= 0) {
                actor_remove(self);
                return;
            }
        }
        break;
    }
    thing_draw(self, 0, justice_model, &self->turn, (Vec3 *)&self->x, &self->scale_x, (my->whirls_left + 0x20), 2, 0, 0);
}

void justice_bomb(Actor *self) {
    Actor *hit;
    u32 flags;
    u8 *made;
    flags = self->flags;
    if (!(flags & 1)) {
        self->flags = flags | 1;
        self->model = &justice_body_2;
        self->scale_x = self->scale_y = self->scale_z = 0x1000;
        TURN_TO_PLAYER(self);
        actor_set_speed((random_next() & 0x3000) + 0x6800, 0, self->angle, self);
        my->whirls_left = 0;
        my->pause = 0;
        self->dy = -0x4800;
    }
    if (actor_is_off_map(self)) {
        actor_remove(self);
        return;
    }
    switch (my->ball_step) {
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
            my->ball_step++;
            self->wait = 5;
            sound_play(0x11d, 0x200, (s32)self);
        }
        break;
    case 1:
        if (--self->wait == 0) {
            actor_set_attack(self, g_enemy_powers[14], 1);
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

void justice_splash(JusticeEffect *self) {
    s32 speed, way;
    if (!(self->state & STARTED)) {
        if (self->lands == 0) {
            speed = -(random_next() & 0x3c00) - 0x5000;
            way = (self->way + (justice_ways[self->n] >> 8)) & 0xff0;
        } else {
            speed = (random_next() & 0x3c00) + 0x5000;
            way = (self->way + (justice_ways[self->n] >> 8) / 3) & 0xff0;
        }
        actor_set_speed(speed, 0, (s16)way, (Actor *)self);
        self->speed.y = -(random_next() & 0x1c00) - 0x2800;
        self->size.x = self->size.y = self->size.z = 0xccc;
        self->n = random_bits() & 7;
        self->state |= STARTED;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    self->speed.y += 0x800;
    self->size.x = self->size.y = self->size.z -= 0x170;
    if (self->size.z <= 0) {
        big_effect_clear(self);
        return;
    }
    thing_draw(self, 0, justice_model, &self->turn, &self->at, &self->size, (self->n + 0x20), 2, 0, 0);
}

/* Looks for something in the bag that can get worse, and makes it so. */
void justice_spoil(void) {
    Item *found[20];
    Item *item;
    u16 n, k;
    s16 i;
    s32 what;
    n = 0;
    item = g_bag;
    k = 0;
    do {
        u16 kind = (long)item->id & 0xff00;
        u16 worn = item->flags & 0x3000;
        u16 known = item->flags & 1;
        if ((kind == 0x600 && !worn) || (kind == 0x500 && !worn) || (kind == 0x100 && !worn && known) || (kind == 0x300 && !worn && known)) {
            if ((kind != 0x600 || (item->id & 0xff) != 4) && (kind != 0x500 || (item->id & 0xff) != 3)) {
                found[k] = item;
                k++;
                n++;
            }
        }
    } while (++item < &g_bag[20]);
    if (n) {
        if (n != 1) {
            i = random_bits() & 0x1f;
            while (i >= 0) {
                i -= n;
            }
            i += n;
        } else {
            i = 0;
        }
        item = found[i];
        what = item->id & 0xff00;
        if (what == 0x500 || what == 0x600) {
            item->flags |= 0x1000;
            message_show(g_say_rots, 0, (s32)item_name(item));
        } else {
            item->bonus--;
            if (item->bonus < -99) {
                item->bonus = -99;
            } else {
                message_show(g_say_gets_worse, 0, (s32)item_name(item));
            }
        }
    }
}

typedef union Steps { s32 all; u8 n[4]; } Steps;      /* how far each of four puffs is */

/* Eight puffs in a ring that climbs; one after the other lights up. */
void justice_puffs_ring(JusticeEffectB *self) {
    Steps steps;
    Vec3 at;
    SVec3 turn;
    s32 way;
    u16 n, step, bit;
    if (!(self->state & STARTED)) {
        self->turn.y = random_next() & 0xfc0;
        self->size.x = self->size.y = self->size.z = 0xb33;
        self->lit = 1;
        self->steps_a = 0;
        self->steps_b = 0;
        self->state |= STARTED;
    }
    turn.x = turn.y = 0;
    way = self->turn.y;
    bit = 1;
    for (n = 0; n < 8; n++) {
        if (bit & self->lit) {
            if (n < 4) {
                steps.all = self->steps_a;
            } else {
                steps.all = self->steps_b;
            }
            step = steps.n[n & 3];
            if (step < 7) {
                turn.z = random_bits() & 0xf8000;
                vector_turn(&at, 0, 0, 0x10000, 0, 0, (s16)way);
                at.x += self->at.x;
                at.z += self->at.z;
                at.y = self->at.y;
                thing_draw(self, 0, g_puff_model, &turn, &at, &self->size, step + 0x38, 0, 0, 0);
                step++;
                steps.n[n & 3] = step;
                if (n < 4) {
                    self->steps_a = steps.all;
                } else {
                    self->steps_b = steps.all;
                }
            }
        }
        bit <<= 1;
        way += 0x200;
    }
    self->turn.y += 0x100;
    self->at.y -= 0x6000;
    if (self->lit != 0xff) {
        self->lit |= *(s32 *)&self->lit << 1;
    } else if ((self->steps_a + self->steps_b) == 0x0e0e0e0e) {
        big_effect_clear(self);
    }
}

void justice_puffs_column(JusticeEffectC *self) {
    Steps steps;
    Vec3 at;
    SVec3 turn;
    u16 n, step, bit;
    if (!(self->state & STARTED)) {
        self->at.y = 0;
        self->size.x = self->size.y = self->size.z = 0xb33;
        self->lit = 1;
        self->steps_a = 0;
        self->steps_b = 0;
        self->speed.y = -0xa000;
        self->state |= STARTED;
    }
    turn.x = turn.y = 0;
    at.x = self->at.x;
    at.y = self->at.y;
    at.z = self->at.z;
    bit = 1;
    for (n = 0; n < 8; n++) {
        if (bit & self->lit) {
            if (n < 4) {
                steps.all = self->steps_a;
            } else {
                steps.all = self->steps_b;
            }
            step = steps.n[n & 3];
            if (step < 7) {
                turn.z = random_bits() & 0xf8000;
                thing_draw(self, 0, g_puff_model, &turn, &at, &self->size, step + 0x38, 0, 0, 0);
                step++;
                steps.n[n & 3] = step;
                if (n < 4) {
                    self->steps_a = steps.all;
                } else {
                    self->steps_b = steps.all;
                }
            }
        }
        at.x += self->speed.x;
        at.y += self->speed.y;
        at.z += self->speed.z;
        bit <<= 1;
    }
    if (self->lit != 0xff) {
        self->lit |= *(int *)&self->lit << 1;
    } else if ((self->steps_a + self->steps_b) == 0x0e0e0e0e) {
        big_effect_clear(self);
    }
}

