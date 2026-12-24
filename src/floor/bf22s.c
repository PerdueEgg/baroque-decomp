#include "creature.h"

/* Only in BF22S, a second BF22: it sees to it that the player has the angel gun, and that it is loaded. */

CREATURE(Thing, u8 pad58; u8 is_set;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 empty_frames; };
} Own;
#define own ((Own *)self)

extern void rev_snow_master(Actor *self);
extern void last_mes00(Actor *self);
extern __declspec(data) u8 bf22s_things_1[];
extern __declspec(data) u8 bf22s_things_2[];
extern __declspec(data) Model bf22s_body;
extern __declspec(data) u16 g_tries;
extern s32 bag_has_kind(u16 id);
extern void item_draw_at(Actor *item, Vec3 *pos);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf22s_start(void);
void bf22s_gun_hover(Actor *self);
void bf22s_gun_watch(Actor *self);
void bf22s_gun_appear(Actor *self);
void bf22s_remove(Actor *self);
void bf22s_crystal(Actor *self, Vec3 *more);

void bf22s_start(void) {
    Actor *made;
    ActorInfo *info;
    room_take(0, 1);
    if (g_tries == 0) {
        rooms_add_things(bf22s_things_2, 1);
    } else {
        rooms_add_things(bf22s_things_1, 1);
    }
    big_effect_add(g_actors, &last_mes00);
    big_effect_add(g_actors, &rev_snow_master);
    if (bag_has_kind(0x200) == 0) {
        made = actor_add(bf22s_gun_hover, 0xf, 0);
        if (made) {
            info = actor_info(made);
            info->item.id = 0x201;
            item_make(made, info->item.id);
            info->item.flags |= 0x8000;
            made->x = -0xd48000;
            made->y = -0x28000;
            made->z = 0x8e0000;
            made->dy = 0x1333;
            made->turn.z = 0x400;
        }
    }
}

void bf22s_gun_hover(Actor *self) {

    if (my->is_set == 0) {
        self->model = &bf22s_body;
        my->is_set = 1;
    }
    if (self->y >= -0x27fff) {
        self->dy -= 0x199;
    } else {
        self->dy += 0x199;
    }
    self->y += self->dy;
    item_show_turned(self);
}

/* No gun in the bag or lying about: a new one comes down before the player. One without shots is loaded again after ten
 * frames. */
void bf22s_gun_watch(Actor *self) {
    Actor *made;
    Actor *gun;
    Actor *other;
    ActorInfo *info;
    ActorInfo *gun_info;
    s32 found;
    u16 n;
    other = &g_actors[15];
    found = 0;
    actor_info(other);
    do {
        if (actor_info(other)->item.id == 0x201) {
            found = 1;
        }
    } while (++other < &g_actors[65]);
    if (found == 0) {
        for (n = 0; n < 0x14; n++) {
            if (g_bag[n].id == 0x201) {
                made = actor_add(bf22s_remove, 0xf, 0);
                if (made) {
                    info = actor_info(made);
                    info->item.id = 0x201;
                    item_make(made, info->item.id);
                    if (g_bag[n].bonus == 0) {
                        own->empty_frames++;
                        if (own->empty_frames > 10) {
                            own->empty_frames = 0;
                            g_bag[n].bonus = info->item.bonus;
                            sound_play(0xaa24, 0, 0);
                        }
                    }
                }
                found = 1;
            }
        }
    }
    if (found == 0) {
        gun = actor_add(bf22s_gun_appear, 0xf, 0);
        if (gun) {
            gun_info = actor_info(gun);
            gun_info->item.id = 0x201;
            item_make(gun, gun_info->item.id);
            gun_info->item.flags |= 0x8000;
            gun->y = -0x28000;
            gun->dy = 0x1333;
            gun->scale_x = 0x28;
            gun->scale_y = 0x5000;
            sound_play(0xaaa9, 0, 0);
        }
    }
}

void bf22s_gun_appear(Actor *self) {
    u16 n;
    self->step++;
    n = 0;
    self->x = g_player.x + fixed_mul_cos_sin(0x20000, 0, g_shake_angle);
    self->z = g_player.z + fixed_mul_cos_cos(0x20000, 0, g_shake_angle);
    self->scale_y -= 0x800;
    if (self->scale_y < 0x4000) {
        self->scale_x += 0x199;
    }
    if (self->scale_y < 0x1000) {
        self->scale_y = 0x1000;
        n++;
    }
    if (self->scale_x >= 0x1001) {
        self->scale_x = 0x1000;
        n++;
    }
    if (self->step & 1) {
        item_draw_at((void *)(self), (void *)(&self->x));
    }
    if (n == 2) {
        self->update = (void *)bf22s_gun_hover;
    }
}

void bf22s_remove(Actor *self) {
    actor_remove(self);
}

void bf22s_crystal(Actor *self, Vec3 *unused) {

    self->z -= 0x666;
    if (g_tries == 0) {
        self->scale_x += 0x7a;
        self->scale_y += 0x7a;
    } else {
        self->scale_x += 0xcc;
        self->scale_y += 0xcc;
    }
    item_draw_at((void *)(self), (void *)(&self->x));
}

