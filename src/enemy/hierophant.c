#include "creature.h"

/* The Hierophant, number 5 ("Hiero" in the original source). It floats about and throws a cross of ice. */

CREATURE(Hierophant, u8 wait;)
#define my ((Hierophant *)self)

extern __declspec(data) Model g_hierophant_model;
extern __declspec(data) Model g_ice_cross_box;
extern __declspec(data) s32 *g_hierophant_scripts[];
extern __declspec(data) u8 g_ice_colors_b[];
extern __declspec(data) u8 *g_ice_models[];
extern __declspec(data) u8 g_ice_colors[];
extern __declspec(data) u8 g_ice_cross_flat[];
extern __declspec(data) u8 g_ice_cross_model[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern __declspec(data) s16 g_contact_angle;                              /* 0x800bf4a0 */
extern s32 model_draw_near(s32 a0, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, s32 colors, u16 mode);
Actor *hierophant_make(void);
void hierophant(Actor *self);
void hierophant_turn(Actor *self);
void hierophant_chase_begin(Actor *self);
void hierophant_chase(Actor *self);
void hierophant_float(Actor *self);
void hierophant_find(Actor *self);
void hierophant_float_begin(Actor *self);
void hierophant_strike(Actor *self);
void ice_cross(Actor *self);
void ice_piece();
void ice_pieces_make(Actor *self, s32 more);

/* HieroInit */
Actor *hierophant_make(void) {
    Actor *self = actor_add(hierophant, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 5);
    actor_reset_info(self);
    self->model = &g_hierophant_model;
    self->flags |= 0x20;
    actor_restart_picture(self);
    return self;
}

/* Hiero */
void hierophant(Actor *self) {
    actor_run_script(self, g_hierophant_scripts);
}

/* Dir_set */
void hierophant_turn(Actor *self) {
    TURN_TO_PLAYER(self);
}

/* chace_init */
void hierophant_chase_begin(Actor *self) {
    my->wait = ((random_bits() & 0x1f) * 2) + 0x19;
}

/* Hiero_Chace */
void hierophant_chase(Actor *self) {
    hierophant_float(self);
    if (self->flags & HELD) {
        return;
    }
    if (player_in_way(self) == 0 && (--my->wait == 0 || actor_sees_near(self, g_actors, 0xb4000, 0x800))) {
        actor_next_state(self);
    }
}

/* Floating_Hie */
void hierophant_float(Actor *self) {
    if (self->y > -0xf000) {
        self->dy -= 0x333;
    } else {
        self->dy += 0x333;
    }
    self->y += self->dy;
}

/* Turns round and round until the player is there. Roll */
void hierophant_find(Actor *self) {
    s32 room;
    self->angle = (self->angle + 0x20) & 0xff0;
    if ((g_frame_count & 1) != (g_turn_count & 1)) {
        room = map_room_at(self) & 0xffff;
        if (room == map_room_at(g_actors) || actor_sees_near(self, g_actors, 0x100000, 0x1000)) {
            actor_next_state(self);
        }
    }
}

/* FloatingInit_Hie */
void hierophant_float_begin(Actor *self) {
    self->y = -0x15000;
}

/* Icereq */
void hierophant_strike(Actor *self) {
    Actor *cross = actor_add(ice_cross, 73, 0);
    if (cross) {
        cross->own68 = (s32)self;
        sound_play(0xaa5e, 0, (s32)self);
    }
}

/* The cross grows above it, rises, falls over towards the player, and breaks on what it hits. step: 0 = grows, 1 = rises,
 * 2 = tips over, 3 = strikes down, 255 = its maker has been hit: it just drops. At_Closs */
CREATURE(IceCross, u8 step; u8 unused_59; u16 size; u8 wait; u8 unused_5d; u8 delay; u8 unused_5f; s32 way; u32 reach; Actor *maker;)
#undef my
#define my ((IceCross *)self)
void ice_cross(Actor *self) {
    Vec3 size, at, before, way;
    SVec3 turn;
    Actor *hit;
    Actor *maker;
    s32 dx, dy, dz;
    s32 off;
    u16 n;
    if (!(self->flags & 1)) {
        self->flags |= 0x1001;
        my->step = 0;
        my->unused_59 = 0;
        my->size = 0x200;
        my->wait = 5;
        my->unused_5d = 0;
        my->delay = 5;
        my->unused_5f = 0;
        my->way = 0;
        my->reach = 0x5000;
        maker = my->maker;
        self->x = maker->x;
        self->y = -0x32000;
        self->z = maker->z;
        self->turn.z = 0x200;
        self->model = &g_ice_cross_box;
    }
    if (my->step == 0xff) {
        self->y += self->dy;
        self->dy += 0x4cc;
        if (self->y > -0x14000) {
            at.x = self->x;
            at.y = self->y;
            at.z = self->z;
            goto broken;
        }
        size.x = size.y = size.z = my->size;
        model_draw_near(0, g_ice_cross_model, &self->turn, (Vec3 *)&self->x, &size, 0, 0, (s32)g_ice_colors, 0);
        return;
    }
    if (my->delay) {
        my->delay--;
        return;
    }
    if (my->step != 3 || self->look < 0x120) {
        TURN_TO_PLAYER(self);
    }
    actor_set_speed(my->reach, 0, self->angle, self);
    at.x = self->x + self->dx;
    at.z = self->z + self->dz;
    at.y = self->y;
    if (my->step >= 2) {
        vector_turn(&before, 0, my->way << 8, 0, 0, 0x380, self->angle);
        at.x += before.x;
        at.y += before.y;
        at.z += before.z;
    }
    size.x = size.y = size.z = my->size;
    if (my->step >= 2) {
        turn.x = self->turn.x;
        turn.z = 0;
        turn.y = self->angle;
        model_draw_near(0, g_ice_cross_model, &turn, &at, &size, 0, 0, (s32)g_ice_colors, 0);
        before.x = self->x;
        before.y = self->y;
        before.z = self->z;
        self->x = at.x;
        self->y = at.y;
        self->z = at.z;
        dx = self->dx;
        dy = self->dy;
        dz = self->dz;
        actor_set_speed(0x19000, 0, self->angle, self);
        if (contact_room(self)) {
            goto broken;
        }
        self->dx = dx;
        self->dy = dy;
        self->dz = dz;
        hit = contact_any(self, g_actors, 0);
        if (hit == 0) {
            vector_turn(&way, 0x19000, 0, 0, 0, 0, self->angle);
            self->x += way.x;
            self->z += way.z;
            hit = contact_any(self, g_actors, 0);
        }
        if (hit == (Actor *)1) {
            goto broken;
        }
        if (hit && my->way > 0) {
            if (hit == (Actor *)1) {
                goto broken;
            }
            if (my->maker != hit && !(hit->flags & 0x1000)) {
                actor_set_attack(self, g_enemy_powers[5], 2);
                actor_hit(self, hit, 0xb4000, -0x1000, 0);
                goto broken;
            }
        } else if (self->y > 0) {
            goto broken;
        }
        self->x = before.x;
        self->y = before.y;
        self->z = before.z;
    } else {
        thing_draw(self, 0, g_ice_cross_flat, &self->turn, &at, &size, 0, 0, (s32)g_ice_colors, 0);
    }
    maker = my->maker;
    switch (my->step) {
    case 0:
        if (my->size < 0x1800) {
            my->size += 0x200;
        } else if (--my->wait == 0) {
            my->step = 1;
        }
        break;
    case 1:
        if (self->turn.z == 0 && self->y < -0x47fff) {
            my->step = 2;
            self->turn.x = 0xc80;
        } else {
            self->turn.z = (self->turn.z - 0x200) & 0xe00;
        }
        if (my->reach < 0x14000) {
            my->reach += 0x5000;
        }
        if (self->y >= -0x48000) {
            self->y -= 0x2000;
        }
        break;
    case 2:
        if (self->turn.x) {
            self->turn.x = (self->turn.x + 0x80) & 0xff0;
            if (self->turn.x == 0) {
                my->step = 3;
                self->look = -0x100;
                sound_play(0xaa5f, 0, (s32)self);
            }
        }
        break;
    case 3:
        my->way += self->look;
        self->look += 0x30;
        break;
    }
    if (my->step != 3 && my->step != 0xff && maker->flags & 0x1000) {
        my->step = 0xff;
        self->dy = 0;
    }
    return;
broken:
    off = 0;
    for (n = 0; n < 4; n++) {
        vector_turn(&before, 0, off, 0, 0, -0x8000, self->angle);
        self->x = at.x + before.x;
        self->y = at.y + before.y + 0x9000;
        self->z = at.z + before.z;
        ice_pieces_make(self, 1);
        off -= 0x10000;
    }
    sound_play(0x115, 0x200, (s32)self);
    actor_remove(self);
}

/* Two pieces that fly apart. Ice_Hahen */
EFFECT(IcePiece, s32 which; s32 turns; Vec3 way; Vec3 way2;)
void ice_piece(IcePiece *self) {
    Vec3 size, at;
    s32 angle;
    u16 left = 0;
    if (!(self->state & STARTED)) {
        self->size.x = 0x1000;
        self->size.y = 0x800;
        angle = (self->which + (random_next() & 0x7f0)) & 0xff0;
        self->speed.x = fixed_mul_cos_sin(0x1800, 0, angle);
        self->speed.z = fixed_mul_cos_cos(0x1800, 0, angle);
        self->which = self->turn.z;
        self->turn.z = random_next() & 0xff0;
        self->turns = (random_next() & 0xf0) - 0x70;
        self->way.x = 0;
        self->way.y = 0;
        self->way.z = 0;
        self->way2.x = 0;
        self->way2.y = 0;
        self->way2.z = 0;
        self->speed.y = -0x2000 - (random_next() & 0x1e00);
        self->size.z = -0x2000 - (random_next() & 0x1e00);
        if (self->at.y > -0x1000) {
            self->at.y = -0x1000;
        }
        self->state |= STARTED | MAY_END;
    }
    self->way.x += self->speed.x;
    self->way.y += self->speed.y;
    self->way.z += self->speed.z;
    at.x = self->at.x + self->way.x;
    at.y = self->at.y + self->way.y;
    at.z = self->at.z + self->way.z;
    if (at.y < 0 && self->size.x) {
        self->speed.y += 0x666;
        self->turn.x += self->turns;
        size.x = size.y = size.z = self->size.x;
        thing_draw(self, 0, g_ice_models[self->which], &self->turn, &at, &size, 0, 0, (s32)g_ice_colors_b, 0);
        self->size.x -= 0x40;
        left++;
    }
    self->way2.x -= self->speed.x;
    self->way2.y += self->size.z;
    self->way2.z -= self->speed.z;
    at.x = self->at.x + self->way2.x;
    at.y = self->at.y + self->way2.y;
    at.z = self->at.z + self->way2.z;
    if (at.y < 0 && self->size.y) {
        self->size.z += 0x666;
        size.x = size.y = size.z = self->size.y;
        thing_draw(self, 0, g_ice_models[self->which], &self->turn, &at, &size, 0, 0, (s32)g_ice_colors_b, 0);
        self->size.y -= 0x20;
        left++;
    }
    if (left == 0) {
        big_effect_clear(self);
    }
}

/* Three of them, away from the wall that was hit. ahead = not where it is, but where it aims. Born_Hahen */
void ice_pieces_make(Actor *self, s32 ahead) {
    s32 angle;
    s32 wall = g_contact_angle;
    u16 n;
    BigEffect *piece;
    if (wall < 0) {
        angle = (self->angle - (wall + 0x400)) & 0xff0;
    } else {
        angle = (self->angle + (-0x400 - wall)) & 0xff0;
    }
    for (n = 0; n < 3; n++) {
        piece = big_effect_add(self, ice_piece);
        if (piece) {
            piece->x = self->x;
            piece->z = self->z;
            if (ahead) {
                piece->x += fixed_mul_cos_sin(0x2d000, 0, self->angle);
                piece->z += fixed_mul_cos_cos(0x2d000, 0, self->angle);
            }
            ((IcePiece *)piece)->which = angle;
            ((IcePiece *)piece)->turn.z = n;
        }
    }
}
