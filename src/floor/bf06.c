#include "creature.h"
#include "model.h"

/* Only in BF06: how the floor begins, a gate that melts when it is struck, the item that follows the belt to the Collector,
 * and Alice where she stands and wanders. */

CREATURE(Thing, union { struct { u16 pad58; u8 pad5a; u8 unused_5b; }; struct { u16 pad58_2; u8 pad5a_2; u8 ring_every; }; }; s32 was_x; s32 was_z; u8 leaving_b; u8 leaving_a; u8 leaving_for_good;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 pads00[0x22]; s16 unused_22; };
} Own;

typedef struct {
    void (*update)();
    SVec3 turn;
    s32 x, y, z;                /* 0x0c */
    void *shape;
    u8 step, way;               /* 0x1c: way = place in the wave, 256 steps */
    s32 height;                 /* 0x20 */
    s32 pad24[2];
    s32 flags;                  /* 0x2c */
    u16 kind;                   /* 0x30 */
    u16 power;
} Gate;
extern s16 *gate_corners_a();
extern __declspec(data) s16 g_sines[];
extern __declspec(data) FloorModels bf06_shape_1, bf06_shape_2;
extern void small_effect_clear();
void bf06_gate_update(Gate *self);
extern void item_hand_over(Actor *self, Actor *other);
extern __declspec(data) u8 bf06_things[];
extern __declspec(data) s32 *bf06_wheel_scripts[];
extern __declspec(data) s32 *bf06_hopper_scripts[];
extern __declspec(data) s32 *bf06_empress_b_1_scripts[];
extern __declspec(data) s32 *bf06_star_scripts[];
extern __declspec(data) u16 bf06_pictures[];
extern __declspec(data) u8 bf06_colors[];
extern __declspec(data) u8 bf06_model[];
extern __declspec(data) u8 g_say_belt_takes;
extern __declspec(data) u8 g_say_belt_no;
extern __declspec(data) u8 g_say_belt_refuses;
extern __declspec(data) u16 g_alice_talks;
extern __declspec(data) u16 g_alice_part;
extern __declspec(data) u8 g_alice_refusal;
extern __declspec(data) u8 g_alice_has_given_back;
extern __declspec(data) u8 g_alice_light_step;
extern __declspec(data) u8 g_alice_has_given;
extern __declspec(data) u8 g_alice_state;
extern __declspec(data) u8 g_archangel_heard_on;
extern __declspec(data) u8 smoke_model;
extern void item_draw_in(s32 self);
extern void alice_light_side_add();
extern void alice_1_rings_add(Actor *self);
extern __declspec(data) u16 g_region;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern s32 item_name(Item *item);
extern void item_show_turned(Actor *item);
extern u16 keeper_take(Actor *actor);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
void bf06_start(void);
void bf06_draw_in_make(void);
void item_follow(Actor *self);
void item_let_fall(Actor *self);
void bf06_wheel(Actor *self);
void bf06_hopper(Actor *self);
void bf06_empress_strike_end(Actor *self, u16 more);
void bf06_empress_b_1(Actor *self);
void bf06_star(Actor *self);
void alice_vanish_for_good(Actor *self);
void alice_vanish_a(Actor *self);
void alice_vanish_b(Actor *self);
void alice_hide_below(Actor *self);
void alice_give_if_new(Actor *self);
void alice_gift_update(Actor *self);
s32 alice_give_back(Actor *self);
void alice_wander(Actor *self);
void alice_rise(Actor *self);
void alice_take_item(Actor *self);
void alice_light_column();
void alice_light_side();

EFFECT(Bf06242Bac, s32 picture; s32 frames;)
EFFECT(Bf06242De8, s32 unused_5c; s32 pad60; s32 frames; s32 right;)

void bf06_start(void) {
    room_take(0, 0);
    room_take(1, 1);
    rooms_add_things(bf06_things, 5);
    g_archangel_heard_on |= 4;
}

void bf06_draw_in_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(item_draw_in);
    do {

    } while (effect == 0);
    *(u16 *)&((Actor *)effect)->dy = 0x56;
    *(u16 *)&((Actor *)effect)->dz = 0x28;
    ((Own *)effect)->unused_22 = 0x28;
}

/* step 0: keeps the corners of its model; 1: waits for a blow, and tells the other half; 2: the corners run down; 3: what is
 * left shrinks on the ground. */
void bf06_gate_update(Gate *self) {
    Vertex *from;
    s16 *to;
    s32 unused[1];
    s32 at[3];
    s32 sink[2];
    FloorModels *shape;
    u16 n, left;
    u16 along;
    u16 kind;                   /* also: whether the corner is at the open side */
    Gate *other;
    switch (self->step) {
    case 0:
        self->shape = g_floor->shapes[self->flags & 0xff];
        self->height = self->y;
        to = gate_corners_a(self->kind);
        if (to) {
            from = ((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->verts;
            n = *(u16 *)&((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->vert_count;
            do {
                *to++ = from->x;
                *to++ = from->y;
                *to++ = from->z;
                from++;
            } while (--n);
        }
        self->step++;
        break;
    case 1:
        if (self->flags & 0x100) {
            sound_play(0xaa84, 0, 0);
            sound_play(0xaa70, 0, 0);
            other = (Gate *)g_small_effects;
            do {
                if (other->update) {
                    switch (self->kind) {
                    case 1:
                    case 2:
                        if (other->kind == 1 || other->kind == 2) {
                            other->way = 0x40;
                            other->step = 2;
                        }
                        break;
                    case 3:
                    case 4:
                        if (other->kind == 3 || other->kind == 4) {
                            other->way = 0x40;
                            other->step = 2;
                        }
                        break;
                    }
                }
            } while (++other < (Gate *)&g_small_effects[30]);
        }
        break;
    case 2:
        to = gate_corners_a(self->kind);
        if (to) {
            if (self->way < 0x80) {
                sink[0] = sink[1] = g_sines[self->way];
                sink[0] >>= 4;
                sink[1] >>= 5;
            } else {
                sink[0] = sink[1] = -g_sines[self->way];
                sink[0] >>= 5;
                sink[1] >>= 4;
            }
            self->way += 4;
            from = ((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->verts;
            n = *(u16 *)&((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->vert_count;
            left = 0;
            at[0] = from->x & ~0x3f;
            along = at[0] == -0x1000 || at[0] == 0x1000;
            do {
                at[0] = from->x & ~0x3f;
                at[1] = from->y & ~0x3f;
                at[2] = from->z & ~0x3f;
                to++;
                if (along) {
                    kind = (at[2] > 0 && (at[0] == -0x1000 || at[0] == 0x1000)) || (at[2] < 0 && at[0] == 0);
                } else {
                    kind = (at[0] > 0 && (at[2] == -0x1000 || at[2] == 0x1000)) || (at[0] < 0 && at[2] == 0);
                }
                if (kind) {
                    if (at[1] == 0) {
                        *to += (s16)(sink[0] >> 1);
                    } else {
                        *to += (s16)sink[0];
                    }
                } else {
                    if (at[1] == 0) {
                        *to += (s16)(sink[1] >> 1);
                    } else {
                        *to += (s16)sink[1];
                    }
                }
                left++;
                if (*to > 0x1000) {
                    *to = 0x1000;
                    left--;
                }
                to += 2;
                from++;
            } while (--n);
            if (left == 0) {
                self->step++;
                self->shape = 0;
            }
        }
        self->y += 0x1999;
        break;
    case 3:
        to = gate_corners_a(self->kind);
        if (to) {
            n = *(u16 *)&((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->vert_count;
            left = 0;
            do {
                if (*to > 0) {
                    *to -= 0x20;
                    if (*to < 0) {
                        *to = 0;
                    }
                    left++;
                } else if (*to < 0) {
                    *to += 0x20;
                    if (*to > 0) {
                        *to = 0;
                    }
                    left++;
                }
                to += 2;
                if (*to > 0) {
                    *to -= 0x80;
                    if (*to < 0) {
                        *to = 0;
                    }
                    left++;
                } else if (*to < 0) {
                    *to += 0x80;
                    if (*to > 0) {
                        *to = 0;
                    }
                    left++;
                }
                to++;
            } while (--n);
            if (left == 0) {
                kind = self->kind;
                small_effect_clear(self);
                other = (Gate *)g_small_effects;
                do {
                    if (other->update) {
                        switch (kind) {
                        case 1:
                        case 2:
                            if (other->kind == 1 || other->kind == 2) {
                                small_effect_clear(other);
                            }
                            break;
                        case 3:
                        case 4:
                            if (other->kind == 3 || other->kind == 4) {
                                small_effect_clear(other);
                            }
                            break;
                        }
                    }
                } while (++other < (Gate *)&g_small_effects[30]);
                return;
            }
        }
        break;
    }
    at[1] = self->y;
    self->y = self->height;
    if (self->kind == 1 || self->kind == 2) {
        shape = &bf06_shape_1;
    } else {
        shape = &bf06_shape_2;
    }
    square_draw_parts(shape, &self->turn, (Vec3 *)&self->x, self->flags & 0xc000, 0);
    self->y = at[1];
}

/* An item that goes to the one in scale_z, gets smaller, and is taken or refused. */
void item_follow(Actor *self) {
    Actor *to = (Actor *)self->scale_z;
    s32 x, z;
    if (actor_distance(to, self) > 0x1e000) {
        if ((self->x > to->x + 0x3000) || (self->x < to->x - 0x3000)) {
            if (to->x < self->x) {
                self->x -= 0x3000;
            } else {
                self->x += 0x3000;
            }
        }
        if ((self->z > to->z + 0x3000) || (self->z < to->z - 0x3000)) {
            if (to->z < self->z) {
                self->z -= 0x3000;
            } else {
                self->z += 0x3000;
            }
        }
    }
    if ((self->y > to->y + 0x5000) || (self->y < to->y - 0x5000)) {
        if (to->y < self->y) {
            self->y -= 0x3000;
        } else {
            self->y += 0x3000;
        }
    }
    if (self->scale_y) {
        self->scale_y -= 0x100;
        if (self->scale_y == 0) {
            self->y = to->y;
            if ((g_region == 0) || (((u8 *)to)[0x24] != 0)) {
                message_show(&g_say_belt_no, 0, 0);
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)item_let_fall;
            } else if (keeper_take(self)) {
                message_show((void *)(&g_say_belt_takes), 0, item_name(&actor_info(self)->item));
                sound_play(0xaaa6, 0x200, (s32)self);
                actor_remove(self);
                ((u8 *)to)[0x24]++;
            } else {
                message_show(&g_say_belt_refuses, 0, 0);
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)item_let_fall;
            }
            return;
        }
    }
    self->turn.z += 0x200;
    x = self->scale_x;
    z = self->scale_z;
    self->scale_x = self->scale_y;
    self->scale_z = self->scale_y;
    item_show_turned(self);
    self->scale_x = x;
    self->scale_z = z;
}

void item_let_fall(Actor *self) {

    self->scale_x = 0x1000;
    self->scale_y = 0x1000;
    self->scale_z = 0x1000;
    (actor_info(self))->item.flags |= 0x80;
    actor_set_speed(0xa000, 0, (s16)((direction_to(self, g_actors) & 0xff) * 0x10), self);
    self->dy = 0;
    self->push = 0;
    item_lie(self);
    self->update = (void *)item_fly;
    self->flags &= ~0x100;
}

void bf06_wheel(Actor *self) {
    actor_run_script(self, bf06_wheel_scripts);
}

void bf06_hopper(Actor *self) {
    actor_run_script(self, bf06_hopper_scripts);
}

void bf06_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void bf06_empress_b_1(Actor *self) {
    actor_run_script(self, bf06_empress_b_1_scripts);
}

void bf06_star(Actor *self) {
    actor_run_script(self, bf06_star_scripts);
}

void alice_vanish_for_good(Actor *self) {
    g_alice_state |= 2;
    g_alice_talks |= 0x8000;
    g_alice_part = 0;
    self->flags |= 0x1000;
    my->leaving_for_good = 1;
    actor_set_state(self, 1);
}

void alice_vanish_a(Actor *self) {
    self->flags |= 0x1000;
    my->leaving_a = 1;
    actor_set_state(self, 1);
}

void alice_vanish_b(Actor *self) {
    self->flags |= 0x1000;
    my->leaving_b = 1;
    actor_set_state(self, 1);
}

void alice_hide_below(Actor *self) {
    self->y = 0x3c000;
}

void alice_give_if_new(Actor *self) {
    if (g_alice_has_given == 0) {
        alice_light_side_add(LEFT_OUT(self));
    }
    g_alice_light_step = 1;
}

void alice_gift_update(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z = self->z + fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    self->step++;
    if (self->step == 0xa) {
        (actor_info(self))->item.flags &= ~0x80;
        self->angle = (direction_to(self, g_actors) - 0x50) * 0x10;
        actor_set_speed(0x14000, 0, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

s32 alice_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_alice_has_given_back) {
        return 1;
    }
    info = actor_info(self);
    g_alice_has_given_back = 1;
    made = actor_add(alice_gift_update, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        actor_info(made);
        info->item.flags |= 0x80;
        item_hand_over(self, made);
        made->x = self->x;
        made->y = -0x32000;
        made->z = self->z;
        made->flags |= 0x220;
    }
    return 0;
}

/* Walks near the place where she began. The less she moves, the slower the rings come. */
void alice_wander(Actor *self) {
    my->was_x = self->x;
    my->was_z = self->z;
    if (self->step == 0) {
        self->step++;
        self->dx = self->x;
        self->dz = self->z;
    }
    if (actor_distance(self, g_actors) < 0xc0000) {
        actor_walk_to(self, g_actors, 0x1000, 0x70);
    } else {
        actor_wander(self, 0x1000, 0x40);
    }
    if (self->x > self->dx + 0x28000) {
        self->x = self->dx + 0x28000;
    }
    if (self->x < self->dx - 0x28000) {
        self->x = self->dx - 0x28000;
    }
    if (self->z > self->dz + 0x28000) {
        self->z = self->dz + 0x28000;
    }
    if (self->z < self->dz - 0x28000) {
        self->z = self->dz - 0x28000;
    }
    my->ring_every = 0;
    if (self->x > my->was_x) {
        if (self->x - my->was_x < 0x800) {
            my->ring_every++;
        }
    } else {
        if (my->was_x - self->x < 0x800) {
            my->ring_every++;
        }
    }
    if (self->z > my->was_z) {
        if (self->z - my->was_z < 0x800) {
            my->ring_every++;
        }
    } else {
        if (my->was_z - self->z < 0x800) {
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
    alice_1_rings_add(self);
}

void alice_rise(Actor *self) {
    if ((my->leaving_b == 0) && (my->leaving_a == 0) && (my->leaving_for_good == 0)) {
        self->y = (s32)(self->y - 0x6000);
        if (self->y < -0x1a000) {
            self->y = -0x1a000;
            g_alice_light_step = 0;
        }
    }
}

/* g_alice_refusal: 4 = a parasite, 3 = one certain brand, 2 = something not known, 5 = the pure water, 1 = anything else. One
 * certain crystal she keeps. */
void alice_take_item(Actor *self) {
    ActorInfo *info;
    u16 id;
    g_alice_has_given_back = 0;
    if (text_get_tile() == 0) {
        g_alice_refusal = 0;
    }
    info = actor_info(self);
    if (self->flags & 0x400) {
        if ((id = info->item.id) == 0xe05) {
            actor_set_state(self, 2);
            return;
        }
        if ((id & 0xff00) == 0xd00) {
            alice_give_back(self);
            g_alice_refusal = 4;
        } else if (id == 0x907) {
            alice_give_back(self);
            g_alice_refusal = 3;
        } else if (info->item.flags & 0x1000) {
            alice_give_back(self);
            g_alice_refusal = 2;
        } else if (id == 0xe02) {
            alice_give_back(self);
            g_alice_refusal = 5;
        } else {
            alice_give_back(self);
            g_alice_refusal = 1;
        }
    }
}

/* A column of light that opens before her and closes again. */
void alice_light_column(Bf06242Bac *self) {
    s32 x;
    s32 z;
    x = self->at.x;
    z = self->at.z;
    self->at.x += fixed_mul_cos_sin(-0x1000, 0, g_shake_angle);
    self->at.z += fixed_mul_cos_cos(-0x1000, 0, g_shake_angle);
    if (!(self->state & STARTED)) {
        self->at.y = -0x3c000;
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
    thing_draw(self, 0, &smoke_model, &self->turn, &self->at, &self->size, (bf06_pictures[self->picture] + 0x10), 0, (s32)bf06_colors, 143);
    self->at.x = x;
    self->at.z = z;
}

void alice_light_side(Bf06242De8 *self) {
    s32 x;
    s32 z;
    x = self->at.x;
    z = self->at.z;
    if (self->right) {
        self->at.x += fixed_mul_cos_sin(-0x4000, 0, (s16)(g_shake_angle + 0x40));
        self->at.z = self->at.z + fixed_mul_cos_cos(-0x4000, 0, (s16)(g_shake_angle + 0x40));
    } else {
        self->at.x += fixed_mul_cos_sin(-0x4000, 0, (s16)(g_shake_angle - 0x40));
        self->at.z = self->at.z + fixed_mul_cos_cos(-0x4000, 0, (s16)(g_shake_angle - 0x40));
    }
    if (!(self->state & STARTED)) {
        self->at.y = -0x48000;
        self->speed.y = 0x800;
        self->size.x = 0xccc;
        self->size.y = 0xccc;
        self->unused_5c = 2;
        self->state |= STARTED;
    }
    self->turn.z += 0x200;
    self->frames++;
    if (!(self->frames & 1) || (self->at.y < -0x1dfff)) {
        thing_draw(self, 0, bf06_model, &self->turn, &self->at, &self->size, 0, 0, 0, 0);
    }
    self->at.y += self->speed.y;
    self->speed.y += 0x199;
    if (self->at.y >= -0x9fff) {
        big_effect_clear(self);
        return;
    }
    self->at.x = x;
    self->at.z = z;
}

