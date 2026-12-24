#include "creature.h"
#include "model.h"

/* Only in BF22, the bottom: how the floor begins, what is said there, the view that is held on the god, the pipes, and the
 * snow that falls upwards. */

CREATURE(Thing, s32 pad58; union { s32 step; struct { u8 step_u8; u8 pad5d; u16 pad5e; }; }; s32 count;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 is_set; u8 step; u8 rest; };
    struct { u8 padw00[0x24]; s32 width; s32 height; s32 what; };
} Own;
#define own ((Own *)self)

extern void fade_out_begin(void);
extern __declspec(data) void (*g_task)(void);
extern void scene_setup(), floor_draw_with_text();
extern __declspec(data) u16 g_square_angle_y;
extern __declspec(data) SVec3 g_square_angle;
extern void *model_draw_tiled(void *view, void *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s16 page, s32 *colors);
extern __declspec(data) u8 g_absolute_god_shot;
void bf22_absolute_god_is_shot(s32 self);
extern __declspec(data) u8 g_absolute_god_view_made;
s32 bf22_view_once(Actor *self);
extern __declspec(data) u8 bf22_things_1[];
extern __declspec(data) u8 bf22_things_2[];
extern __declspec(data) u8 bf22_model[];
extern __declspec(data) u8 bf22_colors[];
extern __declspec(data) u16 g_pad_stick_held;
extern __declspec(data) u16 g_tries;
extern __declspec(data) s32 g_angelicus_other_actor;
extern __declspec(data) u16 g_absolute_god_part_now;
extern __declspec(data) u8 g_absolute_god_view;
extern __declspec(data) u8 g_absolute_god_steps_on;
extern __declspec(data) u8 g_absolute_god_end_told;
extern __declspec(data) Actor *g_work_actor;
extern void rev_snow_master(Actor *self);
extern void bf22_view_task(void);
void last_pipe(Actor *self);
extern __declspec(data) Pad g_pad;
extern s32 model_show(void *view, void *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
void bf22_start(void);
SmallEffect *bf22_pipe_make_0(void);
SmallEffect *bf22_pipe_make_2(void);
SmallEffect *bf22_pipe_make_3(void);
SmallEffect *bf22_pipe_make_5(void);
void last_mes00(Actor *self);
void bf22_view_begin_at(Actor *self);
s32 bf22_view_begin(s32 self);
void bf22_absolute_god_end_note(void);
void bf22_sound_after_text(void);
s32 bf22_player_still_comes(Actor *self);
s32 bf22_view_clear_2(void);
s32 bf22_view_clear_1(void);
s32 bf22_view_clear_8(void);
s32 bf22_absolute_god_part_forget(void);
void rev_snow();

EFFECT(RevSnow, s32 unused_5c;)

void bf22_start(void) {
    g_angelicus_other_actor = 0;
    room_take(0, 1);
    if (g_tries == 0) {
        rooms_add_things(bf22_things_2, 1);
    } else {
        rooms_add_things(bf22_things_1, 1);
    }
    big_effect_add(g_actors, last_mes00);
    big_effect_add(g_actors, rev_snow_master);
}

/* The number is where the pipe begins to rest, so that they do not beat together. */
SmallEffect *bf22_pipe_make_0(void) {
    SmallEffect *effect;
    effect = small_effect_add(last_pipe);
    if (effect == 0) {
        return 0;
    }
    effect->pushed[0][2] = 0;
    return effect;
}

SmallEffect *bf22_pipe_make_2(void) {
    SmallEffect *effect;
    effect = small_effect_add(last_pipe);
    if (effect == 0) {
        return 0;
    }
    effect->pushed[0][2] = 2;
    return effect;
}

SmallEffect *bf22_pipe_make_3(void) {
    SmallEffect *effect;
    effect = small_effect_add(last_pipe);
    if (effect == 0) {
        return 0;
    }
    effect->pushed[0][2] = 3;
    return effect;
}

SmallEffect *bf22_pipe_make_5(void) {
    SmallEffect *effect;
    effect = small_effect_add(last_pipe);
    if (effect == 0) {
        return 0;
    }
    effect->pushed[0][2] = 5;
    return effect;
}

void rev_snow_master(Actor *self) {
    BigEffect *made[2];
    BigEffect *new;
    if (self->timer++ >= 4) {
        for (my->count = 0; my->count < 2; my->count++) {
            new = big_effect_add(g_actors, rev_snow);
            made[self->timer] = new;
            if (new) {
                if (random_next() & 1) {
                    my->step = g_shake_angle + ((random_next() & 0x8f) << 4);
                } else {
                    my->step = g_shake_angle - ((random_next() & 0x8f) << 4);
                }
                self->dx = ((random_next() & 0x80) + 0xa0) << 0xc;
                made[self->timer]->x += fixed_mul_cos_sin(self->dx, 0, (s16)my->step);
                made[self->timer]->z += fixed_mul_cos_cos(self->dx, 0, (s16)my->step);
            }
            self->timer = 0;
        }
    }
}

/* LastMes00 */
void last_mes00(Actor *self) {
    switch (my->step) {
    case 5:
            if (text_get_tile() == 0) {
                sound_play(0xaaa6, 0, 0);
                text_start((u8 *)0x801bffe2, 65535, 0x10, 2, 0, 1, 0x28);
            } else {
                my->step--;
            }
        break;
    case 6:
        if (text_get_tile() == 0) {
        text_start((u8 *)0x801c000c, 65535, 0x10, 2, 0, 1, 0x28);
    } else {
        my->step--;
    }
        break;
    }
    my->step++;
}

void bf22_view_begin_at(Actor *self) {
    my->step_u8 = 1;
    bf22_view_begin((s32)self);
}

s32 bf22_view_begin(s32 self) {
    if (g_task == 0) {
        if (g_player.flags & 0x1000) {
            return 0;
        }
        g_work_actor = (void *)(self);
        g_task = bf22_view_task;
        goto block_4;
    }
block_4:
    return 1;
}

s32 bf22_view_once(Actor *self) {
    if (g_absolute_god_view_made == 0) {
        bf22_view_begin_at(self);
        g_absolute_god_view_made = 1;
    }
    return 1;
}

void bf22_absolute_god_end_note(void) {
    g_absolute_god_end_told |= 1;
}

void bf22_sound_after_text(void) {
    if (text_get_tile() == 0) {
        sound_play(0xaaa6, 0, 0);
    }
}

void bf22_absolute_god_is_shot(s32 self) {
    bf22_view_begin(self);
    g_absolute_god_shot |= 1;
}

/* 0 = the player has kept walking on for seven frames. */
s32 bf22_player_still_comes(Actor *self) {
    if (actor_sees_near(g_actors, self, 0x100000, 0x1800)) {
        if ((g_pad.held & 0x1000) || (g_pad_stick_held & 0x1000)) {
            g_absolute_god_steps_on++;
            if ((u8)g_absolute_god_steps_on >= 7) {
                return 0;
            }
        } else {
            g_absolute_god_steps_on = 0;
        }
    } else {
        g_absolute_god_steps_on = 0;
    }
    return 1;
}

s32 bf22_view_clear_2(void) {
    g_absolute_god_view &= 0xfd;
    return 1;
}

s32 bf22_view_clear_1(void) {
    g_absolute_god_view &= 0xfe;
    return 1;
}

s32 bf22_view_clear_8(void) {
    g_absolute_god_view &= 0xf7;
    return 1;
}

s32 bf22_absolute_god_part_forget(void) {
    g_absolute_god_part_now = 0;
    return 1;
}

/* While it runs only the god, the effects and the items move. */
void bf22_view_task(void) {
    SmallEffect *small;
    BigEffect *big;
    Actor *actor, *view;
    if (g_player.flags & 0x1000) {
        g_task = 0;
        return;
    }
    view = g_work_actor;
    scene_setup();
    ((void (*)(Actor *))view->update)(view);
    small = g_small_effects;
    do {
        if (small->update) {
            small->update(small);
        }
    } while (++small < &g_small_effects[30]);
    big = g_big_effects;
    do {
        if (big->update) {
            big->update(big);
        }
    } while (++big < &g_big_effects[32]);
    actor = &g_actors[15];
    do {
        if (actor->update) {
            ((void (*)(Actor *))actor->update)(actor);
        }
    } while (++actor < &g_actors[65]);
    if (((u8 *)view)[0x60] & 1) {
        fade_out_begin();
    }
    floor_draw_with_text();
}

/* A pipe that beats like a vein: gets wider and narrower, then rests for seven frames. */
void last_pipe(Actor *self) {
    s32 way;
    u8 step;
    if (own->is_set == 0) {
        self->dz = 0x1000;
        self->flags = 0x1000;
        own->height = 0x1000;
        own->is_set = 1;
        own->step = 10;
    }
    step = own->step;
    switch (step) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        own->rest++;
        if ((u8)own->rest >= 7) {
            own->step = 10;
            own->rest = 0;
        }
        break;
    case 10:                                        /* switch 1 */
        own->height += 0x51;
        own->width += 0xcc;
        self->y += 0x2000;
        self->z += 0x3000;
        if (own->width >= 0x1199) {
            own->step = 11;
        }
        break;
    case 11:                                        /* switch 1 */
        own->height -= 0x51;
        own->width -= 0xcc;
        self->y -= 0x2000;
        self->z -= 0x3000;
        if (own->width == 0x1000) {
            own->step = 0;
        }
        break;
    }
    way = own->what & 0xc000;
    switch (way) {                            /* switch 2; irregular */
    case 0x0:                                       /* switch 2 */
        g_square_angle_y = 0;
        break;
    case 0x4000:                                    /* switch 2 */
        g_square_angle_y = 0x400;
        break;
    case 0x8000:                                    /* switch 2 */
        g_square_angle_y = 0x800;
        break;
    case 0xc000:                                    /* switch 2 */
        g_square_angle_y = 0xc00;
        break;
    }
    model_draw_tiled(0, &g_floor->models_b[own->what & 0xff], &g_square_angle, (Vec3 *)&self->x, 0, 0x299, 0x85, 0);
    g_square_angle_y = 0;
}

/* RevSnow */
/* A flake that rises. A blow drives it away. */
void rev_snow(RevSnow *self) {
    s32 way;
    if (!(self->state & STARTED)) {
        self->size.x = 0x333;
        self->size.y = 0x333;
        self->speed.y = 0x1000;
        self->at.y = 0xa000;
        self->turn.z = 0x800;
        self->unused_5c = 0;
        self->state |= STARTED;
    }
    if ((g_game_flags & 2) && (((g_weapon != 0) && (actor_distance((Actor *)self, g_actors) < 0x100000)) || ((g_weapon == 0) && (actor_distance((Actor *)self, g_actors) < 0x80000)))) {
        self->speed.x = fixed_mul_cos_sin(0x6000, 0, g_shake_angle);
        self->speed.z = fixed_mul_cos_cos(0x6000, 0, g_shake_angle);
    }
    self->speed.y += 0x199;
    self->at.y -= self->speed.y;
    if (self->at.y < -0x80000) {
        big_effect_clear(self);
        return;
    }
    self->turn.y = g_shake_angle;
    model_show(0, bf22_model, &self->turn, &self->at, &self->size, 0, 0, (s32)bf22_colors, 0);
    self->at.x += self->speed.x;
    self->at.z += self->speed.z;
    if (self->speed.x > 0) {
        if (*(s32 *)&self->speed.x > 0x2000) {
            self->speed.x -= 0x1000;
        } else {
            self->speed.x -= 0x333;
        }
    } else if (self->speed.x < 0) {
        if (*(s32 *)&self->speed.x < -0x2000) {
            self->speed.x += 0x1000;
        } else {
            self->speed.x += 0x333;
        }
    }
    if (self->speed.z > 0) {
        if (*(s32 *)&self->speed.z > 0x2000) {
            self->speed.z -= 0x1000;
        } else {
            self->speed.z -= 0x333;
        }
    } else if (self->speed.z < 0) {
        if (*(s32 *)&self->speed.z < -0x2000) {
            self->speed.z += 0x1000;
        } else {
            self->speed.z += 0x333;
        }
    }
}

