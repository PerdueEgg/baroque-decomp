#include "creature.h"
#include "model.h"
#include "rooms.h"

/* Only in BF11F: how the floor begins, its gates (see gate_double_update in bf12f.c), and copies of creature functions. */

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
extern __declspec(data) s16 g_sines[];
extern __declspec(data) FloorModels bf11f_shape_1, bf11f_shape_2, bf11f_shape_3, bf11f_shape_4;
extern void small_effect_clear();
void bf11f_gate_double_update(Gate *self);
extern __declspec(data) MoreThings bf11f_things[];
extern __declspec(data) u8 g_koriels_freed;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(MoreThings *more, u16 count);
extern void scene_set_back(s32 top, s32 bottom, s32 r, s32 g, u16 b, u16 r2, u16 g2, u16 b2);
void bf11f_start(void);
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) void *bf11f_anim[];
extern __declspec(data) s32 *bf11f_reaper_scripts[];
extern __declspec(data) s32 *bf11f_hanged_man_scripts[];
extern __declspec(data) u8 bf11f_animate_anim_1[];
extern __declspec(data) s32 *bf11f_tower_scripts[];
s32 bf11f_gate_corners(s32 self);
extern s32 actor_animate(Actor *actor, s32 list);
void bf11f_reaper(Actor *self);
void bf11f_reaper_walk(Actor *self, s32 more, s32 more_2);
void bf11f_hanged_man(Actor *self);
void bf11f_tower(Actor *self);
void bf11f_tower_put(Actor *self);
void bf11f_collect_within_32(Actor *self);
void bf11f_remove(Actor *self);

s32 bf11f_gate_corners(s32 self) {
    if (self == 0) {
        return 0x801ea800;
    }
    if (self == 1) {
        return 0x801ea8fc;
    }
    if (self == 4) {
        return 0x801ea9f8;
    }
    if (self == 8) {
        return 0x801eaaf4;
    }
    return 0;
}

void bf11f_reaper(Actor *self) {
    actor_run_script(self, bf11f_reaper_scripts);
}

/* Put_Blade */
void bf11f_reaper_walk(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf11f_anim, 0x4008);
}

void bf11f_hanged_man(Actor *self) {
    actor_run_script(self, bf11f_hanged_man_scripts);
}

void bf11f_tower(Actor *self) {
    actor_run_script(self, bf11f_tower_scripts);
}

/* Tower_put */
void bf11f_tower_put(Actor *self) {
    self->turn.y = self->angle ^ my->way;
    actor_animate(self, (s32)bf11f_animate_anim_1);
}

void bf11f_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf11f_remove(Actor *self) {
    actor_remove(self);
}

void bf11f_start(void) {
    s32 take;
    scene_set_floor(0x20000);
    if (g_koriels_freed == 3 || g_koriels_freed == 6) {
        take = 1;
    } else {
        take = 0;
    }
    room_take(4, take);
    rooms_add_things(bf11f_things, 6);
    scene_set_back(100, 240, 0, 0, 0, 32, 64, 96);
}

void bf11f_gate_double_update(Gate *self) {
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
        to = (void *)(bf11f_gate_corners((s32)self->kind));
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
            case 0:
                self->way = 0;
                self->age = 0;
                if (g_player.x > self->x) {
                    self->step = 2;
                } else if (g_player.x < self->x) {
                    self->step = 3;
                }
                break;
            case 1:
                self->way = 0;
                self->age = 0;
                if (g_player.z > self->z) {
                    self->step = 2;
                } else if (g_player.z < self->z) {
                    self->step = 3;
                }
                break;
            case 4:
            case 5:
                if (g_player.z > self->z) {
                    i = 2;
                } else if (g_player.z < self->z) {
                    i = 3;
                }
                break;
            case 8:
            case 9:
            case 10:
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
                    case 4:
                    case 5:
                        if (other->kind == 4 || other->kind == 5) {
                            other->way = 0;
                            other->age = 0;
                            other->step = i;
                        }
                        break;
                    case 8:
                    case 9:
                    case 10:
                        if (other->kind == 8 || other->kind == 9 || other->kind == 10) {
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
        to = (void *)(bf11f_gate_corners((s32)self->kind));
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
        to = (void *)(bf11f_gate_corners((s32)self->kind));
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
                        case 4:
                        case 5:
                            if (other->kind == 4 || other->kind == 5) {
                                small_effect_clear(other);
                            }
                            break;
                        case 8:
                        case 9:
                        case 10:
                            if (other->kind == 8 || other->kind == 9 || other->kind == 10) {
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
    if (self->kind == 0) {
        shape = &bf11f_shape_1;
    } else if (self->kind == 1) {
        shape = &bf11f_shape_2;
    } else if (self->kind == 4 || self->kind == 5) {
        shape = &bf11f_shape_3;
    } else {
        shape = &bf11f_shape_4;
    }
    square_draw_parts(shape, &self->turn, (Vec3 *)&self->x, self->flags & 0xc000, 0);
    self->y = y;
}
