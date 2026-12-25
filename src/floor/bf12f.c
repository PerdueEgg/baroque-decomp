#include "creature.h"
#include "model.h"

/* Only in BF12F: how the floor begins, two kinds of gate that melt when they are struck, and copies of creature functions. */

CREATURE(Thing, s32 pad58[3]; s32 way;)
#define my ((Thing *)self)

typedef struct {
    void (*update)();
    SVec3 turn;
    s32 x, y, z;                /* 0x0c */
    void *shape;
    u8 step, way, age;               /* 0x1c: way = place in the wave, 256 steps */
    s32 height;                 /* 0x20 */
    s32 pad24[2];
    s32 flags;                  /* 0x2c */
    u16 kind;                   /* 0x30 */
    u16 power;
} Gate;
extern __declspec(data) FloorModels bf12f_shape_3, bf12f_shape_4;
void gate_double_update(Gate *self);
extern s16 *gate_corners_c();
extern __declspec(data) s16 g_sines[];
extern __declspec(data) FloorModels bf12f_shape_1, bf12f_shape_2;
extern void small_effect_clear();
void gate_update_c(Gate *self);
extern void bf12_eliza_core(Actor *self);
extern __declspec(data) u8 bf12f_things[];
extern __declspec(data) s32 *bf12f_hanged_man_scripts[];
extern __declspec(data) u8 bf12f_animate_anim_1[];
extern __declspec(data) s32 *bf12f_tower_scripts[];
extern __declspec(data) u16 bf12f_pictures[];
extern u8 bf12f_smoke_color;
extern __declspec(data) u8 g_eliza_state;
extern __declspec(data) u8 g_alice_has_given;
extern __declspec(data) u8 smoke_model;
extern s32 actor_animate(Actor *actor, s32 list);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern void scene_set_back(s32 top, s32 bottom, s32 r, s32 g, u16 b, u16 r2, u16 g2, u16 b2);
void bf12f_start(void);
void bf12f_eliza_core_make(void);
void bf12f_hanged_man(Actor *self);
void bf12f_tower(Actor *self);
void bf12f_tower_put(Actor *self);
void bf12f_light_column();

EFFECT(Bf12F602Df4, s32 picture; s32 frames;)

void bf12f_start(void) {
    scene_set_floor(0x20000);
    room_take(1, 1);
    room_take(0, 1);
    rooms_add_things(bf12f_things, 6);
    scene_set_back(0x64, 0xf0, 0, 0, 0, 0x20, 0x40, 0x60);
}

void bf12f_eliza_core_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(&bf12_eliza_core);
    do {

    } while (effect == 0);
    if (g_eliza_state & 0x80) {
        effect->pushed[3][0] = 0x80;
        effect->pushed[1][0]++;
        ((Actor *)effect)->flags = 0x10000;
    }
}

/* Melts from the side that is struck: step 2 or 3; the middle follows after 30 frames, and 4 is what is left. */
void gate_update_c(Gate *self) {
    Vertex *from;
    s16 *to;
    s32 pad[1];
    s32 side[2];
    s32 middle[2];
    s32 x, y, z, drop;
    u16 n, left;
    u16 part, ahead;
    FloorModels *shape;
    switch (self->step) {
    case 0:
        self->shape = g_floor->shapes[self->flags & 0xff];
        self->height = self->y;
        to = gate_corners_c(self->kind);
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
            sound_play(0xaa70, 0, 0);
            self->way = 0;
            self->age = 0;
            if (self->kind == 1) {
                if (g_player.x > self->x - 0x900) {
                    self->step = 2;
                } else if (g_player.x < self->x - 0x900) {
                    self->step = 3;
                }
            } else {
                if (g_player.z > self->z - 0x900) {
                    self->step = 2;
                } else if (g_player.z < self->z - 0x900) {
                    self->step = 3;
                }
            }
        }
        break;
    case 2:
    case 3:
        to = gate_corners_c(self->kind);
        if (to) {
            side[0] = middle[0] = g_sines[self->way];
            middle[1] = side[1] = g_sines[(self->way + 0x40) & 0xff];
            side[0] /= 24;
            side[1] /= 24;
            middle[0] >>= 4;
            middle[1] >>= 4;
            if (side[0] < 0) {
                side[0] *= -1;
                side[0] >>= 1;
            }
            if (side[1] < 0) {
                side[1] *= -1;
                side[1] >>= 1;
            }
            if (middle[0] < 0) {
                middle[0] *= -1;
            }
            if (middle[1] < 0) {
                middle[1] *= -1;
            }
            self->way += 2;
            if (self->age != 0xff) {
                self->age++;
            }
            from = ((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->verts;
            n = *(u16 *)&((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->vert_count;
            left = 0;
            do {
                to++;
                x = from->x & ~0x3f;
                y = from->y & ~0x3f;
                z = from->z & ~0x3f;
                if (self->step == 2) {
                    ahead = z < 0;
                } else {
                    ahead = z > 0;
                }
                if (ahead) {
                    part = (x == -0x1000 || x == 0x1000) + 1;
                } else if (self->age > 30) {
                    part = (x == 0) + 3;
                } else {
                    part = 0;
                }
                switch (part) {
                case 1:
                    drop = side[0];
                    break;
                case 2:
                    drop = side[1];
                    break;
                case 3:
                    drop = middle[0];
                    break;
                case 4:
                    drop = middle[1];
                    break;
                default:
                    drop = 0;
                }
                if (y == 0) {
                    *to += (s16)(drop >> 1);
                    left++;
                } else {
                    *to += (s16)drop;
                    left++;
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
    case 4:
        to = gate_corners_c(self->kind);
        if (to) {
            n = *(u16 *)&((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->vert_count;
            left = 0;
            do {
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
                to += 2;
                if (*to > 0) {
                    *to -= 0x10;
                    if (*to < 0) {
                        *to = 0;
                    }
                    left++;
                } else if (*to < 0) {
                    *to += 0x10;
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
    y = self->y;
    self->y = self->height;
    if (self->kind == 1) {
        shape = &bf12f_shape_1;
    } else {
        shape = &bf12f_shape_2;
    }
    square_draw_parts(shape, &self->turn, (Vec3 *)&self->x, self->flags & 0xc000, 0);
    self->y = y;
}

/* The same for a gate of several parts, which go together. */
void gate_double_update(Gate *self) {
    Vertex *from;
    s16 *to;
    s32 side[2];
    s32 middle[2];
    s32 back[2];
    s32 x, y, z, drop, sine;
    u16 n, left;
    u16 i, ahead;
    FloorModels *shape;
    Gate *other;
    switch (self->step) {
    case 0:
        self->shape = g_floor->shapes[self->flags & 0xff];
        self->height = self->y;
        to = gate_corners_c(self->kind);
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
        i = 0;
        if (self->flags & 0x100) {
            sound_play(0xaa70, 0, 0);
            switch (self->kind) {
            case 12:
            case 13:
                if (g_player.z > self->z) {
                    i = 2;
                } else if (g_player.z < self->z) {
                    i = 3;
                }
                break;
            case 16:
            case 17:
            case 18:
                if (g_player.x > self->x) {
                    i = 2;
                } else if (g_player.x < self->x) {
                    i = 3;
                }
                break;
            }
        }
        if (i) {
            other = (Gate *)g_small_effects;
            do {
                if (other->update) {
                    switch (self->kind) {
                    case 12:
                    case 13:
                        if (other->kind == 12 || other->kind == 13) {
                            other->way = 0;
                            other->age = 0;
                            other->step = i;
                        }
                        break;
                    case 16:
                    case 17:
                    case 18:
                        if (other->kind == 16 || other->kind == 17 || other->kind == 18) {
                            other->way = 0;
                            other->age = 0;
                            other->step = i;
                        }
                        break;
                    }
                }
            } while (++other < (Gate *)&g_small_effects[30]);
        }
        break;
    case 2:
    case 3:
        to = gate_corners_c(self->kind);
        if (to) {
            side[0] = g_sines[self->way];
            side[1] = g_sines[(self->way + 0x40) & 0xff];
            middle[0] = g_sines[(self->way + 0x20) & 0xff];
            middle[1] = g_sines[(self->way + 0x60) & 0xff];
            back[0] = g_sines[(self->way + 0x40) & 0xff];
            back[1] = g_sines[(self->way + 0x80) & 0xff];
            for (i = 0; i < 2; i++) {
                side[i] >>= 5;
                middle[i] >>= 5;
                back[i] >>= 5;
                sine = side[i];
                if (sine < 0) {
                    side[i] = -sine;
                    side[i] >>= 1;
                }
                sine = middle[i];
                if (sine < 0) {
                    middle[i] = -sine;
                    middle[i] >>= 1;
                }
                sine = back[i];
                if (sine < 0) {
                    back[i] = -sine;
                    back[i] >>= 1;
                }
            }
            self->way += 2;
            if (self->age != 0xff) {
                self->age++;
            }
            from = ((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->verts;
            n = *(u16 *)&((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->vert_count;
            left = 0;
            do {
                to++;
                x = from->x & ~0x3f;
                y = from->y & ~0x3f;
                z = from->z & ~0x3f;
                if (self->step == 2) {
                    ahead = z > 0;
                } else {
                    ahead = z < 0;
                }
                if (ahead) {
                    if (x == -0x1000 || x == 0x1000) {
                        drop = side[0];
                    } else {
                        drop = side[1];
                    }
                } else if (z == 0) {
                    if (self->age > 20) {
                        if (x == -0x1000 || x == 0x1000) {
                            drop = middle[0];
                        } else {
                            drop = middle[1];
                        }
                    } else {
                        drop = 0;
                    }
                } else {
                    if (self->age > 40) {
                        if (x == -0x1000 || x == 0x1000) {
                            drop = back[0];
                        } else {
                            drop = back[1];
                        }
                    } else {
                        drop = 0;
                    }
                }
                if (y == 0) {
                    *to += (s16)(drop >> 1);
                    left++;
                } else {
                    *to += (s16)drop;
                    left++;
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
        self->y += 0xccc;
        break;
    case 4:
        to = gate_corners_c(self->kind);
        if (to) {
            n = *(u16 *)&((FloorModels *)g_floor->models_b)[self->flags & 0xff].parts->model->vert_count;
            left = 0;
            do {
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
                i = self->kind;
                small_effect_clear(self);
                other = (Gate *)g_small_effects;
                do {
                    if (other->update) {
                        switch (i) {
                        case 12:
                        case 13:
                            if (other->kind == 12 || other->kind == 13) {
                                small_effect_clear(other);
                            }
                            break;
                        case 16:
                        case 17:
                        case 18:
                            if (other->kind == 16 || other->kind == 17 || other->kind == 18) {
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
    y = self->y;
    self->y = self->height;
    if (self->kind == 12 || self->kind == 13) {
        shape = &bf12f_shape_3;
    } else {
        shape = &bf12f_shape_4;
    }
    square_draw_parts(shape, &self->turn, (Vec3 *)&self->x, self->flags & 0xc000, 0);
    self->y = y;
}

void bf12f_hanged_man(Actor *self) {
    actor_run_script(self, bf12f_hanged_man_scripts);
}

void bf12f_tower(Actor *self) {
    actor_run_script(self, bf12f_tower_scripts);
}

/* Tower_put */
void bf12f_tower_put(Actor *self) {
    self->turn.y = self->angle ^ my->way;
    actor_animate(self, (s32)bf12f_animate_anim_1);
}

void bf12f_light_column(Bf12F602Df4 *self) {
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
    thing_draw(self, 0, &smoke_model, &self->turn, &self->at, &self->size, (bf12f_pictures[self->picture] + 0x10), 0, (s32)&bf12f_smoke_color, 143);
    self->at.x = x;
    self->at.z = z;
}

