#include "creature.h"

/* What the floors with the angel of curses and burials share: he works on items. Whatever he gives comes out of nothing,
 * turning; roasted things come in a light with drops. */

CREATURE(Thing, u8 hits; u8 pad59; u8 tilt; u8 pad5b; u8 done; u8 pad5d; u16 pad5e; u8 frames;)
#define my ((Thing *)self)

extern __declspec(data) u8 g_drop_model[];
extern __declspec(data) s32 g_drop_sizes[8];
extern __declspec(data) s32 g_drop_speeds[4];
extern __declspec(data) struct { s32 side, up; } g_drop_places[4];
extern __declspec(data) struct { s32 turn, x; } common_f684_drop_turns[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_cursebringer_says;
extern __declspec(data) u8 g_cursebringer_work_step;
extern __declspec(data) u8 g_cursebringer_work_count;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u16 g_cursebringer_item;
extern u16 text_get_tile(void);
void sagyob(Actor *self);
extern __declspec(data) u8 common_f684_colors[];
extern __declspec(data) u8 common_f684_model[];
extern __declspec(data) u16 common_f684_pictures[];
extern __declspec(data) u8 g_cursebringer_hits;
extern void item_hand_over(Actor *self, Actor *more);
void burial_drop_update();
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern u16 item_pick(void);
extern s32 item_pick_kind(u16 kind);
extern void item_show(Actor *actor);
extern void item_show_turned(Actor *item);
extern s32 model_show(void *view, void *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode);
void cursebringer_says_nothing(void);
void common_cursebringer_state_1(Actor *self);
void common_cursebringer_state_2(Actor *self);
s32 coliel_gun_chk(Actor *self);
void cursebringer_give_back(Actor *self);
void item_trade_crystal(Actor *self);
void cursebringer_give_toy_box(Actor *self);
u16 item_trade_cursed(Actor *self);
u16 cursebringer_roast_flesh(Actor *self);
u16 cursebringer_roast_heart(Actor *self);
s32 cursebringer_trade(Actor *self);
void cursebringer_gift(Actor *self);
void cursebringer_gift_roasted(Actor *self);
void burial_light_add(Actor *self);
void burial_drops_add(Actor *self);
void burial_light_update();
void cursebringer_count_hits(Actor *self);

EFFECT(Common1101C, s32 picture; s32 unused_60; s32 frames;)

EFFECT(Common10Dc0, s32 n; s32 left; s32 next;)

void cursebringer_says_nothing(void) {
    g_cursebringer_says = 0;
}

void common_cursebringer_state_1(Actor *self) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 1);
    g_cursebringer_hits |= 1;
}

void common_cursebringer_state_2(Actor *self) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 2);
    g_cursebringer_hits |= 2;
}

/* ColielGunChk */
/* ColielGunChk. A parasite that has grown to 30 or more. (What it gets is the ActorInfo.) */
s32 coliel_gun_chk(Actor *self) {
    ActorInfo *info = (ActorInfo *)self;
    if ((info->item.id & 0xff00) != 0xd00) {
        return 0;
    }
    if (info->item.attack_more >= 30) {
        return 1;
    }
    if (info->item.defence_more >= 30) {
        return 1;
    }
    return 0;
}

/* What is remembered of him, all together: a part of his record in the saved game (docs/characters.md). */
typedef struct {
    u8 told, says, work_step, work_count;
    u8 hits, made_once, done, called;
    u8 unused_08[2];
    u16 item;
} CursebringerNotes;
extern __declspec(data) u8 g_cursebringer_told_04;
#define notes ((CursebringerNotes *)&g_cursebringer_told_04)

/* What he does with an item, and what he says about it (g_cursebringer_says): 10 = too strong already, 8 = traded, 1 to 4 =
 * the two traps that he collects, 6 = mended or made known, 5 = roasted, 7 = kept until there is a second one. */
void sagyob(Actor *self) {
    ActorInfo *info;
    if (text_get_tile() == 0) {
        notes->says = 0;
    }
    if (self->flags & 0x400) {
        if (g_tries) {
            notes->done = 1;
        }
        info = actor_info(self);
        if ((((info->item.id & 0xff00) == 0x100) || ((info->item.id & 0xff00) == 0x300)) && (info->item.bonus >= 0x1e)) {
            cursebringer_give_back(self);
            notes->says = 0xa;
            my->done = 0;
            return;
        }
        if (coliel_gun_chk((Actor *)info)) {
            cursebringer_give_back(self);
            notes->says = 0xa;
            my->done = 0;
            return;
        }
        if ((info->item.id & 0xff00) == 0xe00) {
            item_trade_crystal(self);
            notes->says = 8;
            my->done = 0;
            return;
        }
        if (info->item.id == 0xc15) {
            cursebringer_give_toy_box(self);
            notes->says = 1;
            my->done = 0;
            return;
        }
        if (info->item.id == 0xc14) {
            switch (notes->work_step) {                   /* irregular */
            case 0:
                notes->work_step = 1;
                notes->says = 2;
                my->done = 0;
                return;
            case 1:
                notes->work_step = 2;
                notes->says = 3;
                my->done = 0;
                return;
            case 2:
                notes->work_step = 0;
                cursebringer_give_toy_box(self);
                notes->says = 4;
                my->done = 0;
                return;
            default:
                notes->work_step = 0;
                return;
            }
        } else {
            if (item_trade_cursed(self) != 1) {
                notes->says = 6;
                my->done = 0;
                return;
            }
            if (cursebringer_roast_flesh(self) != 1) {
                notes->says = 5;
                my->done = 0;
                return;
            }
            if (cursebringer_roast_heart(self) != 1) {
                notes->says = 5;
                my->done = 0;
                return;
            }
            if (notes->work_count == 0) {
                notes->item = info->item.id;
                notes->work_count++;
                my->done = 0;
                notes->says = 7;
                my->done = 0;
                return;
            }
            notes->work_count = 0;
            cursebringer_trade(self);
            notes->says = 8;
            my->done = 0;
        }
    }
}

void cursebringer_give_back(Actor *self) {
    Actor *made;
    made = actor_add(cursebringer_gift, 0xf, 0);
    if (made) {
        item_make(made, actor_info(self)->item.id);
        actor_info(made);
        item_hand_over(self, made);
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        made->flags |= 0x220;
    }
}

/* Each crystal for one certain thing; Eliza's comes back. */
void item_trade_crystal(Actor *self) {
    Actor *made;
    ActorInfo *info;
    ActorInfo *new;
    u16 id;
    info = actor_info(self);
    made = actor_add(cursebringer_gift, 0xf, 0);
    if (made) {
        new = actor_info(made);
        if (info->item.id == 0xe01) {
            new->item.id = 0x501;
            item_make(made, new->item.id);
            new->item.flags &= ~0x1000;
        } else if (info->item.id == 0xe02) {
            new->item.id = 0xe02;
            item_make(made, new->item.id);
        } else if (info->item.id == 0xe04) {
            new->item.id = 0xa13;
            item_make(made, new->item.id);
        } else if (info->item.id == 0xe05) {
            new->item.id = 0x201;
            item_make(made, new->item.id);
        } else if (info->item.id == 0xe06) {
            new->item.id = 0xc17;
            item_make(made, new->item.id);
            *(s32 *)&made->push = 1;
        } else if (info->item.id == 0xe07) {
            id = random_range(1, 27);
            id |= 0x700;
            item_make(made, id);
        } else if (info->item.id == 0xe03) {
            new->item.id = 0x816;
            item_make(made, new->item.id);
        }
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        made->flags |= 0x220;
    }
}

void cursebringer_give_toy_box(Actor *self) {
    Actor *made;
    made = actor_add(cursebringer_gift, 0xf, 0);
    if (made) {
        item_make(made, 1818);
        (actor_info(made))->item.flags |= 0x8000;
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        made->flags |= 0x220;
    }
}

/* A curse is lifted, something unknown is made known. 0 = done. */
u16 item_trade_cursed(Actor *self) {
    Actor *made;
    Actor *made_known;
    ActorInfo *info;
    ActorInfo *info_known;
    ActorInfo *info_own;
    info_own = actor_info(self);
    if ((info_own->item.bonus < 0) && ((u16)info_own->item.id < 0x500)) {
        made = actor_add(cursebringer_gift, 0xf, 0);
        if (made) {
            item_make(made, info_own->item.id);
            info = actor_info(made);
            item_hand_over(self, made);
            info->item.bonus = 0;
            made->x = self->x;
            made->y = -0x28000;
            made->z = self->z;
            made->flags |= 0x220;
        }
        return 0;
    }
    if (info_own->item.flags & 0x1000) {
        made_known = actor_add(cursebringer_gift, 0xf, 0);
        if (made_known) {
            item_make(made_known, info_own->item.id);
            info_known = actor_info(made_known);
            item_hand_over(self, made_known);
            info_known->item.flags &= ~0x1000;
            made_known->x = self->x;
            made_known->y = -0x28000;
            made_known->z = self->z;
            made_known->flags |= 0x220;
        }
        return 0;
    }
    return 1;
}

u16 cursebringer_roast_flesh(Actor *self) {
    Actor *made;
    u16 id;
    if (((id = actor_info(self)->item.id) == 0x601) || (id == 0x602) || (id == 0x603)) {
        made = actor_add(cursebringer_gift_roasted, 0xf, 0);
        if (made) {
            item_make(made, 0x604);
            (actor_info(made))->item.flags |= 0x8000;
            made->x = self->x;
            made->y = -0x28000;
            made->z = self->z;
            made->flags |= 0x220;
        }
        return 0;
    }
    return 1;
}

u16 cursebringer_roast_heart(Actor *self) {
    Actor *made;
    u16 id;
    if (((id = actor_info(self)->item.id) == 0x501) || (id == 0x502)) {
        made = actor_add(cursebringer_gift_roasted, 0xf, 0);
        if (made) {
            item_make(made, 0x503);
            (actor_info(made))->item.flags |= 0x8000;
            made->x = self->x;
            made->y = -0x28000;
            made->z = self->z;
            made->flags |= 0x220;
        }
        return 0;
    }
    return 1;
}

/* Two items for one: certain pairs give certain things, all others something at random. */
s32 cursebringer_trade(Actor *self) {
    ActorInfo *info;
    Actor *made;
    u16 id;
    info = actor_info(self);
    made = actor_add(cursebringer_gift, 0xf, 0);
    if (made) {
        if ((info->item.id == 0x604) && (g_cursebringer_item == 0x604)) {
            info = actor_info(made);
            id = random_range(1, 3);
            id |= 0x600;
            item_make(made, id);
            info->item.flags &= ~0x1000;
        } else if ((info->item.id == 0x503) && (g_cursebringer_item == 0x503)) {
            info = actor_info(made);
            id = random_range(1, 2);
            id |= 0x500;
            item_make(made, id);
            info->item.flags &= ~0x1000;
        } else if ((info->item.id == 0x112) || (g_cursebringer_item == 0x112)) {
            info = actor_info(made);
            item_make(made, item_pick_kind(0x100));
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
        } else if ((info->item.id == 0x30d) || (g_cursebringer_item == 0x30d)) {
            info = actor_info(made);
            item_make(made, item_pick_kind(0x300));
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
        } else if (((info->item.id == 0x809) && (g_cursebringer_item == 0x80a)) || ((info->item.id == 0x80a) && (g_cursebringer_item == 0x809))) {
            info = actor_info(made);
            info->item.id = 0x80b;
            item_make(made, info->item.id);
        } else if (((info->item.id == 0xd02) && ((g_cursebringer_item & 0xff00) == 0x100)) || ((g_cursebringer_item == 0xd02) && ((info->item.id & 0xff00) == 0x100))) {
            info = actor_info(made);
            info->item.id = 0x105;
            item_make(made, info->item.id);
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
        } else if (((info->item.id == 0xd03) && ((g_cursebringer_item & 0xff00) == 0x100)) || ((g_cursebringer_item == 0xd03) && ((info->item.id & 0xff00) == 0x100))) {
            info = actor_info(made);
            info->item.id = 0x106;
            item_make(made, info->item.id);
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
        } else if (((info->item.id == 0xd04) && ((g_cursebringer_item & 0xff00) == 0x100)) || ((g_cursebringer_item == 0xd04) && ((info->item.id & 0xff00) == 0x100))) {
            info = actor_info(made);
            info->item.id = 0x107;
            item_make(made, info->item.id);
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
        } else if (((info->item.id == 0xd02) && ((g_cursebringer_item & 0xff00) == 0x300)) || ((g_cursebringer_item == 0xd02) && ((info->item.id & 0xff00) == 0x300))) {
            info = actor_info(made);
            info->item.id = 0x304;
            item_make(made, info->item.id);
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
        } else if (((info->item.id == 0xd03) && ((g_cursebringer_item & 0xff00) == 0x300)) || ((g_cursebringer_item == 0xd03) && ((info->item.id & 0xff00) == 0x300))) {
            info = actor_info(made);
            info->item.id = 0x305;
            item_make(made, info->item.id);
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
        } else if (((info->item.id == 0xd04) && ((g_cursebringer_item & 0xff00) == 0x300)) || ((g_cursebringer_item == 0xd04) && ((info->item.id & 0xff00) == 0x300))) {
            info = actor_info(made);
            info->item.id = 0x306;
            item_make(made, info->item.id);
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
        } else if (((info->item.id == 0x701) && ((g_cursebringer_item & 0xff00) == 0x100)) || ((g_cursebringer_item == 0x701) && ((info->item.id & 0xff00) == 0x100))) {
            info = actor_info(made);
            info->item.id = 0x711;
            item_make(made, info->item.id);
        } else if (((info->item.id == 0x701) && ((g_cursebringer_item & 0xff00) == 0x300)) || ((g_cursebringer_item == 0x701) && ((info->item.id & 0xff00) == 0x300))) {
            info = actor_info(made);
            info->item.id = 0x711;
            item_make(made, info->item.id);
        } else if (((info->item.id == 0x701) && ((g_cursebringer_item & 0xff00) == 0x400)) || ((g_cursebringer_item == 0x701) && ((info->item.id & 0xff00) == 0x400))) {
            info = actor_info(made);
            info->item.id = 0x711;
            item_make(made, info->item.id);
        } else if (((info->item.id == 0x701) && ((g_cursebringer_item & 0xff00) == 0x700)) || ((g_cursebringer_item == 0x701) && ((info->item.id & 0xff00) == 0x700))) {
            info = actor_info(made);
            info->item.id = 0x70a;
            item_make(made, info->item.id);
        } else if (((info->item.id == 0x701) && ((g_cursebringer_item & 0xff00) == 0xb00)) || ((g_cursebringer_item == 0x701) && ((info->item.id & 0xff00) == 0xb00))) {
            info = actor_info(made);
            info->item.id = 0x712;
            item_make(made, info->item.id);
        } else {
            item_make(made, item_pick());
            info = actor_info(made);
            if ((info->item.id & 0xc00) == 0xc00) {
                *(s32 *)&made->push = 1;
            }
            if (info->item.bonus < 0) {
                info->item.bonus = 0;
            }
            info->item.flags &= ~0x1000;
        }
        g_cursebringer_item = 0;
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        made->flags |= 0x220;
    }
    return 0;
}

void cursebringer_gift(Actor *self) {
    if (self->step == 0) {
        self->scale_x = 0;
        self->scale_y = 0;
        self->step++;
    }
    if (self->step == 4) {
        sound_play(0xaa0c, 0, (s32)self);
    }
    self->turn.z += 0x190;
    self->scale_x += 0x199;
    self->scale_y += 0x199;
    if (self->scale_x >= 0x1001) {
        self->scale_x = 0x1000;
        self->scale_y = 0x1000;
    }
    self->y -= 0x800;
    self->step++;
    if (self->step == 0x14) {
        self->turn.z = 0;
        TURN_TO_PLAYER(self);
        actor_set_speed(0x7000, 0x280, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    if ((u16)self->step >= 0x14) {
        item_show(self);
        return;
    }
    item_show_turned(self);
}

void cursebringer_gift_roasted(Actor *self) {
    if (self->step == 0) {
        sound_play(0x114, 0, (s32)self);
        burial_light_add(self);
        self->scale_x = 0;
        self->scale_y = 0;
        self->step++;
    }
    my->frames++;
    if (my->frames == 0x12) {
        burial_drops_add(self);
    }
    self->scale_x += 0x199;
    self->scale_y += 0x199;
    if (self->scale_x >= 0x1001) {
        self->scale_x = 0x1000;
        self->scale_y = 0x1000;
    }
    self->step++;
    if (self->step == 0x14) {
        self->turn.z = 0;
        TURN_TO_PLAYER(self);
        actor_set_speed(0x7000, 0x280, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    if ((u16)self->step >= 0x14) {
        item_show(self);
        return;
    }
    item_show_turned(self);
}

void burial_light_add(Actor *self) {
    BigEffect *effect;
    BigEffect *effect_b;
    BigEffect *effect_c;
    BigEffect *effect_d;
    effect = big_effect_add(self, burial_light_update);
    if (effect) {
        effect->x = self->x;
        effect->y = self->y;
        effect->z = self->z;
        ((Common1101C *)effect)->turn.z = 0;
    }
    effect_b = big_effect_add(self, burial_light_update);
    if (effect_b) {
        effect_b->x = self->x;
        effect_b->y = self->y;
        effect_b->z = self->z;
        ((Common1101C *)effect_b)->turn.z = 0x400;
    }
    effect_c = big_effect_add(self, burial_light_update);
    if (effect_c) {
        effect_c->x = self->x;
        effect_c->y = self->y;
        effect_c->z = self->z;
        ((Common1101C *)effect_c)->turn.z = 0x800;
    }
    effect_d = big_effect_add(self, burial_light_update);
    if (effect_d) {
        effect_d->x = self->x;
        effect_d->y = self->y;
        effect_d->z = self->z;
        ((Common1101C *)effect_d)->turn.z = 0xc00;
    }
}

void burial_drops_add(Actor *self) {
    BigEffect *effect;
    BigEffect *effect_b;
    BigEffect *effect_c;
    BigEffect *effect_d;
    effect = big_effect_add(self, burial_drop_update);
    if (effect) {
        effect->x = self->x;
        effect->y = self->y;
        effect->z = self->z;
        effect->count = 0;
    }
    effect_b = big_effect_add(self, burial_drop_update);
    if (effect_b) {
        effect_b->x = self->x;
        effect_b->y = self->y;
        effect_b->z = self->z;
        effect_b->count = 1;
    }
    effect_c = big_effect_add(self, burial_drop_update);
    if (effect_c) {
        effect_c->x = self->x;
        effect_c->y = self->y;
        effect_c->z = self->z;
        effect_c->count = 2;
    }
    effect_d = big_effect_add(self, burial_drop_update);
    if (effect_d) {
        effect_d->x = self->x;
        effect_d->y = self->y;
        effect_d->z = self->z;
        effect_d->count = 3;
    }
}

void burial_drop_update(Common10Dc0 *self) {
    if (!(self->state & STARTED)) {
        self->size.y = g_drop_sizes[(u16)(random_next() & 7)];
        self->size.x = self->size.z = 0x1000;
        self->at.x += fixed_mul_cos_sin(g_drop_places[self->n].side, 0, (s16)(self->turn.y + common_f684_drop_turns[self->n].turn));
        self->at.y = g_drop_places[self->n].up - 0x32000;
        self->at.z += fixed_mul_cos_cos(g_drop_places[self->n].side, 0, (s16)(self->turn.y + common_f684_drop_turns[self->n].turn));
        self->turn.y = 0;
        self->left = 12;
        self->next = 3;
        self->state |= STARTED;
    }
    self->at.y -= 0x999;
    thing_draw(self, 0, g_drop_model, &self->turn, &self->at, &self->size, self->n + 0x29, 1, 0, 3);
    self->size.y += g_drop_speeds[self->n];
    if (self->left == 0) {
        self->size.x -= 0x199;
        if (self->size.x < 0x4cc) {
            big_effect_clear(self);
            return;
        }
    } else {
        self->left--;
    }
    if (--self->next == 0) {
        self->next = 3;
        if (++self->n == 4) {
            self->n = 0;
        }
    }
}

void burial_light_update(Common1101C *self) {

    if (!(self->state & STARTED)) {
        self->picture = 0;
        self->unused_60 = 0xa;
        self->size.z = 0x2000;
        self->size.x = 0x199;
        self->size.y = 0x1000;
        self->state |= STARTED;
    }
    model_show(0, common_f684_model, &self->turn, &self->at, &self->size, common_f684_pictures[self->picture], 0, (s32)common_f684_colors, 0x100);
    self->picture++;
    self->turn.z += 0xa0;
    self->at.y -= 0x800;
    self->turn.y = g_shake_angle + 0x400;
    if (self->picture == 5) {
        self->picture = 0;
    }
    self->frames++;
    if (self->frames < 0xa) {
        if (self->size.x < 0x4000) {
            self->size.x += 0x800;
            self->size.y += 0x333;
        }
    } else {
        if ((self->size.x > 0) && (self->size.y > 0)) {
            self->size.x -= 0x800;
            self->size.y -= 0x333;
            self->size.z -= 0x333;
            return;
        }
        big_effect_clear(self);
    }
}

/* The fourth killing blow makes him topple. */
void cursebringer_count_hits(Actor *self) {

    if ((self->flags & 0x100) && !(self->flags & 0x400) && (self->flags & 0x800)) {
        my->hits++;
    }
    if (my->hits >= 4) {
        self->flags &= ~0x100;
        my->tilt = 0x64;
        self->flags |= 0x1000;
        actor_set_state(self, 5);
    }
}

