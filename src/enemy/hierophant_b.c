#include "creature.h"

/* The Hierophant, number 5: the kinds that come in other places. The rest is in hierophant.c. */

CREATURE(HierophantB, u8 step; u8 unused_59; u16 size; u8 wait; u8 unused_5d; u8 delay; u8 unused_5f; s32 way; u32 reach; Actor *maker;)
#define my ((HierophantB *)self)

extern __declspec(data) Model hierophant_b_body_2;
extern __declspec(data) u8 hierophant_b_model_2[], hierophant_b_model_1[], hierophant_b_colors[];
extern s32 model_draw_near(s32 a0, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, s32 colors, u16 mode);
extern void ice_pieces_make(Actor *self, s32 ahead);
void hierophant_b_ice_cross(Actor *self);
extern __declspec(data) Model hierophant_b_body_1;
extern __declspec(data) s32 *hierophant_b_scripts[];
Actor *hierophant_b_make(void);
void hierophant_b(Actor *self);

Actor *hierophant_b_make(void) {
    Actor *self = actor_add(hierophant_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 31);
    actor_reset_info(self);
    self->model = &hierophant_b_body_1;
    self->flags |= 0x20;
    actor_restart_picture(self);
    return self;
}

void hierophant_b(Actor *self) {
    actor_run_script(self, hierophant_b_scripts);
}

/* The cross of ice: step 0 grows, 1 goes up, 2 tips, 3 comes down on its way; 0xff = its maker has died, it falls. */
void hierophant_b_ice_cross(Actor *self) {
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
        self->model = &hierophant_b_body_2;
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
        model_draw_near(0, hierophant_b_model_2, &self->turn, (Vec3 *)&self->x, &size, 0, 0, (s32)hierophant_b_colors, 0);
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
        model_draw_near(0, hierophant_b_model_2, &turn, &at, &size, 0, 0, (s32)hierophant_b_colors, 0);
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
                actor_set_attack(self, g_enemy_powers[44], 2);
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
        thing_draw(self, 0, hierophant_b_model_1, &self->turn, &at, &size, 0, 0, (s32)hierophant_b_colors, 0);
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

