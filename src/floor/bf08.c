#include "creature.h"
#include "model.h"

/* Only in BF08: how the floor begins, its gate (it works like the one in bf06.c, without a second half), and the third
 * working angel. */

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
extern s16 *gate_corners_b();
extern __declspec(data) s16 g_sines[];
extern __declspec(data) FloorModels bf08_shape_1, bf08_shape_2;
extern void small_effect_clear();
void gate_update_b(Gate *self);
extern void item_hand_over(Actor *self, Actor *other);
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) u8 bf08_things[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_worker_part;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u8 g_cursebringer_called;
extern __declspec(data) u8 g_worker_3_has_given_back;
extern __declspec(data) u8 g_worker_3_offer;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
void bf08_start(void);
void worker_3_offer_forget(void);
u16 worker_3_not_ill(Actor *self);
void worker_3_lean_back(Actor *self);
void worker_3_lean_forward(Actor *self);
void worker_3_forget_when_far(Actor *self);
void sagyob_item_act(Actor *self);
s32 item_chk(Actor *self);
void worker_3_take_item(Actor *self);
void bf08_collect_within_32(Actor *self);
void bf08_cursebringer_state_3(Actor *self, u16 more);
void bf08_cursebringer_state_1(Actor *self, u16 more);
void bf08_cursebringer_state_0(Actor *self, u16 more);
void bf08_remove(Actor *self);

void bf08_start(void) {
    room_take(0, 0);
    rooms_add_things(bf08_things, 5);
}

void gate_update_b(Gate *self) {
    Vertex *from;
    s16 *to;
    s32 unused[1];
    s32 at[3];
    s32 sink[2];
    FloorModels *shape;
    u16 n, left;
    u16 along;
    u16 kind;                   /* also: whether the corner is at the open side */
    switch (self->step) {
    case 0:
        self->shape = g_floor->shapes[self->flags & 0xff];
        self->height = self->y;
        to = gate_corners_b(self->kind);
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
            self->way = 0x40;
            self->step = 2;
        }
        break;
    case 2:
        to = gate_corners_b(self->kind);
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
                        left++;
                    } else {
                        *to += (s16)sink[0];
                        left++;
                    }
                } else {
                    if (at[1] == 0) {
                        *to += (s16)(sink[1] >> 1);
                        left++;
                    } else {
                        *to += (s16)sink[1];
                        left++;
                    }
                }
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
        to = gate_corners_b(self->kind);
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
                small_effect_clear(self);
                return;
            }
        }
        break;
    }
    at[1] = self->y;
    self->y = self->height;
    if (self->kind == 0) {
        shape = &bf08_shape_1;
    } else {
        shape = &bf08_shape_2;
    }
    square_draw_parts(shape, &self->turn, (Vec3 *)&self->x, self->flags & 0xc000, 0);
    self->y = at[1];
}

void worker_3_offer_forget(void) {
    g_worker_3_offer = 0;
}

u16 worker_3_not_ill(Actor *self) {
    s32 kind = self->flags & 0x70000;
    if (kind == 0) {
        return 1;
    }
    if (kind == 0x40000) {
        return 1;
    }
    if (kind == 0x20000) {
        return 1;
    }
    if (kind == 0x10000) {
        return 1;
    }
    return 0;
}

void worker_3_lean_back(Actor *self) {
    s16 lean;
    lean = self->turn.x;
    if (lean >= -0x2cf) {
        self->turn.x = lean - 0x20;
    }
}

void worker_3_lean_forward(Actor *self) {
    self->turn.x += 0x80;
    if (self->turn.x > 0) {
        self->turn.x = 0;
    }
}

void worker_3_forget_when_far(Actor *self) {
    g_worker_3_has_given_back = 0;
    if (actor_distance(self, g_actors) >= 0x80001) {
        g_worker_part = 0;
    }
}

/* SagyobItemAct */
void sagyob_item_act(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    self->step++;
    if (self->step == 2) {
        self->angle = (direction_to(self, g_actors) + 0x30) * 0x10;
        actor_set_speed(0xa000, 0xa0, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

/* ItemChk */
s32 item_chk(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_worker_3_has_given_back) {
        return 1;
    }
    info = actor_info(self);
    g_worker_3_has_given_back = 1;
    made = actor_add(sagyob_item_act, 0xf, 0);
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

/* g_worker_3_offer: 2 = the Little one's crystal, 3 = the gun, 4 and 5 = one certain torturer and one certain fluid, 1 =
 * anything else. It all comes back. */
void worker_3_take_item(Actor *self) {
    u16 id;
    g_worker_3_has_given_back = 0;
    if (text_get_tile() == 0) {
        g_worker_3_offer = 0;
    }
    if (self->flags & 0x400) {
        if ((id = actor_info(self)->item.id) == 0xe05) {
            g_worker_3_offer = 2;
        } else if (id == 0x201) {
            g_worker_3_offer = 3;
        } else if (id == 0xa17) {
            g_worker_3_offer = 4;
        } else if (id == 0x807) {
            g_worker_3_offer = 5;
        } else {
            g_worker_3_offer = 1;
        }
        item_chk(self);
        return;
    }
    g_worker_3_offer = 0;
}

void bf08_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf08_cursebringer_state_3(Actor *self, u16 unused) {
    actor_set_state(self, 3);
}

void bf08_cursebringer_state_1(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 1);
}

void bf08_cursebringer_state_0(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    g_cursebringer_called = 1;
    actor_set_state(self, 0);
}

void bf08_remove(Actor *self) {
    actor_remove(self);
}

