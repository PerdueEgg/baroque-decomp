#include "creature.h"

/* Only in BF16: how the floor begins, the Lovers, and Alice, who goes away here in six columns of light. */

CREATURE(Thing, s32 pad58; u8 pad5c; u8 begun;)
#define my ((Thing *)self)

extern void item_hand_over(Actor *self, Actor *other);
extern void alice_light_side_add();
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) u8 bf16_things[];
extern __declspec(data) s32 *bf16_lovers_scripts[];
extern __declspec(data) u16 bf16_pictures[];
extern __declspec(data) u8 bf16_colors[];
extern __declspec(data) u16 g_alice_talks;
extern __declspec(data) u16 g_alice_part;
extern __declspec(data) u8 g_alice_has_given_back;
extern __declspec(data) u8 g_alice_light_step;
extern __declspec(data) u8 g_alice_state;
extern __declspec(data) u8 g_koriel_which;
extern __declspec(data) u8 smoke_model;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf16_start(void);
void bf16_lovers(Actor *self);
void bf16_alice_leave(Actor *self);
void bf16_alice_give_if_new(Actor *self);
void bf16_alice_vanish_for_good(Actor *self);
void bf16_vanish(Actor *self);
void bf16_light_column();
void bf16_alice_gift_update(Actor *self);
s32 bf16_alice_give_back(Actor *self);
void bf16_collect_within_32(Actor *self);
void bf16_remove(Actor *self);

EFFECT(Bf16830E0C, s32 picture; s32 frames;)

/* Two rooms are only there while the ninth Koriel is. */
void bf16_start(void) {
    s32 take;
    if (g_koriel_which == 9) {
        take = 1;
    } else {
        take = 0;
    }
    room_take(0, take);
    room_take(8, take);
    room_take(1, 1);
    rooms_add_things(bf16_things, 5);
}

void bf16_lovers(Actor *self) {
    actor_run_script(self, bf16_lovers_scripts);
}

void bf16_alice_leave(Actor *self) {
    BigEffect *effect;
    BigEffect *effect_b;
    BigEffect *effect_c;
    BigEffect *effect_d;
    BigEffect *effect_e;
    BigEffect *effect_f;
    if (my->begun == 0) {
        my->begun++;
        g_alice_state |= 2;
        effect = big_effect_add(self, bf16_light_column);
        if (effect) {
            effect->x = self->x;
            effect->z = self->z;
            ((Bf16830E0C *)effect)->turn.z = 0;
        }
        effect_b = big_effect_add(self, bf16_light_column);
        if (effect_b) {
            effect_b->x = self->x;
            effect_b->z = self->z;
            ((Bf16830E0C *)effect_b)->turn.z = 0x2a0;
        }
        effect_c = big_effect_add(self, bf16_light_column);
        if (effect_c) {
            effect_c->x = self->x;
            effect_c->z = self->z;
            ((Bf16830E0C *)effect_c)->turn.z = 0x540;
        }
        effect_d = big_effect_add(self, bf16_light_column);
        if (effect_d) {
            effect_d->x = self->x;
            effect_d->z = self->z;
            ((Bf16830E0C *)effect_d)->turn.z = 0x800;
        }
        effect_e = big_effect_add(self, bf16_light_column);
        if (effect_e) {
            effect_e->x = self->x;
            effect_e->z = self->z;
            ((Bf16830E0C *)effect_e)->turn.z = 0xaa0;
        }
        effect_f = big_effect_add(self, bf16_light_column);
        if (effect_f) {
            effect_f->x = self->x;
            effect_f->z = self->z;
            ((Bf16830E0C *)effect_f)->turn.z = 0xd40;
        }
    }
}

void bf16_alice_give_if_new(Actor *self) {
    if (g_alice_light_step == 0) {
        alice_light_side_add(LEFT_OUT(self));
    }
    g_alice_light_step = 1;
}

void bf16_alice_vanish_for_good(Actor *self) {
    g_alice_state |= 2;
    g_alice_talks |= 0x8000;
    g_alice_part = 0;
    bf16_vanish(self);
}

void bf16_vanish(Actor *self) {
    self->dy = -0x4000;
    self->model = 0;
    actor_set_state(self, 1);
}

void bf16_light_column(Bf16830E0C *self) {
    s32 x;
    s32 z;
    x = self->at.x;
    z = self->at.z;
    self->at.x += fixed_mul_cos_sin(-0x1000, 0, g_shake_angle);
    self->at.z += fixed_mul_cos_cos(-0x1000, 0, g_shake_angle);
    if (!(self->state & STARTED)) {
        self->at.y = -0x24000;
        self->size.x = 0x199;
        self->size.y = 0x1000;
        self->picture = 2;
        self->state |= STARTED;
    }
    if (self->frames < 5) {
        self->frames++;
        self->size.y += 0x800;
    } else if (self->frames < 0xa) {
        self->frames++;
        self->size.y -= 0x851;
        self->size.x += 0x199;
    } else if (g_alice_light_step) {
        self->size.y -= 0xcc;
        if (self->size.y < 0) {
            self->size.y = 0xcc;
        }
        self->size.x -= 0xcc;
        if (self->size.x < 0) {
            self->size.x = 0xcc;
        }
        if ((self->size.x < 0xcd) && (self->size.y < 0xcd)) {
            big_effect_clear(self);
        }
    }
    self->turn.z += 0x40;
    thing_draw(self, 0, &smoke_model, &self->turn, &self->at, &self->size, (bf16_pictures[self->picture] + 0x10), 0, (s32)bf16_colors, 143);
    self->at.x = x;
    self->at.z = z;
}

void bf16_alice_gift_update(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    self->step++;
    if (self->step == 0xa) {
        self->angle = 0x800;
        if (random_range(0, 1)) {
            self->angle = self->angle + (s16)(random_range(0, 10) * 0x10);
        } else {
            self->angle = self->angle - (s16)(random_range(0, 10) * 0x10);
        }
        actor_set_speed(0xa000, 0, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

s32 bf16_alice_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_alice_has_given_back) {
        return 1;
    }
    info = actor_info(self);
    if (info->item.id == 0xe05) {
        return 1;
    }
    g_alice_has_given_back = 1;
    made = actor_add(bf16_alice_gift_update, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        actor_info(made);
        item_hand_over(self, made);
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
    return 0;
}

void bf16_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf16_remove(Actor *self) {
    actor_remove(self);
}

