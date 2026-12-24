#include "creature.h"

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 pads00[0x8]; s16 turn_z; };
    struct { u8 padu00[0x68]; u32 right; };
} Own;

/* What the floors with Alice share. */

extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_region_shot;
extern __declspec(data) u8 g_alice_refusal;
extern __declspec(data) u8 g_alice_has_given_back;
extern __declspec(data) u8 g_alice_leaving;
extern __declspec(data) u8 g_alice_state;
extern __declspec(data) u8 g_alice_seen;
extern s32 bag_has(u16 id);
extern void alice_light_column(Effect *self);
extern void alice_light_side(Effect *self);
extern __declspec(data) u16 g_region;
void alice_refusal_forget(void);
s32 gun_not_fired_here(void);
s32 common_bag_lacks_crystal_little(void);
void alice_leave(Actor *self);
void alice_light_side_add(Actor *self);
void alice_has_given_back_forget(void);
void alice_seen(Actor *self);

void alice_refusal_forget(void) {
    g_alice_refusal = 0;
}

s32 gun_not_fired_here(void) {
    if (g_region_shot != g_region) {
        return 1;
    }
    return 0;
}

s32 common_bag_lacks_crystal_little(void) {
    if (bag_has(3589)) {
        return 0;
    }
    return 1;
}

/* Six columns of light around her. */
void alice_leave(Actor *self) {
    BigEffect *effect;
    BigEffect *effect_b;
    BigEffect *effect_c;
    BigEffect *effect_d;
    BigEffect *effect_e;
    BigEffect *effect_f;
    if (g_alice_leaving == 0) {
        g_alice_leaving = 1;
        g_alice_state |= 2;
        effect = big_effect_add(self, alice_light_column);
        if (effect) {
            effect->x = self->x;
            effect->z = self->z;
            (*(s16 *)((u8 *)effect + 0x8)) = 0;
        }
        effect_b = big_effect_add(self, alice_light_column);
        if (effect_b) {
            effect_b->x = self->x;
            effect_b->z = self->z;
            (*(s16 *)((u8 *)effect_b + 0x8)) = 0x2a0;
        }
        effect_c = big_effect_add(self, alice_light_column);
        if (effect_c) {
            effect_c->x = self->x;
            effect_c->z = self->z;
            (*(s16 *)((u8 *)effect_c + 0x8)) = 0x540;
        }
        effect_d = big_effect_add(self, alice_light_column);
        if (effect_d) {
            effect_d->x = self->x;
            effect_d->z = self->z;
            (*(s16 *)((u8 *)effect_d + 0x8)) = 0x800;
        }
        effect_e = big_effect_add(self, alice_light_column);
        if (effect_e) {
            effect_e->x = self->x;
            effect_e->z = self->z;
            (*(s16 *)((u8 *)effect_e + 0x8)) = 0xaa0;
        }
        effect_f = big_effect_add(self, alice_light_column);
        if (effect_f) {
            effect_f->x = self->x;
            effect_f->z = self->z;
            (*(s16 *)((u8 *)effect_f + 0x8)) = 0xd40;
        }
    }
}

void alice_light_side_add(Actor *self) {
    BigEffect *effect;
    effect = big_effect_add(self, alice_light_side);
    if (effect) {
        effect->x = self->x;
        effect->z = self->z;
        ((Own *)effect)->right = random_range(0, 1);
    }
}

void alice_has_given_back_forget(void) {
    g_alice_has_given_back = 0;
}

void alice_seen(Actor *self) {
    if ((actor_sees_near(g_actors, self, 0x80000, 0x1800) != 0) && (g_tries != 0)) {
        g_alice_seen |= 1;
    }
}

