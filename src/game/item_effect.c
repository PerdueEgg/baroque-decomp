#include "bag.h"

/* What the injected fluids do. */

extern __declspec(data) Actor g_actors[];
extern __declspec(data) u16 g_base_attack, g_base_defence;     /* what attack and defence go back to */
extern __declspec(data) s32 g_game_flags;
extern s16 g_states_all;
extern s32 g_states_ending;                                  /* which of the player's states end now */
extern u8 g_number_text[4];
extern void use_effect_start(u16 a0);
extern void level_up(void);
extern void fire_breath_start(void);
extern Item *bag_find(u16 id, s32 worn);                /* 0x800e80a0 */
extern void item_about_draw(Item *item, s32 how);
s16 sword_mend(Item *item);
s16 coat_mend(Item *item);
void sword_mend_show(Item *item, s32 sound);
void coat_mend_show(Item *item);

void fluid_evolve(void) {
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    if (g_level < 99) {
        g_experience = g_next_level;
        level_up();
        text_draw(TEXT(0x2f2), 3, 18, 0, 0);
    } else {
        sound_play(0xaa11, 0, 0);
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
    }
    status_draw();
    text_flush();
    bag_item_remove();
    if (g_brand == 19) {
        fire_breath_start();
        g_use_step = 8;
    } else {
        g_use_step = 0;
    }
    use_effect_start(3);
}

void fluid_armour(Item *item) {
    coat_mend_show(item);
    bag_item_remove();
    g_use_step = 0;
    use_effect_start(3);
    g_use_wait = 100;
}

void fluid_attack(Item *item) {
    sword_mend_show(item, 0xaa0d);
    bag_item_remove();
    g_use_step = 0;
    use_effect_start(3);
    g_use_wait = 100;
}

/* For a sword or coat that is worn; useless without one. */
void fluid_both(void) {
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    if (g_coat || (g_weapon && g_weapon != 0x201)) {
        g_use_step = 1;
        g_use_wait = 1;
    } else {
        sound_play(0x121, 0, 0);
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
        text_flush();
        bag_item_remove();
        g_use_step = 0;
        g_use_wait = 100;
    }
    use_effect_start(3);
}

/* Fills up health and vitality. */
void fluid_nourishing(Item *item) {
    u16 x;
    sound_play(0xaa11, 0, 0);
    item_info(item->id);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    player_values_update();
    x = text_draw(TEXT(4), 3, 16, 0, 0);
    text_draw(TEXT(0x2c), x, 16, 0, 0);
    heal(g_actors, (s16)(u16)(g_hp_max - g_hp));
    x = text_draw(TEXT(8), 3, 18, 0, 0);
    text_draw(TEXT(0x2c), x, 18, 0, 0);
    vt_change((u16)(g_vt_max - g_vt));
    g_states_ending = g_player.flags & EXHAUSTED;
    if (g_states_ending) {
        g_states_all = 0;
        g_use_step = 7;
    } else {
        g_use_step = 0;
    }
    status_draw();
    text_flush();
    bag_item_remove();
    g_use_wait = 100;
}

void fluid_use(void) {
    Item *item;
    g_use_changed = 0;
    item = bag_item(g_bag_place);
    if (item->flags & 0x8000) {
        g_use_changed = 1;
    }
    g_use_choice = (item->id & 0xff) - 1;
}

/* Mends the sword that is worn, and shows how good it is now. 0x1313 = two swords. */
void sword_mend_show(Item *item, s32 sound) {
    ItemInfo *info;
    s16 change;
    u16 x, y, n;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    change = sword_mend(item);
    if (change == 0) {
        sound_play(0x121, 0, 0);
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
    } else {
        if (g_weapon == 0x1313) {
            item = bag_find(0x113, 1);
            info = item_info(0x113);
            item_name_draw(item, 3, 16, 0x1000);
            y = 18;
            n = item->bonus;
            item = g_bag;
            do {
                if (item->id == 0x113 && (item->flags & 1) && ((s16)n >= 0 || !(item->flags & 0x2000))) {
                    x = text_draw(TEXT(0x12), 3, y, 0, 0);
                    text_set_number(info->values[2]);
                    x = text_draw(g_number_text, x, y, 0, 0);
                    if (item->bonus >= 0) {
                        x = text_draw(TEXT(0x5c8), x, y, 0x1000, 0);
                        text_set_number((u16)item->bonus);
                    } else {
                        x = text_draw(TEXT(0x5ca), x, y, 0x1000, 0);
                        text_set_number((u16)-item->bonus);
                    }
                    text_draw(g_number_text, x, y, 0x1000, 0);
                    y += 2;
                }
            } while (++item < &g_bag[20]);
        } else {
            n = g_weapon | SWORD;
            item = bag_find(n, 1);
            info = item_info(n);
            item_name_draw(item, 3, 16, 0x1000);
            x = text_draw(TEXT(0x12), 3, 18, 0, 0);
            text_set_number(info->values[2]);
            x = text_draw(g_number_text, x, 18, 0, 0);
            if (item->bonus >= 0) {
                x = text_draw(TEXT(0x5c8), x, 18, 0x1000, 0);
                text_set_number((u16)item->bonus);
            } else {
                x = text_draw(TEXT(0x5ca), x, 18, 0x1000, 0);
                text_set_number((u16)-item->bonus);
            }
            text_draw(g_number_text, x, 18, 0x1000, 0);
            y = 20;
        }
        if (change > 0) {
            sound_play(sound, 0, 0);
            text_set_number((u16)change);
            x = text_draw(TEXT(0x52), 3, y, 0x1000, 0);
            text_draw(TEXT(0x3e), x, y, 0x1000, 0);
        } else {
            sound_play(0xaa10, 0, 0);
            text_set_number((u16)-change);
            x = text_draw(TEXT(0x52), 3, y, 0x1000, 0);
            text_draw(TEXT(0x42), x, y, 0x1000, 0);
        }
    }
    status_draw();
    text_flush();
}

/* Everything eaten or drunk also gives a little health (1) and vitality (2). */
void use_effect_start(u16 what) {
    if (what & 1) {
        heal(g_actors, 10);
    }
    if (what & 2) {
        vt_change(10);
    }
}

void coat_mend_show(Item *item) {
    ItemInfo *info;
    s16 change;
    u16 x, id;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    change = coat_mend(item);
    if (change == 0) {
        sound_play(0x121, 0, 0);
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
    } else {
        id = g_coat | COAT;
        item = bag_find(id, 1);
        info = item_info(id);
        item_name_draw(item, 3, 16, 0x1000);
        x = text_draw(TEXT(0x16), 3, 18, 0, 0);
        text_set_number(info->values[2]);
        x = text_draw(g_number_text, x, 18, 0, 0);
        if (item->bonus >= 0) {
            x = text_draw(TEXT(0x5c8), x, 18, 0x1000, 0);
            text_set_number((u16)item->bonus);
        } else {
            x = text_draw(TEXT(0x5ca), x, 18, 0x1000, 0);
            text_set_number((u16)-item->bonus);
        }
        text_draw(g_number_text, x, 18, 0x1000, 0);
        if (change > 0) {
            sound_play(0xaa0d, 0, 0);
            text_set_number((u16)change);
            x = text_draw(TEXT(0x52), 3, 20, 0x1000, 0);
            text_draw(TEXT(0x3e), x, 20, 0x1000, 0);
        } else {
            sound_play(0xaa10, 0, 0);
            text_set_number((u16)-change);
            x = text_draw(TEXT(0x52), 3, 20, 0x1000, 0);
            text_draw(TEXT(0x42), x, 20, 0x1000, 0);
        }
    }
    status_draw();
    text_flush();
}

/* Raises attack (1), defence (2) or both, and gives back what is missing of them. */
void fluid_raise(Item *item, u16 which) {
    ItemInfo *info = item_info(item->id);
    u16 x, y, attack, defence, more;
    player_values_update();
    y = 18;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    attack = defence = 0;
    if ((which & 1) && (g_player_attack != g_base_attack || g_base_attack < 99)) {
        x = text_draw(TEXT(0x12), 3, y, 0, 0);
        if (g_player_attack == g_base_attack) {
            attack = info->values[1];
            g_base_attack += attack;
            text_set_number(attack);
            text_draw(TEXT(0x2ea), x, y, 0, 0);
        } else {
            text_draw(TEXT(0x2c), x, y, 0, 0);
            attack = 999;
        }
        g_player_attack += 999;
        y += 2;
    }
    if ((which & 2) && (g_player_defence != g_base_defence || g_base_defence < 99)) {
        x = text_draw(TEXT(0x16), 3, y, 0, 0);
        if (g_player_defence == g_base_defence) {
            defence = info->values[1];
            g_base_defence += defence;
            text_set_number(defence);
            text_draw(TEXT(0x2ea), x, y, 0, 0);
        } else {
            text_draw(TEXT(0x2c), x, y, 0, 0);
            defence = 999;
        }
        g_player_defence += 999;
    }
    if (which & 4) {
        if (g_player_attack != g_base_attack) {
            g_player_attack = g_base_attack;
            x = text_draw(TEXT(0x12), 3, y, 0, 0);
            text_draw(TEXT(0x2c), x, y, 0, 0);
            y += 2;
            attack = 999;
        }
        if (g_player_defence != g_base_defence) {
            g_player_defence = g_base_defence;
            x = text_draw(TEXT(0x16), 3, y, 0, 0);
            text_draw(TEXT(0x2c), x, y, 0, 0);
            y += 2;
            defence = 999;
        }
        more = info->values[1];
        if (g_base_attack < 99) {
            g_base_attack += more;
            g_player_attack += more;
            x = text_draw(TEXT(0x12), 3, y, 0, 0);
            text_set_number(more);
            text_draw(TEXT(0x2ea), x, y, 0, 0);
            y += 2;
            attack = more;
        }
        if (g_base_defence < 99) {
            g_base_defence += more;
            g_player_defence += more;
            x = text_draw(TEXT(0x16), 3, y, 0, 0);
            text_set_number(more);
            text_draw(TEXT(0x2ea), x, y, 0, 0);
            defence = more;
        }
    }
    bag_item_remove();
    use_effect_start(3);
    g_use_wait = 100;
    if ((g_player.flags & STOMACH_ACHE) && g_base_attack <= g_player_attack && g_base_defence <= g_player_defence) {
        g_states_ending = 0x10000000;
        g_states_all = 0;
        g_use_step = 7;
    } else {
        g_use_step = 0;
    }
    if ((attack | defence) == 0 && g_use_step == 0) {
        sound_play(0x121, 0, 0);
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
    } else {
        sound_play(0xaa29, 0, 0);
    }
    status_draw();
    text_flush();
}

/* Ends states of the player. */
void fluid_cure(Item *item, s32 states, s16 all) {
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    states &= g_player.flags;
    if (states || (all && (g_game_flags & 4))) {
        g_use_step = 7;
        g_states_ending = states;
        g_states_all = all;
        g_use_wait = 1;
    } else {
        sound_play(0x121, 0, 0);
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
        g_use_step = 0;
        g_use_wait = 100;
    }
    status_draw();
    text_flush();
    bag_item_remove();
}

/* Gives bones more uses, one kind after the other. */
void fluid_iron_bones_step(void) {
    Item *item, *used;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    used = bag_item(g_bag_place);
    item = *(Item **)&g_list_place;
    while (item < &g_bag[20]) {
        if ((item->id & 0xff00) == BONE) {
            item_about_draw(item, 0x8000);
            if (item->bonus < 99) {
                sound_play(0xaa0f, 0, 0);
                item->bonus += used->bonus;
                if (item->bonus >= 100) {
                    used->bonus = item->bonus - 99;
                    item->bonus = 99;
                }
                text_set_number((u16)used->bonus);
                text_draw(TEXT(0x14c), 3, 16, 0x1000, 0);
            } else {
                text_draw(TEXT(0x2bc), 3, 18, 0, 0);
            }
            bag_draw(g_bag_place, 0);
            status_draw();
            text_flush();
            *(Item **)&g_list_place = item + 1;
            g_use_wait = 100;
            g_use_choice = 1;
            return;
        }
        item++;
    }
    bag_item_remove();
    g_use_wait = 1;
    g_use_choice = 0;
}

s16 sword_mend(Item *item) {
    s16 change;
    if (g_weapon == 0 || g_weapon == 0x201) {
        return 0;
    }
    change = item->bonus;
    if (g_weapon == 0x1313) {
        item = g_bag;
        do {
            if (item->id == 0x113 && (item->flags & 1) && (change >= 0 || !(item->flags & 0x2000))) {
                item->bonus += change;
                if (item->bonus > 99) {
                    item->bonus = 99;
                    change = 0;
                } else if (item->bonus < -99) {
                    item->bonus = -99;
                    change = 0;
                }
            }
        } while (++item < &g_bag[20]);
    } else {
        item = bag_find(g_weapon | SWORD, 1);
        if (change < 0 && (item->flags & 0x2000)) {
            return 0;
        }
        item->bonus += change;
        if (item->bonus > 99) {
            item->bonus = 99;
            change = 0;
        } else if (item->bonus < -99) {
            item->bonus = -99;
            change = 0;
        }
    }
    return change;
}

s16 coat_mend(Item *item) {
    s16 change;
    if (g_coat == 0) {
        return 0;
    }
    change = item->bonus;
    item = bag_find(g_coat | COAT, 1);
    if (change < 0 && (item->flags & 0x2000)) {
        return 0;
    }
    item->bonus += change;
    if (item->bonus > 99) {
        item->bonus = 99;
        change = 0;
    } else if (item->bonus < -99) {
        item->bonus = -99;
        change = 0;
    }
    return change;
}

void fluid_mend_weapon(void) {
    if (g_weapon && g_weapon != 0x201) {
        sword_mend_show(bag_item(g_bag_place), 0xaa29);
        g_use_wait = 100;
    } else {
        g_use_wait = 1;
    }
}

void fluid_mend_coat(void) {
    if (g_coat) {
        coat_mend_show(bag_item(g_bag_place));
        g_use_wait = 100;
    } else {
        g_use_wait = 1;
    }
}
