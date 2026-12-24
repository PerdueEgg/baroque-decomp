#include "creature.h"

/* The Fool, number 22. It throws a bouncing ball, lets four flames circle around itself, for as long as they last nothing
 * hurts it, and jumps out of sight to another square. (The first loop in fool_flames, when the Fool dies, never counts down: it
 * goes on until there is no room for another effect.) */

CREATURE(Fool, union { s32 far_out; struct { u8 step; u8 wait; s16 defence_kept; }; struct { u16 pad58; u8 head_step; u8 pad5b; }; }; union { s32 spin; struct { u16 picture; u8 flames; u8 flames_wait; }; }; union { struct { u16 body_size; u8 has_picture; u8 pad63; }; struct { u8 flames_before; u8 unused_61; u16 pad62; }; }; u16 head_width; u16 head_height; union { s32 other; Actor *other_actor; };)
#define my ((Fool *)self)

extern void do_nothing(void);
extern __declspec(data) s32 g_map_objects[];
void fool_vanish(Actor *self);
extern void do_nothing(void);
extern __declspec(data) u8 fool_pieces_1[];
extern __declspec(data) u8 fool_carried[];
extern __declspec(data) u8 fool_model_2[];
extern __declspec(data) u8 fool_model_1[][0x1c];
extern __declspec(data) u8 fool_body_model[];
extern __declspec(data) u8 fool_model_3[];
extern __declspec(data) u8 fool_model_4[];
extern __declspec(data) u8 fool_model_5[];
extern __declspec(data) u8 fool_model_6[];
extern __declspec(data) Model fool_body_1;
extern __declspec(data) Model fool_body_2;
extern __declspec(data) s8 fool_steps[];
extern __declspec(data) s32 *fool_scripts[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern s32 actor_is_off_map(Actor *actor);
extern void actor_put_on_square(Actor *actor, s32 square);
extern Actor *carried_add(Actor *owner, void *part, void *update);
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));
extern s32 actor_draw_if_near(Actor *actor, s32 a1, s32 a2, s32 a3, Vec3 *pos, s32 a5, s16 a6, s16 a7, s32 a8, u16 a9);
extern void actor_animation_start(Actor *actor);
extern s32 square_is_free(Actor *actor, u16 square, void *map);
extern __declspec(data) s32 g_map_objects[0x1000];
extern void light_cross(Actor *item);
extern void sprite_load_parts(Actor *actor, void *part);
extern void sprite_load_standin(Actor *actor, s32 hidden);
Actor *fool_make(void);
void fool(Actor *self);
s32 fool_wall_between(Actor *self);
void fool_float(Actor *self);
void fool_flames(Actor *self);
void fool_choose(Actor *self);
void fool_lose_flame(Actor *self);
s32 fool_ball_make(Actor *self);
void fool_jump(Actor *self);
void fool_choose_begin(Actor *self);
void fool_unfold(Actor *self);
void fool_unfold_begin(Actor *self, s32 more);
void fool_throw(Actor *self);
void fool_throw_begin(s32 self, s32 more);
void fool_light_flames(Actor *self);
void fool_ball(Actor *self);
void fool_ball_place(Actor *self);
void fool_flames_place(Actor *self);
void fool_flame_away();

EFFECT(FoolEffect, u32 flame; s32 pull; s32 life; s32 pad68; s32 way; s32 unused_70;)

Actor *fool_make(void) {
    Actor *self = actor_add(fool, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x16);
    actor_reset_info(self);
    self->y = -0xc000;
    self->own60 = 0;
    self->own5c = 0;
    self->own58 = 0;
    (*(s16 *)((u8 *)self + 0x64)) = 0x100;
    (*(s16 *)((u8 *)self + 0x66)) = 0x100;
    self->model = &fool_body_1;
    self->flags |= 0x1020;
    (*(s8 *)((u8 *)self + 0x5f)) = (s8) (((random_bits() & 0x1f) * 2) + 0x3c);
    return self;
}

void fool(Actor *self) {
    actor_run_script(self, fool_scripts);
}

/* Is there a wall between it and the player? Looks three ways. */
s32 fool_wall_between(Actor *self) {
    u16 blocked = 0;
    u16 n;
    s32 reach, size, way, free;
    way = (self->angle - 0x20) & 0xff0;
    reach = self->model->size + 0xa000;
    size = self->model->box[0] << 0xc;
    for (n = 0; n < 3; n++) {
        actor_set_speed(reach, 0, (s16)way, self);
        if (contact_room(self)) {
            free = g_contact_distance + 0x4000;
            if (free < actor_distance(self, g_actors) - size) {
                blocked++;
                break;
            }
        }
        way = (way + 0x20) & 0xff0;
    }
    return blocked;
}

void fool_float(Actor *self) {
    s32 room;
    if (self->y >= -0x7fff) {
        self->dy -= 0x333;
    } else {
        self->dy += 0x333;
    }
    self->y += self->dy;
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if ((g_frame_count & 1) != (g_turn_count & 1)) {
        room = map_room_at(self) & 0xffff;
        if (room == map_room_at(g_actors) || actor_distance(self, g_actors) < 0x180000) {
            actor_next_state(self);
        }
    }
}

/* What a small flame looks like, kept in one word of the effect. */
typedef union Flame {
    s32 all;
    u16 look;
    struct { u8 a, b, step, wait; } n;
    struct { u16 look, rest; } h;
} Flame;

/* The flames that circle around it; each hit costs one. */
void fool_flames(Actor *self) {
    Vec3 at;
    Flame flame;
    Actor *from;
    BigEffect *new;
    s32 way;
    u16 n;
    s32 lost = 0;
    if (self->model) {
        from = (Actor *)my->other;
        if (from->flags & 0x1000) {
            self->flags |= 0x1000;
        }
        self->x = from->x;
        self->z = from->z;
        self->y = from->y + actor_middle(from) + 0x10000;
        way = self->angle;
        if (((u8 *)from)[0x5e] != my->flames_before) {
            lost = 1;
            my->flames_before = ((u8 *)from)[0x5e];
        }
        for (n = 0; n < ((u8 *)from)[0x5e]; n++) {
            vector_turn(&at, 0, 0, my->far_out, 0, 0, (s16)way);
            at.x += from->x;
            at.z += from->z;
            at.y = self->y;
            if (!(self->flags & 0x1000)) {
                thing_draw(self, 0, fool_model_1[1], 0, &at, &self->scale_x, (self->own6c & 0x3ff), ((s32)self->own6c >> 0xa), 0, 0);
            } else {
                n = 3;
                flame.h.look = self->own6c;
                flame.h.rest = 0;
                while (n) {
                    new = big_effect_add(self, fool_flame_away);
                    if (new == 0) {
                        break;
                    }
                    ((FoolEffect *)new)->flame = flame.all;
                    new->x += at.x;
                    new->z += at.z;
                    new->y = self->y;
                }
            }
            way += 0x400;
        }
        if (self->flags & 0x1000) {
            actor_remove(self);
            return;
        }
        if (lost) {
            n = 3;
            vector_turn(&at, 0, 0, my->far_out, 0, 0, (s16)way);
            flame.h.look = self->own6c;
            flame.h.rest = 0;
            while (n) {
                new = big_effect_add(self, fool_flame_away);
                if (new == 0) {
                    break;
                }
                ((FoolEffect *)new)->flame = flame.all;
                new->x += at.x;
                new->z += at.z;
                new->y = self->y;
                n--;
            }
        }
        if (my->flames_before == 0) {
            actor_remove(self);
            return;
        }
        if (my->far_out > 0x20000) {
            self->angle += (s16)my->spin;
            my->spin += 4;
            if (my->spin > 0x60) {
                my->spin = 0x60;
            }
        } else {
            my->far_out += 0x4000;
        }
        my->unused_61 = (my->unused_61 + 1) & 3;
    }
}

/* Lights its flames, jumps to a square near the player when he is far away, or throws. */
void fool_choose(Actor *self) {
    Actor *made;
    Actor *made_b;
    ActorInfo *info_b;
    s16 row;
    u16 column;
    s16 to_column;
    s16 to_row;
    s32 square;
    s32 room;
    s32 z;
    s32 x;
    s32 k;
    u16 tries;
    u16 id;
    u32 kind;
    u16 way;
    u8 left;
    u8 has;
    u8 wait;
    fool_lose_flame(self);
    if (!(self->flags & HELD)) {
        if (my->flames == 0) {
            left = my->flames_wait;
            if (left == 0) {
                if ((random_bits() & 7) == 4) {
                    my->flames_wait = (u8)(((random_bits() & 0x1f) * 2) + 0x50);
                    if (actor_distance(self, g_actors) < 0x180000) {
                        made = carried_add(self, fool_carried, fool_flames);
                        if (made) {
                            has = my->has_picture;
                            if (has == 0) {
                                my->has_picture = (u8)(has + (u32)1);
                                my->picture = (s16)made->own6c;
                            }
                            my->flames = 4;
                            actor_set_state(self, 8);
                        }
                    } else {
                        goto block_12;
                    }
                } else {
                    wait = ((random_bits() & 0x1f) * 2) + 0x1e;
                    goto block_11;
                }
            } else {
                wait = (u32)left - 1;
block_11:
                my->flames_wait = wait;
                goto block_12;
            }
        } else {
block_12:
            room = room_inside(self) & 0xffff;
            if (room != 0xffff) {
                if (room == room_inside(g_actors)) {
                    if ((actor_distance(self, g_actors) >= 0x200001) && (my->wait == 0)) {
                        tries = 0x50;
                        column = (s16)((s32)g_player.x >> 0x13) + 0x20;
                        row = 0x1f - (s16)((s32)g_player.z >> 0x13);
                        z = self->z;
                        x = self->x;
                        way = random_bits() & 0x1f & 0xffff;
loop_17:
                        to_column = column + fool_steps[(k = way * 2)];
                        to_row = row + fool_steps[k + 1];
                        if ((to_column >= 0) && (to_row >= 0) && (to_column < 0x40) && (to_row < 0x40) && (square = (to_row << 6) + to_column, kind = g_map_objects[square] & 0xff, (kind != 0xff)) && (kind < 236) && (actor_put_on_square(self, square & 0xffff), (square_is_free(self, square & 0xffff, g_map_objects) != 0))) {
                            made_b = actor_add(do_nothing, 1, 0);
                            if (made_b) {
                                made_b->flags |= 0x1000;
                                made_b->x = self->x;
                                made_b->z = self->z;
                                made_b->model = &fool_body_1;
                                id = actor_info(self)->id;
                                info_b = actor_info(made_b);
                                info_b->id = id;
                                info_b->hp = 0x3e7;
                                info_b->defence_more = 0x3e7;
                                my->other = (s32)made_b;
                                my->step = 0;
                                my->wait = 5;
                                self->x = x;
                                self->z = z;
                                self->flags |= 0x1000;
                                sound_play(0xf00, 0, (s32)self);
                                actor_next_state(self);
                            }
                        } else {
                            way++;
                            if (way >= 0x50) {
                                way = 0;
                            }
                            tries--;
                            if (tries) {
                                goto loop_17;
                            }
                        }
                        self->x = x;
                        self->z = z;
                    } else if (!(self->flags & IN_DARKNESS) && (fool_wall_between(self) == 0)) {
                        if ((actor_distance(self, g_actors) < 0x200000) && (my->wait == 0)) {
                            if (fool_ball_make(self)) {
                                actor_set_state(self, 5);
                            }
                        } else if ((actor_distance(self, g_actors) < 0x90000) && (my->wait < 10) && (fool_ball_make(self) != 0)) {
                            actor_set_state(self, 5);
                        }
                    }
                } else if (!(self->flags & IN_DARKNESS) && (fool_wall_between(self) == 0)) {
                    if ((actor_distance(self, g_actors) < 0x200000) && (my->wait == 0)) {
                        if (fool_ball_make(self)) {
                            actor_set_state(self, 5);
                        }
                    } else if ((actor_distance(self, g_actors) < 0x90000) && (my->wait < 10) && (fool_ball_make(self) != 0)) {
                        actor_set_state(self, 5);
                    }
                }
            } else if ((actor_sees_near(self, g_actors, 0xc8000, 0) != 0) && (fool_wall_between(self) == 0) && (fool_ball_make(self) != 0)) {
                actor_set_state(self, 5);
            }
            if (my->wait) {
                my->wait--;
            }
        }
    }
}

/* Each hit takes a flame; with the last one it can be hurt again. */
void fool_lose_flame(Actor *self) {
    if (self->flags & 0x100) {
        if (my->flames) {
            if (--my->flames == 0) {
                ActorInfo *info = actor_info(self);
                info->defence_more = my->defence_kept;
            }
        }
    }
}

s32 fool_ball_make(Actor *self) {
    Actor *made;
    if (self->flags & HELD) {
        return 0;
    }
    made = carried_add(self, fool_carried, fool_ball);
    if (made) {
        made->angle = self->angle;
        if (my->has_picture == 0) {
            my->has_picture++;
            my->picture = made->own6c;
        }
        return 1;
    }
    return 0;
}

/* Shrinks to nothing, waits at the other place, and grows again. */
void fool_jump(Actor *self) {
    s32 place;
    fool_lose_flame(self);
    switch (my->step) {                              /* irregular */
    case 0:
        self->scale_y -= 0x333;
        if (self->scale_y <= 0) {
            self->scale_y = 0;
            place = my->other;
            self->x = ((Actor *)place)->x;
            self->z = ((Actor *)place)->z;
            my->step++;
            self->flags |= 2;
            return;
        }
        return;
    case 1:
        if (--my->wait == 0) {
            my->step++;
            my->wait = 0xf;
            sound_play(0xf00, 0, (s32)self);
            self->flags &= ~2;
            return;
        }
        break;
    case 2:
        self->scale_y += 0x333;
        if (self->scale_y >= 0x1000) {
            self->scale_y = 0x1000;
            actor_remove((Actor *)my->other);
            self->flags &= ~0x1000;
            my->step++;
            return;
        }
        break;
    case 3:
        if (--my->wait == 0) {
            my->wait = 0x3c;
            actor_next_state(self);
        }
        break;
    }
}

void fool_vanish(Actor *self) {
    Actor *made;
    ActorInfo *info;
    s32 x, z, way;
    u32 square;
    u32 kind;
    s16 column, row;
    u16 left, id;
    fool_lose_flame(self);
    switch (my->step) {
    case 0:
        if (--my->wait == 0) {
            x = self->x;
            z = self->z;
            room_inside(self);
            way = self->angle;
            for (left = 16; left; left--) {
                if (left & 8) {
                    actor_set_speed(-0x100000, 0, (s16)way, self);
                } else {
                    actor_set_speed(-0x80000, 0, (s16)way, self);
                }
                self->x = x + self->dx;
                self->z = z + self->dz;
                column = (s16)(self->x >> 19) + 32;
                row = 31 - (s16)(self->z >> 19);
                if (column >= 0 && row >= 0 && column < 64 && row < 64) {
                    square = (row << 6) + column;
                    if ((kind = g_map_objects[square] & 0xff) != 0xff && kind < 236) {
                        actor_put_on_square(self, (u16)square);
                        if (square_is_free(self, (row << 6) + column, g_map_objects)) {
                            made = actor_add(do_nothing, 1, 0);
                            if (made) {
                                made->flags |= 0x1000;
                                made->x = self->x;
                                made->z = self->z;
                                made->model = &fool_body_1;
                                id = actor_info(self)->id;
                                info = actor_info(made);
                                info->id = id;
                                info->hp = 999;
                                ((u16 *)info)[19] = 999;
                                my->other_actor = made;
                                my->wait = 5;
                                my->step++;
                                self->flags |= 0x1000;
                                break;
                            }
                        }
                    }
                }
                way = (way + 0x200) & 0xff0;
            }
            self->x = x;
            self->z = z;
            if (my->step == 0) {
                actor_next_state(self);
            }
            my->wait = 2;
        }
        break;
    case 1:
        self->scale_y -= 0x333;
        if (self->scale_y <= 0) {
            self->scale_y = 0;
            made = my->other_actor;
            self->x = made->x;
            self->z = made->z;
            my->step++;
            self->flags |= 2;
        }
        break;
    case 2:
        if (--my->wait == 0) {
            my->step++;
            my->wait = 15;
            sound_play(0xf00, 0, (s32)self);
            self->flags &= ~2;
        }
        break;
    case 3:
        self->scale_y += 0x333;
        if (self->scale_y >= 0x1000) {
            self->scale_y = 0x1000;
            actor_remove(my->other_actor);
            self->flags &= ~0x1000;
            my->step++;
        }
        break;
    case 4:
        if (--my->wait == 0) {
            my->wait = (random_bits() & 3) + 15;
            actor_next_state(self);
        }
        break;
    }
}

void fool_choose_begin(Actor *self) {
    u32 flags;
    flags = self->flags;
    if (flags & 0x1000) {
        self->flags = flags & ~0x1000;
    }
}

/* The way it first appears: head, body and hands swell up one after the other. */
void fool_unfold(Actor *self) {
    Vec3 at, size;
    u8 *model;
    s16 id, row;
    s32 frame;
    u16 n;
    if (g_player.flags & IN_LUST) {
        if (actor_is_near_camera(self)) {
            sprite_load_standin(self, 0);
        }
    } else {
        sprite_load_parts(self, fool_pieces_1);
    }
    switch (my->step) {
    case 1:
        my->picture += 0x20u;
        if (my->picture > 0x100) {
            my->step++;
            my->head_step++;
        }
        break;
    case 2:
        my->picture -= 2u;
        if (my->picture < 0x100) {
            my->picture = 0x100;
            my->step = 0xff;
        }
        break;
    case 3:
        my->picture += 2u;
        if (my->picture > 0x108) {
            my->step++;
        }
        break;
    case 4:
        my->picture--;
        if (my->picture < 0x100) {
            my->picture = 0x100;
            my->step = 0xff;
        }
        break;
    }
    switch (my->wait) {
    case 1:
        my->body_size += 0x20u;
        if (my->body_size > 0x100) {
            my->wait++;
            my->head_step = 3;
        }
        break;
    case 2:
        my->body_size -= 2u;
        if (my->body_size < 0x100) {
            my->body_size = 0x100;
            my->wait = 0xff;
        }
        break;
    }
    switch (my->head_step) {
    case 1:
        my->head_width -= 0x10u;
        my->head_height += 0x10u;
        if (my->head_width < 240) {
            my->head_step++;
        }
        break;
    case 2:
        my->head_width += 4u;
        my->head_height -= 4u;
        if (my->head_width > 0x100) {
            my->head_width = my->head_height = 0x100;
            my->head_step = 0xff;
            my->wait++;
            sound_play(0xaa4a, 0, (s32)self);
        }
        break;
    case 3:
        my->head_width += 4u;
        my->head_height -= 4u;
        if (my->head_width > 0x110) {
            my->head_step++;
            my->step = 3;
        }
        break;
    case 4:
        my->head_width -= 2u;
        my->head_height += 2u;
        if (my->head_width < 0x100) {
            my->head_width = my->head_height = 0x100;
            my->head_step = 0xfe;
            TURN_TO_PLAYER(self);
            actor_next_state(self);
        }
        break;
    }
    id = actor_info(self)->id & 0x3ff;
    row = ((id - 0x77) / 18) * 8 + 0x15;
    if (!(g_player.flags & IN_LUST)) {
        frame = actor_draw_if_near(self, 0, (s32)fool_body_model, (s32)&self->turn, (Vec3 *)&self->x, 0, id, row, 0, 0x2000);
    }
    size.z = 0x1000;
    at.z = -0x199;
    for (n = 0; n < 4; n++) {
        switch (n) {
        case 0:
            model = fool_model_3;
            size.x = my->head_width;
            size.y = my->head_height;
            at.x = 0;
            at.y = -0x28000;
            break;
        case 1:
            if (my->spin) {
                size.x = size.y = my->body_size;
                at.y = -0x20000;
                model = fool_model_4;
            } else {
                model = 0;
            }
            break;
        case 2:
            if (my->far_out) {
                size.x = size.y = my->picture;
                at.x = -0xe000;
                at.y = -0x2c000;
                model = fool_model_5;
            } else {
                model = 0;
            }
            break;
        default:
            if (my->far_out) {
                size.x = size.y = my->picture;
                at.x = 0xe000;
                model = fool_model_6;
            } else {
                model = 0;
            }
            break;
        }
        if (model) {
            size.x *= 0x10;
            size.y *= 0x10;
            if (!(g_player.flags & IN_LUST)) {
                actor_draw_if_near(self, frame, (s32)model, (s32)&self->turn, &at, (s32)&size, id, row, 0, 0);
            }
        }
    }
    if (my->head_step == 0xfe) {
        my->far_out = 0;
    }
}

void fool_unfold_begin(Actor *self, s32 unused) {
    my->step++;
    sound_play(0xaa4a, 0, (s32)self);
}

void fool_throw(Actor *self) {
    carried_leave(self, fool_ball_place);
    TURN_TO_PLAYER(self);
    if (actor_distance(self, g_actors) < 0x80000) {
        my->step = 0;
        my->wait = 5;
        actor_next_state(self);
        return;
    }
    my->wait = (random_bits() & 3) + 0xf;
    actor_set_state(self, 2);
}

void fool_throw_begin(s32 self, s32 unused) {
    sound_play(0xaa4a, 0, self);
}

void fool_light_flames(Actor *self) {
    ActorInfo *info;
    carried_leave(self, fool_flames_place);
    info = actor_info(self);
    my->defence_kept = (s16)info->defence_more;
    info->defence_more = 0x3e7;
}

void fool_ball(Actor *self) {
    Actor *hit = (Actor *)my->other;
    if (self->model == 0) {
        if (hit->flags & 0x1000) {
            actor_remove(self);
        }
    } else {
        if (actor_is_off_map(self)) {
            actor_remove(self);
            return;
        }
        if (actor_distance(self, g_actors) >= 0x500001) {
            actor_remove(self);
            return;
        }
        hit = contact_any(self, g_actors, 1);
        if (((u32)hit != 0) && ((u32)hit != my->other)) {
            if (hit == (Actor *)1) {
                if (contact_room_level(self)) {
                    self->flags |= 0x1000;
                    light_cross(self);
                    actor_remove(self);
                    return;
                }
                goto block_17;
            }
            if (!(hit->flags & 0x1000)) {
                self->flags |= 0x1000;
                actor_set_speed(g_contact_distance, 0, self->angle, self);
                sound_play(0x12e, 0x200, (s32)self);
                if (!(random_bits() & 7)) {
                    actor_set_attack(self, g_enemy_powers[33], CAUSES(POISONED));
                } else {
                    actor_set_attack(self, g_enemy_powers[33], 0);
                }
                actor_hit(self, hit, 0, (s32)self->angle, 0xa000);
                light_cross(self);
                actor_remove(self);
                return;
            }
            goto block_17;
        }
block_17:
        self->dy += 0x1666;
        actor_move(self);
        actor_info(self);
        self->pushed_way = 0;
        if ((self->dy > 0) && (self->y >= -0xefff)) {
            self->scale_x = 0x1800;
            self->scale_y = 0x2800;
            self->pushed_way = 1;
        }
        if ((self->dy < 0) && (self->y >= -0xbfff)) {
            sound_play(0xf02, 0, (s32)self);
            self->scale_x = 0x2800;
            self->scale_y = 0x1800;
            self->pushed_way = 1;
        }
        if (self->pushed_way == 0) {
            self->scale_x = 0x2000;
            self->scale_y = 0x2000;
        }
        if (self->y > 0) {
            self->y = 0;
            self->dy = -0xb333;
            self->scale_x = 0x3000;
            self->scale_y = 0x1000;
        }
        thing_draw(self, 0, fool_model_2, &self->turn, (Vec3 *)&self->x, &self->scale_x, (self->own6c & 0x3ff), ((s32)self->own6c >> 0xa), 0, 0);
    }
}

void fool_ball_place(Actor *self) {
    s32 from;
    from = my->other;
    TURN_TO_PLAYER(self);
    self->x = ((Actor *)from)->x;
    self->z = ((Actor *)from)->z;
    self->y += -0x1e000;
    actor_set_speed(0xa000, 0, self->angle, self);
    self->model = &fool_body_2;
    actor_animation_start(self);
}

void fool_flames_place(Actor *self) {
    TURN_TO_PLAYER(self);
    self->model = &fool_body_2;
    actor_animation_start(self);
    my->far_out = 0x8000;
    my->spin = 0;
    my->flames_before = 4;
    self->scale_y = self->scale_z = 0x1ccc;
    self->scale_x = 0x1ccc;
}

void fool_flame_away(FoolEffect *self) {
    Vec3 at;
    Flame flame;
    s32 far_;
    if (!(self->state & STARTED)) {
        self->speed.x = -0x2000;
        self->pull = 0;
        self->speed.y = (random_bits() & 0xc00) + 0x800;
        self->turn.y = random_next() & 0xf80;
        far_ = (random_next() & 0x3000) + 0x4000;
        vector_turn(&at, far_, 0, 0, 0, 0, (random_next() & 0xf00));
        self->at.x += at.x;
        self->at.y -= random_next() & 0x7000;
        self->at.z += at.z;
        self->life = (random_bits() & 7) + 0xf;
        flame.n.a = flame.n.b = flame.n.step = 0;
        flame.n.wait = 2;
        self->flame |= flame.all;
        self->way = random_bits() & 0xfc0;
        self->unused_70 = random_bits() & 0x3000;
        self->size.x = self->size.y = self->size.z = 0x300;
        self->state |= STARTED | MAY_END;
    }
    self->speed.x += self->pull;
    if (self->speed.x > 0) {
        self->pull -= 0x333;
    } else {
        self->pull += 0x333;
    }
    vector_turn(&at, self->speed.x, 0, 0, 0, 0, self->turn.y);
    at.x += self->at.x;
    at.z += self->at.z;
    at.y = self->at.y;
    flame.all = self->flame;
    thing_draw(self, 0, fool_model_1[1], 0, &at, &self->size, (flame.look & 0x3ff) + flame.n.step, flame.look >> 0xa, 0, 0);
    vector_turn(&at, -self->speed.x, 0, 0, 0, 0, self->way);
    at.x += self->at.x;
    at.z += self->at.z;
    at.y = self->at.y;
    thing_draw(self, 0, fool_model_1[1], 0, &at, &self->size, (flame.look & 0x3ff) + flame.n.step, flame.look >> 0xa, 0, 0);
    self->at.y -= self->speed.y;
    if (self->life) {
        self->life--;
        return;
    }
    if (--flame.n.wait == 0) {
        flame.n.wait = 2;
        if (++flame.n.step == 4) {
            big_effect_clear(self);
        }
    }
    self->flame = flame.all;
}

