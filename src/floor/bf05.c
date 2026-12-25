#include "creature.h"
#include "rooms.h"
#include "model.h"

/* Only in BF05: how the floor begins, the plate that sends two balls of light through the corridor, and the Boxbearer, who
 * gives something in return for a box and hands back everything else. */

CREATURE(Thing, union { s32 burst_way; struct { u8 unused_58; u8 known; u8 has_traded; u8 pad5b; }; }; u8 left; u8 heard; u16 pad5e; s32 pad60[6]; s32 height;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padh00[0x32]; u16 pressed; };
    struct { u8 padw00[0x2c]; s32 what; };
} Own;

extern u8 g_light_model[];
extern void sparks_scatter(Actor *self, s32 way);
extern __declspec(data) u8 g_boxbearer_offer;
extern __declspec(data) u8 g_boxbearer_state;
extern __declspec(data) u8 g_boxbearer_has_given_back;
extern __declspec(data) u8 g_boxbearer_tears_shown;
extern __declspec(data) u8 g_boxbearer_waits;
extern __declspec(data) u16 g_boxbearer_noted_in_try;
extern u16 text_get_tile(void);
void boxbearer_take_item(Actor *self);
extern void square_draw_parts(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors);
void square_draw_near(Actor *self);
extern void item_hand_over(Actor *self, Actor *other);
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) u8 bf05_things[];
extern __declspec(data) Model bf05_body_1;
extern __declspec(data) s32 *bf05_empress_scripts[];
extern __declspec(data) u8 boxbearer_animate_anim_1[];
extern __declspec(data) u8 boxbearer_anim_5[];
extern __declspec(data) Model bf05_body_2;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_boxbearer_can_take;
extern __declspec(data) u8 g_boxbearer_second_made;
extern __declspec(data) u16 g_boxbearer_met_in_try;
extern s32 actor_animate(Actor *actor, s32 list);
extern s32 bag_has_kind(u16 id);
extern void death_start(Actor *actor);
extern void square_draw_near(Actor *self);
extern void plate_ball(Actor *self);
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern u16 item_pick(void);
extern s32 item_pick_kind(u16 kind);
extern void item_show(Actor *actor);
extern void item_show_turned(Actor *item);
extern void rooms_add_things(void *more, u16 count);
void bf05_start(s32 self, u16 more);
void plate_update(Actor *self);
void bf05_empress(Actor *self);
void bf05_empress_strike_end(Actor *self, u16 more);
void bf05_collect_within_32(Actor *self);
void boxbearer_offer_forget(void);
void boxbearer_give_back_and_wait(Actor *self);
void boxbearer_give_back();
void boxbearer_note_day(void);
void boxbearer_give_box(Actor *self);
void boxbearer_animate_if_met(Actor *self);
void boxbearer_take_no_more(void);
void boxbearer_shake(Actor *self);
void boxbearer_reset(Actor *self);
s32 boxbearer_can_take(Actor *self);
void boxbearer_meet(void);
s32 boxbearer_met_in_this_try(void);
void boxbearer_die(Actor *self);
s32 boxbearer_met_earlier(void);
void boxbearer_crystal(Actor *self);
void boxbearer_gift_throw_back(Actor *self);
void boxbearer_gift_throw(Actor *self);
void boxbearer_give_two(Actor *self, s32 more);
void boxbearer_give_one(Actor *self);
void boxbearer_forget(Actor *self);
void boxbearer_animate(Actor *self);
void bf05_remove_actor(Actor *self);

void bf05_start(s32 self, u16 unused) {
    rooms_add_things(bf05_things, 5);
}

/* Draws one of the floor's models, when it is near enough to be seen. */
void square_draw_near(Actor *self) {
    s32 what;
    s32 far_x;
    s32 far_z;
    far_x = (u32)(self->x & -0x80000) - (g_player.x & -0x80000);
    far_z = (u32)(self->z & -0x80000) - (g_player.z & -0x80000);
    if (((far_x >= -0x80000) && (far_x < 0x80001) && (far_z >= -0x80000) && (far_z < 0x80001)) || (actor_is_near_camera(self) != 0)) {
        what = *(s32 *)&self->pushed_way;
        square_draw_parts((void *)&g_floor->models_b[what & 0xff], &self->turn, (Vec3 *)&self->x, what & 0xc000, 0);
    }
}

/* A plate in the floor. When somebody steps on it, two balls of light come from both ends of the corridor. */
void plate_update(Actor *self) {
    s32 front, back, left, right;
    s32 o_front, o_back, o_left, o_right;
    Actor *other, *made;
    u16 n;
    front = self->z + 0x20000;
    back = self->z - 0x20000;
    left = self->x - 0x20000;
    right = self->x + 0x20000;
    other = g_actors;
    do {
        if ((other->update != 0) && !(other->flags & 0x20)) {
            o_front = other->z + 0x20000;
            o_back = other->z - 0x20000;
            o_right = other->x + 0x20000;
            o_left = other->x - 0x20000;
            if ((o_left < right) && (left < o_right) && (back < o_front) && (o_back < front)) {
                if (((u16 *)self)[25] == 0) {
                    sound_play(0xaa45, 0, (s32)self);
                    ((u16 *)self)[25] = 1;
                    self->y = 0x8000;
                    for (n = 0; n < 2; n++) {
                        made = actor_add(plate_ball, 0x49, 0);
                        if (made) {
                            made->y = -0x40000;
                            made->z = self->z;
                            made->wait = 0xa;
                            made->step = 0;
                            if (n == 0) {
                                made->x = self->x + 0x380000;
                                actor_set_speed(0x14000, 0, 0xc00, made);
                            } else {
                                made->x = self->x - 0x380000;
                                actor_set_speed(0x14000, 0, 0x400, made);
                            }
                            made->model = &bf05_body_1;
                        }
                    }
                }
                break;
            }
        }
    } while (++other < &g_actors[15]);
    if (other == &g_actors[15]) {
        ((u16 *)self)[25] = 0;
        self->y = 0;
    }
    square_draw_near(self);
}

/* The ball: bursts on whom it meets, on a wall, or on the other ball. It is drawn eight times, as a tail. */
void plate_ball(Actor *self) {
    Vec3 at, size;
    Actor *other;
    u16 i, n;
    if (self->wait) {
        self->wait--;
        if (self->wait == 0) {
            sound_play(0xaa39, 0, (s32)self);
        }
    } else {
        if (self->flags & 0x1000) {
            sparks_scatter(self, my->burst_way);
            my->left--;
            if (my->left == 0) {
                sound_play(0x114, 0x100, 0);
                actor_remove(self);
                return;
            }
        } else {
            other = contact_any(self, g_actors, 1);
            if (other) {
                sound_play(0x126, 0x200, (s32)self);
                actor_set_speed(g_contact_distance, 0, 0xc00, self);
                if (other != (Actor *)1) {
                    actor_set_attack(self, 70, 1);
                    actor_hit(self, other, 0, 0xc00, 0xa000);
                    if (self->dx < 0) {
                        my->burst_way = 0xc00;
                    } else {
                        my->burst_way = 0x400;
                    }
                } else {
                    if (self->dx < 0) {
                        my->burst_way = 0x400;
                    } else {
                        my->burst_way = 0xc00;
                    }
                }
                self->flags |= 0x1000;
                my->left = 5;
            } else {
                if (my->heard == 0 && distance_within(self, g_actors, 0x100000)) {
                    my->heard++;
                    sound_play(0x114, 0, (s32)self);
                }
                other = &g_actors[73];
                do {
                    if (other != self && (void *)other->update == (void *)plate_ball && other->dx != self->dx) {
                        my->burst_way = 0;
                        if (self->dx < 0) {
                            if (self->x < other->x) {
                                my->burst_way = 0xc00;
                            }
                        } else if (self->x > other->x) {
                            my->burst_way = 0x400;
                        }
                        if (my->burst_way) {
                            sound_play(0x126, 0x200, (s32)self);
                            self->flags |= 0x1000;
                            my->left = 5;
                        }
                    }
                } while (++other < &g_actors[ACTOR_COUNT]);
            }
        }
        actor_move(self);
    }
    self->step++;
    self->step &= 7;
    if (actor_is_near_camera(self)) {
        for (i = 0; i < 8; i++) {
            n = (self->step + i) & 7;
            if (self->dx < 0) {
                at.x = self->x + (n << 16);
            } else {
                at.x = self->x - (u16)n * 0x10000;
            }
            at.y = self->y;
            at.z = self->z;
            size.x = size.y = size.z = (8 - i) << 12;
            self->turn.z = random_next() & 0xff0;
            model_draw(0, g_light_model, &self->turn, &at, &size, n + 0x17, 2, 0, 0);
        }
    }
}

void bf05_empress(Actor *self) {
    actor_run_script(self, bf05_empress_scripts);
}

void bf05_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void bf05_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void boxbearer_offer_forget(void) {
    g_boxbearer_offer = 0;
}

void boxbearer_give_back_and_wait(Actor *self) {
    boxbearer_give_back(LEFT_OUT(self));
    g_boxbearer_offer = 0;
}

void boxbearer_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    ActorInfo *gift;
    g_boxbearer_has_given_back = 1;
    info = actor_info(self);
    made = actor_add(boxbearer_gift_throw_back, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        gift = actor_info(made);
        item_hand_over(self, made);
        if (my->known) {
            gift->item.flags |= 0x8000;
        }
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
}

void boxbearer_note_day(void) {
    g_boxbearer_state |= 8;
    g_boxbearer_noted_in_try = g_tries;
}

/* A box of any kind, once. */
void boxbearer_give_box(Actor *self) {
    Actor *made;
    if (g_boxbearer_second_made == 0) {
        made = actor_add(boxbearer_gift_throw, 0xf, 0);
        if (made) {
            g_boxbearer_second_made = 1;
            item_make(made, item_pick_kind(0x700));
            (actor_info(made))->item.flags |= 0x8000;
            made->x = self->x;
            made->y = -0x1e000;
            made->z = self->z;
            made->flags |= 0x220;
        }
    }
}

void boxbearer_animate_if_met(Actor *self) {
    if (g_boxbearer_state & 1) {
        actor_animate(self, (s32)boxbearer_anim_5);
    }
}

void boxbearer_take_no_more(void) {
    g_boxbearer_can_take = 0x1e;
}

/* Shakes to the sides in ten steps. */
void boxbearer_shake(Actor *self) {
    u8 step;
    my->left++;
    step = my->left;
    switch (step) {
    case 0:
        my->height = 0xe66;
        self->turn.z = 0x10;
        return;
    case 1:
        my->height = 0x1199;
        self->turn.z = 0x20;
        return;
    case 2:
        my->height = 0xe66;
        self->turn.z = 0x30;
        return;
    case 3:
        my->height = 0x1199;
        self->turn.z = 0x20;
        return;
    case 4:
        my->height = 0xe66;
        self->turn.z = 0x100;
        return;
    case 5:
        my->height = 0x1000;
        self->turn.z = 0;
        return;
    case 6:
        my->height = 0xe66;
        self->turn.z = -0x10;
        return;
    case 7:
        my->height = 0x1199;
        self->turn.z = -0x20;
        return;
    case 8:
        my->height = 0xe66;
        self->turn.z = -0x30;
        return;
    case 9:
        my->height = 0x1199;
        self->turn.z = -0x20;
        return;
    case 10:
        my->height = 0xe66;
        self->turn.z = -0x10;
        return;
    default:
        my->height = 0x1000;
        self->turn.z = 0;
        my->left = 0;
        return;
    }
}

void boxbearer_reset(Actor *self) {
    g_boxbearer_waits = 1;
    g_boxbearer_offer = 0;
    g_boxbearer_can_take = 0;
    my->has_traded = 0;
}

s32 boxbearer_can_take(Actor *self) {
    if (g_boxbearer_can_take == 0x1e) {
        return 0;
    }
    if (my->has_traded) {
        return 0;
    }
    return 1;
}

void boxbearer_meet(void) {
    if (!(g_boxbearer_state & 1)) {
        g_boxbearer_state |= 1;
        g_boxbearer_met_in_try = g_tries;
    }
}

s32 boxbearer_met_in_this_try(void) {
    if (g_boxbearer_met_in_try == g_tries) {
        return 1;
    }
    return 0;
}

/* Leaves its crystal. */
void boxbearer_die(Actor *self) {
    Actor *made;
    g_boxbearer_state |= 4;
    made = actor_add(boxbearer_crystal, 0xf, 0);
    if (made) {
        item_make(made, 3591);
        actor_info(made);
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
    }
    self->flags |= 0x1000;
    self->update = (void *)death_start;
}

s32 boxbearer_met_earlier(void) {
    if (g_boxbearer_met_in_try == g_tries) {
        return 0;
    }
    return 1;
}

/* Its crystal, which floats where it stood. */
void boxbearer_crystal(Actor *self) {

    if (self->step >= 0x15) {
        self->model = &bf05_body_2;
        if (self->y >= -0x27fff) {
            self->dy -= 0x333;
        } else {
            self->dy += 0x333;
        }
        self->y += self->dy;
        item_show(self);
        return;
    }
    self->step++;
}

void boxbearer_gift_throw_back(Actor *self) {
    s32 x = self->x;
    s32 z;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, (s16)(g_shake_angle + 0x3a0));
    self->z += fixed_mul_cos_cos(-0xc000, 0, (s16)(g_shake_angle + 0x3a0));
    self->step++;
    if (self->step == 0x14) {
        sound_play(0x102, 0, (s32)self);
        self->angle = (random_next() & 0xff) * 0x10;
        actor_set_speed(0x14000, 0x140, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
        item_show_turned(self);
        return;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

/* Held out for a moment, then thrown to the player. */
void boxbearer_gift_throw(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->flags |= 2;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    self->step++;
    if (self->step == 0x14) {
        self->flags &= ~2;
        sound_play(0x102, 0, (s32)self);
        TURN_TO_PLAYER(self);
        actor_set_speed(0x7000, 0x280, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

/* Something of a kind that the player has nothing of, and no box. Called twice. or_heart: which one it is when nothing was
 * found. */
void boxbearer_give_two(Actor *self, s32 second) {
    Actor *made;
    ActorInfo *info;
    s32 kind;
    u16 n, id;
    made = actor_add(boxbearer_gift_throw, 0xf, 0);
    if (made) {
        for (n = 0; n < 0x64; n++) {
            id = item_pick();
            if (!bag_has_kind(kind = id & 0xff00) && (kind != 0x700)) {
                break;
            }
        }
        if (n == 0x64) {
            if (second) {
                id = 0x602;
            } else {
                id = 0x501;
            }
        }
        item_make(made, id);
        info = actor_info(made);
        info->item.flags |= 0x8000;
        info->item.flags &= ~0x1000;
        if (info->item.bonus < 0) {
            info->item.bonus = 0;
        }
        made->x = self->x;
        made->y = -0x3c000;
        made->z = self->z;
        made->flags |= 0x220;
    }
}

/* The same for an ordinary box. */
void boxbearer_give_one(Actor *self) {
    Actor *made;
    ActorInfo *info;
    s32 kind;
    u16 n, id;
    made = actor_add(boxbearer_gift_throw, 0xf, 0);
    if (made) {
        for (n = 0; n < 0x64; n++) {
            id = item_pick();
            if (!bag_has_kind(kind = id & 0xff00) && (kind != 0x700)) {
                break;
            }
        }
        if (n == 0x64) {
            id = 0x602;
        }
        item_make(made, id);
        info = actor_info(made);
        info->item.flags |= 0x8000;
        info->item.flags &= ~0x1000;
        if (info->item.bonus < 0) {
            info->item.bonus = 0;
        }
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
}

void boxbearer_forget(Actor *self) {
    g_boxbearer_has_given_back = 0;
    my->unused_58 = 0;
}

void boxbearer_animate(Actor *self) {
    if (g_boxbearer_state & 1) {
        actor_animate(self, (s32)boxbearer_anim_5);
        return;
    }
    actor_animate(self, (s32)boxbearer_animate_anim_1);
}

/* What it says (g_boxbearer_offer) goes by the item: 1 = the box it wanted, 2 = another box; most others are thrown back. */
void boxbearer_take_item(Actor *self) {
    ActorInfo *info;
    u16 id;
    s32 kind;
    g_boxbearer_has_given_back = 0;
    if (text_get_tile() == 0) {
        g_boxbearer_offer = 0;
    }
    g_boxbearer_offer = 0;
    info = actor_info(self);
    if (self->flags & 0x400) {
        my->known = 0;
        if ((id = info->item.id) == 0x716) {
            boxbearer_give_two(self, 0);
            boxbearer_give_two(self, 1);
            sound_play(0x131, 0, 0);
            g_boxbearer_offer = 1;
            g_boxbearer_waits = 0;
            my->has_traded = 1;
            g_boxbearer_state &= 0xfe;
            return;
        }
        if ((kind = id & 0xff00) == 0x700) {
            boxbearer_give_one((Actor *)self);
            g_boxbearer_offer = 2;
            g_boxbearer_state &= 0xfe;
            return;
        }
        if (id == 0x906) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 3;
            my->known = 1;
            return;
        }
        if ((kind == 0x600) && (info->item.flags & 0x1000)) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 4;
            my->known = 1;
            return;
        }
        if (kind == 0x600) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 5;
            my->known = 1;
            return;
        }
        if ((kind == 0x500) && (info->item.flags & 0x1000)) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 6;
            my->known = 1;
            return;
        }
        if (kind == 0x500) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 7;
            my->known = 1;
            return;
        }
        if (id == 0x817) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 8;
            my->known = 1;
            return;
        }
        if (id == 0xd16) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 9;
            my->known = 1;
            return;
        }
        if (id == 0xe05) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 0xc;
            my->known = 1;
            return;
        }
        if (id == 0x816) {
            g_boxbearer_offer = 0xd;
            my->known = 1;
            return;
        }
        if (id == 0x914) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 0xe;
            my->known = 1;
            return;
        }
        if (id == 0x80d) {
            boxbearer_give_back((Actor *)self);
            g_boxbearer_offer = 0xf;
            my->known = 1;
            return;
        }
        if (id == 0xe04) {
            g_boxbearer_offer = 0xa;
            g_boxbearer_tears_shown = 0x80;
            g_boxbearer_state |= 8;
            g_boxbearer_noted_in_try = g_tries;
            return;
        }
        boxbearer_give_back((Actor *)self);
        g_boxbearer_offer = 0xb;
    }
}

void bf05_remove_actor(Actor *self) {
    actor_remove(self);
}

