#include "bag.h"

/* What takes several steps: one item after the other is changed, or the player has to choose one. */

extern __declspec(data) Actor g_actors[];
extern __declspec(data) Pad g_pad;
extern __declspec(data) u8 g_scene_fade;
extern __declspec(data) s16 g_no_hunger, g_no_tiring, g_ears_time;
extern __declspec(data) s16 g_shake_angle;
extern s32 states_change(u32 a0, s32 a1, s32 a2);
extern void item_about_draw(Item *item, s32 how);
extern void item_line_draw(u16 place, u16 how);
extern s32 list_move(u16 *place, u16 how);
extern u16 brand_fits(Item *with, Item *item);
extern void item_identify(Item *item);                  /* 0x800d96bc */
extern void bone_used(u16 what);                      /* 0x800d88c8 */
extern s32 room_is_allowed(Actor *actor, u16 a1, Room *room);
extern Actor *item_put_down(void *update, u16 place);   /* 0x800e495c */
extern void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor);
extern u16 contact_room_level(Actor *actor);
extern void torturer_use(Actor *actor);
extern void item_fly(Actor *item, Actor *unused);
extern Actor *contact_with_things(Actor *actor);
extern void player_blast_add(void);
extern void fire_breath_start(void);
extern HitEffect *hit_effect_add(Actor *actor);
extern void cd_volume_low(void);
extern void shield_start(Actor *actor);

/* Cures one thing at a time: the player, then food that has gone bad, then what is worn. */
void antidote_step(void) {
    Item *item;
    u16 kind, x;
    g_use_wait = 100;
    if (states_change(0x10000000, 0, 1)) {
        g_use_choice = 1;
        return;
    }
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    item = g_bag;
    do {
        if (item->id == 0) {
            break;
        }
        kind = item->id & 0xff00;
        if ((item->flags & 0x1000) && (kind == HEART || kind == FLESH)) {
            sound_play(0xaa11, 0, 0);
            item->flags &= ~0x1000;
            item_name_draw(item, 4, 14, 0x1000);
            x = text_draw(TEXT(0x308), 3, 16, 0x1000, 0);
            text_draw(TEXT(0x26), x, 16, 0x1000, 0);
            bag_draw(g_bag_place, 0);
            text_flush();
            g_use_choice = 1;
            return;
        }
    } while (++item < &g_bag[20]);
    item = g_bag;
    do {
        if (item->id == 0) {
            break;
        }
        kind = item->id & 0xff00;
        if ((item->flags & 1) && item->bonus < 0 && (kind == SWORD || kind == RIFLE || kind == COAT)) {
            sound_play(0xaa11, 0, 0);
            item->bonus = 0;
            item_about_draw(item, 0x8000);
            x = text_draw(TEXT(0x302), 3, 18, 0x1000, 0);
            text_draw(TEXT(0x26), x, 18, 0x1000, 0);
            bag_draw(g_bag_place, 0);
            status_draw();
            text_flush();
            g_use_choice = 1;
            return;
        }
    } while (++item < &g_bag[20]);
    bag_item_remove();
    g_use_choice = 0;
    g_use_wait = 1;
}

/* Finds out what the items are. */
void fluid_identify_step(void) {
    Item *item;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    item = g_bag;
    do {
        if (item->id == 0) {
            break;
        }
        if (!(item->flags & 0x8000)) {
            item_identify(item);
            g_use_choice = 1;
            g_use_wait = 100;
            return;
        }
    } while (++item < &g_bag[20]);
    bag_item_remove();
    g_use_choice = 0;
    g_use_wait = 1;
}

/* Makes food keep and what is worn last. */
void fluid_preserve_step(void) {
    Item *item;
    u16 kind, x;
    g_use_wait = 100;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    item = g_bag;
    do {
        if (item->id == 0) {
            break;
        }
        kind = item->id & 0xff00;
        if (!(item->flags & 0x2000) && !(item->flags & 0x1000) && (kind == HEART || kind == FLESH) && item->id != 0x503
            && item->id != 0x604) {
            sound_play(0xaa11, 0, 0);
            item_name_draw(item, 4, 14, 0x1000);
            item->flags |= 0x2000;
            x = text_draw(TEXT(0x308), 3, 16, 0x1000, 0);
            text_draw(TEXT(0x30c), x, 16, 0x1000, 0);
            bag_draw(g_bag_place, 0);
            text_flush();
            g_use_choice = 1;
            return;
        }
    } while (++item < &g_bag[20]);
    item = g_bag;
    do {
        if (item->id == 0) {
            break;
        }
        kind = item->id & 0xff00;
        if (!(item->flags & 0x2000) && (item->flags & 1) && (kind == SWORD || kind == COAT)) {
            sound_play(0xaa11, 0, 0);
            item_about_draw(item, 0x8000);
            item->flags |= 0x2000;
            x = text_draw(TEXT(0x302), 3, 18, 0x1000, 0);
            text_draw(TEXT(0x30c), x, 18, 0x1000, 0);
            bag_draw(g_bag_place, 0);
            status_draw();
            text_flush();
            g_use_choice = 1;
            return;
        }
    } while (++item < &g_bag[20]);
    bag_item_remove();
    g_use_choice = 0;
    g_use_wait = 1;
}

/* Choosing what to burn a brand into. */
void brand_choose(void) {
    u16 none, held;
    item_info(g_chosen_id);
    if (g_pad.pressed & g_button_cancel) {
        sound_play(0xaa06, 0, 0);
        g_script_wait = 0;
        g_use_step = 0;
        return;
    }
    none = list_move(&g_list_place, 0x4000);
    if (none) {
        screen_clear(1, 12, 23, 26);
        text_set_font(62);
        text_draw(TEXT(0x508), 3, 18, 0, 0);
        text_flush();
        g_script_wait = 0;
        g_use_step = 2;
    } else {
        item_line_draw(g_list_place, 0x4000);
    }
    text_flush();
    held = (g_pad.held & 0xf000) | (g_pad.stick_held & 0xf000);
    if (none == 0 && held == 0
        && (g_pad.pressed & (g_button_bag | g_state.buttons[0]))) {
        g_scene_fade = 0;
        none = g_list_place & 0xff;
        if (none == 10) {
            g_chosen_other = 0;
        } else {
            none += g_list_place >> 8;
            g_chosen_other = g_bag[none].id;
        }
        g_script_wait = 0;
        g_use_step = 1;
    }
}

/* Burns it in; 0x90c takes one off. */
void brand_burn(void) {
    Item *brand = bag_item(g_bag_place);
    Item *item = bag_item(g_list_place);
    ItemInfo *info;
    u16 x;
    if (brand_fits(brand, item)) {
        if (brand->id == 0x90c) {
            sound_play(0xaa1f, 0, 0);
            if (g_chosen_other == 0) {
                x = g_brand;
                g_brand = 0;
            } else {
                x = item->brand;
                item->brand = 0;
            }
            x |= BRAND;
            info = item_info(x);
            screen_clear(1, 12, 23, 26);
            text_set_font(62);
            x = text_draw(TEXT(*info->text), 3, 18, 0, 0);
            text_draw(TEXT(0x514), x, 18, 0, 0);
            text_flush();
            g_effect_step = 2;
        } else {
            if (brand->id == 0x905) {
                g_effect_step = 1;
            } else {
                g_effect_step = 0;
            }
            sound_play(0x122, 0, 0);
            if (g_chosen_other == 0) {
                g_brand = g_chosen_id;
            } else {
                item->brand = g_chosen_id;
            }
        }
        g_use_changed = 0;
        if (brand->flags & 0x8000) {
            g_use_changed = 1;
        }
        g_use_choice = 0;
        return;
    }
    g_use_choice = 1;
}

/* Puts the item down where the player stands. */
void item_drop(void) {
    Item *item = bag_item(g_bag_place);
    Actor *actor;
    u16 room = room_inside(g_actors);
    u16 allowed;
    if (room != 0xffff) {
        allowed = room_is_allowed(g_actors, 0xff, room_get(room));
    } else {
        allowed = 1;
    }
    if (item->id == 0xa0d && allowed == 0) {
        screen_clear(1, 12, 23, 26);
        text_set_font(62);
        text_draw(TEXT(0x548), 3, 18, 0, 0);
        text_flush();
        g_use_step = 2;
        g_use_wait = 100;
        return;
    }
    actor = item_put_down(torturer_use, g_bag_place);
    if (actor) {
        actor->x = g_player.x;
        actor->y = 0;
        actor->z = g_player.z;
        actor->angle = g_shake_angle;
        g_use_changed = 0;
        if (item->flags & 0x8000) {
            g_use_changed = 1;
        }
        g_use_step = 1;
        return;
    }
    g_use_step = 0;
}

/* Throws it the way the player looks, if there is space. */
void item_throw(void) {
    Actor *actor = item_put_down(item_fly, g_bag_place);
    if (actor) {
        actor->x = g_player.x;
        actor->y = -0x8000;
        actor->z = g_player.z;
        actor->angle = g_shake_angle;
        actor->step = 0x100;
        actor_set_speed(0x40000, 0, actor->angle, actor);
        if (contact_room_level(actor) || contact_with_things(actor)) {
            actor_remove(actor);
            g_use_step = 0;
        } else {
            actor->x += actor->dx;
            actor->z += actor->dz;
            actor->dx = actor->dy = actor->dz = 0;
            g_use_changed = 0;
            if (bag_item(g_bag_place)->flags & 0x8000) {
                g_use_changed = 1;
            }
            g_use_step = 1;
            return;
        }
    }
    item_message(0x552);
    g_use_step = 0;
    g_use_wait = 100;
}

/* ---- gnawing at bones: each gives a little health and vitality and does something ---- */

void bone_identify(void) {
    Item *item;
    s16 hurt;
    u16 x;
    sound_play(0xaa27, 0, 0);
    if (g_hp > 20) {
        hurt = 20;
    } else {
        hurt = g_hp - 1;
    }
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x1fe), 3, 16, 0, 0);
    if (hurt) {
        text_set_number((u16)hurt);
        x = text_draw(TEXT(0x52), 3, 18, 0, 0);
        text_draw(TEXT(0x46), x, 18, 0, 0);
    }
    heal(g_actors, (s16)(hurt * -1));
    bone_used(2);
    status_draw();
    text_flush();
    g_use_wait = 100;
    item = g_bag;
    do {
        if (item->id == 0) {
            break;
        }
        if (!(item->flags & 0x8000)) {
            g_use_choice = 1;
            return;
        }
    } while (++item < &g_bag[20]);
    g_use_choice = 3;
}

void bone_golden(void) {
    player_blast_add();
    bone_used(3);
    g_use_choice = 2;
}

void bone_silver(void) {
    fire_breath_start();
    bone_used(3);
    g_use_choice = 2;
}

void bone_body_fluid(void) {
    sound_play(0x127, 0, 0);
    hit_effect_add(g_actors);
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 1;
}

/* Leaves one point of health. */
void bone_dead_use(void) {
    u16 hurt;
    sound_play(0xaa2a, 0, 0);
    hurt = g_hp - 1;
    heal(g_actors, (s16)(hurt * -1));
    bone_used(2);
    g_use_choice = 0;
    g_use_wait = 1;
}

void bone_ears(void) {
    sound_play(0x10f, 0, 0);
    cd_volume_low();
    g_ears_time = 1200;
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 1;
}

void bone_invincible(void) {
    u16 x;
    sound_play(0x10f, 0, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(0x52c), 3, 16, 0, 0);
    text_draw(TEXT(0x532), x, 16, 0, 0);
    text_flush();
    shield_start(g_actors);
    g_overcharged = 300;
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_rotten_flesh(void) {
    if (states_change(0x10000000, 0, 0) == 0) {
        sound_play(0x10f, 0, 0);
    }
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_exhaustion(void) {
    if (states_change(0x40000000, 0, 0) == 0) {
        sound_play(0x10f, 0, 0);
    }
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_lust(void) {
    if (states_change(0x20000000, 0, 0) == 0) {
        sound_play(0x10f, 0, 0);
    }
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_stomach_ache(void) {
    if (states_change(0x10000000, 0, 0) == 0) {
        sound_play(0x10f, 0, 0);
    }
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_darkness(void) {
    if (states_change(0x8000000, 0, 0) == 0) {
        sound_play(0x10f, 0, 0);
    }
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_poison(void) {
    if (states_change(0x4000000, 0, 0) == 0) {
        sound_play(0x10f, 0, 0);
    }
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_confusion(void) {
    if (states_change(0x2000000, 0, 0) == 0) {
        sound_play(0x10f, 0, 0);
    }
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_paralysis(void) {
    if (states_change(0x1000000, 0, 0) == 0) {
        sound_play(0x10f, 0, 0);
    }
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

/* No getting tired for a while. */
void bone_experience(void) {
    sound_play(0x10f, 0, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x522), 3, 16, 0, 0);
    text_flush();
    g_no_tiring = 1200;
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

/* No hunger for a while. */
void bone_protecting(void) {
    sound_play(0x10f, 0, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x536), 3, 16, 0, 0);
    text_flush();
    g_no_hunger = 1600;
    bone_used(3);
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_homing(void) {
    u16 hurt, x;
    sound_play(0xaa27, 0, 0);
    if (g_hp > 10) {
        hurt = 10;
    } else {
        hurt = g_hp - 1;
    }
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x1fe), 3, 16, 0, 0);
    if (hurt) {
        text_set_number(hurt);
        x = text_draw(TEXT(0x52), 3, 18, 0, 0);
        text_draw(TEXT(0x46), x, 18, 0, 0);
    }
    heal(g_actors, (s16)(hurt * -1));
    bone_used(2);
    text_flush();
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_arrow(void) {
    u16 hurt, x;
    sound_play(0xaa27, 0, 0);
    if (g_hp > 15) {
        hurt = 15;
    } else {
        hurt = g_hp - 1;
    }
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x1fe), 3, 16, 0, 0);
    if (hurt) {
        text_set_number(hurt);
        x = text_draw(TEXT(0x52), 3, 18, 0, 0);
        text_draw(TEXT(0x46), x, 18, 0, 0);
    }
    heal(g_actors, (s16)(hurt * -1));
    bone_used(2);
    text_flush();
    g_use_choice = 0;
    g_use_wait = 100;
}

void bone_stone(void) {
    u16 hurt, x;
    sound_play(0xaa27, 0, 0);
    if (g_hp > 10) {
        hurt = 10;
    } else {
        hurt = g_hp - 1;
    }
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x1fe), 3, 16, 0, 0);
    if (hurt) {
        text_set_number(hurt);
        x = text_draw(TEXT(0x52), 3, 18, 0, 0);
        text_draw(TEXT(0x46), x, 18, 0, 0);
    }
    heal(g_actors, (s16)(hurt * -1));
    bone_used(2);
    text_flush();
    g_use_choice = 0;
    g_use_wait = 100;
}
