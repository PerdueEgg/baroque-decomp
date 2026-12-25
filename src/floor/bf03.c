#include "creature.h"

/* Only in BF03: how the floor begins, and the one who reads minds, who gives bones and traps in return for what he takes. */

CREATURE(Bf03, u16 pad58; u8 number; u8 pieces; u8 choice;)
#define my ((Bf03 *)self)

extern __declspec(data) u8 g_mind_reader_gifts_left, g_mind_reader_gifts_owed;
extern __declspec(data) u8 g_angelicus_has_given;
extern void angelicus_item_act(Actor *self);
extern void item_make(void *item, u16 id);
extern __declspec(data) s32 g_contact_distance;
s32 player_in_way(Actor *self);
extern __declspec(data) u8 bf03_things[];
extern __declspec(data) u8 mind_reader_animate_anim_1[];
extern __declspec(data) u8 mind_reader_picture_first[];
extern __declspec(data) u8 mind_reader_animate_anim_2[];
extern __declspec(data) u8 mind_reader_picture_later[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_death_region;
extern __declspec(data) u8 g_koriel_talked;
extern __declspec(data) u16 g_mind_reader_voice;
extern __declspec(data) u8 g_mind_reader_told_0a;
extern __declspec(data) u8 g_mind_reader_gifts_left;
extern __declspec(data) u8 g_mind_reader_offer;
extern __declspec(data) u8 g_mind_reader_reads;
extern __declspec(data) u8 g_mind_reader_shown;
extern __declspec(data) u8 g_mind_reader_gifts_owed;
extern __declspec(data) u8 g_mind_reader_gift_step;
extern __declspec(data) u8 g_mind_reader_asked;
extern __declspec(data) u16 g_mind_reader_met_in_try;
extern __declspec(data) u16 g_mind_reader_left_in_try;
extern __declspec(data) u8 g_mind_reader_gift_step_before;
extern __declspec(data) u8 g_worker_3_told_04;
extern __declspec(data) u8 g_brand;
extern s32 actor_animate(Actor *actor, s32 list);
extern s32 bag_has(u16 id);
extern s32 bag_has_kind(u16 id);
extern void mind_reader_give();
void bf03_give_item(Actor *self, u16 more);
extern volatile __declspec(data) u16 g_level;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
void bf03_start(s32 self, u16 more);
void bf03_remove(Actor *self);
s32 *mind_reader_picture(void);
s32 bag_has_room(void);
s32 bf03_bag_lacks_identifying_bone(void);
void mind_reader_note_left(void);
s32 mind_reader_has_not_given(void);
void mind_reader_give_80d(Actor *self);
void mind_reader_give_90c(Actor *self);
s32 brand_is_not_14(void);
void mind_reader_give_808(Actor *self);
s32 player_below_level_15(void);
void mind_reader_note_met(void);
void mind_reader_note_asked(void);
s32 koriel_not_heard_of(void);
void mind_reader_meet(s32 self);
void mind_reader_give_first(Actor *self);
void mind_reader_give_done(void);
s32 mind_reader_not_told_0a(void);
s32 bf03_bag_lacks_sword(void);
void mind_reader_note_reads(void);
s32 died_low_in_tower(void);
void mind_reader_give_a(Actor *self);
void mind_reader_give_b(Actor *self);
void mind_reader_gift_update(Actor *self);
void mind_reader_shown_forget(void);
void mind_reader_animate(Actor *self);
void mind_reader_seen(Actor *self, s32 more, s32 more_2, u16 more_3);
void mind_reader_take_item(Actor *self);

void bf03_start(s32 self, u16 unused) {
    rooms_add_things(bf03_things, 2);
}

/* Looks along three ways close to each other: how many walls stand between the two. */
s32 player_in_way(Actor *self) {
    s32 way, far_, near_, wall;
    u16 n;
    u16 found = 0;
    way = (self->angle - 0x20) & 0xff0;
    far_ = self->model->size + 0xa000;
    near_ = (*self->model->box << 0xc) + 0x23000;
    for (n = 0; n < 3; n++) {
        actor_set_speed(far_, 0, (s16)way, self);
        if (contact_room(self)) {
            wall = g_contact_distance + 0x4000;
            if (wall < actor_distance(self, g_actors) - near_) {
                found++;
                break;
            }
        }
        way = (way + 0x20) & 0xff0;
    }
    return found;
}

void bf03_remove(Actor *self) {
    actor_remove(self);
}

s32 *mind_reader_picture(void) {
    if ((g_mind_reader_gift_step & 1) && !(g_mind_reader_gift_step_before & 1)) {
        return (void *)((s32)(mind_reader_picture_later));
    }
    return (void *)((s32)(mind_reader_picture_first));
}

s32 bag_has_room(void) {
    if (bag_count() >= 0x14) {
        return 0;
    }
    return 1;
}

s32 bf03_bag_lacks_identifying_bone(void) {
    if (bag_has(3095)) {
        return 0;
    }
    return 1;
}

void mind_reader_note_left(void) {
    g_mind_reader_left_in_try = g_tries;
}

s32 mind_reader_has_not_given(void) {
    if (g_mind_reader_gift_step & 2) {
        return 0;
    }
    return 1;
}

void mind_reader_give_80d(Actor *self) {
    bf03_give_item(self, 0x80d);
}

void mind_reader_give_90c(Actor *self) {
    bf03_give_item(self, 0x90c);
}

s32 brand_is_not_14(void) {
    if (g_brand == 0x14) {
        return 0;
    }
    return 1;
}

void mind_reader_give_808(Actor *self) {
    bf03_give_item(self, 0x808);
}

s32 player_below_level_15(void) {
    if ((u16)g_level >= 15) {
        return 0;
    }
    return 1;
}

void mind_reader_note_met(void) {
    g_mind_reader_met_in_try = g_tries;
}

void mind_reader_note_asked(void) {
    g_mind_reader_asked |= 1;
}

s32 koriel_not_heard_of(void) {
    if ((g_koriel_talked & 1) || (g_worker_3_told_04 & 1)) {
        return 0;
    }
    return 1;
}

void mind_reader_meet(s32 self) {
    if (!(g_mind_reader_gift_step & 1)) {
        sound_play(0xaa89, 0, self);
    }
    g_mind_reader_gift_step |= 1;
}

void mind_reader_give_first(Actor *self) {
    g_mind_reader_voice = 0x2f;
    if (!(g_mind_reader_gift_step & 2)) {
        g_mind_reader_gifts_left = 0x14;
        mind_reader_give(LEFT_OUT(self));
    }
    g_mind_reader_gift_step |= 2;
    actor_set_state(self, 1);
}

void mind_reader_give_done(void) {
    g_mind_reader_voice = 0;
    g_mind_reader_gift_step |= 4;
}

s32 mind_reader_not_told_0a(void) {
    if ((g_mind_reader_told_0a & 0x20) || (g_mind_reader_told_0a & 0x40)) {
        return 0;
    }
    return 1;
}

s32 bf03_bag_lacks_sword(void) {
    if (bag_has_kind(0x100)) {
        return 0;
    }
    return 1;
}

void mind_reader_note_reads(void) {
    g_mind_reader_reads |= 1;
}

s32 died_low_in_tower(void) {
    if (((g_death_region & 0xff00) == 0x100) && ((g_death_region & 0xff) < 3)) {
        return 0;
    }
    return 1;
}

void mind_reader_give_a(Actor *self) {
    g_mind_reader_offer = 0;
    mind_reader_give(LEFT_OUT(self));
}

void mind_reader_give_b(Actor *self) {
    g_mind_reader_offer = 0;
    mind_reader_give(LEFT_OUT(self));
}

/* The first time twenty single things. Later, for each thing given to him: one bone, or a set of three to six things that go
 * together (choice). */
void mind_reader_give(Actor *self) {
    Actor *made;
    ActorInfo *info;
    u16 what, left, n;
    what = 0xc04;
    my->number = 0;
    actor_info(self);
    if (g_mind_reader_gifts_left == 0) {
        left = g_mind_reader_gifts_owed;
        while (left) {
            my->pieces = 1;
            my->choice = random_range(1, 11);
            switch (my->choice) {
            case 1:
                what = 0xc04;
                break;
            case 2:
                what = 0xc12;
                break;
            case 3:
                what = 0xc16;
                break;
            case 4:
                what = 0xc13;
                break;
            case 5:
                what = 0xc17;
                break;
            case 6:
                my->pieces = 4;
                break;
            case 7:
                my->pieces = 6;
                break;
            case 8:
                my->pieces = 3;
                break;
            case 9:
                my->pieces = 3;
                break;
            case 10:
                my->pieces = 3;
                break;
            case 11:
                my->pieces = 3;
                break;
            }
            n = my->pieces;
            while (n) {
                made = actor_add(mind_reader_gift_update, 15, 0);
                if (made) {
                    switch (my->choice) {
                    case 6:
                        switch (n) {
                        case 4:
                            what = 0xc12;
                            break;
                        case 3:
                            what = 0xc16;
                            break;
                        case 2:
                            what = 0xc06;
                            break;
                        case 1:
                            what = 0xc13;
                            break;
                        }
                        break;
                    case 7:
                        switch (n) {
                        case 6:
                            what = 0xc04;
                            break;
                        case 5:
                            what = 0xc10;
                            break;
                        case 4:
                            what = 0xc12;
                            break;
                        case 3:
                            what = 0xc16;
                            break;
                        case 2:
                            what = 0xc13;
                            break;
                        case 1:
                            what = 0xc17;
                            break;
                        }
                        break;
                    case 8:
                        switch (n) {
                        case 3:
                            what = 0xb02;
                            break;
                        case 2:
                            what = 0xb11;
                            break;
                        case 1:
                            what = 0xc03;
                            break;
                        }
                        break;
                    case 9:
                        switch (n) {
                        case 3:
                            what = 0xb02;
                            break;
                        case 2:
                            what = 0xb01;
                            break;
                        case 1:
                            what = 0xc10;
                            break;
                        }
                        break;
                    case 10:
                        switch (n) {
                        case 3:
                            what = 0xb0d;
                            break;
                        case 2:
                            what = 0xb0c;
                            break;
                        case 1:
                            what = 0xc13;
                            break;
                        }
                        break;
                    case 11:
                        switch (n) {
                        case 3:
                            what = 0xb02;
                            break;
                        case 2:
                            what = 0xb0f;
                            break;
                        case 1:
                            what = 0xc17;
                            break;
                        }
                        break;
                    }
                    item_make(made, what);
                    info = actor_info(made);
                    if ((info->item.id & 0xff00) == 0xc00) {
                        info->item.bonus = 1;
                    }
                    info->item.flags |= 0x8000;
                    made->step = my->number;
                    made->x = self->x;
                    made->y = -0x1e000;
                    made->z = self->z;
                    made->flags |= 0x220;
                    my->number += 2;
                }
                n--;
            }
            g_mind_reader_gifts_owed--;
            left--;
        }
    } else {
        left = g_mind_reader_gifts_left;
        while (left) {
            my->pieces = 1;
            my->choice = random_range(1, 15);
            switch (my->choice) {
            case 1:
                what = 0xc04;
                break;
            case 2:
                what = 0xc12;
                break;
            case 3:
                what = 0xc16;
                break;
            case 4:
                what = 0xc13;
                break;
            case 5:
                what = 0xc17;
                break;
            case 6:
                what = 0xc10;
                break;
            case 7:
                what = 0xc06;
                break;
            case 8:
                what = 0xc04;
                break;
            case 9:
                what = 0xc12;
                break;
            case 10:
                what = 0xc16;
                break;
            case 11:
                what = 0xc13;
                break;
            case 12:
                what = 0xc17;
                break;
            case 13:
                what = 0xc10;
                break;
            case 14:
                what = 0x707;
                break;
            case 15:
                what = 0xc06;
                break;
            }
            made = actor_add(mind_reader_gift_update, 15, 0);
            if (made) {
                item_make(made, what);
                info = actor_info(made);
                if ((info->item.id & 0xff00) == 0xc00) {
                    info->item.bonus = 1;
                }
                info->item.flags |= 0x8000;
                made->step = my->number;
                made->x = self->x;
                made->y = -0x1e000;
                made->z = self->z;
                made->flags |= 0x220;
                my->number += 8;
            }
            g_mind_reader_gifts_left--;
            left--;
        }
    }
}

void bf03_give_item(Actor *self, u16 id) {
    Actor *made;
    ActorInfo *info;
    info = actor_info(self);
    if (id) {
        info->item.id = id;
    }
    g_angelicus_has_given = 1;
    made = actor_add(angelicus_item_act, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        (actor_info(made))->item.flags |= 0x8000;
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
}

void mind_reader_gift_update(Actor *self) {
    s32 x;
    u32 way;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    if (self->step == 0) {
        sound_play(0x102, 0, (s32)self);
        if (random_range(0, 1)) {
            self->angle = ((direction_to(self, g_actors)) - random_range(10, 0x28)) * 0x10;
        } else {
            way = direction_to(self, g_actors);
            self->angle = (way + random_range(10, 0x28)) * 0x10;
        }
        actor_set_speed(0xb000, 0x280, self->angle, self);
        item_lie(self);
        self->own6c = 0;
        self->update = (void *)item_fly;
    } else {
        self->step--;
    }
    self->x = x;
    self->z = z;
}

void mind_reader_shown_forget(void) {
    g_mind_reader_shown = 0;
}

void mind_reader_animate(Actor *self) {
    if ((g_mind_reader_gift_step & 1) && !(g_mind_reader_gift_step_before & 1)) {
        actor_animate(self, (s32)mind_reader_animate_anim_2);
        return;
    }
    actor_animate(self, (s32)mind_reader_animate_anim_1);
}

void mind_reader_seen(Actor *self, s32 unused, s32 unused_2, u16 unused_3) {
    actor_sees_near(g_actors, self, 0x80000, 0x1800);
}

void mind_reader_take_item(Actor *self) {
    ActorInfo *info;
    g_mind_reader_shown = 0;
    if (text_get_tile() == 0) {
        g_mind_reader_offer = 0;
    }
    info = actor_info(self);
    if (self->flags & 0x400) {
        if (info->item.id == 0xc0c) {
            g_mind_reader_offer = 2;
            g_mind_reader_gifts_owed++;
            return;
        }
        g_mind_reader_offer = 1;
        g_mind_reader_gifts_owed++;
        return;
    }
    g_mind_reader_offer = 0;
}

