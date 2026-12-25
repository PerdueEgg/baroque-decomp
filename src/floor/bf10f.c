#include "creature.h"
#include "rooms.h"
#include "model.h"

/* Only in BF10F: how the floor begins, two kinds of gate (see bf12f.c), and copies of creature functions. */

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
extern __declspec(data) FloorModels bf10f_shape_1, bf10f_shape_2;
extern __declspec(data) MoreThings bf10f_things[];
extern __declspec(data) u8 g_koriels_freed;
extern __declspec(data) u8 g_archangel_heard_on;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(MoreThings *more, u16 count);
extern void scene_set_back(s32 top, s32 bottom, s32 r, s32 g, u16 b, u16 r2, u16 g2, u16 b2);
void bf10f_start(void);
void bf10f_gate_double_update(Gate *self);
extern __declspec(data) s16 g_sines[];
extern __declspec(data) FloorModels bf10f_gate_models;
extern void small_effect_clear();
void bf10f_gate_update(Gate *self);
extern __declspec(data) void *bf10f_anim_1[];
extern __declspec(data) s32 *bf10f_power_scripts[];
extern __declspec(data) void *bf10f_anim_2[];
extern __declspec(data) s32 *bf10f_reaper_scripts[];
extern __declspec(data) u8 tower_put_anim_1[];
extern __declspec(data) s32 *bf10f_tower_scripts[];
s32 bf10f_gate_corners(s32 self);
extern s32 actor_animate(Actor *actor, s32 list);
void bf10f_power(Actor *self);
void bf10f_power_draw(Actor *self, s32 more, s32 more_2);
void bf10f_reaper(Actor *self);
void bf10f_reaper_walk(Actor *self, s32 more, s32 more_2);
void bf10f_tower(Actor *self);
void tower_put(Actor *self);

s32 bf10f_gate_corners(s32 self) {
    if (self == 0) {
        return 0x801ea800;
    }
    if (self == 8) {
        return 0x801ea8d8;
    }
    if (self == 0xc) {
        return 0x801ea9d4;
    }
    return 0;
}

void bf10f_power(Actor *self) {
    actor_run_script(self, bf10f_power_scripts);
}

/* Put_Body */
void bf10f_power_draw(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf10f_anim_1, 0x4008);
}

void bf10f_reaper(Actor *self) {
    actor_run_script(self, bf10f_reaper_scripts);
}

/* Put_Blade */
void bf10f_reaper_walk(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf10f_anim_2, 0x4008);
}

void bf10f_tower(Actor *self) {
    actor_run_script(self, bf10f_tower_scripts);
}

/* Tower_put */
void tower_put(Actor *self) {
    self->turn.y = self->angle ^ my->way;
    actor_animate(self, (s32)tower_put_anim_1);
}

void bf10f_gate_update(Gate *self) {
    Vertex *from;
    s16 *to;
    s32 pad[1];
    s32 side[2];
    s32 middle[2];
    s32 x, y, z, drop;
    u16 n, left;
    u16 part, ahead;
    switch (self->step) {
    case 0:
        self->shape = g_floor->shapes[self->flags & 0xff];
        self->height = self->y;
        to = (void *)(bf10f_gate_corners((s32)self->kind));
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
        part = 0;
        if (self->flags & 0x100) {
            sound_play(0xaa70, 0, 0);
            if (g_player.x > self->x) {
                part = 2;
            } else if (g_player.x < self->x) {
                part = 3;
            }
            self->way = 0;
            self->age = 0;
            self->step = part;
        }
        break;
    case 2:
    case 3:
        to = (void *)(bf10f_gate_corners((s32)self->kind));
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
                    ahead = z > 0x800;
                } else {
                    ahead = z < 0x800;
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
                if (y == -0x1000) {
                    *to += (s16)(drop >> 1);
                    left++;
                } else {
                    *to += (s16)drop;
                    left++;
                }
                if (*to > 0) {
                    *to = 0;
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
        to = (void *)(bf10f_gate_corners((s32)self->kind));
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
                if (*to > 0x800) {
                    *to -= 0x40;
                    if (*to < 0x800) {
                        *to = 0x800;
                    }
                    left++;
                } else if (*to < 0x800) {
                    *to += 0x40;
                    if (*to > 0x800) {
                        *to = 0x800;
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
    square_draw_parts(&bf10f_gate_models, &self->turn, (Vec3 *)&self->x, self->flags & 0xc000, 0);
    self->y = y;
}

/* Two rooms are only there while Koriel 1, 7 or 8 is the next. */
void bf10f_start(void) {
    s32 take;
    scene_set_floor(0x20000);
    if (g_koriels_freed == 1 || g_koriels_freed == 7 || g_koriels_freed == 8) {
        take = 1;
    } else {
        take = 0;
    }
    room_take(4, take);
    if (take) {
        room_take(14, 1);
    }
    room_take(0, 1);
    rooms_add_things(bf10f_things, 6);
    g_archangel_heard_on |= 2;
    scene_set_back(100, 240, 0, 0, 0, 32, 64, 96);
}

void bf10f_gate_double_update(Gate *self) {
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
        to = (void *)(bf10f_gate_corners((s32)self->kind));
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
            case 8:
            case 9:
                if (g_player.z > self->z) {
                    i = 2;
                } else if (g_player.z < self->z) {
                    i = 3;
                }
                break;
            case 12:
            case 13:
            case 14:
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
                    case 8:
                    case 9:
                        if (other->kind == 8 || other->kind == 9) {
                            other->way = 0;
                            other->age = 0;
                            other->step = i;
                        }
                        break;
                    case 12:
                    case 13:
                    case 14:
                        if (other->kind == 12 || other->kind == 13 || other->kind == 14) {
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
        to = (void *)(bf10f_gate_corners((s32)self->kind));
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
        to = (void *)(bf10f_gate_corners((s32)self->kind));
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
                        case 8:
                        case 9:
                            if (other->kind == 8 || other->kind == 9) {
                                small_effect_clear(other);
                            }
                            break;
                        case 12:
                        case 13:
                        case 14:
                            if (other->kind == 12 || other->kind == 13 || other->kind == 14) {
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
    if (self->kind == 8 || self->kind == 9) {
        shape = &bf10f_shape_1;
    } else {
        shape = &bf10f_shape_2;
    }
    square_draw_parts(shape, &self->turn, (Vec3 *)&self->x, self->flags & 0xc000, 0);
    self->y = y;
}
