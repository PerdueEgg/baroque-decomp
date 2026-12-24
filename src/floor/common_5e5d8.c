#include "creature.h"
#include "palette.h"
#include "model.h"

/* What several floors share: the plate with one ball of light, sparks, water, and the wheel that opens a gate or turns the
 * current on. */

CREATURE(Thing, s32 burst_way; u8 wait; u8 heard;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 phase_x; u8 phase_y; u8 phase_z; u8 phase_speed; };
    struct { u8 padh00[0x1c]; u16 turning_and_on; u8 padh1e[0x12]; u16 kind_of; };
    struct { u8 padw00[0x24]; s32 off_y; s32 off_z; s32 what; };
} Own;
#define own ((Own *)self)

typedef struct Wheel {
    void (*update)();
    SVec3 turn;
    s32 x, y, z;                /* 0x0c */
    s32 pad18;
    u8 turning, on;             /* 0x1c: 1 = it is being turned now */
    u16 fade;                   /* 0x1e */
    s32 pad20[3];
    s32 flags;                  /* 0x2c */
    u16 kind, power;            /* 0x30 */
} Wheel;
extern __declspec(data) u16 g_pad_pressed;
extern void colors_turn(void), colors_step(s32 step), clut_fade_finish(u16 n);
extern __declspec(data) u16 common_5e5d8_fade_cluts[];
extern void wheel_update();
void wheel_begin(Actor *self);
extern __declspec(data) s16 g_sines[];
void water_wave(Actor *self);
extern void square_draw_parts(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors);
extern __declspec(data) Model common_5e5d8_body;
extern void square_draw_here(Actor *self);
extern u8 g_light_model[];
void plate_one_update(Actor *self);
void plate_one_ball(Actor *self);
void sparks_scatter(Actor *self, s32 more);
void spark_update();

EFFECT(Common5Eb78, s32 picture;)

/* As plate_update, with one ball only. */
void plate_one_update(Actor *self) {
    s32 front, back, left, right;
    s32 o_front, o_back, o_left, o_right;
    Actor *other, *made;
    front = self->z + 0x20000;
    back = self->z - 0x20000;
    left = self->x - 0x20000;
    right = self->x + 0x20000;
    other = g_actors;
    do {
        if ((other->update != 0) && !(other->flags & 0x20)) {
            o_front = other->z + 0x20000;
            o_back = other->z - 0x20000;
            o_right = other->x + 0x20000;
            o_left = other->x - 0x20000;
            if ((o_left < right) && (left < o_right) && (back < o_front) && (o_back < front)) {
                if (((u16 *)self)[25] == 0) {
                    sound_play(0xaa45, 0, (s32)self);
                    ((u16 *)self)[25] = 1;
                    self->y = 0x8000;
                    made = actor_add(plate_one_ball, 0x49, 0);
                    if (made) {
                        made->x = self->x + 0x380000;
                        made->y = -0x40000;
                        made->z = self->z;
                        made->wait = 0xa;
                        made->step = 0;
                        actor_set_speed(0x14000, 0, 0xc00, made);
                        made->model = &common_5e5d8_body;
                    }
                }
                break;
            }
        }
    } while (++other < &g_actors[15]);
    if (other == &g_actors[15]) {
        ((u16 *)self)[25] = 0;
        self->y = 0;
    }
    square_draw_here(self);
}

void plate_one_ball(Actor *self) {
    Vec3 at;
    Vec3 size;
    Actor *hit;
    s32 smaller;
    u16 place;
    u16 n;
    if (self->wait) {
        self->wait--;
        if (self->wait == 0) {
            sound_play(0xaa39, 0, (s32)self);
        }
        goto block_15;
    }
    if (self->flags & 0x1000) {
        sparks_scatter(self, my->burst_way);
        my->wait--;
        if (my->wait == 0) {
            sound_play(0x114, 0x100, 0);
            actor_remove(self);
            return;
        }
        goto block_14;
    }
    hit = contact_any(self, g_actors, 1);
    if (hit) {
        sound_play(0x126, 0x200, (s32)self);
        actor_set_speed(g_contact_distance, 0, 0xc00, self);
        if (hit != (Actor *)1) {
            actor_set_attack(self, 60, 1);
            actor_hit(self, hit, 0, 0xc00, 0xa000);
            my->burst_way = 0xc00;
        } else {
            my->burst_way = 0x400;
        }
        self->flags |= 0x1000;
        my->wait = 5;
    } else if ((my->heard == 0) && (distance_within(self, g_actors, 0x100000) != 0)) {
        my->heard++;
        sound_play(0x114, 0, (s32)self);
    }
block_14:
    actor_move(self);
block_15:
    self->step++;
    self->step &= 7;
    if (actor_is_near_camera(self)) {
        for (n = 0; n < 8; n++) {
            place = (self->step + n) & 7 & 0xffff;
            at.x = self->x + (place << 0x10);
            at.y = self->y;
            at.z = self->z;
            smaller = (8 - n) << 0xc;
            size.z = smaller;
            size.y = smaller;
            size.x = smaller;
            self->turn.z = random_next() & 0xff0;
            model_draw(0, g_light_model, &self->turn, &at, &size, (place + 0x17), 2, 0, 0);
        }
    }
}

void sparks_scatter(Actor *self, s32 way) {
    BigEffect *effect;
    effect = big_effect_add(self, spark_update);
    if (effect) {
        effect->x = self->x;
        effect->y = self->y;
        effect->z = self->z;
        effect->y += (s32)((random_next() & 0xffff) - 0x8000);
        effect->z += (s32)((random_next() & 0xffff) - 0x8000);
        way += (random_next() & 0x7f0) - 0x400;
        way &= 0xff0;
        actor_set_speed(0xc000, (s32)(s16)(((random_next() & 0x7f0) - 0x400) & 0xff0), (s16)way, (Actor *)effect);
        ((Common5Eb78 *)effect)->picture = 0;
        effect->size_x = effect->size_y = effect->size_z = 0x4000;
    }
}

void spark_update(Common5Eb78 *self) {
    s32 picture;
    actor_move((Actor *)self);
    if (actor_is_near_camera((Actor *)self) != 0) {
        model_draw(0, g_light_model, &self->turn, &self->at, &self->size, (self->picture + 0x17), 2, 0, 0);
    }
    picture = self->picture;
    if (picture < 8) {
        self->picture = picture + 1;
        return;
    }
    big_effect_clear(self);
}

void square_draw_here(Actor *self) {
    s32 what;
    what = own->what;
    square_draw_parts((void *)&g_floor->models_b[what & 0xff], &self->turn, (Vec3 *)&self->x, what & 0xc000, 0);
}

/* A square of water that moves along three waves. */
void water_wave(Actor *self) {
    s32 what;
    s32 z;
    s32 x;
    s32 y;
    if (actor_is_near_camera(self)) {
        x = self->x;
        y = self->y;
        z = self->z;
        self->dz = g_sines[own->phase_x] * 4;
        self->flags = g_sines[*((u8 *)self + 0x1d)] * 0x10;
        own->off_z = (g_sines[*((u8 *)self + 0x1e)] * 4);
        own->phase_x += 8;
        own->phase_y += own->phase_speed;
        own->phase_z += 0x10;
        self->x += self->dz;
        self->y += own->off_y;
        self->z += own->off_z;
        what = own->what;
        square_draw_parts((void *)&g_floor->models_b[what & 0xff], &self->turn, (Vec3 *)&self->x, what & 0xc000, 0);
        self->x = x;
        self->y = y;
        self->z = z;
    }
}

void wheel_begin(Actor *self) {
    ClutFade fade;
    if (own->kind_of == 9) {
        if (g_game_flags & 0x400000) {
            self->turn.x = 0x200;
            own->turning_and_on = 0x100;
            fade.first = 142;
            fade.to.cluts = common_5e5d8_fade_cluts;
            fade.speed = 2;
            *((u16 *)self + 15) = clut_fade_start_list(&fade);
        } else {
            self->turn.x = 0xe00;
            own->turning_and_on = 0;
        }
    } else {
        self->turn.x = 0xe00;
    }
    self->update = wheel_update;
    wheel_update(self);
}

/* The player turns it with the button for use, when he stands before it. Kind 9 is the one for the current (0x400000 in
 * g_game_flags); 5 and 6 open gate 7. */
void wheel_update(Wheel *self) {
    SmallEffect *other;
    ClutFade fade;
    u16 way;
    s32 x, y, z;
    if ((g_pad_pressed & g_state.buttons[0]) && self->turning == 0) {
        x = self->x;
        y = self->y;
        z = self->z;
        if (self->kind != 9) {
            if (self->flags & 0xc000) {
                self->x += 0x40000;
            } else {
                self->x -= 0x40000;
            }
        }
        if (actor_distance((Actor *)self, g_actors) < 0x60000) {
            way = direction_seen(g_actors, (Actor *)self);
            way += 0x10;
            way &= 0xff;
            if (way < 0x20) {
                self->turning = 1;
                sound_play(0x305, 0, 0);
            }
        }
        self->x = x;
        self->y = y;
        self->z = z;
    }
    if (self->turning == 1) {
        if (self->on) {
            self->turn.x -= 0x80;
            self->turn.x &= 0xfff;
            if (self->turn.x > 0x800 && self->turn.x < 0xe00) {
                self->turn.x = 0xe00;
                *(u16 *)&self->turning = 0;
                g_game_flags ^= 0x400000;
                colors_turn();
                clut_fade_finish(self->fade);
            }
        } else {
            self->turn.x += 0x80;
            self->turn.x &= 0xfff;
            if (self->turn.x < 0x800 && self->turn.x > 0x200) {
                self->turn.x = 0x200;
                if (self->kind == 9) {
                    *(u16 *)&self->turning = 0x100;
                    g_game_flags ^= 0x400000;
                    colors_turn();
                    fade.first = 142;
                    fade.to.cluts = common_5e5d8_fade_cluts;
                    fade.speed = 2;
                    self->fade = clut_fade_start_list(&fade);
                } else {
                    self->turning = 2;
                    other = g_small_effects;
                    do {
                        switch (self->kind) {
                        case 5:
                        case 6:
                            if (other->what == 5 || other->what == 6) {
                                *(u16 *)other->pushed = 0x102;
                                *(s16 *)&other->turn_a = 0x200;
                            } else if (other->what == 7) {
                                other->power = 1;
                                other = &g_small_effects[30];
                                sound_play(0xaa3d, 0, 0);
                            }
                            break;
                        }
                    } while (++other < &g_small_effects[30]);
                }
            }
        }
    }
    if (self->kind == 9) {
        colors_step(0x80);
    }
    square_draw_here((Actor *)self);
}
