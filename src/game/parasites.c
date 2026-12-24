#include "bag.h"

/* Parasites: what they do to other items and to the player when they are put on them. The first functions are about bones. g_list_place = where the other item is. */

extern __declspec(data) u8 g_parasite;                  /* the one that lives on the player */
extern __declspec(data) s32 g_parasite_powers[8];              /* its powers: the same as in an item from 0x08 on */
extern __declspec(data) s32 g_parasite_kinds;
extern __declspec(data) u16 g_parasite_hp, g_parasite_vt;
extern __declspec(data) u8 g_parasite_attack, g_parasite_defence, g_parasite_critical;
extern __declspec(data) s32 g_powers_before[8];            /* 0x800ff0c4: the powers that have been replaced */
extern __declspec(data) void (*g_bone_effects[])(Item *item);   /* 0x800f39d4 */
extern u16 g_parasite_before;
extern s32 states_change(u32 states, s32 all, s32 how);
extern u16 parasite_takes(Item *parasite, Item *item);
extern void item_line_draw(u16 place, u16 how);
extern void bag_place_after(s32 removed);
extern void bone_strike(Actor *item, Actor *user);
extern __declspec(data) Actor g_actors[];

void bone_use_chosen(Actor *item) {
    bone_strike(item, g_actors);
}

void bone_effect(void) {
    Item *item = bag_item(g_bag_place);
    g_bone_effects[(u16)((item->id & 0xff) - 1)](item);
}

void bone_count_down(void) {
    Item *item = bag_item(g_bag_place);
    item->bonus--;
    if (item->bonus == 0) {
        bag_item_remove();
    }
}

/* Does the parasite go on what has been chosen? g_use_choice: 0 = no; 1 = on an item; 2 = 0xd14; 3 = to look at it. */
void parasite_try(void) {
    Item *parasite = bag_item(g_bag_place);
    Item *item = bag_item(g_list_place);
    g_use_changed = 1;
    if (parasite_takes(parasite, item)) {
        if (item) {
            if ((item->id & 0xff00) != PARASITE) {
                if (!(parasite->flags & 0x8000)) {
                    g_use_changed = 0;
                }
            } else {
                parasite->flags |= 0x8000;
                item->flags |= 0x8000;
            }
        } else if (!(parasite->flags & 0x8000)) {
            g_use_changed = 0;
        }
        switch (parasite->id) {
        case 0xd14:
            g_use_choice = 2;
            break;
        case 0xd12:
            if (item->id == 0xd15) {
                g_use_choice = 1;
            } else {
                g_use_choice = 3;
            }
            break;
        default:
            g_use_choice = 1;
            break;
        }
    } else {
        g_use_choice = 0;
    }
}

/* What happens to which kind of item. */
void parasite_step(void) {
    Item *parasite = bag_item(g_bag_place);
    Item *item = bag_item(g_list_place);
    if (g_chosen_other == 0) {
        g_effect_step = 0;
        return;
    }
    if ((item->id & 0xff00) == PARASITE) {
        switch (item->id) {
        case 0xd14:
            g_effect_step = 1;
            break;
        case 0xd17:
            g_effect_step = 2;
            break;
        case 0xd16:
            if (parasite->id == 0xd17) {
                g_effect_step = 3;
            } else {
                g_effect_step = 5;
            }
            break;
        case 0xd12:
            if (parasite->id == 0xd15) {
                g_effect_step = 5;
            } else {
                g_effect_step = 4;
            }
            break;
        default:
            g_effect_step = 5;
            break;
        }
    } else if ((item->id & 0xff00) == BOX) {
        if (parasite->id == 0xd13) {
            g_effect_step = 7;
        } else {
            g_effect_step = 8;
        }
    } else {
        g_effect_step = 8;
    }
}

/* Puts it to a collecting one; with more than ten, they all become one. */
void parasite_collect(void) {
    Item *parasite = bag_item(g_bag_place);
    Item *item = bag_item(g_list_place);
    u16 x;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = item_name_draw(item, 3, 16, 0);
    text_draw(TEXT(0x280), x, 16, 0, 0);
    if (item->id == 0xd14) {
        item->bonus += parasite->bonus;
    } else {
        item->bonus = parasite->bonus + 1;
        item->id = parasite->id;
        item->parasite = parasite->parasite;
        item->kinds = parasite->kinds;
        item->hp_more = parasite->hp_more;
        item->vt_more = parasite->vt_more;
        item->attack_more = parasite->attack_more;
        item->defence_more = parasite->defence_more;
        item->critical_more = parasite->critical_more;
    }
    if (item->bonus > 10) {
        item_make(parasite, 0xd07);
        item_make(item, 0xd08);
        item->parasite = parasite->id;
        item->id = parasite->id;
        item->kinds |= parasite->kinds;
        item->hp_more += parasite->hp_more;
        item->vt_more += parasite->vt_more;
        item->attack_more += (u8)(parasite->attack_more + 3);
        item->defence_more += (u8)(parasite->defence_more + 3);
        item->critical_more += parasite->critical_more;
        item->flags |= 0x8000;
        text_draw(TEXT(0x434), 3, 18, 0, 0);
    } else {
        text_set_number((u16)item->bonus);
        text_draw(TEXT(0x424), 3, 18, 0, 0);
    }
    text_flush();
    sound_play(0x111, 0, 0);
}

/* Makes the other item known. */
void parasite_identify(void) {
    Item *item = bag_item(g_list_place);
    item->flags |= 0x8000;
    bag_draw(g_list_place, 0x8000);
    item_line_draw(g_list_place, 0xd12);
    text_flush();
    sound_play(0xaa0e, 0, 0);
}

/* It lives on the player from now on, and ends the states that it protects from. */
void parasite_use_player(void) {
    Item *parasite;
    u16 n;
    sound_play(0xaa13, 0, 0);
    parasite = bag_item(g_bag_place);
    if (g_parasite) {
        g_parasite_before = g_parasite;
        for (n = 0; n < 8; n++) {
            g_powers_before[n] = g_parasite_powers[n];
        }
        g_use_choice = 0;
    } else {
        g_use_choice = 1;
    }
    if (parasite->parasite) {
        g_parasite = parasite->parasite;
    } else {
        g_parasite = parasite->id;
    }
    g_parasite_kinds = parasite->kinds;
    g_parasite_hp = parasite->hp_more;
    g_parasite_vt = parasite->vt_more;
    g_parasite_attack = parasite->attack_more;
    g_parasite_defence = parasite->defence_more;
    g_parasite_critical = parasite->critical_more;
    if (g_parasite_kinds & 0x200) {
        states_change(0x1000000, 0, 1);
    }
    if (g_parasite_kinds & 0x400) {
        states_change(0x2000000, 0, 1);
    }
    if (g_parasite_kinds & 0x800) {
        states_change(0x4000000, 0, 1);
    }
    if (g_parasite_kinds & 0x1000) {
        states_change(0x8000000, 0, 1);
    }
    if (g_parasite_kinds & 0x2000) {
        states_change(0x10000000, 0, 1);
    }
    if (g_parasite_kinds & 0x4000) {
        states_change(0x20000000, 0, 1);
    }
    if (g_parasite_kinds & 0x8000) {
        states_change(0x40000000, 0, 1);
    }
}

void parasite_identify_itself(void) {
    Item *item = bag_item(g_bag_place);
    item->flags |= 0x8000;
    bag_draw(g_bag_place, 0x8000);
    item_line_draw(g_bag_place, 0xd12);
    text_flush();
    sound_play(0xaa0e, 0, 0);
}

/* Says what is in a box, and whether it is trapped. */
void parasite_look_into(void) {
    Item *item;
    u16 x;
    bag_item(g_bag_place);
    item = bag_item(g_list_place);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    item_name_draw(item, 4, 14, 0x1000);
    x = text_draw(TEXT(0x47c), 3, 18, 0, 0);
    text_draw(item_text((u16)item->bonus), x, 18, 0, 0);
    switch (item->id & 0xff) {
    case 19:
        text_draw(TEXT(0x4ba), 3, 20, 0, 0);
        break;
    case 20:
        text_draw(TEXT(0x4d2), 3, 20, 0, 0);
        break;
    default:
        if (item->trapped) {
            text_draw(TEXT(0x492), 3, 20, 0, 0);
        }
        break;
    }
    text_flush();
    sound_play(0xaa0e, 0, 0);
}

/* Takes the trap out. */
void parasite_make_safe(void) {
    Item *item = bag_item(g_list_place);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x484), 3, 18, 0, 0);
    item->trapped = 0;
    text_flush();
    sound_play(0xaa0e, 0, 0);
}

/* One more for the collecting one. */
void parasite_collect_into(void) {
    Item *parasite = bag_item(g_bag_place);
    Item *item = bag_item(g_list_place);
    u16 x;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = item_name_draw(parasite, 3, 16, 0);
    text_draw(TEXT(0x280), x, 16, 0, 0);
    if (parasite->id == 0xd14) {
        item->bonus += parasite->bonus;
    } else {
        item->bonus++;
    }
    if (item->bonus > 10) {
        item_make(parasite, 0xd07);
        item_make(item, 0xd08);
        item->parasite = parasite->id;
        item->id = parasite->id;
        item->kinds |= parasite->kinds;
        item->hp_more += parasite->hp_more;
        item->vt_more += parasite->vt_more;
        item->attack_more += (u8)(parasite->attack_more + 3);
        item->defence_more += (u8)(parasite->defence_more + 3);
        item->critical_more += parasite->critical_more;
        item->flags |= 0x8000;
        text_draw(TEXT(0x434), 3, 18, 0, 0);
    } else {
        text_set_number((u16)item->bonus);
        text_draw(TEXT(0x424), 3, 18, 0, 0);
    }
    text_flush();
    sound_play(0x111, 0, 0);
}

/* The two change places, and the one that was closed becomes what it is. */
void parasite_exchange(void) {
    Item *parasite = bag_item(g_bag_place);
    Item *item = bag_item(g_list_place);
    u16 id;
    s32 kinds;
    u16 worked;
    id = item->id;
    worked = item->parasite;
    kinds = item->kinds;
    if (parasite->real_id) {
        item->id = parasite->real_id | PARASITE;
    } else {
        item_make(item, random_range(2, 17) | PARASITE);
    }
    item->parasite = parasite->parasite;
    item->flags = parasite->flags;
    item->flags |= 0x8000;
    item->kinds = parasite->kinds;
    item->hp_more = parasite->hp_more;
    item->vt_more = parasite->vt_more;
    item->attack_more = parasite->attack_more;
    item->defence_more = parasite->defence_more;
    item->critical_more = parasite->critical_more;
    parasite->parasite = worked;
    parasite->kinds = kinds;
    parasite->id = id;
    bag_draw(g_list_place, 0x8000);
    item_message(0x44a);
    sound_play(0xaa14, 0, 0);
}

void parasite_reveal(void) {
    Item *item = bag_item(g_list_place);
    if (item->real_id) {
        item->id = item->real_id | PARASITE;
    } else {
        item_make(item, random_range(2, 17) | PARASITE);
    }
    item->flags |= 0x8000;
    bag_draw(g_list_place, 0x8000);
    item_message(0x44a);
    sound_play(0xaa14, 0, 0);
}

/* Adds the powers of one to another. */
void parasite_add(void) {
    Item *parasite, *item;
    u16 n;
    sound_play(0xaa13, 0, 0);
    parasite = bag_item(g_bag_place);
    item = bag_item(g_list_place);
    if (item->parasite) {
        g_parasite_before = item->parasite;
        for (n = 0; n < 8; n++) {
            g_powers_before[n] = item->powers[n];
        }
        g_use_choice = 0;
    } else {
        g_use_choice = 1;
    }
    if (parasite->parasite || item->parasite == 0) {
        item->parasite = parasite->id;
        if ((parasite->id & 0xff) != 21) {
            item->id = parasite->id;
        }
    } else {
        item->parasite = item->id;
    }
    item->kinds |= parasite->kinds;
    item->hp_more += parasite->hp_more;
    if (item->hp_more > 999) {
        item->hp_more = 999;
    }
    item->vt_more += parasite->vt_more;
    if (item->vt_more > 999) {
        item->vt_more = 999;
    }
    item->attack_more += parasite->attack_more;
    if (item->attack_more > 99) {
        item->attack_more = 99;
    }
    item->defence_more += parasite->defence_more;
    if (item->defence_more > 99) {
        item->defence_more = 99;
    }
    item->critical_more += parasite->critical_more;
    if (item->critical_more > 99) {
        item->critical_more = 99;
    }
}

/* The item takes the powers of the parasite in place of its own. */
void parasite_use_item(void) {
    Item *parasite, *item;
    u16 n;
    sound_play(0xaa13, 0, 0);
    parasite = bag_item(g_bag_place);
    item = bag_item(g_list_place);
    if (item->parasite) {
        for (n = 0; n < 8; n++) {
            g_powers_before[n] = item->powers[n];
        }
        g_use_choice = 0;
    } else {
        g_use_choice = 1;
    }
    if (parasite->parasite) {
        item->parasite = parasite->parasite;
    } else {
        item->parasite = parasite->id;
    }
    item->kinds = parasite->kinds;
    item->hp_more = parasite->hp_more;
    item->vt_more = parasite->vt_more;
    item->attack_more = parasite->attack_more;
    item->defence_more = parasite->defence_more;
    item->critical_more = parasite->critical_more;
}

/* The parasite keeps the powers that have been replaced. */
void parasite_keep_old(void) {
    Item *parasite = bag_item(g_bag_place);
    u16 n;
    for (n = 0; n < 8; n++) {
        parasite->powers[n] = g_powers_before[n];
    }
    parasite->brand = 0;
    parasite->id = 0xd17;
    parasite->real_id = parasite->parasite;
    item_message(0x40a);
    bag_place_after(0);
}

void parasite_used_up(void) {
    bag_item_remove();
    bag_place_after(1);
}
