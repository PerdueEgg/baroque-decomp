#include "creature.h"
#include "story.h"
#include "palette.h"

/* Number 50: イライザ, Eliza. She floats up and down a little, walks along a path of legs (x, z, steps), and at last changes her
 * colors and shrinks away. */

CREATURE(Eliza, u8 steps_left; u8 leg; u8 last_leg; u8 walks; u8 pad5c; u8 floats_high; u16 pad5e; u8 rises_left; u8 pad61; u8 pad62; u8 placed; u8 pad64; u8 fades; u8 comes_back;)
#define my ((Eliza *)self)

typedef struct { u16 x, z, steps; } Leg;
typedef struct { u32 pictures, cluts; u16 kind; } EnemyFiles;
extern __declspec(data) s32 *eliza_2_scripts[];
extern __declspec(data) Leg eliza_2_legs[];
extern __declspec(data) s32 eliza_2_anim_6[];
extern __declspec(data) Model eliza_body;
extern __declspec(data) u8 g_researcher_freed, g_eliza_state_before, g_eliza_state;
extern __declspec(data) EnemyFiles g_enemy_files[];
extern __declspec(data) s32 *eliza_1_scripts[];
extern __declspec(data) Leg eliza_1_legs[];
extern __declspec(data) s32 eliza_1_anim_6[], eliza_1_anim_1[];
extern __declspec(data) u8 g_eliza_mood, g_eliza_state;
extern void character_greet(Actor *self), text_set_wait(s32 on), eliza_1_float(Actor *self);
extern s32 clut_fade_is_running(u16 n), picture_shrink(Actor *self);
extern __declspec(data) u8 g_eliza_state;
extern void eliza_2(Actor *self);
Actor *eliza_2_make(void);
extern __declspec(data) struct { u16 flags, part; u8 now[32], before[32]; } g_talks[];
extern __declspec(data) u8 g_eliza_mood;
extern __declspec(data) u8 g_eliza_mood_before;
extern void eliza_1(Actor *self);
extern __declspec(data) s32 g_story_flags;
Actor *eliza_1_make(void);
extern u16 g_picture_kept;
void eliza_1_keep_picture(Actor *self);
void eliza_1_float(Actor *self);
void eliza_2_keep_picture(Actor *self);
void eliza_2_float(Actor *self);

void eliza_1_keep_picture(Actor *self) {
    if (my->fades) {
        g_picture_kept = 1;
        return;
    }
    g_picture_kept = 0;
}

void eliza_1_float(Actor *self) {

    if (self->y >= -0xbfff) {
        self->dy -= 0x20;
    } else {
        self->dy += 0x20;
    }
    self->y += self->dy;
}

Actor *eliza_1_make(void) {
    Actor *self;
    if (g_story_flags & (STORY_END_4 | STORY_END_4_SHOT)) {
        return 0;
    }
    if ((g_eliza_mood & 2) != (g_eliza_mood_before & 2)) {
        if (g_eliza_mood_before & 2) {
            g_eliza_mood |= 2;
        } else {
            g_eliza_mood &= 0xfd;
        }
    }
    self = actor_add(eliza_1, 1, 0);
    if (self) {
        actor_find_files(self, 0x32);
        actor_reset_info(self);
        g_eliza_mood &= 0xfe;
        g_talks->flags = 0;
        self->flags |= 0x1000;
    }
    return self;
}

Actor *eliza_2_make(void) {
    Actor *self;
    if (g_eliza_state & 0x80) {
        return 0;
    }
    self = actor_add(eliza_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    g_picture_kept = 0;
    (*(s8 *)((u8 *)self + 0x67)) = 0;
    actor_find_files(self, 0x32);
    actor_reset_info(self);
    g_talks->flags = 0;
    self->flags |= 0x1000;
    return self;
}

void eliza_2_keep_picture(Actor *self) {
    if (my->fades) {
        g_picture_kept = 1;
    }
}

void eliza_2_float(Actor *self) {
    if (my->floats_high == 0) {
        if (self->y >= -0xbfff) {
            self->dy -= 0x20;
        } else {
            self->dy += 0x20;
        }
        self->y += self->dy;
    } else {
        if (self->y >= -0x10fff) {
            self->dy -= 0x20;
        } else {
            self->dy += 0x20;
        }
        self->y += self->dy;
    }
}

void eliza_1(Actor *self) {
    ClutFade fade;
    ActorInfo *info;
    s32 id;
    u16 n;
    character_greet(self);
    actor_run_script(self, eliza_1_scripts);
    if ((g_eliza_state & 0x80) && my->placed == 0) {
        my->placed++;
        self->x += -0x40000;
        self->z += 0x4d0000;
        self->flags &= ~0x1000;
        g_eliza_mood |= 1;
    }
    if (my->walks & 1) {
        if (!(my->walks & 2)) {
            my->walks |= 2;
            self->dx = eliza_1_legs[my->leg].x << 12;
            self->dz = eliza_1_legs[my->leg].z << 12;
            my->steps_left = eliza_1_legs[my->leg].steps;
        }
        self->x += self->dx;
        self->z += self->dz;
        my->steps_left--;
        if (my->steps_left == 0) {
            my->leg++;
            if (my->leg == my->last_leg) {
                sound_play(0xaa20, 0, (s32)self);
                my->walks = 0;
                text_set_wait(1);
            } else {
                self->dx = eliza_1_legs[my->leg].x << 12;
                self->dz = eliza_1_legs[my->leg].z << 12;
                my->steps_left = eliza_1_legs[my->leg].steps;
            }
        }
    }
    if (my->fades) {
        if (self->step == 0) {
            info = actor_info(self);
            id = info->id & 0x3ff;
            fade.first = (id - 119) / 18 * 8 + 21;
            fade.count = 2;
            fade.to.color = g_enemy_files[(info->id >> 10) & 0x3f].cluts + 0x80;
            fade.speed = 1;
            n = clut_fade_start(&fade);
            if (n != 0xffff) {
                self->step = n | 0x100;
            }
        }
        switch (self->step & 0xff00) {
        case 0x100:
            if (clut_fade_is_running(self->step & 0xff) == 0) {
                actor_restart_picture(self);
                actor_animate(self, (s32)eliza_1_anim_6);
                self->step = 0x200;
            } else {
                sprite_draw(self);
            }
            break;
        case 0x200:
            if (picture_shrink(self) == 0) {
                if (my->comes_back == 0) {
                    actor_remove(self);
                } else {
                    g_eliza_mood |= 1;
                    my->fades = 0;
                    my->comes_back = 0;
                    self->x += -0x40000;
                    self->z += 0x310000;
                    actor_restart_picture(self);
                    actor_animate(self, (s32)eliza_1_anim_1);
                    self->step = 0;
                    self->flags &= ~0x1000;
                }
            } else {
                sprite_draw(self);
                self->z += 0x1000;
            }
            break;
        default:
            sprite_draw(self);
        }
    }
    if (my->rises_left) {
        my->rises_left--;
        self->y -= 0x4000;
        if (my->rises_left == 0) {
            my->fades |= 1;
            sound_play(0xaaa6, 0, (s32)self);
        }
    } else if (my->fades == 0) {
        eliza_1_float(self);
    }
}

void eliza_2(Actor *self) {
    ClutFade fade;
    ActorInfo *info;
    s32 id;
    character_greet(self);
    actor_run_script(self, eliza_2_scripts);
    eliza_2_float(self);
    if ((g_eliza_state_before & 0x80) && my->placed == 0) {
        my->placed++;
        self->y = -0x10000;
        self->z += 0x19c000;
    }
    if (my->walks & 1) {
        g_picture_kept = 1;
        if (!(my->walks & 2)) {
            my->walks |= 2;
            self->dx = eliza_2_legs[my->leg].x << 12;
            self->dz = eliza_2_legs[my->leg].z << 12;
            my->steps_left = eliza_2_legs[my->leg].steps;
        }
        self->x += self->dx;
        self->z += self->dz;
        my->steps_left--;
        if (my->steps_left == 0) {
            my->leg++;
            if (my->leg == my->last_leg) {
                my->fades = 1;
                my->comes_back++;
                my->walks = 0;
                my->floats_high = 0xff;
            } else {
                self->dx = eliza_2_legs[my->leg].x << 12;
                self->dz = eliza_2_legs[my->leg].z << 12;
                my->steps_left = eliza_2_legs[my->leg].steps;
            }
        }
    }
    if (my->fades) {
        if (self->step == 0) {
            sound_play(0xaa20, 0, (s32)self);
            info = actor_info(self);
            id = info->id & 0x3ff;
            fade.first = (id - 119) / 18 * 8 + 21;
            fade.count = 2;
            fade.to.color = g_enemy_files[(info->id >> 10) & 0x3f].cluts + 0x80;
            fade.speed = 1;
            self->step = clut_fade_start(&fade) | 0x100;
        }
        switch (self->step & 0xff00) {
        case 0x100:
            if (clut_fade_is_running(self->step & 0xff) == 0) {
                actor_restart_picture(self);
                actor_animate(self, (s32)eliza_2_anim_6);
                self->step = 0x200;
            } else {
                sprite_draw(self);
            }
            break;
        case 0x200:
            if (picture_shrink(self) == 0) {
                if (my->comes_back == 0) {
                    actor_remove(self);
                } else {
                    g_picture_kept = 0;
                    g_researcher_freed |= 1;
                    self->model = &eliza_body;
                    self->dy = 0;
                    my->fades = 0;
                    my->comes_back = 0;
                    self->y = -0x10000;
                    self->z += 0x14e000;
                    actor_restart_picture(self);
                    self->step = 0;
                    self->flags &= ~0x1000;
                    if (text_get_tile()) {
                        text_set_wait(1);
                    }
                }
            } else {
                sprite_draw(self);
                self->z += 0x1000;
            }
            break;
        default:
            sprite_draw(self);
        }
    }
    if (!(my->rises_left & 0x80)) {
        if (my->rises_left & 1) {
            self->x += self->dx;
            self->z += self->dz;
            self->dx = ~self->dx;
            self->dz = ~self->dz;
            if (my->pad61) {
                my->pad61--;
                if (my->pad61 == 0) {
                    sound_play(0xaa0c, 0, 0);
                }
            } else {
                self->scale_x -= 0x4cc;
                self->scale_y += 0x333;
                self->y -= 0x5000;
                if (self->scale_x < 0) {
                    self->scale_x = 0;
                    self->scale_y = 0;
                    my->rises_left |= 0x80;
                }
            }
        }
    } else if (g_eliza_state & 0x80) {
        actor_remove(self);
    }
}
