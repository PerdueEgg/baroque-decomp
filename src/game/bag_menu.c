#include "bag.h"

/* The menu of the bag. */

extern __declspec(data) Actor g_actors[];
extern __declspec(data) Pad g_pad;
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) u8 g_scene_fade, g_choice, g_about_page;
extern __declspec(data) s16 g_shake_angle;
extern __declspec(data) Cmd g_bag_script[], g_chest_script[];
#define CHEST ((Item *)0x8010bf10)
extern __declspec(data) u16 g_chest_size;                 /* how much there is space for */
extern u16 bag_add(Item *item);
extern void items_sort(Item *items, s32 count, u16 *cursor);
extern u16 item_name_draw(Item *item, u16 x, u16 y, s32 look);
void chest_move(u16 *place);
extern __declspec(data) void (*g_script_ops[])(void);
extern u16 g_chest_place;                                  /* the place in the list of the chest */
extern u16 g_held_way;
extern u8 g_number_text[4];
extern void item_about_draw(Item *item, s32 how);
extern void item_line_draw(u16 place, u16 how);
extern s32 list_move(u16 *place, u16 how);
extern void list_first(u16 *place, u16 how);
extern void item_list_draw(u16 place, s32 how, Item *items, Item *with);
extern void item_menu_draw(s32 chosen);
extern void item_use_nothing(void);
extern void bag_sort(void);
extern void number_draw(s32 number, u16 x, u16 y, s32 look);
extern void label_draw(u16 *label, u16 x, u16 y, u16 width, u16 look);
extern Actor *item_put_down(void *update, u16 place);
extern u16 actor_kind(Actor *actor);
extern void bone_use_chosen(Actor *actor);
extern void item_fly_start(Actor *item, Actor *unused);

extern __declspec(data) u16 g_label_floor[], g_label_level[], g_label_bag[], g_label_experience[], g_label_attack[], g_label_defence[], g_label_slashes[];
extern u16 g_label_hp[2], g_label_vt[2];
extern void cd_volume_low(void);
extern void cd_volume_normal(void);
extern void text_init(void);
extern void layers_set_position(u16 layers, s32 x, s32 y);
extern void layers_set_priority(u16 layers, s16 priority);
extern void layers_set_y(u16 layers, s32 y);
extern void layers_show(u16 layers);
extern void layers_hide(u16 layers);
extern void layers_nothing_b(s32 a0, s32 a1);
extern void layers_nothing_c(s32 a0, s32 a1, s32 a2);
extern void layers_darken_shown(u16 layers, s32 a1);
extern void layers_darken_on(u16 layers);
extern s32 vram_copy_part(s32 to, void *from, s32 a2, s32 a3, s32 a4);
extern void layers_darken_off(u16 layers);
extern void stage_layers_only(void);

void item_identify(Item *item);
void item_menu_choose(void);

/* Every bone also gives a little health (1) and vitality (2). */
void bone_used(u16 what) {
    if (what & 1) {
        heal(g_actors, 10);
    }
    if (what & 2) {
        vt_change(10);
    }
}

void bone_use(void) {
    Item *item;
    Actor *actor;
    g_use_changed = 0;
    item = bag_item(g_bag_place);
    if (item->flags & 0x8000) {
        g_use_changed = 1;
    }
    switch (item->id) {
    case 0xc04:
    case 0xc0f:
    case 0xc16:
        actor = item_put_down(bone_use_chosen, g_bag_place);
        if (actor) {
            actor->x = g_player.x;
            actor->y = 0;
            actor->z = g_player.z;
            actor->angle = g_shake_angle;
            g_use_step = 1;
        } else {
            g_use_step = 2;
            g_use_changed = 1;
        }
        break;
    default:
        g_use_step = 0;
        break;
    }
}

void bag_identify(void) {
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
            g_effect_step = 1;
            g_use_wait = 100;
            return;
        }
    } while (++item < &g_bag[20]);
    g_effect_step = 0;
    g_use_wait = 1;
}

void bag_say_used_up(void) {
    item_message(0x2ca);
}

/* Choosing what a parasite is to live on. */
void parasite_choose(void) {
    u16 none, held;
    item_info(g_chosen_id);
    if (g_pad.pressed & g_button_cancel) {
        sound_play(0xaa06, 0, 0);
        g_task = item_menu_choose;
        g_use_step = 0;
        g_script_wait = 0;
        return;
    }
    none = list_move(&g_list_place, 0x8000);
    item_line_draw(g_list_place, 0x8000);
    if (none) {
        text_draw(TEXT(0x418), 3, 16, 0, 0);
        g_use_step = 2;
        g_script_wait = 0;
    }
    text_flush();
    held = (g_pad.held & 0xf000) | (g_pad.stick_held & 0xf000);
    if (none == 0 && held == 0 && (g_pad.pressed & (g_button_bag | g_state.buttons[0]))) {
        g_scene_fade = 0;
        none = g_list_place & 0xff;
        if (none == 10) {
            g_chosen_other = 0;
        } else {
            none += g_list_place >> 8;
            g_chosen_other = g_bag[none].id;
        }
        g_use_step = 1;
        g_script_wait = 0;
    }
}

void bag_show_name(void) {
    Item *item = bag_item(g_bag_place);
    u16 x;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = item_name_draw(item, 3, 18, 0);
    text_draw(TEXT(0x3fc), x, 18, 0, 0);
    text_flush();
}

/* Gives the item to a person who stands in front of the player. */
void crystal_give(void) {
    Item *item = bag_item(g_bag_place);
    Actor *actor = &g_actors[1];
    u16 n;
    Item *to;
    do {
        n = actor_kind(actor);
        if (n >= 50 && n != 52 && actor_sees_near(g_actors, actor, 0x80000, 0x1800)) {
            to = &actor_info(actor)->item;
            for (n = 0; n < sizeof(Item); n++) {
                ((u8 *)to)[n] = ((u8 *)item)[n];
            }
            actor->flags |= 0x400;
            bag_item_remove();
            status_draw();
            g_use_step = 1;
            g_use_wait = 1;
            return;
        }
    } while (++actor < &g_actors[15]);
    item_message(0x55c);
    g_use_step = 0;
    g_use_wait = 100;
}

/* ---- a chest ---- */

Item *chest_item(u16 place) {
    if ((place & 0xff) < 10) {
        return &CHEST[(place & 0xff) + (place >> 8)];
    }
    return 0;
}

s32 chest_can_choose(u16 place) {
    Item *item;
    u16 up = place >> 8;
    u16 line = place & 0xff;
    up += line;
    if (up < g_chest_size) {
        return 1;
    }
    item = chest_item(place);
    if (item == 0 || (item && item->id == 0)) {
        return 0;
    }
    return 1;
}

/* Like list_move. */
void chest_move(u16 *place) {
    u16 line = *place & 0xff;
    u16 up = *place >> 8;
    u16 n, base;
    if (g_pad.pressed == 0x8000 || g_pad.stick_pressed == 0x8000) {
        if (up) {
            sound_play(0xaa09, 0, 0);
            g_scene_fade = 0;
            up -= 10;
            line = 0;
            g_about_page = 0;
        }
    } else if (g_pad.pressed == 0x2000 || g_pad.stick_pressed == 0x2000) {
        if (up < g_chest_size - 10) {
            sound_play(0xaa09, 0, 0);
            g_scene_fade = 0;
            up += 10;
            line = 0;
            g_about_page = 0;
        }
    }
    n = 0;
    if ((g_pad.held & 0x5000) || (g_pad.stick_held & 0x5000)) {
        g_about_page = 0;
        if (g_scene_fade & 0x7f) {
            g_scene_fade--;
        } else {
            if ((g_pad.held & 0x1000) || (g_pad.stick_held & 0x1000)) {
                for (n = 0; n < 10; n++) {
                    if (line == 0) {
                        line = 9;
                    } else {
                        line--;
                    }
                    if (chest_can_choose(line + (up << 8))) {
                        break;
                    }
                }
            } else if ((g_pad.held & 0x4000) || (g_pad.stick_held & 0x4000)) {
                for (n = 0; n < 10; n++) {
                    if (line == 9) {
                        line = 0;
                    } else {
                        line++;
                    }
                    if (chest_can_choose(line + (up << 8))) {
                        break;
                    }
                }
            }
            if (!(g_scene_fade & 0x80)) {
                if (n < 10) {
                    sound_play(0xaa09, 0, 0);
                }
                g_scene_fade = 0x82;
            }
        }
    } else {
        base = up << 8;
        g_scene_fade = 0;
        if (chest_can_choose(line + base) == 0) {
            for (; n < 10; n++) {
                if (chest_can_choose(n + base)) {
                    line = n;
                    break;
                }
            }
        }
    }
    *place = line | (up << 8);
    item_list_draw(*place, 0x80000000, CHEST, 0);
}

/* ---- the script ---- */

void op_jump(void) {
    g_script = (Cmd *)g_script->arg;
}

/* Calls the function that a variable selects, if there is one. The number of functions stands before them. */
void op_call_table(void) {
    u8 *index = (u8 *)g_script->arg;
    u32 count;
    g_script++;
    count = g_script->op;
    g_script++;
    if (*index < count) {
        ((void (*)(void))g_script[*index].arg)();
    }
    g_script = (Cmd *)((u8 *)g_script + count * sizeof(Cmd));
}

void op_end(void) {
    g_task = 0;
    g_script = 0;
    g_script_wait = 1;
    g_script_yield = 1;
}

/* From now on this runs every frame, until something clears g_script_wait. */
void op_wait_task(void) {
    g_task = (void (*)(void))g_script->arg;
    g_script++;
    g_script_wait = 1;
    g_script_yield = 1;
}

void op_jump_table(void) {
    u8 *index = (u8 *)g_script->arg;
    g_script++;
    g_script += *index;
}

void op_call(void) {
    void (*func)(void) = (void (*)(void))g_script->arg;
    g_script++;
    func();
}

void script_run(void) {
    if (!g_script_wait) {
        while (!g_script_yield) {
            g_script_ops[g_script->op]();
        }
        g_script_yield = 0;
    }
}

/* ---- the bag ---- */

/* Takes everything away; what is on the shelf only at the very beginning. */
void bag_clear(void) {
    u16 n;
    for (n = 0; n < sizeof(Item) * 20; n++) {
        ((u8 *)g_bag)[n] = 0;
    }
    for (n = 0; n < sizeof(Item); n++) {
        ((u8 *)&g_bag[20])[n] = 0;
    }
    if (g_progress.tries == 0) {
        for (n = 0; n < sizeof(Item) * 20; n++) {
            ((u8 *)g_state.shelf)[n] = 0;
        }
    }
    g_bag_place = 0;
    g_chest_place = 0;
}

/* Takes the item that is pointed at out of the list. */
void items_remove(Item *items, s32 count, u16 *place) {
    u16 at = (*place & 0xff) + (*place >> 8);
    Item *item = items + at;
    Item *first = item;
    u16 n;
    while (item != items + (count - 1)) {
        for (n = 0; n < sizeof(Item); n++) {
            ((u8 *)item)[n] = ((u8 *)(item + 1))[n];
        }
        item++;
    }
    for (n = 0; n < sizeof(Item); n++) {
        ((u8 *)item)[n] = 0;
    }
    if (first->id == 0) {
        if (at == 0) {
            n = 0xffff;
        } else {
            n = at - 1;
        }
    } else {
        n = at;
    }
    if (n == 0xffff) {
        *place = 0;
    } else if (n < 10) {
        *place = n;
    } else {
        *place = n % 10 | n / 10 * 0xa00;
    }
}

void bag_item_remove(void) {
    items_remove(g_bag, 20, &g_bag_place);
}

/* How many parasites this one is made of, less one. */
u16 parasite_is_mixed(Item *parasite) {
    u16 count = 0;
    s32 bit = 1;
    while (bit) {
        if (bit != 0x100000 && (parasite->kinds & bit)) {
            count++;
        }
        bit <<= 1;
    }
    if (count == 0) {
        return 0;
    }
    return count - 1;
}

/* Points at the other item now; 1 = the first one is gone. */
void bag_place_after(s32 removed) {
    u16 at;
    if ((g_list_place & 0xff) >= 10) {
        g_bag_place = g_list_place;
        return;
    }
    at = (g_list_place & 0xff) + (g_list_place >> 8);
    if ((u16)((g_bag_place & 0xff) + (g_bag_place >> 8)) >= at) {
        g_bag_place = g_list_place;
        return;
    }
    if (removed) {
        at--;
    }
    if (at < 10) {
        g_bag_place = at;
    } else {
        g_bag_place = (at - 10) | 0xa00;
    }
}

void item_identify(Item *item) {
    sound_play(0xaa0e, 0, 0);
    item->flags |= 0x8000;
    g_about_page = 0;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    bag_draw(g_bag_place, 0);
    item_about_draw(item, 0x8001);
    text_flush();
    g_use_wait = 100;
}

/* How much something has gone up; 999 = all. */
void text_amount(s32 amount, u16 x, u16 y) {
    if (amount == 999) {
        text_draw(TEXT(0x2c), x, y, 0, 0);
    } else {
        text_set_number(amount);
        x = text_draw(g_number_text, x, y, 0, 0);
        text_draw(TEXT(0x26), x, y, 0, 0);
    }
}

void bag_script_start(void) {
    g_script = g_bag_script;
    g_script_wait = 0;
    g_held_way = 0;
    if (!(g_game_flags & 0x200000)) {
        g_bag_place = 0;
    }
    *(s32 *)&g_list_place = 0;
    *(s32 *)&g_scene_fade = 0;
}

void bag_screen_open(void) {
    sound_play(0xaa08, 0, 0);
    cd_volume_low();
    text_init();
    text_set_font(0);
    layers_set_position(1, 0, 0);
    layers_set_position(2, 16, 0);
    layers_nothing_b(1, 0);
    layers_nothing_c(0, 0, 0);
    layers_darken_shown(2, 12);
    layers_darken_on(2);
    layers_set_priority(1, 7);
    layers_set_priority(2, 6);
    vram_copy(0x25e08000, (void *)0x801ad800, 0x1800);
    vram_copy(0x25e0a000, (void *)0x801af000, 0x1200);
    vram_copy_part(0x25e48000, 0, 64, 64, 0x2500);
    vram_copy_part(0x25e48084, (void *)0x801b0200, 44, 28, 0x400);
    layers_set_y(2, 8);
    colors_load(16, (void *)0x801ad4c0, 16, 1);
    colors_load(32, (void *)0x801ad500, 16, 1);
    colors_load(48, (void *)0x801ad4e0, 4, 1);
    colors_load(64, (void *)0x801ad4e8, 4, 1);
    colors_load(80, (void *)0x801ad4f0, 4, 1);
    colors_load(96, (void *)0x801ad4f8, 4, 1);
    colors_load(0, (void *)0x801ad4e0, 16, 1);
    if (g_region & 0xff) {
        label_draw(g_label_floor, 3, 1, 8, 2);
        number_draw((u16)(g_region & 0xff), 11, 1, 0);
    }
    label_draw(g_label_level, 3, 3, 10, 2);
    label_draw(g_label_experience, 3, 5, 3, 1);
    label_draw(g_label_hp, 5, 7, 2, 1);
    label_draw(g_label_vt, 5, 8, 2, 1);
    label_draw(g_label_attack, 5, 9, 3, 1);
    label_draw(g_label_defence, 5, 10, 3, 1);
    label_draw(g_label_slashes, 12, 7, 1, 4);
    label_draw(g_label_bag, 27, 1, 8, 2);
    status_draw();
    g_game_flags |= 0x20;
    layers_show(3);
}

void bag_screen_close(void) {
    cd_volume_normal();
    layers_darken_off(2);
    layers_set_y(2, 0);
    stage_layers_only();
    g_game_flags &= ~0x20;
    g_progress.events |= 1;
}

void bag_screen_hide(void) {
    layers_hide(3);
    g_task = item_use_nothing;
    g_script_yield = 1;
}

void bag_choose_start(void) {
    g_about_page = 0;
}

void bag_choose(void) {
    u16 at;
    if (g_pad.pressed & g_button_cancel) {
        sound_play(0xaa06, 0, 0);
        g_use_step = 0;
        g_script_wait = 0;
        return;
    }
    status_draw();
    list_move(&g_bag_place, 0);
    item_line_draw(g_bag_place, 0);
    text_flush();
    if (g_pad.pressed & g_button_sort) {
        bag_sort();
        g_use_step = 2;
        g_script_wait = 0;
        return;
    }
    if (g_pad.pressed & (g_button_bag | g_state.buttons[0])) {
        at = g_bag_place & 0xff;
        if (at != 10) {
            sound_play(0xaa05, 0, 0);
            g_scene_fade = 0;
            g_about_page = 0;
            g_choice = 0;
            at += g_bag_place >> 8;
            g_chosen_id = g_bag[at].id;
            g_use_step = 1;
            g_script_wait = 0;
        }
    }
}

/* Use, throw or put down? 3 = back. */
void item_menu_choose(void) {
    if (g_pad.pressed & g_button_cancel) {
        sound_play(0xaa06, 0, 0);
        g_choice = 3;
        g_script_wait = 0;
        return;
    }
    if ((g_pad.pressed & 0x1000) || (g_pad.stick_pressed & 0x1000)) {
        sound_play(0xaa09, 0, 0);
        if (g_choice) {
            g_choice--;
        } else {
            g_choice = 2;
        }
    } else if ((g_pad.pressed & 0x4000) || (g_pad.stick_pressed & 0x4000)) {
        sound_play(0xaa09, 0, 0);
        if (g_choice < 2) {
            g_choice++;
        } else {
            g_choice = 0;
        }
    }
    if (!(u16)((g_pad.held & 0xf000) | (g_pad.stick_held & 0xf000)) && (g_pad.pressed & (g_button_bag | g_state.buttons[0]))) {
        g_script_wait = 0;
        return;
    }
    item_menu_draw(g_choice);
    text_flush();
}

/* Throws it (1) or puts it down (2), if it lets the player. */
void item_let_go(void) {
    Item *item;
    Actor *actor;
    g_use_step = 0;
    g_use_choice = 0;
    item = bag_item(g_bag_place);
    if (item->flags & 1) {
        if (item->id == 0x310 || item->id == 0x40c) {
            g_use_step = 1;
            return;
        }
        if (item->brand == 11) {
            g_use_step = 2;
            return;
        }
        if (item->id == 0x119 && item->bonus) {
            g_use_choice = 1;
        } else if (item->id == 0x11a) {
            g_use_choice = 2;
            return;
        } else if (item->id == 0x30f && item->bonus) {
            g_use_choice = 3;
        } else if (item->id == 0x312) {
            g_use_choice = 4;
            return;
        } else if (item->id == 0x40d) {
            g_use_choice = 5;
            return;
        }
    }
    actor = item_put_down(item_fly_start, g_bag_place);
    if (actor) {
        actor->wait = 1;
        actor->push = g_choice - 1;
        if (actor->push == 0 && (item->id & 0xff00) == BONE) {
   ActorInfo *info = actor_info(actor);
            info->item.bonus = 1;
            item->bonus--;
            if (item->bonus == 0) {
                bag_item_remove();
            }
        } else {
            bag_item_remove();
        }
        status_draw();
        return;
    }
    g_use_step = 3;
}

/* Which part of the script is for this kind of item. */
void item_kind_step(void) {
    switch (g_chosen_id & 0xff00) {
    case SWORD:
    case RIFLE:
    case COAT:
    case WING:
        g_use_step = 0;
        break;
    case HEART:
    case FLESH:
        g_use_step = 1;
        break;
    case BOX:
        g_use_step = 2;
        break;
    case FLUID:
        g_use_step = 3;
        break;
    case BRAND:
        sound_play(0xaa05, 0, 0);
        g_scene_fade = 0;
        list_first(&g_list_place, 0x4000);
        g_use_step = 4;
        break;
    case TORTURER:
        g_use_step = 5;
        break;
    case TRAP:
        g_use_step = 6;
        break;
    case BONE:
        g_use_step = 7;
        break;
    case PARASITE:
        sound_play(0xaa05, 0, 0);
        g_scene_fade = 0;
        list_first(&g_list_place, 0x8000);
        g_use_step = 8;
        break;
    case 0xe00:
        g_use_step = 9;
        break;
    }
}

/* Leaves a text on the screen for a while or until a button is pressed. */
void text_wait(void) {
    g_use_wait--;
    if (g_pad.pressed) {
        g_use_wait = 0;
    }
    if (g_use_wait == 0) {
        g_script_wait = 0;
    }
}

/* Takes off everything that is worn. */
void wear_take_all_off(void) {
    Item *item;
    sound_play(0xaa0a, 0, 0);
    item = g_bag;
    do {
        if (item->flags & 1) {
            item->flags &= ~1;
        }
    } while (++item < &g_bag[20]);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    bag_draw(g_bag_place, 0);
    text_draw(TEXT(0x3d0), 3, 18, 0, 0);
    status_draw();
    text_flush();
    g_use_wait = 100;
}

/* Takes nearly all health. */
void parasite_take_health(void) {
    u16 x;
    sound_play(0xaa2a, 0, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(4), 3, 18, 0, 0);
    text_draw(TEXT(0x34), x, 18, 0, 0);
    heal(g_actors, -0x8000);
    text_flush();
    status_draw();
    g_use_wait = 100;
}

void parasite_stomach_ache(void) {
    if (status_add(g_actors, 0x10000000) & 0x10000000) {
        screen_clear(1, 12, 23, 26);
        text_set_font(62);
        text_draw(TEXT(0x2e0), 3, 18, 0, 0);
        text_flush();
        g_use_wait = 100;
    } else {
        g_use_wait = 1;
    }
}

void bag_identify_chosen(void) {
    item_identify(bag_item(g_bag_place));
}

/* ---- the menu for a chest ---- */

/* What to take out? */
void chest_choose(void) {
    u16 line, up;
    Item *item;
    if (g_pad.pressed & g_button_cancel) {
        sound_play(0xaa06, 0, 0);
        g_use_step = 0;
        g_script_wait = 0;
        return;
    }
    status_draw();
    chest_move(&g_chest_place);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    if ((g_chest_place & 0xff) != 0xff) {
        line = g_chest_place & 0xff;
        up = g_chest_place >> 8;
        line += up;
        item = &CHEST[line];
        if (item->id) {
            item_about_draw(item, 0);
            if (g_pad.pressed & g_button_sort) {
                items_sort(CHEST, g_chest_size, &g_chest_place);
                g_use_step = 2;
                g_script_wait = 0;
            } else if ((g_pad.pressed & (g_button_bag | g_state.buttons[0])) && item->id) {
                sound_play(0xaa05, 0, 0);
                g_scene_fade = 0;
                g_about_page = 0;
                g_choice = 0;
                g_chosen_id = item->id;
                g_use_step = 1;
                g_script_wait = 0;
            }
        }
    }
    text_flush();
}

/* Takes it out, if there is space in the bag. */
void chest_take(void) {
    u16 line = g_chest_place & 0xff;
    u16 up = g_chest_place >> 8;
    Item *item;
    line += up;
    item = &CHEST[line];
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    if (bag_add(item)) {
        text_draw(TEXT(0x3a2e), 3, 18, 0, 0);
        item_name_draw(item, 3, 20, 0);
        text_draw(TEXT(0x3a32), 3, 22, 0, 0);
        items_remove(CHEST, g_chest_size, &g_chest_place);
    } else {
        text_draw(TEXT(0x3a1a), 3, 18, 0, 0);
        text_draw(TEXT(0x3a26), 3, 20, 0, 0);
    }
    text_flush();
    g_use_wait = 100;
}

void chest_open(void) {
    g_script = g_chest_script;
    g_script_wait = 0;
    if (!(g_game_flags & 0x200000)) {
        g_chest_place = 0;
    }
    *(s32 *)&g_list_place = 0;
    *(s32 *)&g_scene_fade = 0;
}
