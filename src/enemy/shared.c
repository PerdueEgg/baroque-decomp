#include "creature.h"

/* What several creatures have in common: the hopper (a small thing that jumps at the player, and can be trodden on), and the
 * scripts and calls of the characters. */

CREATURE(Shared, u8 step; u8 count; u8 tremble_left; u8 after_player; s32 speed;)
#define my ((Shared *)self)

extern void item_hand_over(Actor *self, Actor *other);
extern __declspec(data) Model shared_body_1;
extern __declspec(data) Model shared_body_2;
extern __declspec(data) u16 shared_heights[];
extern __declspec(data) s32 *hopper_scripts[];
extern __declspec(data) s32 *character_stand_scripts[];
extern __declspec(data) Model shared_body_3;
extern __declspec(data) Model shared_body_4;
extern __declspec(data) s32 *hopper_b_scripts[];
extern void character_greet(Actor *actor);
extern void crumbs(Actor *at);
extern void experience_for(Actor *enemy);
extern void floor_draw(Vec3 *pos, SVec3 *angle);
extern void bf02_remove(Actor *self);
extern void longneck_2_crystal_watch(Actor *self);
extern __declspec(data) u8 g_footprint_model[];
extern __declspec(data) s16 g_shake_x;
extern __declspec(data) s16 g_shake_y;
extern void item_show(Actor *actor);
extern void text_update(void);
Actor *hopper_make(void);
void hopper(Actor *self);
void hopper_drop_in(Actor *self);
void hopper_tremble(Actor *self);
void hopper_splash();
void hopper_jump(Actor *self);
void do_nothing(void);
void character_stand(Actor *self);
void floor_draw_with_text(void);
void item_collect(Actor *self, s16 more);
void state_countdown(Actor *self);
void scene_setup(void);
void longneck_2_float(Actor *self);
void item_hover(Actor *self);
Actor *hopper_b_make(void);
void hopper_b(Actor *self);
void hopper_b_jump(Actor *self);

EFFECT(SharedEffectE99C, s32 pad5c; s32 picture;)

/* SagyobInit */
Actor *hopper_make(void) {
    Actor *self = actor_add(hopper, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x17);
    actor_reset_info(self);
    self->model = &shared_body_1;
    self->done[0] = 0;
    self->done[1] = 0;
    return self;
}

void hopper(Actor *self) {
    actor_run_script(self, hopper_scripts);
}

void hopper_drop_in(Actor *self) {
    switch (my->step) {                              /* irregular */
    case 0:
        if (self->y == 0) {
            self->scale_y = (s32)shared_heights[my->count];
            if (++my->count == 8) {
                self->dx = self->x;
                self->dz = self->z;
                my->step = 1;
                my->count = 0x14;
                my->tremble_left = 0x1e;
                my->speed = 0;
                return;
            }
        } else {
            if (my->step == 0) {
                self->model = &shared_body_1;
                if (contact_room_level(self) == 0) {
                    actor_move(self);
                }
                self->model = 0;
            } else {
                my->step -= 1;
                actor_move(self);
            }
            self->y += my->speed;
            my->speed += 0x1333;
            if (self->y > 0) {
                self->y = 0;
                self->scale_y = 0xa00;
                my->count = 0;
                sound_play(0x111, 0, (s32)self);
                return;
            }
            return;
        }
        break;
    case 1:
        if (--my->count == 0) {
            actor_next_state(self);
            sound_play(0xaaa4, 0, (s32)self);
        }
        break;
    }
}

void hopper_tremble(Actor *self) {
    s32 dx;
    s32 dz;
    s32 dy;
    s32 z;
    if (my->tremble_left & 1) {
        self->x = self->dx;
        z = self->dz;
    } else {
        self->x = self->dx + fixed_mul_cos_sin(-0x1000, 0, (random_next() & 0xff0));
        z = self->dz + fixed_mul_cos_cos(-0x1000, 0, (random_next() & 0xff0));
    }
    self->z = z;
    dx = self->dx;
    dy = self->dy;
    dz = self->dz;
    self->dx = self->dy = self->dz = 0;
    if (--my->tremble_left == 0) {
        my->step = 0;
        my->after_player = 0;
        self->model = &shared_body_1;
        self->flags &= ~0x1000;
        actor_next_state(self);
    }
    self->dx = dx;
    self->dy = dy;
    self->dz = dz;
}

void hopper_splash(SharedEffectE99C *self) {
    if (!(self->state & STARTED)) {
        self->speed.x += fixed_mul_cos_sin(-0x2000, 0, self->turn.y);
        self->speed.z += fixed_mul_cos_cos(-0x2000, 0, self->turn.y);
        self->speed.y = -0x4000;
        self->size.x = self->size.y = self->size.z = 0xccc;
        self->picture = 2;
        self->state |= STARTED | MAY_END;
    }
    actor_move((Actor *)self);
    self->speed.y += 0xb33;
    thing_draw(self, 0, g_footprint_model, &self->turn, &self->at, &self->size, (self->picture + 0x20), 2, 0, 0);
    if ((self->speed.y > 0) && (self->at.y > 0)) {
        big_effect_clear(self);
    }
}

/* step 0: chooses a free direction; 1: is in the air, hits whom it meets; 2: lies flat, and can be trodden on; 3: jumps at
 * the player. */
void hopper_jump(Actor *self) {
    Actor *found;
    BigEffect *new;
    u16 n, k;
    s32 way, more, back;
    switch (my->step) {
    case 0:
        way = random_next() & 0xf80;
        for (n = 0; n < 32; n++) {
            actor_set_speed(0x40000, 0, (s16)way, self);
            if (contact_any(self, g_actors, 0) == 0) {
                break;
            }
            way = (way + 0x80) & 0xff0;
            if (n == 31) {
                break;
            }
        }
        actor_set_speed(0x2800, 0, (s16)way, self);
        self->dy = 0;
        self->angle = way;
        my->speed = -0x8000;
        my->step = 1;
        my->count = 0;
        actor_set_state(self, 2);
        sound_play(0xaaa2, 0, (s32)self);
        break;
    case 1:
        if (contact_any(self, g_actors, 0) == 0) {
            actor_move(self);
        }
        self->y += my->speed;
        if (my->count == 0) {
            found = nearest_target(self, 0x46000, 0x1800, 0);
            if (found) {
                if ((my->after_player != 0) && !(self->flags & HELD)) {
                    actor_set_attack(self, g_enemy_powers[34], 0);
                    actor_hit(self, found, 0x46000, -0x1000, 0);
                    sound_play(0x1904, 0, (s32)self);
                }
                actor_set_speed(0x2800, 0, (s16)(self->angle ^ 0x800), self);
                self->dy = 0;
                my->speed = -0x5000;
                actor_restart_picture(self);
                my->count = 1;
            }
        }
        my->speed += 0xb33;
        self->dy = my->speed;
        if ((my->speed > 0x1000) && contact_standing(self)) {
            sound_play(0x111, 0, (s32)self);
            self->dx = self->dy = self->dz = 0;
            self->y = 0;
            my->step = 2;
            my->count = 0;
            if (self->flags & EXHAUSTED) {
                more = 0x28;
            } else {
                more = 0;
            }
            if (my->after_player) {
                my->count = more + 7;
            } else {
                my->count = more + ((random_bits() & 7) + 0xa);
            }
            self->model = &shared_body_2;
            actor_next_state(self);
            return;
        }
        self->dy = 0;
        if (self->y > 0xa000) {
            crumbs(self);
            sound_play(0x128, 0x200, (s32)self);
            actor_remove(self);
            return;
        }
        break;
    case 2:
        if (!(self->flags & PARALYSED)) {
            my->count--;
        }
        if (my->count == 0) {
            self->model = &shared_body_1;
            actor_restart_picture(self);
            my->step = 0;
            if (distance_within(self, g_actors, 0xb4000) && !(self->flags & (CONFUSED | IN_DARKNESS))) {
                my->step = 3;
                my->after_player = 1;
            } else {
                my->step = 0;
                my->after_player = 0;
            }
        } else {
            found = nearest_target(self, 0x28000, 0xff00, 0);
            if (found && !(found->flags & 0x20)) {
                hit_effect_add(self);
                way = random_next() & 0xf80;
                for (k = 0; k < 8; k++) {
                    if ((new = big_effect_add(self, hopper_splash)) == 0) {
                        break;
                    }
                    ((SVec3 *)((u8 *)new + 4))->y = way;
                    way += 0x200;
                }
                if (found == g_actors) {
                    experience_for(self);
                }
                sound_play(0xaa85, 0x200, (s32)self);
                actor_remove(self);
                return;
            }
        }
        break;
    case 3:
        back = direction_to(self, g_actors) << 4;
        actor_set_speed(0x2800, 0, (s16)back, self);
        self->dy = 0;
        self->angle = back;
        my->speed = -0x8000;
        my->step = 1;
        actor_next_state(self);
        sound_play(0xaaa3, 0, (s32)self);
        break;
    }
}

void do_nothing(void) {

}

void character_stand(Actor *self) {
    character_greet(self);
    actor_run_script(self, character_stand_scripts);
}

void item_hand_over(Actor *self, Actor *other) {
    u16 i;
    u8 *from, *to;
    to = (u8 *)&actor_info(self)->item;
    from = (u8 *)&actor_info(other)->item;
    for (i = 0; i < sizeof(Item); i++) {
        from[i] = to[i];
        to[i] = 0;
    }
}

/* Tendo6LoopOut */
void floor_draw_with_text(void) {
    text_update();
    floor_draw((void *)(&g_player.x), (void *)((SVec3 *)&g_shake_x));
}

void item_collect(Actor *self, s16 squares) {
    Actor *other;
    ActorInfo *info;
    if ((actor_distance(self, g_actors) <= squares * 0x6000) && !(self->flags & 0x400)) {
        other = &g_actors[15];
        do {
            info = actor_info(other);
            if (!(other->flags & 0x200) && !(info->item.flags & 0x80) && (actor_distance(self, other) < (squares << 0xc))) {
                other->update = (void *)bf02_remove;
                other->flags |= 0x200;
                info->item.flags |= 0x80;
                item_hand_over(other, self);
                self->flags |= 0x400;
                return;
            }
        } while (++other < &g_actors[65]);
    }
}

/* stop */
void state_countdown(Actor *self) {

    if (--my->step == 0) {
        actor_next_state(self);
    }
}

void scene_setup(void) {
    draw_set_corner(0xff, 351, 223);
    draw_set_clip(0xfe, 0, 0, 0x15f, 223);
    draw_set_offset(0xfd, 0xb0, 0x70);
    camera_look_at(g_player.x, g_player.y, g_player.z);
    camera_turn(g_shake_x, g_shake_angle, g_shake_y);
    view_move(0, (void *)&g_shake_x, (void *)&g_player.x);
    scene_begin();
}

void longneck_2_float(Actor *self) {
    Actor *made;
    if (my->step == 0) {
        made = actor_add(longneck_2_crystal_watch, 1, 0);
        if (made) {
            made->update = (void *)longneck_2_crystal_watch;
            made->own60 = (s32)self;
            (*(u16 *)((u8 *)made + 0x64)) = (u16)self->serial;
        }
        my->step++;
    }
    if (self->y >= -0x27fff) {
        self->dy -= 0x199;
    } else {
        self->dy += 0x199;
    }
    self->y += self->dy;
    item_show(self);
}

void item_hover(Actor *self) {

    if (self->y >= -0x3fff) {
        self->dy -= 0xcc;
    } else {
        self->dy += 0xcc;
    }
    self->y += self->dy;
}

/* SagyobInit */
Actor *hopper_b_make(void) {
    Actor *self = actor_add(hopper_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x31);
    actor_reset_info(self);
    self->model = &shared_body_3;
    self->done[0] = 0;
    self->done[1] = 0;
    return self;
}

void hopper_b(Actor *self) {
    actor_run_script(self, hopper_b_scripts);
}

void hopper_b_jump(Actor *self) {
    Actor *found;
    BigEffect *new;
    u16 n, k;
    s32 way, more, back;
    switch (my->step) {
    case 0:
        way = random_next() & 0xf80;
        for (n = 0; n < 32; n++) {
            actor_set_speed(0x40000, 0, (s16)way, self);
            if (contact_any(self, g_actors, 0) == 0) {
                break;
            }
            way = (way + 0x80) & 0xff0;
            if (n == 31) {
                break;
            }
        }
        actor_set_speed(0x2800, 0, (s16)way, self);
        self->dy = 0;
        self->angle = way;
        my->speed = -0x8000;
        my->step = 1;
        my->count = 0;
        actor_set_state(self, 2);
        sound_play(0xaaa2, 0, (s32)self);
        break;
    case 1:
        if (contact_any(self, g_actors, 0) == 0) {
            actor_move(self);
        }
        self->y += my->speed;
        if (my->count == 0) {
            found = nearest_target(self, 0x46000, 0x1800, 0);
            if (found) {
                if ((my->after_player != 0) && !(self->flags & HELD)) {
                    actor_set_attack(self, g_enemy_powers[64], 0);
                    actor_hit(self, found, 0x46000, -0x1000, 0);
                    sound_play(0x1904, 0, (s32)self);
                }
                actor_set_speed(0x2800, 0, (s16)(self->angle ^ 0x800), self);
                self->dy = 0;
                my->speed = -0x5000;
                actor_restart_picture(self);
                my->count = 1;
            }
        }
        my->speed += 0xb33;
        self->dy = my->speed;
        if ((my->speed > 0x1000) && contact_standing(self)) {
            sound_play(0x111, 0, (s32)self);
            self->dx = self->dy = self->dz = 0;
            self->y = 0;
            my->step = 2;
            my->count = 0;
            if (self->flags & EXHAUSTED) {
                more = 0x28;
            } else {
                more = 0;
            }
            if (my->after_player) {
                my->count = more + 7;
            } else {
                my->count = more + ((random_bits() & 7) + 0xa);
            }
            self->model = &shared_body_4;
            actor_next_state(self);
            return;
        }
        self->dy = 0;
        if (self->y > 0xa000) {
            crumbs(self);
            sound_play(0x128, 0x200, (s32)self);
            actor_remove(self);
            return;
        }
        break;
    case 2:
        if (!(self->flags & PARALYSED)) {
            my->count--;
        }
        if (my->count == 0) {
            self->model = &shared_body_3;
            actor_restart_picture(self);
            my->step = 0;
            if (distance_within(self, g_actors, 0xb4000) && !(self->flags & (CONFUSED | IN_DARKNESS))) {
                my->step = 3;
                my->after_player = 1;
            } else {
                my->step = 0;
                my->after_player = 0;
            }
        } else {
            found = nearest_target(self, 0x28000, 0xff00, 0);
            if (found && !(found->flags & 0x20)) {
                hit_effect_add(self);
                way = random_next() & 0xf80;
                for (k = 0; k < 8; k++) {
                    if ((new = big_effect_add(self, &hopper_splash)) == 0) {
                        break;
                    }
                    ((SVec3 *)((u8 *)new + 4))->y = way;
                    way += 0x200;
                }
                if (found == g_actors) {
                    experience_for(self);
                }
                sound_play(0xaa85, 0x200, (s32)self);
                actor_remove(self);
                return;
            }
        }
        break;
    case 3:
        back = direction_to(self, g_actors) << 4;
        actor_set_speed(0x2800, 0, (s16)back, self);
        self->dy = 0;
        self->angle = back;
        my->speed = -0x8000;
        my->step = 1;
        actor_next_state(self);
        sound_play(0xaaa3, 0, (s32)self);
        break;
    }
}

