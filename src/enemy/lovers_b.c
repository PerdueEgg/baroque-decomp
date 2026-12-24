#include "creature.h"

/* The Lovers, number 6: the kinds that come in other places. They have a hold of their own on the player's face, and share
 * the rest with lovers.c. */

CREATURE(LoversB, union { struct { u8 hits_left; u8 wait; s8 hit_wait_s8; u8 unused_5b; }; struct { u16 pad58; u8 hit_wait; u8 unused_5b_2; }; }; s32 kept_angle; u16 pad60; u8 keys; u8 keys_changed; union { struct { s8 sound_wait_s8; u8 letting_go; u16 pad66; }; struct { u8 sound_wait; u8 pad65; u16 pad66_2; }; };)
#define my ((LoversB *)self)

extern void lovers_splash();
extern __declspec(data) Model lovers_b_body;
extern __declspec(data) s32 *lovers_b_scripts[];
extern __declspec(data) Pad g_pad;
Actor *lovers_b_make(void);
void lovers_b(Actor *self);
void lovers_b_hold(Actor *self);

Actor *lovers_b_make(void) {
    Actor *self = actor_add(lovers_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x20);
    actor_reset_info(self);
    self->model = &lovers_b_body;
    self->flags |= 0x20;
    self->own64 = 0;
    self->own68 = 0;
    return self;
}

void lovers_b(Actor *self) {
    actor_run_script(self, lovers_b_scripts);
}

typedef struct LoversSplash { s32 pad0[24]; s32 which; s32 pad64; s32 delay; s32 pad6c[2]; Actor *from; s32 angle; } LoversSplash;

/* On the player's face. It lets go (0xff) when he has changed the way he presses 25 times, when it is held, and one time in
 * two when it is hit. */
void lovers_b_hold(Actor *self) {
    Vec3 way;
    Actor *target;
    LoversSplash *splash;
    u16 n;
    s32 which;
    u8 keys;
    if (--my->sound_wait == 0) {
        sound_play(0xaa83, 0, (s32)self);
    }
    keys = (g_pad.held & 0xf000) >> 12;
    if (my->keys != keys) {
        my->keys = keys;
        if (++my->keys_changed > 24) {
            my->letting_go = 0xff;
        }
    }
    if (self->flags & HELD) {
        my->letting_go = 0xff;
    } else if (self->flags & 0x100) {
        if (my->letting_go == 0) {
            if ((u16)(random_bits() & 7) & 1) {
                my->letting_go = 0xff;
            } else {
                my->letting_go = 1;
            }
        }
    } else if (my->letting_go == 1) {
        my->letting_go = 0;
    }
    self->turn.z = (random_next() & 0x70) - 0x40;
    self->x = g_actors[0].x + fixed_mul_cos_sin(0x4000, 0, g_actors[0].angle);
    self->z = g_actors[0].z + fixed_mul_cos_cos(0x4000, 0, g_actors[0].angle);
    vector_turn(&way, self->dx, 0, self->dz, 0, 0, g_actors[0].angle - (u32)my->kept_angle);
    self->x += way.x;
    self->z += way.z;
    if (my->hit_wait) {
        if (--my->hit_wait == 0) {
            if (my->hits_left == 0 || my->letting_go == 0xff) {
                my->hit_wait = 1;
                actor_next_state(self);
            } else {
                my->wait = 6;
                actor_set_state(self, 4);
                my->sound_wait = 4;
            }
        }
    } else if (--my->wait == 0) {
        my->hits_left--;
        my->hit_wait = 14;
        TURN_TO_PLAYER(self);
        target = nearest_target(self, 0x8c000, 0x2000, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[45], 0);
            actor_hit(self, target, 0x8c000, -0x1000, 0);
            which = (u16)(random_bits() & 7);
            for (n = 0; n < 8; n++) {
                splash = (LoversSplash *)big_effect_add(self, &lovers_splash);
                if (splash == 0) {
                    break;
                }
                splash->from = self;
                splash->angle = self->angle;
                splash->delay = n / 2;
                splash->which = which;
                which = (u16)((which + 1) & 7);
            }
        }
    }
}

