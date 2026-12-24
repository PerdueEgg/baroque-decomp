#include "creature.h"
#include "model.h"
#include "rooms.h"

/* Only in BF07: how the floor begins, and its gate (the same as in bf06.c). */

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
extern __declspec(data) FloorModels bf07_shape_1, bf07_shape_2;
extern void small_effect_clear();
void bf07_gate_update(Gate *self);
extern __declspec(data) MoreThings bf07_things[];
extern __declspec(data) u8 g_koriels_freed;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(MoreThings *more, u16 count);
void bf07_start(void);
extern __declspec(data) s32 *bf07_devil_scripts[];
extern __declspec(data) s32 *bf07_star_scripts[];
void bf07_devil(Actor *self);
void bf07_star(Actor *self);
void bf07_remove(Actor *self);

void bf07_devil(Actor *self) {
    actor_run_script(self, bf07_devil_scripts);
}

void bf07_star(Actor *self) {
    actor_run_script(self, bf07_star_scripts);
}

void bf07_remove(Actor *self) {
    actor_remove(self);
}

/* One room is only there while Koriel 0 or 5 is the next. */
void bf07_start(void) {
    s32 take;
    if (g_koriels_freed == 0 || g_koriels_freed == 5) {
        take = 1;
    } else {
        take = 0;
    }
    room_take(0, take);
    room_take(1, 0);
    rooms_add_things(bf07_things, 3);
}

void bf07_gate_update(Gate *self) {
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
        shape = &bf07_shape_1;
    } else {
        shape = &bf07_shape_2;
    }
    square_draw_parts(shape, &self->turn, (Vec3 *)&self->x, self->flags & 0xc000, 0);
    self->y = at[1];
}
