#include "creature.h"

/* Judgement, number 20: the kinds that come in other places. Their light takes VT away (while they are in lust it gives
 * some), the rest is in judgement.c. */

CREATURE(JudgementB, u8 lit; u8 pad59; u16 vt_part; u32 flicker; s32 wait; u32 height;)
#define my ((JudgementB *)self)

extern void judgement_drop();
extern __declspec(data) Model judgement_b_body;
extern __declspec(data) s32 *judgement_b_scripts[];
extern void vt_tell(void);
extern __declspec(data) u16 g_overcharged;
extern __declspec(data) s16 g_vt;
extern void vt_add(u16 amount);
extern void vt_take(u16 amount);
Actor *judgement_b_make(void);
void judgement_b(Actor *self);
void judgement_b_light(Actor *self);

Actor *judgement_b_make(void) {
    Actor *self = actor_add(judgement_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 46);
    actor_reset_info(self);
    self->model = &judgement_b_body;
    return self;
}

void judgement_b(Actor *self) {
    actor_run_script(self, judgement_b_scripts);
}

void judgement_b_light(Actor *self) {
    BigEffect *effect;
    if ((--*(u32 *)&my->wait == 0) || (actor_sees_near(self, g_actors, 0xb4000, 0x2800) == 0)) {
        sound_play(0xaa62, 0x100, 0);
        actor_next_state(self);
        return;
    }
    if (my->lit) {
        self->scale_x = self->dx;
        self->scale_y = self->dy;
        if (self->flags & IN_LUST) {
            if (self->scale_x >= 0x801) {
                self->scale_x -= 0x18;
                self->scale_y -= 0xc;
                self->dx = self->scale_x;
                self->dy = self->scale_y;
                my->height += 0x140;
            }
        } else {
            if (self->scale_x < 0x1800) {
                self->scale_x += 0x18;
                self->scale_y += 0xc;
                self->dx = self->scale_x;
                self->dy = self->scale_y;
                my->height -= 0x100;
            }
        }
        self->scale_x += my->flicker;
        self->scale_y += my->flicker;
        my->flicker ^= 0x40;
        effect = big_effect_add(self, &judgement_drop);
        if (effect) {
            effect->x = self->x;
            effect->z = self->z;
            (*(s32 *)((u8 *)effect + 0x64)) = (s32)self->angle;
            (*(s32 *)((u8 *)effect + 0x68)) = (s32)my->height;
            if (self->flags & IN_LUST) {
                effect->dz = 0x2000;
            } else {
                effect->dz = -0x2000;
            }
        }
    }
    if ((my->vt_part += g_enemy_powers[60]) >= 0x100) {
        my->vt_part &= 0xff;
        if (self->flags & IN_LUST) {
            vt_add(1);
            return;
        }
        if ((g_vt != 0) && (g_overcharged == 0)) {
            vt_take(1);
            vt_tell();
        }
    }
}

