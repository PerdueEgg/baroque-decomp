#include "creature.h"
#include "story.h"
#include "palette.h"

/* Number 67: the god that made and keeps the world, at the very bottom (BF22). It wants to become one with the player again and warns
 * him to stay away; the Archangel's voice tells him to shoot. */

CREATURE(AbsoluteGod, u8 half; u8 pad59; u16 pad5a; u8 end_step; u8 pad5d; u16 pad5e; union { struct { u8 has_ended; u8 pad61; s16 frames; }; struct { u16 pad60; u16 frames_u16; }; }; u16 pad64; u8 n;)
#define my ((AbsoluteGod *)self)

extern __declspec(data) u16 absolute_god_heights[];
extern __declspec(data) u8 absolute_god_anim_1[];
extern __declspec(data) u8 absolute_god_anim_2[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_absolute_god_shot;
extern __declspec(data) u8 g_absolute_god_sound_made;
extern s32 actor_animate(Actor *actor, s32 list);
extern void absolute_god_feathers_add(Actor *self);
extern __declspec(data) s16 g_shake_x;
void absolute_god_show(Actor *self);
extern __declspec(data) Model absolute_god_body;
extern __declspec(data) s32 *absolute_god_scripts[];
extern __declspec(data) s32 *absolute_god_scripts_2[];
extern __declspec(data) s32 *absolute_god_scripts_3[];
extern __declspec(data) s32 *absolute_god_scripts_4[];
extern __declspec(data) u8 absolute_god_colors[];
extern __declspec(data) u8 absolute_god_model[];
extern __declspec(data) u8 g_eliza_state;
extern __declspec(data) u8 g_alice_state;
extern __declspec(data) s32 g_angelicus_other_actor;
extern __declspec(data) u8 g_absolute_god_view;
extern __declspec(data) u8 g_absolute_god_view_made;
extern __declspec(data) u8 g_absolute_god_near_told;
extern __declspec(data) u8 g_absolute_god_steps_on;
extern __declspec(data) u8 g_absolute_god_end_told;
extern __declspec(data) u8 g_feather_model[];
extern __declspec(data) s32 g_story_flags;
extern void item_draw_at(Actor *item, Vec3 *pos);
extern void item_make(void *item, u16 id);
Actor *absolute_god_make(void);
void absolute_god(Actor *self);
void absolute_god_light();
void absolute_god_crystal_make(Actor *self);
void absolute_god_feather();
void absolute_god_crystal(Actor *self, Vec3 *more);

EFFECT(AbsoluteGodLight, s32 unused_5c;)
EFFECT(AbsoluteGodFeather, s32 unused_5c; s32 way; s32 pad64; s32 step; s32 frames; s32 second_frame;)

Actor *absolute_god_make(void) {
    Actor *self = actor_add(absolute_god, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x43);
    actor_reset_info(self);
    self->model = &absolute_god_body;
    self->flags |= 0x20;
    self->scale_x = 0x1000;
    self->scale_y = 0x1000;
    g_absolute_god_shot = 0;
    g_absolute_god_view = 0;
    g_absolute_god_sound_made = 0;
    g_absolute_god_view_made = 0;
    g_absolute_god_near_told = 0;
    g_absolute_god_steps_on = 0;
    g_absolute_god_end_told = 0;
    return self;
}

void absolute_god(Actor *self) {
    g_angelicus_other_actor = (s32)self;
    if (g_story_flags & (STORY_END_4 | STORY_END_4_SHOT)) {
        actor_run_script(self, absolute_god_scripts_4);
        return;
    }
    if (g_alice_state & 2) {
        actor_run_script(self, absolute_god_scripts_4);
        return;
    }
    if (g_eliza_state & 0x80) {
        actor_run_script(self, absolute_god_scripts_3);
        return;
    }
    if (g_story_flags & (STORY_END_1 | STORY_END_1_DEATH)) {
        actor_run_script(self, absolute_god_scripts_2);
        return;
    }
    actor_run_script(self, absolute_god_scripts);
}

/* Flickers between two sizes. At the end (end_step 1) it comes over the player when it has not been shot; when it has, it
 * goes down, bursts into feathers and leaves its crystal. */
void absolute_god_show(Actor *self) {
    ClutFade darker;
    BigEffect *light;
    s32 picture;
    my->half++;
    if (my->end_step == 0) {
        self->scale_x = 0x1333;
        self->scale_y = 0x1333;
        self->y = 0xa000;
    }
    if (my->half >= 2) {
        my->half = 0;
        if (g_tries == 0) {
            picture = actor_info(self)->id & 0x3ff;
            darker.first = ((((picture - 0x77) / 18)) * 8) + 0x15;
            darker.count = 8;
            *(s32 *)&darker.to = (0x101010);
            darker.speed = 0x1001;
            clut_fade_start(&darker);
        }
        if (my->end_step == 0) {
            self->scale_x = 0x1000;
            self->scale_y = 0x1000;
            self->y = 0;
            return;
        }
        if (g_absolute_god_shot == 0) {
            if (g_shake_angle) {
                if (g_shake_angle < 0x800) {
                    g_shake_angle -= 0x60;
                } else {
                    g_shake_angle += 0x60;
                }
                if ((g_shake_angle < 0x30) || (g_shake_angle >= 0xfd1)) {
                    g_shake_angle = 0;
                    goto block_15;
                }
            } else {
block_15:
                if (g_shake_x < 0xa0) {
                    g_shake_x += 0x20;
                }
                if ((self->scale_y < 0x4000) && (my->end_step == 1)) {
                    self->scale_x += 0x400;
                    self->scale_y += 0x400;
                }
                self->z -= 0x2000;
                self->y += 0xc000;
                my->frames_u16++;
                if (my->frames_u16 == 8) {
                    sound_play(0, 4, 0);
                    sound_play(0xaa00, 0x100, 0);
                    sound_play(0xaa01, 0x100, 0);
                    sound_play(0xaa02, 0x100, 0);
                    sound_play(0xaa03, 0x100, 0);
                }
                if ((self->scale_y >= 0x4000) && (my->end_step == 1)) {
                    self->scale_x = 0x4000;
                    self->scale_y = 0x4000;
                    if (my->has_ended == 0) {
                        my->has_ended = 1;
                    }
                    my->end_step = 2;
                    return;
                }
            }
        } else {
            if (g_absolute_god_sound_made == 0) {
                big_effects_clear();
                absolute_god_feathers_add(self);
                sound_play(0x11c, 0, (s32)self);
                g_absolute_god_sound_made = 1;
            }
            self->scale_x -= 0xcc;
            self->scale_y -= 0xcc;
            self->y -= 0x4000;
            if (self->scale_x < 0x1000) {
                if (g_tries == 0) {
                    actor_animate(self, (s32)absolute_god_anim_2);
                } else {
                    actor_animate(self, (s32)absolute_god_anim_1);
                }
            }
            if (self->scale_x < 0x800) {
                if (g_tries == 0) {
                    actor_animate(self, (s32)absolute_god_anim_2);
                } else {
                    actor_animate(self, (s32)absolute_god_anim_1);
                }
            }
            if (self->scale_x < 0x400) {
                if (g_tries == 0) {
                    actor_animate(self, (s32)absolute_god_anim_2);
                } else {
                    actor_animate(self, (s32)absolute_god_anim_1);
                }
            }
            if (my->frames_u16 == 4) {
                absolute_god_crystal_make(self);
                light = big_effect_add(self, absolute_god_light);
                if (light) {
                    light->x = self->x;
                    light->y = -0x4e000;
                    light->z = self->z + 0x2000;
                }
                my->frames_u16++;
            } else {
                my->frames_u16++;
            }
            if (my->frames_u16 == 0xe) {
                sound_play(0, 4, 0);
                sound_play(0xaa00, 0x100, 0);
                sound_play(0xaa01, 0x100, 0);
                sound_play(0xaa02, 0x100, 0);
                sound_play(0xaa03, 0x100, 0);
            }
            if ((self->scale_y < 0) && (my->end_step == 1)) {
                self->scale_x = 0;
                self->scale_y = 0;
                self->y += 0x4000;
                if (my->has_ended == 0) {
                    my->has_ended = 1;
                }
                my->end_step = 2;
            }
        }
    }
}

void absolute_god_light(AbsoluteGodLight *self) {
    if (!(self->state & STARTED)) {
        self->size.y = 0;
        self->size.x = 0;
        self->state |= STARTED;
        self->turn.y = 0;
    }
    self->size.x += 0x333;
    self->size.y += 0x385;
    thing_draw(self, 0, absolute_god_model, &self->turn, &self->at, &self->size, 0, 0, (s32)absolute_god_colors, 0);
}

void absolute_god_feathers_add(Actor *self) {
    BigEffect *made[40];
    my->n = 0;
    while (my->n < 40) {
        made[my->n] = big_effect_add((Actor *)&self, absolute_god_feather);
        if (made[my->n]) {
            ((s32 *)made[my->n])[24] = absolute_god_heights[my->n];
            made[my->n]->x = self->x;
            made[my->n]->y = self->y + -0x3a000;
            made[my->n]->z = self->z;
        }
        my->n++;
    }
}

void absolute_god_crystal_make(Actor *self) {
    Actor *made;
    made = actor_add(absolute_god_crystal, 0xf, 0);
    if (made) {
        item_make(made, 3587);
        made->x = self->x;
        if (g_tries == 0) {
            made->y = -0x4a000;
        } else {
            made->y = -0x4a000;
        }
        made->z = self->z + 0xa000;
        made->scale_x = 0;
        made->scale_y = 0;
    }
}

void absolute_god_feather(AbsoluteGodFeather *self) {
    Vec3 to;
    s32 way, size;
    if (self->second_frame == 0) {
        self->second_frame = 1;
        return;
    }
    if (!(self->state & STARTED)) {
        self->at.y = -0x46000;
        self->size.x = 0x4000;
        self->size.y = 0x4000;
        self->unused_5c = 2;
        self->turn.z = self->way << 4;
        way = *(volatile s32 *)&self->way << 4;
        vector_turn(&to, 0, -0x2000 - (random_range(0, 6) << 0xc), 0, (s16)way, 0, (g_shake_angle & 0xff0));
        self->speed.x = to.x;
        self->speed.y = to.y;
        self->speed.z = -(random_range(2, 10) << 0xc);
        self->turn.z += 0x800;
        self->state |= STARTED;
    }
    self->frames++;
    if (self->frames < 4) {
        self->step = 0;
    } else if (self->frames < 7) {
        self->step = 1;
    } else if (self->frames < 0xb) {
        self->step = 2;
    } else if (self->frames >= 0xf) {
        self->step = 3;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    if (self->speed.x < 0) {
        self->turn.z += (s16)((*(s32 *)&self->speed.x << 2) - 0xa000);
    } else {
        self->turn.z += (s16)((*(s32 *)&self->speed.x << 2) + 0xa000);
    }
    if ((self->speed.x == 0) || (self->speed.y == 0)) {
        big_effect_clear(self);
        return;
    }
    thing_draw(self, 0, g_feather_model, &self->turn, &self->at, &self->size, 0x30, 3, 0, 0);
}

void absolute_god_crystal(Actor *self, Vec3 *unused) {

    self->z -= 0x666;
    if (g_tries == 0) {
        self->scale_x += 0x7a;
        self->scale_y += 0x7a;
    } else {
        self->scale_x += 0xcc;
        self->scale_y += 0xcc;
    }
    item_draw_at((void *)(self), (void *)(&self->x));
}

