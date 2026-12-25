#include "saturn.h"
/* Death, number 13: the blade that it throws. In the PlayStation version (../../src/enemy/reaper.c) the blade is not tilted: see docs/saturn.md. */

typedef struct ThrownBlade {
    EFFECT_HEAD(ThrownBlade)
    s32 unused_38[9];
    Actor *owner;               /* 0x5c */
    s32 unused_60, unused_64;
    s32 drip_wait, step;        /* 0x68 */
    s32 unused_70[3];
    s32 way;                    /* 0x7c */
    u16 unused_80, state;       /* 0x82: 1 = has begun */
} ThrownBlade;

extern u8 g_footprint_model[];
extern s32 g_thrown_blade_sizes[4];
extern void reaper_drip();

void reaper_blade_thrown(ThrownBlade *self) {
    Vec3 at;
    Actor *owner;
    ThrownBlade *effect;
    if (!(self->state & 1)) {
        self->size.x = 0xb333;
        self->size.y = self->size.z = 0x20000;
        self->at.y = -0x1e0000;
        self->speed.x = -0x30000;
        self->unused_64 = 30;
        self->drip_wait = 1;
        self->step = 0;
        self->turn.z = 0xe40000;
        self->state |= 1;
    }
    owner = self->owner;
    at.x = self->at.x + fixed_mul_cos_sin(0x40000, 0, owner->angle);
    at.z = self->at.z + fixed_mul_cos_cos(0x40000, 0, owner->angle);
    at.x += fixed_mul_cos_sin(self->speed.x, 0, owner->angle - 0x400000);
    at.z += fixed_mul_cos_cos(self->speed.x, 0, owner->angle - 0x400000);
    at.y = self->at.y;
    thing_draw(self, 0, g_footprint_model, &self->turn, &at, &self->size, 0x22, 2, 0, 0);
    self->speed.x += 0x1051e;
    self->at.y += 0x19999;
    self->size.y = g_thrown_blade_sizes[self->step];
    self->step = (self->step + 1) & 3;
    if (--self->drip_wait == 0) {
        effect = (ThrownBlade *)big_effect_add(self, reaper_drip);
        if (effect) {
            effect->at.x = at.x;
            effect->at.y = at.y;
            effect->at.z = at.z;
            effect->way = owner->angle;
        }
        self->drip_wait = (random_bits() & 7) + 2;
    }
    if (at.y > -0xc0000) {
        big_effect_clear(self);
    }
}
