#include "creature.h"

/* Death, number 13. It walks up to the player with its scythe: close by it claws at him, from further away it throws blades. */

CREATURE(Death, u8 wait; u8 turn_wait; u8 has_hit;)
#define my ((Death *)self)

extern __declspec(data) void *g_reaper_body[];
extern __declspec(data) Model g_reaper_model;
extern __declspec(data) s32 *g_reaper_scripts[];
extern __declspec(data) s16 g_blade_heights[];
extern __declspec(data) s16 g_blade_starts[];
extern __declspec(data) s32 g_thrown_blade_sizes[];
extern __declspec(data) u8 g_claw_colors[];
extern __declspec(data) u8 g_claw_model[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern __declspec(data) u8 g_footprint_model[], g_footprint_model_b[];
Actor *reaper_make(void);
void reaper(Actor *self);
void reaper_show(Actor *self, s32 more_2);
void reaper_find(Actor *self);
void reaper_choose(Actor *self);
void reaper_scythe_end(Actor *self);
void reaper_return(Actor *self);
void reaper_claw_end(Actor *self);
void reaper_scythe(Actor *self);
void reaper_claw(Actor *self);
void reaper_blade_thrown();
void reaper_blade();
void reaper_drip();
void reaper_claw_hit(Actor *self);
void reaper_claw_mark();

EFFECT(ThrownBlade, s32 unused_5c; s32 unused_60; s32 drip_wait; s32 step; s32 unused_6c[3]; s32 unused_78;)
EFFECT(DeathBlade, s32 picture; s32 n; s32 other_way; s32 unused_68[3]; s32 on_ground; s32 way;)
EFFECT(Drip, s32 unused_5c[7]; s32 way;)
EFFECT(ClawMark, s32 unused_5c; s32 delay; s32 unused_64[2]; s32 off_x; s32 off_y; s32 off_z;)

/* DeathInit */
Actor *reaper_make(void) {
    Actor *self = actor_add(reaper, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 13);
    actor_reset_info(self);
    self->model = &g_reaper_model;
    self->flags |= 0x20;
    return self;
}

/* Death */
void reaper(Actor *self) {
    actor_run_script(self, g_reaper_scripts);
}

/* Put_Blade */
void reaper_show(Actor *self, s32 unused) {
    sprite_animate(self, g_reaper_body, 0x4008);
}

/* Is the player there? found. */
void reaper_find(Actor *self) {
    s32 room;
    sprite_animate(self, g_reaper_body, 0x4008);
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if ((g_frame_count & 1) != (g_turn_count & 1)) {
        room = map_room_at(self) & 0xffff;
        if (room == map_room_at(g_actors) || actor_distance(self, g_actors) < 0x180000) {
            actor_next_state(self);
        }
    }
}

/* HandanDeath */
void reaper_choose(Actor *self) {
    if (!(self->flags & HELD)) {
        my->wait = 0xa;
        if ((u16)(random_bits() & 15) < 3) {
            actor_set_state(self, 2);
            return;
        }
        actor_set_state(self, 5);
        my->turn_wait = 0xf;
    }
}

/* Handan1Death */
void reaper_scythe_end(Actor *self) {
    if (my->has_hit) {
        actor_next_state(self);
        return;
    }
    actor_set_state(self, 4);
}

/* Returns */
void reaper_return(Actor *self) {
    TURN_TO_PLAYER(self);
    actor_set_state(self, 1);
}

/* Re_Handan */
void reaper_claw_end(Actor *self) {
    if (self->flags & 0x09000000) {
        actor_set_state(self, 1);
        return;
    }
    if (actor_sees_near(self, g_actors, 0x78000, 0x800)) {
        reaper_choose(self);
        return;
    }
    actor_set_state(self, 1);
}

/* Attack_Kama */
void reaper_scythe(Actor *self) {
    Actor *target;
    BigEffect *effect;
    BigEffect *effect_b;
    s32 way;
    u16 n;
    TURN_TO_PLAYER(self);
    if (my->wait < 5) {
        actor_walk_to(self, g_actors, 0x6000, 0x80);
    }
    if (--my->wait == 0) {
        target = nearest_target(self, 0x6e000, 0x2800, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[17], 0);
            actor_hit(self, target, 0x28000, (s32)self->angle, 0x12000);
            sound_play(0x113, 0, (s32)self);
            way = direction_to(self, g_actors) << 4;
            for (n = 0; n < 5; n++) {
                effect = big_effect_add(self, reaper_blade);
                if (effect) {
                    ((DeathBlade *)effect)->n = n;
                    ((DeathBlade *)effect)->way = way;
                }
            }
            effect_b = big_effect_add(self, reaper_blade_thrown);
            if (effect_b) {
                ((ThrownBlade *)effect_b)->unused_78 = way;
                effect_b->owner = self;
            }
            my->has_hit = 1;
            return;
        }
        sound_play(0xaaa5, 0, (s32)self);
        my->has_hit = 0;
    }
}

/* Attack_Tume */
void reaper_claw(Actor *self) {
    Actor *target;
    TURN_TO_PLAYER(self);
    if (my->wait < 5) {
        actor_walk_to(self, g_actors, 0x7800, 0x80);
    }
    if (--my->wait == 0) {
        target = nearest_target(self, 0x6e000, 0x2800, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[18], 0);
            actor_hit(self, target, 0x6e000, -0x1000, 0);
            sound_play(0x1c00, 0, (s32)self);
            reaper_claw_hit(self);
        } else {
            sound_play(0x1c01, 0, (s32)self);
        }
    }
    if (self->turn.y) {
        if (--my->turn_wait == 0) {
            self->turn.y = 0;
        }
    }
}

/* Blade_Bl */
void reaper_blade_thrown(ThrownBlade *self) {
    Vec3 at;
    Actor *owner;
    BigEffect *effect;
    if (!(self->state & STARTED)) {
        self->size.x = 0x166;
        self->size.z = 0x400;
        self->size.y = 0x400;
        self->at.y = -0x1e000;
        self->speed.x = -0x3000;
        self->unused_60 = 0x1e;
        self->drip_wait = 1;
        self->step = 0;
        self->turn.z = 0x4000;
        self->state |= STARTED;
    }
    owner = self->owner;
    at.x = self->at.x + fixed_mul_cos_sin(0x4000, 0, owner->angle);
    at.z = self->at.z + fixed_mul_cos_cos(0x4000, 0, owner->angle);
    at.x += fixed_mul_cos_sin(self->speed.x, 0, (s16)(owner->angle - 0x400));
    at.z += fixed_mul_cos_cos(self->speed.x, 0, (s16)(owner->angle - 0x400));
    at.y = self->at.y;
    thing_draw(self, 0, g_footprint_model, &self->turn, &at, &self->size, 0x22, 2, 0, 0);
    self->speed.x += 0x1051;
    self->at.y += 0x1999;
    self->size.y = g_thrown_blade_sizes[self->step];
    self->step = (self->step + 1) & 3;
    if (--self->drip_wait == 0) {
        effect = big_effect_add((Actor *)self, reaper_drip);
        if (effect) {
            effect->x = at.x;
            effect->y = at.y;
            effect->z = at.z;
            ((Drip *)effect)->way = (s32)owner->angle;
        }
        self->drip_wait = (random_bits() & 7) + 2;
    }
    if (at.y >= -0xbfff) {
        big_effect_clear(self);
    }
}

/* Death_Bl */
void reaper_blade(DeathBlade *self) {
    Vec3 speed;
    s32 size;
    s32 rest;
    s32 smaller;
    s32 tilt;
    u8 *model;
    if (!(self->state & STARTED)) {
        size = ((u32)(random_bits() & 0x700) >> 3) + 0x300;
        self->size.z = size;
        self->size.y = size;
        self->size.x = size;
        self->at.x += fixed_mul_cos_sin(0x4000, 0, (s16)self->way);
        self->at.z += fixed_mul_cos_cos(0x4000, 0, (s16)self->way);
        self->at.x += fixed_mul_cos_sin(g_blade_starts[self->n] << 0xc, 0, (s16)(self->way - 0x400));
        self->at.z += fixed_mul_cos_cos(g_blade_starts[self->n] << 0xc, 0, (s16)(self->way - 0x400));
        self->at.y = g_blade_heights[self->n] << 0xc;
        self->other_way = self->n & 1;
        self->way = ((self->way + (self->n << 7)) - 0x400) & 0xff0;
        tilt = (self->n * 0x50) + (random_bits() & 0x1f0);
        self->picture = (0x880 - tilt) & 0xff0;
        self->turn.z = ((tilt / 2) + 0x100) & 0xff0;
        vector_turn(&speed, 0, -0xb000, 0, self->picture, 0, self->way);
        self->speed.x = speed.x;
        self->speed.y = speed.y;
        self->speed.z = speed.z;
        self->on_ground = 0;
        self->picture = (self->n & 1) + 1;
        self->state |= STARTED;
    }
    switch (self->on_ground) {                            /* irregular */
    case 0:
        if (self->other_way) {
            model = g_footprint_model;
        } else {
            model = g_footprint_model_b;
        }
        self->at.x += self->speed.x;
        self->at.y += self->speed.y;
        self->at.z += self->speed.z;
        if (self->at.y >= 0) {
            self->at.y = 0;
            self->turn.x = -0x400;
            self->picture = 0;
            self->n = 0x1e;
            self->on_ground = 1;
        }
        thing_draw(self, 0, model, &self->turn, &self->at, &self->size, (self->picture + 0x20), 2, 0, 0);
        return;
    case 1:
        rest = self->n;
        if (rest == 0) {
            smaller = self->size.z - 0x66;
            self->size.z = smaller;
            self->size.y = smaller;
            self->size.x = smaller;
            if (self->size.z <= 0) {
                big_effect_clear(self);
                return;
            }
            goto block_16;
        }
        self->n = rest - 1;
block_16:
        thing_draw(self, 0, g_footprint_model, &self->turn, &self->at, &self->size, 0x20, 2, 0, 0);
        return;
    }
}

/* Pota */
void reaper_drip(Drip *self) {
    s32 off;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x66;
        off = (random_bits() & 0x7000) - 0x4000;
        self->at.x += fixed_mul_cos_sin(off, 0, (s16)(self->way - 0x400));
        self->at.z += fixed_mul_cos_cos(off, 0, (s16)(self->way - 0x400));
        self->at.y += off / 2;
        self->speed.y = 0;
        self->state |= STARTED;
    }
    self->at.y += self->speed.y;
    self->speed.y += 0xb33;
    if (self->at.y > 0) {
        big_effect_clear(self);
        return;
    }
    thing_draw(self, 0, g_footprint_model, &self->turn, &self->at, &self->size, 0x20, 2, 0, 0);
}

/* Tume_Hit */
void reaper_claw_hit(Actor *self) {
    u16 n;
    s32 angle;
    BigEffect *mark;
    angle = -0x10000;
    for (n = 0; n < 6; n++) {
        mark = big_effect_add(self, reaper_claw_mark);
        if (mark) {
            mark->owner = self;
            ((ClawMark *)mark)->turn.z = angle >> 8;
        }
        angle += (random_bits() & 0x3000) * 2 + 0xa800;
    }
}

/* Tume_Hit1 */
void reaper_claw_mark(ClawMark *self) {
    s32 off;
    Vec3 at;
    Actor *owner;
    s32 delay;
    owner = self->owner;
    if (!(self->state & STARTED)) {
        self->size.z = 0x1000;
        self->size.x = 0x1000;
        self->size.y = (random_bits() & 0x3000) + 0x6000;
        self->at.y += (owner->model->box[1] << 12) * 70 / 100;
        off = (random_bits() & 0x3000) - 0x2000;
        self->at.y += off;
        off = (random_bits() & 0x3000) - 0x2000;
        vector_turn(&at, off, 0, 0, 0, 0, g_shake_angle);
        self->at.x += at.x;
        self->at.z += at.z;
        self->off_x = 0;
        self->off_y = 0;
        self->off_z = 0;
        self->unused_5c = 0;
        self->delay = random_bits() & 3;
        self->state |= STARTED | MAY_END;
    }
    delay = self->delay;
    if (delay) {
        self->delay = delay - 1;
        return;
    }
    at.x = self->at.x + self->off_x + fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
    at.y = self->at.y + self->off_y;
    at.z = self->at.z + self->off_z + fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
    thing_draw(self, 0, g_claw_model, &self->turn, &at, &self->size, 0, 0, (s32)g_claw_colors, 0);
    vector_turn(&self->speed, 0, -0x8000, 0, self->turn.z, 0, g_shake_angle);
    self->off_x += self->speed.x;
    self->off_y += self->speed.y;
    self->off_z += self->speed.z;
    self->size.y -= 0x3800;
    self->unused_5c++;
    if (self->size.y < 0xccc) {
        big_effect_clear(self);
    }
}

