#include "creature.h"
#include "palette.h"

/* Number 51: アリス, Alice. alice_1 stands in one place and floats up from the ground; alice_2 is the one who gives something
 * and goes away in lights; alice_3 lets herself fall. Rings of light spread around her feet. */

CREATURE(Alice, u8 pad58; u8 count; u8 has_splashed; u8 ring_every; u8 wait; u8 pad5d; u16 pad5e; s32 pad60; u8 leaving_b; u8 leaving_a; u8 leaving_for_good;)
#define my ((Alice *)self)

void alice_3_fall(Actor *self);
extern void character_stand(Actor *self);
extern void character_stand(Actor *self);
extern __declspec(data) Model alice_body_1;
extern __declspec(data) u8 alice_colors_1[];
extern __declspec(data) u8 alice_colors_2[];
extern __declspec(data) u8 alice_colors_3[];
extern __declspec(data) u8 alice_colors_4[];
extern __declspec(data) u8 alice_model_1[];
extern __declspec(data) s32 *alice_1_scripts[];
extern __declspec(data) Model alice_body_2;
extern __declspec(data) u8 alice_colors_5[];
extern __declspec(data) u8 alice_colors_6[];
extern __declspec(data) u8 alice_colors_7[];
extern __declspec(data) u8 alice_colors_8[];
extern __declspec(data) u8 alice_model_2[];
extern __declspec(data) u8 alice_colors_9[];
extern __declspec(data) u8 alice_model_3[];
extern __declspec(data) void *alice_anim[];
extern __declspec(data) Model alice_body_3;
extern __declspec(data) u16 g_alice_talks_missed;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_alice_refusal;
extern __declspec(data) u8 g_alice_light_step;
extern __declspec(data) u8 g_alice_leaving;
extern __declspec(data) u8 g_alice_has_given;
extern __declspec(data) u8 g_alice_state;
extern void character_greet(Actor *actor);
extern s32 model_show(void *view, void *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode);
extern u16 text_get_tile(void);
Actor *alice_1_make(void);
void alice_1(Actor *self);
void alice_1_sink(Actor *self);
void alice_1_rings_add(Actor *self);
void alice_1_ring();
Actor *alice_2_make(void);
void alice_2_light_add(Actor *self);
void alice_2_sink(Actor *self);
void alice_2_rings_add(Actor *self);
void alice_2_ring();
void alice_2_vanish(Actor *self);
void alice_2_light();
Actor *alice_3_make(void);
void alice_3_wait(Actor *self);

EFFECT(Character511Effect, s32 unused_5c;)
EFFECT(Character512Effect, s32 unused_5c;)
EFFECT(Character512EffectB, s32 frames; s32 nearer;)

Actor *alice_1_make(void) {
    Actor *self;
    if (g_alice_state & 2) {
        return 0;
    }
    self = actor_add(alice_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x33);
    actor_reset_info(self);
    g_alice_talks_missed = 0;
    self->model = &alice_body_1;
    self->flags |= 0x20;
    g_alice_refusal = 0;
    return self;
}

void alice_1(Actor *self) {
    if (g_tries) {
        character_greet(self);
        actor_run_script(self, alice_1_scripts);
        return;
    }
    actor_remove(self);
}

/* Goes down into the ground, and is gone when nobody speaks any more. */
void alice_1_sink(Actor *self) {
    if (my->leaving_b) {
        self->y += 0x2000;
        if (self->y == 0x20000) {
            sound_play(0xaa4a, 0, (s32)self);
        }
        if (self->y >= 0x64001) {
            self->y = 0x64000;
            if (text_get_tile() == 0) {
                actor_remove(self);
            }
        }
    } else if (my->leaving_a) {
        self->y += 0x2000;
        if (self->y == 0x20000) {
            sound_play(0xaa4a, 0, (s32)self);
        }
        if (self->y >= 0x64001) {
            self->y = 0x64000;
            if (text_get_tile() == 0) {
                actor_remove(self);
            }
        }
    } else if (my->leaving_for_good) {
        self->y += 0x2000;
        if (self->y == 0x20000) {
            sound_play(0xaa4a, 0, (s32)self);
        }
        if (self->y >= 0x64001) {
            self->y = 0x64000;
            if (text_get_tile() == 0) {
                actor_remove(self);
            }
        }
    }
}

void alice_1_rings_add(Actor *self) {
    my->count++;
    if (my->count > my->ring_every) {
        my->count = 0;
        big_effect_add(self, alice_1_ring);
    }
}

/* A ring that opens on the ground and changes its colors on the way. */
void alice_1_ring(Character511Effect *self) {
    s32 size;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x199;
        self->at.y = -0x18000;
        self->turn.x = -0x400;
        self->state |= STARTED;
    }
    if (self->size.x >= 0x3801) {
        model_show(0, alice_model_1, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_4, 0);
    } else if (self->size.x >= 0x3001) {
        model_show(0, alice_model_1, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_3, 0);
    } else if (self->size.x >= 0x2001) {
        model_show(0, alice_model_1, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_2, 0);
    } else {
        model_show(0, alice_model_1, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_1, 0);
    }
    if (self->size.x >= 0x4001) {
        big_effect_clear(self);
        return;
    }
    size = self->size.y + 0x199;
    self->size.y = size;
    self->size.x = size;
}

Actor *alice_2_make(void) {
    Actor *self;
    if (g_alice_state & 2) {
        return 0;
    }
    self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x33);
    actor_reset_info(self);
    self->model = &alice_body_2;
    self->flags |= 0x20;
    g_alice_talks_missed = 0;
    g_alice_refusal = 0;
    g_alice_light_step = 0;
    g_alice_leaving = 0;
    g_alice_has_given = 0;
    return self;
}

void alice_2_light_add(Actor *self) {
    BigEffect *effect;
    effect = big_effect_add(self, alice_2_light);
    if (effect) {
        effect->x = self->x;
        effect->y = -0x1a000;
        effect->z = self->z;
    }
}

void alice_2_sink(Actor *self) {
    if (my->leaving_b) {
        self->y += 0x2000;
        if (self->y == 0x20000) {
            sound_play(0xaa4a, 0, (s32)self);
        }
        if (self->y >= 0xa0001) {
            self->y = 0xa0000;
            if (text_get_tile() == 0) {
                actor_remove(self);
            }
        }
    } else if (my->leaving_a) {
        self->y += 0x2000;
        if (self->y == 0x20000) {
            sound_play(0xaa4a, 0, (s32)self);
        }
        if (self->y >= 0xa0001) {
            self->y = 0xa0000;
            if (text_get_tile() == 0) {
                actor_remove(self);
            }
        }
    } else if (my->leaving_for_good) {
        self->y += 0x2000;
        if (self->y == 0x20000) {
            sound_play(0xaa4a, 0, (s32)self);
        }
        if (self->y >= 0xa0001) {
            self->y = 0xa0000;
            if (text_get_tile() == 0) {
                actor_remove(self);
            }
        }
    }
}

void alice_2_rings_add(Actor *self) {
    if (g_game_flags & 0x400000) {
        my->count++;
        if (my->count > my->ring_every) {
            my->count = 0;
            big_effect_add(self, alice_2_ring);
        }
    }
}

void alice_2_ring(Character512Effect *self) {
    s32 size;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x199;
        self->at.y = 0x6000;
        self->turn.x = -0x400;
        self->state |= STARTED;
    }
    if (self->size.x >= 0x3801) {
        model_show(0, alice_model_2, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_8, 0);
    } else if (self->size.x >= 0x3001) {
        model_show(0, alice_model_2, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_7, 0);
    } else if (self->size.x >= 0x2001) {
        model_show(0, alice_model_2, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_6, 0);
    } else {
        model_show(0, alice_model_2, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_5, 0);
    }
    if (self->size.x >= 0x4001) {
        big_effect_clear(self);
        return;
    }
    size = self->size.y + 0x199;
    self->size.y = size;
    self->size.x = size;
}

/* One light after the other, faster and faster, covers her; then she is gone. */
void alice_2_vanish(Actor *self) {
    u32 count;
    if ((u8)g_alice_light_step >= 4) {
        self->flags |= 2;
    }
    if (g_alice_light_step == 1) {
        count = my->count;
        if (count >= 12) {
            my->count = 0;
            alice_2_light_add(self);
            return;
        }
        my->count = count + 1;
        return;
    }
    if ((u8)g_alice_light_step < 6) {
        count = my->count;
        if (count >= 2) {
            my->count = (0) & 0xffff;
            alice_2_light_add(self);
            return;
        }
        my->count = count + 1;
        return;
    }
    actor_remove(self);
}

void alice_2_light(Character512EffectB *self) {
    s32 x;
    s32 z;
    x = self->at.x;
    z = self->at.z;
    if (!(self->state & STARTED)) {
        if (g_alice_light_step == 0) {
            self->size.y = 0x199;
            self->size.x = 0x199;
        } else {
            self->size.y = 0x2800;
            self->size.x = 0x2800;
            self->frames = 0xc;
        }
        g_alice_light_step++;
        self->nearer = ((g_alice_light_step * 2) + 4) * -0x1000;
        self->state |= STARTED;
    }
    self->at.x += fixed_mul_cos_sin(self->nearer, 0, g_shake_angle);
    self->at.z += fixed_mul_cos_cos(self->nearer, 0, g_shake_angle);
    thing_draw(self, 0, alice_model_3, &self->turn, &self->at, &self->size, 0, 0, (s32)alice_colors_9, 3);
    if (self->frames < 0xc) {
        self->size.x += 0x333;
        self->size.y += 0x333;
    } else if (self->frames >= 0x10) {
        if (g_alice_light_step == 6) {
            sound_play(0xaaab, 0, (s32)self);
            g_alice_light_step++;
        }
        self->size.x -= 0x333;
        self->size.y -= 0x333;
    }
    self->frames++;
    if ((self->size.x < 0) || (self->size.y < 0)) {
        big_effect_clear(self);
    }
    self->at.x = x;
    self->at.z = z;
}

Actor *alice_3_make(void) {
    Actor *self;
    if (g_alice_state & 2) {
        return 0;
    }
    self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x33);
    actor_reset_info(self);
    self->model = &alice_body_3;
    self->flags |= 0x20;
    g_alice_talks_missed = 0;
    g_alice_light_step = 0;
    g_alice_refusal = 0;
    return self;
}

/* Falls, and changes her colors when she arrives; stretches and is gone. */
void alice_3_fall(Actor *self) {
    ClutFade lighter;

    if (self->y < 0x14000) {
        self->dy += 0x4cc;
        self->y += self->dy;
        self->z += 0x4ccc;
    } else {
        if (my->has_splashed == 0) {
            my->has_splashed++;
            lighter.first = (((actor_info(self)->id & 0x3ff) - 0x77) * 8) + 0x15;
            lighter.count = 8;
            *(s32 *)&lighter.to = (0xd0f8d0);
            lighter.speed = 0x401;
            clut_fade_start(&lighter);
            sound_play(0xaaa5, 0, 0);
        }
    }
    if (my->has_splashed) {
        self->y += 0x5000;
        self->scale_y += 0x800;
        self->scale_x -= 0x333;
        if (self->scale_x < 0) {
            actor_remove(self);
        }
    }
}

/* Gone with a sound when the player has come near, or is too far away. */
void alice_3_wait(Actor *self) {
    sprite_animate(self, alice_anim, 4);
    if (actor_distance(self, g_actors) >= 0x8c001) {
        my->wait = 0;
    } else {
        if (my->wait) {
            my->wait--;
        }
    }
    if (actor_distance(self, g_actors) >= 0x280001) {
        actor_remove(self);
        return;
    }
    if ((actor_distance(self, g_actors) < 0x28000) && (my->wait == 0)) {
        sound_play(0xaaa5, 0, 0);
        actor_remove(self);
    }
}

