#include "creature.h"
#include "rooms.h"

/* What a scene keeps while it runs. */
extern __declspec(data) union {
    s16 fade;
    struct { u8 count, line, text, wait, step, pad5[7]; Actor *who; };
} g_work;

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x5e]; u8 eye_step; };
    struct { u8 padh00[0x1c]; u16 reach; };
} Own;
#define own ((Own *)self)

/* Only in BF10: how the floor begins, and the ride with the angel that guides ("Tendo6" in the original source): talk, dark,
 * the ride with its texts, dark, back. */

extern __declspec(data) u16 bf10_texts[], bf10_text_x[], bf10_text_y[];
extern __declspec(data) u8 bf10_text_ways[];
extern __declspec(data) u16 g_scene_fade;
extern __declspec(data) u8 g_work_pause;
extern __declspec(data) u16 g_cursebringer_count;
extern __declspec(data) void (*g_task)(void);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
void angelicus6_06(void);
extern __declspec(data) MoreThings bf10_things[];
extern __declspec(data) u8 g_koriels_freed;
extern __declspec(data) u8 g_archangel_heard_on;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(MoreThings *more, u16 count);
void bf10_start(void);
extern __declspec(data) u8 g_angelicus_end_step;
extern __declspec(data) SmallEffect *g_angelicus_other_actor;
extern __declspec(data) s32 g_worker_3_player_y;
extern __declspec(data) s16 g_shake_y;
void angelicus6_07(void);
extern void fade_clear_layers(u16 layers);
void angelicus6_back(void);
extern void angelicus6_loop_in(void);
extern void angelicus6_06(void);
extern void belt_item_update(Actor *self);
extern Actor *belt_find_item(Actor *self);
extern void angelicus_item_act(Actor *self);
extern void item_hand_over(Actor *self, Actor *other);
extern void angelicus6_loop_in(void);
extern void floor_draw_with_text(void);
extern __declspec(data) void *bf10_anim_1[];
extern __declspec(data) void *bf10_anim_2[];
extern __declspec(data) s32 *bf10_reaper_scripts[];
extern __declspec(data) u8 g_angelicus_told_06;
extern __declspec(data) u8 g_angelicus_has_given;
extern __declspec(data) u8 g_angelicus_gifts_left;
extern __declspec(data) u8 g_angelicus_offer;
extern __declspec(data) u16 g_angelicus_frames_near;
extern __declspec(data) s32 g_worker_3_player_x;
extern __declspec(data) s32 g_worker_3_player_z;
extern __declspec(data) Actor *g_work_actor;
extern s32 bag_has_kind(u16 id);
extern void angelicus6_04(void);
extern void angelicus6_ride(void);
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
extern u16 text_get_tile(void);
void bf10_belt_make_item(Actor *self);
void bf10_draw_picture(Actor *self, s32 more, s32 more_2);
void bf10_reaper(Actor *self);
void bf10_reaper_walk(Actor *self, s32 more, s32 more_2);
void angelicus_offer_forget(void);
s32 angelicus_chk_event(Actor *self);
s32 flg_chk_tt5(Actor *self);
s32 item_chk_gunafter(Actor *self);
s32 item_chk_gunget(Actor *self);
void angelicus_has_given_forget(void);
s32 item_chk_redr_twin(Actor *self);
s32 item_chk_redr(Actor *self);
void angelicus6_05(void);
void item_chk_msg00(Actor *self);
void angelicus_item_act2(Actor *self);
void angelicus_item_act3(Actor *self);

void bf10_belt_make_item(Actor *self) {
    Actor *item;
    if (g_angelicus_end_step) {
        own->reach = 0x55;
    }
    item = (void *)(belt_find_item(self));
    if (item) {
        (actor_info(item))->item.flags |= 0x80;
        sound_play(0xaaa9, 0, (s32)item);
        item->update = (void *)belt_item_update;
        item->scale_y = 0x1000;
        item->scale_z = (s32)self;
    }
}

/* Put_Body */
void bf10_draw_picture(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf10_anim_1, 0x4008);
}

void bf10_reaper(Actor *self) {
    actor_run_script(self, bf10_reaper_scripts);
}

/* Put_Blade */
void bf10_reaper_walk(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf10_anim_2, 0x4008);
}

void angelicus_offer_forget(void) {
    g_angelicus_offer = 0;
}

/* TendoChk_EVENT */
/* TendoChk_EVENT. Begins the ride. */
s32 angelicus_chk_event(Actor *self) {
    if (g_task == 0) {
        g_work_actor = (void *)((s32)self);
        if (g_player.flags & 0x1000) {
            return 0;
        }
        g_task = angelicus6_04;
        text_clear(0, 9, 0x2a, 0xd);
        g_worker_3_player_x = g_player.x;
        g_worker_3_player_y = g_player.y;
        g_worker_3_player_z = g_player.z;
        actor_set_state(self, 2);
    }
    return 0;
}

/* FlgChk_tt5 */
/* FlgChk_tt5. 0 = the player has been near for 40 frames. */
s32 flg_chk_tt5(Actor *self) {
    if ((u16)g_angelicus_frames_near < 0x29) {
        if (actor_distance(self, g_actors) < 0x80000) {
            g_angelicus_frames_near++;
        }
        return 1;
    }
    return 0;
}

/* ItemChk_GUNafter */
/* ItemChk_GUNafter. For the gun: a sword, a wing or a coat, the first that the player has none of; else a fluid. */
s32 item_chk_gunafter(Actor *self) {
    Actor *made;
    ActorInfo *info;
    ActorInfo *info_own;
    g_angelicus_gifts_left--;
    if (g_angelicus_has_given) {
        return 1;
    }
    info_own = actor_info(self);
    g_angelicus_has_given = 1;
    made = actor_add(angelicus_item_act3, 0xf, 0);
    if (made) {
        if (bag_has_kind(0x100) == 0) {
            info_own->item.id = 0x102;
        } else if (bag_has_kind(0x400) == 0) {
            info_own->item.id = 0x404;
        } else if (bag_has_kind(0x300) == 0) {
            info_own->item.id = 0x303;
        } else {
            info_own->item.id = 0x80c;
        }
        info = actor_info(made);
        item_make(made, info_own->item.id);
        info->item.flags |= 0x80;
        info->item.flags |= 0x8000;
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
    return 0;
}

/* ItemChk_GUNget */
s32 item_chk_gunget(Actor *self) {
    if (actor_info(self)->item.id == 0x201) {
        g_angelicus_has_given = 1;
        return 0;
    }
    return 1;
}

void angelicus_has_given_forget(void) {
    g_angelicus_has_given = 0;
}

/* ItemChk_REDr */
s32 item_chk_redr(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_angelicus_has_given) {
        return 1;
    }
    info = actor_info(self);
    g_angelicus_has_given = 1;
    made = actor_add(angelicus_item_act, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        actor_info(made);
        info->item.flags |= 0x80;
        item_hand_over(self, made);
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
    return 0;
}

/* Waits until the text is over. */
void angelicus6_04(void) {
    Actor *who, *other;
    SmallEffect *effect;
    void (*update)(SmallEffect *);

    if (g_player.flags & 0x1000) {
        g_task = 0;
        return;
    }
    who = (Actor *)g_work_actor;
    other = (Actor *)g_angelicus_other_actor;
    angelicus6_loop_in();
    ((void (*)(Actor *))who->update)(who);
    ((void (*)(Actor *))other->update)(other);
    if (text_get_tile() == 0) {
        fade_set_color(0, 0, 0);
        fade_set_layers(0x8046, 0);
        g_scene_fade = 0;
        g_work_pause = 1;
        g_task = angelicus6_05;
        ((Own *)who)->eye_step = 0;
        sound_play(0xaa18, 0, 0);
        sound_play(0x30cd, 4, 0);
    }
    effect = g_small_effects;
    do {
        if ((update = effect->update)) {
            update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

/* Tendo6_05 */
/* The camera draws back and it gets dark; then the ride begins. */
void angelicus6_05(void) {
    Actor *who = g_work.who;
    SmallEffect *effect;
    ((u8 *)who)[0x5e] += 2;
    camera_set_eye(0, 0, (((u8 *)who)[0x5e] << 0xc) - 0x130d7);
    g_work.fade -= 0x20;
    if (g_work.fade > -0x100) {
        fade_set_color((s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade);
    } else {
        g_work.wait--;
        if (g_work.wait == 0) {
            g_work.fade = -0x100;
            g_work.wait = 1;
            g_task = angelicus6_ride;
            g_angelicus_end_step = 1;
            ((s32 *)who)[24] = 0x18000;
            ((s32 *)who)[25] = g_shake_y;
            g_shake_angle = 0xc00;
            g_player.x = -0x10000;
            g_player.y = -0x42000;
            g_player.z = 0;
            camera_set_eye(0, 0, -0x130d7);
        }
    }
    angelicus6_loop_in();
    (*(void (**)(Actor *))who)(who);
    effect = g_small_effects;
    do {
        if (effect->update) {
            effect->update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

/* Along x, rolling from side to side, while it gets light. */
void angelicus6_ride(void) {
    Actor *who = g_work.who;
    Actor *other = (Actor *)g_angelicus_other_actor;
    SmallEffect *effect;
    s32 x;
    x = g_player.x + 1;
    x += 0x7fff;
    g_player.x = x;
    if (g_shake_y > 0) {
        ((s32 *)who)[24] -= 0xa3d;
    } else {
        ((s32 *)who)[24] += 0xa3d;
    }
    ((s32 *)who)[25] += ((s32 *)who)[24];
    g_shake_y = ((s32 *)who)[25] >> 0xc;
    if (g_work.fade < -0x20) {
        g_work.fade += 0x20;
        fade_set_color((s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade);
    } else {
        g_work.wait--;
        if (g_work.wait == 0) {
            g_work.count = 0;
            g_work.wait = 0x14;
            g_task = angelicus6_06;
        }
    }
    angelicus6_loop_in();
    (*(void (**)(Actor *))who)(who);
    (*(void (**)(Actor *))other)(other);
    effect = g_small_effects;
    do {
        if (effect->update) {
            effect->update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

/* Dark again. The distance of the camera is worked out in another way than in angelicus6_05, (n - far) * 4096 for n * 4096 - far:
 * most likely a slip in the original. */
void angelicus6_07(void) {
    Actor *who = g_work.who;
    Actor *other = (Actor *)g_angelicus_other_actor;
    SmallEffect *effect;
    ((u8 *)who)[0x5e] += 2;
    camera_set_eye(0, 0, (((u8 *)who)[0x5e] - 0x130d7) << 0xc);
    g_work.fade -= 0x20;
    if (g_work.fade > -0x100) {
        fade_set_color((s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade);
    } else {
        g_work.wait--;
        if (g_work.wait == 0) {
            g_work.fade = -0x100;
            g_task = angelicus6_back;
            g_angelicus_end_step = 2;
            camera_set_eye(0, 0, -0x130d7);
            g_shake_y = 0;
            g_player.y = g_worker_3_player_y;
            g_player.x = -0x10000;
        }
    }
    angelicus6_loop_in();
    (*(void (**)(Actor *))who)(who);
    (*(void (**)(Actor *))other)(other);
    effect = g_small_effects;
    do {
        if (effect->update) {
            effect->update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

/* Light again; the end. */
void angelicus6_back(void) {
    Actor *who = (Actor *)g_work_actor;
    SmallEffect *effect;
    void (*update)(SmallEffect *);

    g_player.x += 0x4000;
    if (*(s16 *)&g_scene_fade < 0) {
        *(s16 *)&g_scene_fade += 0x10;
        fade_set_color((s16)g_scene_fade, (s16)g_scene_fade, (s16)g_scene_fade);
    } else {
        fade_clear_layers(0x8047);
        g_task = 0;
    }
    angelicus6_loop_in();
    ((void (*)(Actor *))who->update)(who);
    effect = g_small_effects;
    do {
        if ((update = effect->update)) {
            update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

/* ItemChkMsg00 */
/* ItemChkMsg00. g_angelicus_offer: 3 = the gun, 2 = culture fluid, 1 = anything else. */
void item_chk_msg00(Actor *self) {
    ActorInfo *info;
    g_angelicus_has_given = 0;
    if (text_get_tile() == 0) {
        g_angelicus_offer = 0;
    }
    info = actor_info(self);
    if (self->flags & 0x400) {
        if ((info->item.id) == 0x201) {
            if (g_angelicus_end_step) {
                item_chk_gunget(self);
                g_angelicus_offer = 3;
                g_angelicus_gifts_left++;
                return;
            }
            if (!(g_angelicus_told_06 & 1) && !(g_angelicus_told_06 & 2)) {
                item_chk_redr_twin(self);
                return;
            }
            item_chk_gunget(self);
            g_angelicus_offer = 3;
            g_angelicus_gifts_left++;
            return;
        }
        if ((info->item.id) == 0x817) {
            g_angelicus_offer = 2;
            item_chk_redr(self);
            return;
        }
        item_chk_redr(self);
        g_angelicus_offer = 1;
    }
}

/* TendoItemAct2 */
void angelicus_item_act2(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    TURN_TO_PLAYER(self);
    actor_set_speed(0x4000, 0, self->angle, self);
    item_lie(self);
    self->update = (void *)item_fly;
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

/* TendoItemAct3 */
void angelicus_item_act3(Actor *self) {
    s32 z_too;
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    TURN_TO_PLAYER(self);
    actor_set_speed(0xa000, 0x70, self->angle, self);
    item_lie(self);
    self->update = (void *)item_fly;
    item_show_turned(self);
    self->x = x;
    z_too = z;
    self->z = z_too;
}

void bf10_start(void) {
    s32 take;
    scene_set_floor(0x20000);
    if (g_koriels_freed == 1 || g_koriels_freed == 7 || g_koriels_freed == 8) {
        take = 1;
    } else {
        take = 0;
    }
    room_take(4, take);
    if (take) {
        room_take(14, 1);
    }
    room_take(0, 1);
    rooms_add_things(bf10_things, 6);
    g_archangel_heard_on |= 2;
}

/* The ride itself: the light flickers, and the texts come one after the other. */
void angelicus6_06(void) {
    SmallEffect *small, *other;
    Actor *view;
    u8 n;
    s32 light;
    n = *(u8 *)&g_scene_fade;
    view = g_work_actor;
    other = g_angelicus_other_actor;
    g_cursebringer_count++;
    if (g_cursebringer_count & 1) {
        light = -42;
        fade_set_color(light, light, light);
    } else {
        light = -32;
        fade_set_color(light, light, light);
    }
    if (g_player.turn.z > 0) {
        ((s32 *)view)[24] -= 0xa3d;
    } else {
        ((s32 *)view)[24] += 0xa3d;
    }
    ((s32 *)view)[25] += ((s32 *)view)[24];
    g_player.turn.z = ((s32 *)view)[25] >> 12;
    if (text_get_tile() == 0) {
        if (bf10_texts[n] == 0) {
            if (g_work_pause-- == 0) {
                g_scene_fade = 64;
                g_work_pause = 1;
                g_task = angelicus6_07;
                ((u8 *)view)[0x5e] = 0;
                sound_play(0xaa18, 0, 0);
            }
        } else {
            switch (bf10_text_ways[n]) {
            case 0:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801b6800 + bf10_texts[n], bf10_text_x[n], bf10_text_y[n], 2, 0, 1, 90);
                }
                break;
            case 1:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801b6800 + bf10_texts[n], bf10_text_x[n], bf10_text_y[n], 4, 0, 1, 90);
                }
                break;
            case 2:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801b6800 + bf10_texts[n], bf10_text_x[n], bf10_text_y[n], 2, 0, 1, 1);
                }
                break;
            case 3:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801b6800 + bf10_texts[n], bf10_text_x[n], bf10_text_y[n], 2, 0x10001000, 0, 1);
                }
                break;
            case 4:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801b6800 + bf10_texts[n], bf10_text_x[n], bf10_text_y[n], 2, 0, 0, 90);
                }
                break;
            }
            (*(u8 *)&g_scene_fade)++;
        }
    }
    angelicus6_loop_in();
    ((void (*)(Actor *))view->update)(view);
    other->update(other);
    small = g_small_effects;
    do {
        if (small->update) {
            small->update(small);
        }
    } while (++small < &g_small_effects[30]);
    floor_draw_with_text();
}
