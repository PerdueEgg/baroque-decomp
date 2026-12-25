#include "creature.h"

/* Only in BF12: Alice, who gives something here. Nearly the same as in bf06.c. */

CREATURE(Thing, union { struct { u8 pad58; u8 ring_count; u8 pad5a; u8 unused_5b; }; struct { u16 pad58_2; u8 pad5a_2; u8 ring_every; }; }; s32 was_x; s32 was_z; u8 leaving_b; u8 leaving_a; u8 leaving_for_good;)
#define my ((Thing *)self)

void bf12_alice_vanish_in_lights(Actor *self);
extern void alice_light_side_add();
extern void item_hand_over(Actor *self, Actor *other);
extern __declspec(data) void *bf12_2_anim[];
extern __declspec(data) u16 bf12_2_pictures[];
extern u8 bf12_2_smoke_color;
extern __declspec(data) u16 g_alice_talks;
extern __declspec(data) u16 g_alice_part;
extern __declspec(data) u8 g_alice_has_given_back;
extern __declspec(data) u8 g_alice_has_given;
extern __declspec(data) u8 g_alice_state;
extern __declspec(data) u8 smoke_model;
extern void alice_2_light_add(Actor *self);
extern void alice_2_rings_add(Actor *self);
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
void bf12_alice_give_if_new(Actor *self);
void bf12_alice_vanish_for_good(Actor *self);
void bf12_alice_gift_update(Actor *self);
s32 bf12_alice_give_back(Actor *self);
void bf12_alice_wander(Actor *self);
void bf12_alice_rise(Actor *self);
void bf12_light_column();

EFFECT(Bf125B5870, s32 picture; s32 frames;)

void bf12_alice_give_if_new(Actor *self) {
    if (g_alice_has_given == 0) {
        alice_light_side_add(LEFT_OUT(self));
    }
    g_alice_has_given = 1;
}

void bf12_alice_vanish_for_good(Actor *self) {
    g_alice_state |= 2;
    g_alice_talks |= -32768;
    g_alice_part = (0) & 0xffff;
    self->flags |= 0x1000;
    my->leaving_for_good = 1;
    if (!(0x400000 & g_game_flags)) {
        sound_play(0xaaa9, 0, (s32)self);
        alice_2_light_add(self);
        my->ring_count = 0;
        actor_set_state(self, 2);
        return;
    } else {
        actor_set_state(self, 1);
    }
}

void bf12_alice_gift_update(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    self->step++;
    if (self->step == 0xa) {
        self->angle = 0x10 * (direction_to(self, g_actors) - 0x20);
        actor_set_speed(0x14000, 0, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

s32 bf12_alice_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_alice_has_given_back) {
        return 1;
    }
    info = actor_info(self);
    g_alice_has_given_back = 1;
    made = actor_add(bf12_alice_gift_update, 0xf, 0);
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

void bf12_alice_wander(Actor *self) {
    my->was_x = self->x;
    my->was_z = self->z;
    if (self->step == 0) {
        self->step++;
        self->dx = self->x;
        self->dz = self->z;
    }
    if (actor_distance(self, g_actors) < 0x100000) {
        actor_walk_to(self, g_actors, 0x4000, 0x70);
    } else {
        actor_wander(self, 0x4000, 0x40);
    }
    if (self->x > self->dx + 0x96000) {
        self->x = self->dx + 0x96000;
    }
    if (self->x < self->dx - 0x96000) {
        self->x = self->dx - 0x96000;
    }
    if (self->z > self->dz + 0x118000) {
        self->z = self->dz + 0x118000;
    }
    if (self->z < self->dz - 0x118000) {
        self->z = self->dz - 0x118000;
    }
    my->ring_every = 0;
    if (self->x > my->was_x) {
        if (self->x - *(u32 *)&my->was_x == 0) {
            my->ring_every++;
        }
    } else {
        if (*(u32 *)&my->was_x - self->x == 0) {
            my->ring_every++;
        }
    }
    if (self->z > my->was_z) {
        if (self->z - *(u32 *)&my->was_z == 0) {
            my->ring_every++;
        }
    } else {
        if (*(u32 *)&my->was_z - self->z == 0) {
            my->ring_every++;
        }
    }
    if (my->ring_every == 2) {
        my->ring_every = 0x20;
    } else if (my->ring_every == 1) {
        my->ring_every = 0x10;
    } else {
        my->ring_every = 8;
    }
    sprite_animate(self, bf12_2_anim, 4);
    alice_2_rings_add(self);
}

void bf12_alice_rise(Actor *self) {
    if ((my->leaving_b == 0) && (my->leaving_a == 0)) {
        self->y = (s32)(self->y - 0x6000);
        if (self->y < 0) {
            self->y = 0;
        }
    }
}

void bf12_light_column(Bf125B5870 *self) {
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
    } else if (g_alice_has_given) {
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
    thing_draw(self, 0, &smoke_model, &self->turn, &self->at, &self->size, (bf12_2_pictures[self->picture] + 0x10), 0, (s32)&bf12_2_smoke_color, 143);
    self->at.x = x;
    self->at.z = z;
}

void bf12_alice_vanish_in_lights(Actor *self) {
    sound_play(0xaaa9, 0, (s32)self);
    alice_2_light_add((Actor *)self);
    self->flags = (s32)(self->flags | 0x1000);
    my->ring_count = 0;
    actor_set_state((Actor *)self, 2);
}
