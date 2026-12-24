#include "creature.h"

/* What the later towns (GROUND) share: the Longneck and its heart, the Bagged One and the Horned Girl, who leave their
 * crystals. */

CREATURE(Thing, s32 pad58; u8 wait; u8 grown; u16 pad5e; union { struct { u8 heart_state; u8 heart_place; u16 pad62; }; struct { u8 heart_state_too; u8 pad61; u16 pad62_2; }; };)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padc00[0x5c]; s8 wait_s8; };
    struct { u8 padh00[0x64]; u16 crystal_serial; };
} Own;

extern void crystal_grow(Actor *self);
extern void gift_fly_after(Actor *self);
extern void ground_sun_visible(void);
extern void ground_sky_setup(void);
extern void ground_sun_turn(void);
extern __declspec(data) u8 longneck_town_animate_anim_1[];
extern __declspec(data) u8 longneck_town_animate_anim_2[];
extern __declspec(data) u8 longneck_town_animate_anim_3[];
extern __declspec(data) u16 ground_4_kind_texts[];
extern __declspec(data) u8 ground_4_things[];
s32 longneck_find_heart(Actor *self);
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_mind_reader_met_in_try;
extern __declspec(data) u8 g_longneck_buried_before;
extern __declspec(data) u8 g_horned_girl_crystal_shown;
extern __declspec(data) u8 g_horned_girl_holds;
extern __declspec(data) u8 g_bagged_one_crystal;
extern __declspec(data) u8 g_bagged_one_crystal_shown;
extern s32 actor_animate(Actor *actor, s32 list);
extern void death_start(Actor *actor);
extern s32 text_mark_heard(u32 number);
extern void horned_girl_2_crystal_watch(Actor *self);
extern void ground05_background_turn(void);
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show(Actor *actor);
extern void layers_set_x(u16 layers, s32 x);
extern void rooms_add_things(void *more, u16 count);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
void longneck_town_animate(Actor *self);
void ground_background_turn_b(void);
s32 bagged_one_throw_back(Actor *self);
void thrown_back_update(Actor *self);
s32 mind_reader_met_before(void);
s32 ground_is_not_crystal_boxbearer_c(Actor *self);
s32 bagged_one_town_give_back(Actor *self);
s32 bagged_one_town_give_crystal(Actor *self);
void horned_girl_crystal_grow(Actor *self);
s32 horned_girl_give_crystal(Actor *self);
void ground05_start(void);

/* Looks for a heart lying near it, and notices when it is taken away (2). */
s32 longneck_find_heart(Actor *self) {
    Actor *other;
    u8 n = 0;
    if (!(my->heart_state_too & 2)) {
        if (my->heart_state_too == 0) {
            other = &g_actors[15];
            do {
                if ((other->update != 0) && (actor_info(other)->item.id == 0x501) && (actor_distance(self, other) < 0x90000) && (other->flags & 0x200)) {
                    my->heart_state_too |= 1;
                    my->heart_place = n;
                    return 1;
                }
                n++;
            } while (++other < &g_actors[65]);
            return 1;
        } else {
            other = &g_actors[my->heart_place] + 15;
            if (other->update == 0) {
                my->heart_state_too = 0;
                my->heart_place = 0;
            } else {
                actor_info(other);
                if (actor_distance(self, other) > 0x90000) {
                    my->heart_state_too |= 2;
                } else if (!(other->flags & 0x200)) {
                    my->heart_state_too |= 2;
                }
            }
        }
    }
    return 1;
}

void longneck_town_animate(Actor *self) {
    if ((g_longneck_buried_before & 0x7f) == 1) {
        actor_animate(self, (s32)longneck_town_animate_anim_1);
        return;
    }
    if (g_longneck_buried_before & 2) {
        actor_animate(self, (s32)longneck_town_animate_anim_2);
        return;
    }
    actor_animate(self, (s32)longneck_town_animate_anim_3);
}

void ground_background_turn_b(void) {
    u16 way = g_shake_angle >> 4;
    way *= 2;
    layers_set_x(4, way);
}

s32 bagged_one_throw_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    ActorInfo *info;
    u16 n;
    info_own = actor_info(self);
    made = actor_add(thrown_back_update, 0xf, 0);
    if (made) {
        item_make(made, info_own->item.id);
        made->flags |= 0x20;
        actor_set_speed(0x1e000, 0, (s16)((direction_to(self, g_actors) & 0xffff) * 0x10), made);
        made->x = self->x + made->dx;
        made->y = self->y - 0x1e000;
        made->z = self->z + made->dz;
        info = actor_info(made);
        for (n = 0; n < 44; n++) {
            ((u8 *)&info->item)[n] = ((u8 *)&info_own->item)[n];
        }
    }
    return 1;
}

void thrown_back_update(Actor *self) {
    actor_set_speed(0x7000, 0, 0, self);
    item_lie(self);
    self->update = (void *)item_fly;
}

s32 mind_reader_met_before(void) {
    if (g_mind_reader_met_in_try == 0) {
        return 1;
    }
    if (((g_mind_reader_met_in_try + 1) & 0xffff) == g_tries) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_boxbearer_c(Actor *self) {
    if (actor_info(self)->item.id != 0xe07) {
        return 1;
    }
    g_bagged_one_crystal_shown |= 1;
    return 0;
}

/* Gives everything back but two crystals, and says something about its kind. */
s32 bagged_one_town_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    ActorInfo *info;
    u16 id;
    u16 n;
    info_own = actor_info(self);
    made = actor_add(gift_fly_after, 0xf, 0);
    if (made) {
        item_make(made, info_own->item.id);
        made->flags |= 0x220;
        made->x = self->x;
        made->y = self->y - 0x23000;
        made->z = self->z;
        info = actor_info(made);
        for (n = 0; n < 44; n++) {
            ((u8 *)&info->item)[n] = ((u8 *)&info_own->item)[n];
        }
        made->done[0] = 0x1e;
    }
    if (((id = info_own->item.id) != 0xe01) && (id != 0xe07)) {
        text_start((void *)(ground_4_kind_texts[(((s32)(id & 0xff00) >> 8) - 1)] + 0x801b6800), 65535, 0x13, 2, 0, 1, 90);
        self->flags &= ~0x700;
    }
    if (info_own->item.id == 0x201) {
        text_mark_heard(0x80);
    }
    return 1;
}

s32 bagged_one_town_give_crystal(Actor *self) {
    Actor *made;
    made = actor_add(crystal_grow, 0xf, 0);
    if (made) {
        item_make(made, 3588);
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        item_lie(made);
        made->update = (void *)crystal_grow;
        made->dy = 0xccc;
        made->scale_x = 0;
        made->scale_y = 0;
        made->scale_z = 0;
        ((Own *)made)->wait_s8 = 0x14;
    }
    g_bagged_one_crystal_shown |= 1;
    g_bagged_one_crystal |= 0x80;
    self->flags |= 0x1000;
    self->update = (void *)death_start;
    return 1;
}

void horned_girl_crystal_grow(Actor *self) {
    Actor *made;
    u8 grown;
    if ((grown = my->grown) == 0) {
        my->wait--;
        if (my->wait == 0) {
            my->grown++;
            made = actor_add(horned_girl_2_crystal_watch, 1, 0);
            if (made) {
                made->update = (void *)horned_girl_2_crystal_watch;
                made->own60 = (s32)self;
                ((Own *)made)->crystal_serial = (u16)self->serial;
                sound_play(0xaa0e, 0, 0);
            }
        }
    } else {
        if (grown == 1) {
            self->scale_x += 0x80;
            self->scale_y += 0x80;
            self->scale_z += 0x80;
            if (self->scale_x == 0x1000) {
                my->grown++;
            }
        }
        if (self->y >= -0x27fff) {
            self->dy -= 0x199;
        } else {
            self->dy += 0x199;
        }
        self->y += self->dy;
        item_show(self);
    }
}

s32 horned_girl_give_crystal(Actor *self) {
    Actor *made;
    g_horned_girl_holds = 0;
    made = actor_add(horned_girl_crystal_grow, 0xf, 0);
    if (made) {
        item_make(made, 3590);
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        item_lie(made);
        made->update = (void *)horned_girl_crystal_grow;
        made->dy = 0xccc;
        made->scale_x = 0;
        made->scale_y = 0;
        made->scale_z = 0;
        ((Own *)made)->wait_s8 = 0x19;
    }
    g_horned_girl_crystal_shown |= 0x80;
    self->flags |= 0x1000;
    self->update = (void *)death_start;
    return 1;
}

void ground05_start(void) {
    SmallEffect *effect;
    SmallEffect *sun;
    rooms_add_things(ground_4_things, 1);
    ground_sky_setup();
    effect = small_effect_add(ground05_background_turn);
    *(u16 *)&((Actor *)effect)->dy = 0;
    *(u16 *)&((Actor *)effect)->dz = 0;
    effect->power = 0x14;
    sun = small_effect_add(&ground_sun_turn);
    *(u16 *)&((Actor *)sun)->dy = 0;
    *(u16 *)&((Actor *)sun)->dz = 0;
    sun->power = 0x1c;
    actor_add(ground_sun_visible, 0x49, 0);
}

