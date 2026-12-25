#include "creature.h"

/* Only in BF04: how the floor begins, and the working angel who is hungry. */

extern Actor *archangel_1_make(void);
extern void item_hand_over(Actor *self, Actor *other);
extern __declspec(data) u8 bf04_things[];
extern __declspec(data) s32 *bf04_wheel_scripts[];
extern __declspec(data) s32 *bf04_hopper_scripts[];
extern __declspec(data) s32 *bf04_empress_scripts[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_angelicus_has_given;
extern __declspec(data) u16 g_worker_part;
extern __declspec(data) u8 g_worker_has_given_back;
extern __declspec(data) u8 g_worker_offer;
extern __declspec(data) u8 g_worker_wait_said;
extern __declspec(data) u8 g_worker_left_once;
extern __declspec(data) u8 g_bagged_one_knows_noda;
extern s32 bag_has(u16 id);
extern s32 bag_has_kind(u16 id);
extern void colors_set(s32 changed);
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern s32 item_pick_kind(u16 kind);
extern void item_show_turned(Actor *item);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
void bf04_start(void);
void bf04_wheel(Actor *self);
void bf04_hopper(Actor *self);
void bf04_empress(Actor *self);
void bf04_empress_strike_end(Actor *self, u16 more);
void worker_reset_talk(void);
void worker_thank(Actor *self);
void worker_give_weapon();
s32 player_has_no_stomach_ache(void);
s32 bf04_bag_lacks_me_brand(void);
s32 bf04_bag_lacks_parasite(void);
s32 worker_wait_note(void);
s32 item_is_not_food(Actor *self);
void worker_gift_throw(Actor *self);
s32 worker_give_back(Actor *self);
void worker_forget_when_far(Actor *self);
void worker_near_note(Actor *self);
void worker_take_item(Actor *self);
void bf04_collect_within_32(Actor *self);
void bf04_remove(Actor *self);

void bf04_start(void) {
    room_take(2, 0);
    room_take(0, 1);
    room_take(1, 0);
    rooms_add_things(bf04_things, 5);
    if (g_game_flags & 0x400000) {
        colors_set(1);
    } else {
        colors_set(0);
    }
    archangel_1_make();
}

void bf04_wheel(Actor *self) {
    actor_run_script(self, bf04_wheel_scripts);
}

void bf04_hopper(Actor *self) {
    actor_run_script(self, bf04_hopper_scripts);
}

void bf04_empress(Actor *self) {
    actor_run_script(self, bf04_empress_scripts);
}

void bf04_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void worker_reset_talk(void) {
    g_worker_left_once |= 1;
    g_worker_wait_said = 0;
    g_worker_offer = 0;
}

void worker_thank(Actor *self) {
    worker_give_weapon(LEFT_OUT(self));
    g_worker_left_once |= 1;
    g_worker_wait_said = 0;
    g_worker_offer = 0;
}

/* A sword of any kind, no worse than plain. */
void worker_give_weapon(Actor *self) {
    Actor *made;
    ActorInfo *info;
    made = actor_add(worker_gift_throw, 0xf, 0);
    if (made) {
        item_make(made, item_pick_kind(0x100));
        info = actor_info(made);
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
        if (info->item.bonus < 0) {
            info->item.bonus = 0;
        }
    }
}

s32 player_has_no_stomach_ache(void) {
    if (g_player.flags & STOMACH_ACHE) {
        return 0;
    }
    return 1;
}

s32 bf04_bag_lacks_me_brand(void) {
    if (bag_has(0x907)) {
        return 0;
    }
    return 1;
}

s32 bf04_bag_lacks_parasite(void) {
    if (bag_has_kind(3328)) {
        return 0;
    }
    return 1;
}

s32 worker_wait_note(void) {
    g_worker_wait_said |= 1;
    return 0;
}

s32 item_is_not_food(Actor *self) {
    u16 id;
    if (((id = actor_info(self)->item.id) >= 0x500) && (id < 0x700)) {
        return 0;
    }
    return 1;
}

void worker_gift_throw(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    TURN_TO_PLAYER(self);
    actor_set_speed(0xa000, 0xa0, self->angle, self);
    item_lie(self);
    self->update = (void *)item_fly;
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

s32 worker_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_worker_has_given_back) {
        return 1;
    }
    info = actor_info(self);
    g_angelicus_has_given = 1;
    made = actor_add(worker_gift_throw, 0xf, 0);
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

void worker_forget_when_far(Actor *self) {
    if (actor_distance(self, g_actors) >= 0x100001) {
        g_worker_part = 0;
    }
}

void worker_near_note(Actor *self) {
    if ((g_tries != 0) && (actor_distance(self, g_actors) < 0x80000)) {
        g_bagged_one_knows_noda |= 1;
    }
}

/* g_worker_offer: which kind of item it was; 0x14 = food. */
void worker_take_item(Actor *self) {
    ActorInfo *info;
    s32 kind;
    g_worker_has_given_back = 0;
    if (text_get_tile() == 0) {
        g_worker_offer = 0;
    }
    info = actor_info(self);
    if (self->flags & 0x400) {
        if ((kind = info->item.id & 0xff00) == 0x600 || kind == 0x500) {
            if (g_tries) {
                if (g_worker_left_once == 0) {
                    if (g_worker_wait_said == 0) {
                        worker_give_back(self);
                    } else {
                        item_is_not_food(self);
                    }
                } else {
                    worker_give_back(self);
                }
                g_worker_offer = 0x14;
            } else {
                worker_give_back(self);
                g_worker_offer = 0x15;
            }
        } else if (kind == 0x100) {
            worker_give_back(self);
            g_worker_offer = 1;
        } else if (kind == 0x200) {
            worker_give_back(self);
            g_worker_offer = 2;
        } else if (kind == 0x300) {
            worker_give_back(self);
            g_worker_offer = 3;
        } else if (kind == 0x400) {
            worker_give_back(self);
            g_worker_offer = 4;
        } else if (kind == 0x700) {
            worker_give_back(self);
            g_worker_offer = 5;
        } else if (kind == 0x800) {
            worker_give_back(self);
            g_worker_offer = 6;
        } else if (kind == 0x900) {
            worker_give_back(self);
            g_worker_offer = 7;
        } else if (kind == 0xa00) {
            worker_give_back(self);
            g_worker_offer = 8;
        } else if (kind == 0xb00) {
            worker_give_back(self);
            g_worker_offer = 9;
        } else if (kind == 0xc00) {
            worker_give_back(self);
            g_worker_offer = 10;
        } else if (kind == 0xd00) {
            worker_give_back(self);
            g_worker_offer = 11;
        } else if (kind == 0xe00) {
            worker_give_back(self);
            g_worker_offer = 12;
        }
    }
}

extern void item_collect(Actor *self, s16 squares);

void bf04_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf04_remove(Actor *self) {
    actor_remove(self);
}

