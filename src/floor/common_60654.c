#include "creature.h"

/* What the floors with the second working angel share ("Sagyob" in the original source): his eight stories, and the sword
 * that he gives. */

extern void item_hand_over(Actor *self, Actor *other);
extern __declspec(data) u8 g_worker_2_told_04;
extern __declspec(data) u8 g_worker_2_stories;
extern __declspec(data) u8 g_worker_2_refused;
extern __declspec(data) u8 g_worker_2_has_given;
extern __declspec(data) u8 g_worker_2_gave_sword;
extern __declspec(data) u8 g_bagged_one_knows_noda;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
extern u16 text_get_tile(void);
void worker_2_refused_forget(void);
void flg_set_st1b(Actor *self);
void flg_set_st2(void);
void flg_set_st3(void);
void flg_set_st4(void);
void flg_set_st5(void);
void flg_set_st6(void);
void flg_set_st7(void);
void flg_set_st8b(void);
s32 gun_atk_get(Actor *self);
s32 item_give();
void worker_2_has_given_forget(void);
void worker_gift_update(Actor *self);
s32 worker_2_give_back(Actor *self);
void talk_chk(Actor *self);
void item_chk_msg00_sagyob(Actor *self);
void sagyob_item_act2(Actor *self);

void worker_2_refused_forget(void) {
    g_worker_2_refused = 0;
}

/* FlgSet_st1b */
void flg_set_st1b(Actor *self) {
    g_worker_2_stories |= 1;
    item_give(LEFT_OUT(self));
}

/* FlgSet_st2 */
void flg_set_st2(void) {
    g_worker_2_stories |= 2;
}

/* FlgSet_st3 */
void flg_set_st3(void) {
    g_worker_2_stories |= 4;
}

/* FlgSet_st4 */
void flg_set_st4(void) {
    g_worker_2_stories |= 8;
}

/* FlgSet_st5 */
void flg_set_st5(void) {
    g_worker_2_stories |= 0x10;
}

/* FlgSet_st6 */
void flg_set_st6(void) {
    g_worker_2_stories |= 0x20;
}

/* FlgSet_st7 */
void flg_set_st7(void) {
    g_worker_2_stories |= 0x40;
}

/* FlgSet_st8b */
void flg_set_st8b(void) {
    g_worker_2_told_04 |= 1;
    g_worker_2_stories |= 0x80;
}

/* GunATK_GET */
s32 gun_atk_get(Actor *self) {
    if ((actor_info(self)->item.id == 0x201) || (self->flags & 0x200)) {
        return 0;
    }
    return 1;
}

/* ItemGive */
/* ItemGive. A certain sword, 7 better than plain, with a parasite in it that has one of the three forces. */
s32 item_give(Actor *self) {
    Actor *made;
    ActorInfo *info;
    ActorInfo *info_own;
    g_worker_2_gave_sword = 1;
    if (g_worker_2_has_given) {
        return 1;
    }
    info_own = actor_info(self);
    g_worker_2_has_given = 1;
    made = actor_add(sagyob_item_act2, 0xf, 0);
    if (made) {
        info_own->item.id = 0x116;
        info = actor_info(made);
        item_make(made, info_own->item.id);
        info->item.flags |= 0x80;
        info->item.flags &= -0x8001;
        info->item.bonus = 7;
        switch (random_range(0, 2)) {
        case 0:
            info->item.powers[4] = 0x10002;
            break;
        case 1:
            info->item.powers[4] = 0x10004;
            break;
        case 2:
            info->item.powers[4] = 0x10008;
            break;
        }
        info->item.parasite = 0x11;
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
    return 0;
}

void worker_2_has_given_forget(void) {
    g_worker_2_has_given = 0;
}

/* SagyobItemAct */
void worker_gift_update(Actor *self) {
    s32 z;
    s32 x;
    x = self->x;
    x = x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    self->step++;
    if (self->step == 2) {
        self->angle = (direction_to(self, g_actors) + 0x10) * 0x10;
        actor_set_speed(0xa000, 0xa0, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

/* ItemChk */
s32 worker_2_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_worker_2_has_given) {
        return 1;
    }
    info = actor_info(self);
    g_worker_2_has_given = 1;
    made = actor_add(worker_gift_update, 0xf, 0);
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

/* TalkChk */
void talk_chk(Actor *self) {
    if (actor_distance(self, g_actors) < 0x80000) {
        g_bagged_one_knows_noda |= 1;
    }
}

/* ItemChkMsg00Sagyob */
void item_chk_msg00_sagyob(Actor *self) {
    ActorInfo *info;
    info = actor_info(self);
    g_worker_2_has_given = 0;
    if (text_get_tile() == 0) {
        g_worker_2_refused = 0;
    }
    if (self->flags & 0x400) {
        if (info->item.id != 0x201) {
            g_worker_2_refused = 1;
        }
        worker_2_give_back(self);
    }
}

/* SagyobItemAct2 */
void sagyob_item_act2(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    self->angle = direction_to(self, g_actors) << 0x10;
    actor_set_speed(0xa000, 0x70, self->angle, self);
    item_lie(self);
    self->update = (void *)item_fly;
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

