#include "bag.h"

/* States of the player that food and fluids bring; putting swords and coats on and off; eating hearts and flesh. */

extern __declspec(data) Actor g_actors[];
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) u8 g_protection[7];             /* 0x800c05e9: against states; 10 = never */
extern __declspec(data) s16 g_shake_angle;
extern __declspec(data) u16 g_base_vt;                 /* vitality that comes back by itself up to here */
extern __declspec(data) void (*g_box_effects[])(Item *item);      /* 0x800f3904 */
extern __declspec(data) void (*g_fluid_effects[])(Item *item);        /* 0x800f3970 */
extern u16 g_states_all;
extern s32 g_states_ending;
extern u16 g_shield_time;
extern Item *bag_find(u16 id, s32 worn);
extern Actor *item_put_down(void *update, u16 place);
extern void text_amount(s32 amount, u16 x, u16 y);
extern void bag_place_after(s32 removed);
extern void box_open(Item *box);
extern void box_burst(Actor *item);
extern void box_parasitic(void);
extern u16 bag_take(u16 id, s32 a1);                    /* 0x800e779c: returns where it was */
s32 states_change(u32 states, s32 all, s32 how);
void states_begin_show(u32 state, s32 all, u16 x);
u8 item_take_off(Item *item);
u8 sword_take_off(Item *item, s32 both);

/* how: 0 = the first of these states begins, unless the player is protected; 1 = it ends. all = the player's hunger or so,
 * which is a flag of the game. Returns the state. */
s32 states_change(u32 states, s32 all, s32 how) {
    u32 state;
    u16 x;
    if (how == 1) {
        state = g_player.flags & states;
        if (!(g_game_flags & 4)) {
            all = 0;
        }
    } else {
        state = states;
    }
    if (state || all) {
        player_values_update();
        x = 0;
        screen_clear(1, 12, 23, 26);
        text_set_font(62);
        if (state & 0x2000000) {
            x = text_draw(TEXT(0x66), 3, 18, 0, 0);
            if (g_protection[1] == 10 && how == 0) {
                how = 2;
            } else {
                state = 0x2000000;
                all = 0;
            }
        } else if (state & 0x4000000) {
            x = text_draw(TEXT(0x6c), 3, 18, 0, 0);
            if (g_protection[2] == 10 && how == 0) {
                how = 2;
            } else {
                state = 0x4000000;
                all = 0;
            }
        } else if (state & 0x20000000) {
            x = text_draw(TEXT(0x76), 3, 18, 0, 0);
            if (g_protection[5] == 10 && how == 0) {
                how = 2;
            } else {
                state = 0x20000000;
                all = 0;
            }
        } else if (state & 0x40000000) {
            x = text_draw(TEXT(0x7c), 3, 18, 0, 0);
            if (g_protection[6] == 10 && how == 0) {
                how = 2;
            } else {
                state = 0x40000000;
                all = 0;
            }
        } else if (state & 0x1000000) {
            x = text_draw(TEXT(0x62), 3, 18, 0, 0);
            if (g_protection[0] == 10 && how == 0) {
                how = 2;
            } else {
                state = 0x1000000;
                all = 0;
            }
        } else if (state & 0x8000000) {
            x = text_draw(TEXT(0x70), 3, 18, 0, 0);
            if (g_protection[3] == 10 && how == 0) {
                how = 2;
            } else {
                state = 0x8000000;
                all = 0;
            }
        } else if (state & 0x10000000) {
            x = text_draw(TEXT(0x82), 3, 18, 0, 0);
            if (g_protection[4] == 10 && how == 0) {
                how = 2;
            } else {
                state = 0x10000000;
                all = 0;
            }
        } else if (all) {
            x = text_draw(TEXT(0x92), 3, 18, 0, 0);
            if ((g_coat == 17 || g_wing == 11 || g_overcharged || g_shield_time) && how == 0) {
                how = 2;
            } else {
                state = 0;
            }
        }
        switch (how) {
        case 0:
            if (all) {
                g_game_flags |= 4;
            }
            status_add(g_actors, state);
            states_begin_show(state, all, x);
            break;
        case 1:
            sound_play(0xaa2b, 0, 0);
            if (all) {
                g_game_flags &= ~4;
            }
            status_remove(g_actors, state);
            text_draw(TEXT(0x270), x, 18, 0, 0);
            break;
        case 2:
            text_draw(TEXT(0x322), x, 18, 0, 0);
            state = 0;
            break;
        }
        text_flush();
    }
    return state;
}

/* What is said behind the name of a state when it begins. */
void states_begin_show(u32 state, s32 all, u16 x) {
    switch (state) {
    case 0x1000000:
    case 0x2000000:
    case 0x20000000:
    case 0x40000000:
        text_draw(TEXT(0x318), x, 18, 0, 0);
        break;
    case 0x4000000:
        text_draw(TEXT(0x31c), x, 18, 0, 0);
        break;
    case 0x10000000:
        text_draw(TEXT(0x2a6), x, 18, 0, 0);
        if (g_player_attack) {
            text_set_number(1);
            x = text_draw(TEXT(0x12), 3, 20, 0, 0);
            x = text_draw(TEXT(0x52), x, 20, 0, 0);
            text_draw(TEXT(0x42), x, 20, 0, 0);
        }
        if (g_player_defence) {
            text_set_number(1);
            x = text_draw(TEXT(0x16), 3, 22, 0, 0);
            x = text_draw(TEXT(0x52), x, 22, 0, 0);
            text_draw(TEXT(0x42), x, 22, 0, 0);
        }
        break;
    case 0x8000000:
        break;
    }
    if (all) {
        text_draw(TEXT(0x2a6), x, 18, 0, 0);
    }
}

/* Puts a sword, coat or wing on, or off if it is on. */
void item_wear(void) {
    Item *item = bag_item(g_bag_place);
    Item *old;
    g_effect_step = 0;
    g_use_choice = 0;
    g_use_changed = 0;
    if ((g_game_flags & 4) && !(item->flags & 1)) {
        g_use_step = 0;
        return;
    }
    if (item->flags & 1) {
        g_use_choice = item_take_off(item);
        g_use_step = 1;
        return;
    }
    g_use_step = 2;
    switch (g_chosen_id & 0xff00) {
    case SWORD:
    case RIFLE:
        if (g_weapon) {
            if (g_weapon == 0x1313) {
                if (g_chosen_id == 0x113) {
                    g_use_choice = sword_take_off(item, 0);
                } else {
                    g_use_choice = sword_take_off(item, 1);
                }
            } else if (g_weapon == 0x201) {
                g_use_choice = item_take_off(bag_find(0x201, 1));
            } else {
                old = bag_find(g_weapon | SWORD, 1);
                if (g_chosen_id != 0x113 || old->id != 0x113) {
                    g_use_choice = item_take_off(old);
                }
            }
        }
        break;
    case COAT:
        if (g_coat) {
            g_use_choice = item_take_off(bag_find(g_coat | COAT, 1));
        }
        break;
    case WING:
        if (g_wing) {
            g_use_choice = item_take_off(bag_find(g_wing | WING, 1));
        }
        break;
    }
    if (item->flags & 0x8000) {
        g_use_changed = 1;
    }
}

/* 0 = it is off; 1, 2 = it does not let go. Some leave the player only by breaking (g_box_step). */
u8 item_take_off(Item *item) {
    s32 stuck = 0;
    g_effect_step = 0;
    if (item->id == 0x310 || item->id == 0x40c) {
        stuck = 1;
    } else if (item->brand == 11) {
        stuck = 2;
    } else {
        switch (item->id) {
        case 0x119:
            if (item->bonus) {
                g_effect_step = 1;
            } else {
                item->flags &= ~1;
            }
            break;
        case 0x11a:
            g_effect_step = 2;
            break;
        case 0x30f:
            if (item->bonus) {
                g_effect_step = 3;
            } else {
                item->flags &= ~1;
            }
            break;
        case 0x312:
            g_effect_step = 4;
            break;
        case 0x40d:
            g_effect_step = 5;
            break;
        default:
            item->flags &= ~1;
            break;
        }
    }
    return stuck;
}

/* With two swords: one of them that is not "item", or both. */
u8 sword_take_off(Item *item, s32 both) {
    s32 stuck = 0;
    Item *sword, *first;
    g_effect_step = 0;
    sword = g_bag;
    first = 0;
    do {
        if (sword->id == 0x113 && sword != item && (sword->flags & 1)) {
            if (sword->brand != 11) {
                if (first == 0) {
                    if (both) {
                        first = sword;
                    } else {
                        sword->flags &= ~1;
                        break;
                    }
                } else {
                    sword->flags &= ~1;
                    first->flags &= ~1;
                    break;
                }
            } else {
                stuck = 2;
                break;
            }
        }
    } while (++sword < &g_bag[20]);
    return stuck;
}

void item_put_on(void) {
    Item *item;
    sound_play(0xaa24, 0, 0);
    item = bag_item(g_bag_place);
    item->flags |= 1;
    if (item->brand == 11) {
        g_use_choice = 1;
    } else {
        g_use_choice = 0;
    }
}

void wear_done(void) {
    sound_play(0xaa0a, 0, 0);
    g_use_wait = 1;
}

void wear_say_cannot_a(void) {
    item_message(0x3c2);
    g_use_wait = 100;
}

void wear_say_cannot_b(void) {
    item_message(0x3b4);
    g_use_wait = 100;
}

void wear_say_cannot_c(void) {
    item_message(0x3dc);
    g_use_wait = 100;
}

void wear_say_nothing(void) {
    g_use_wait = 1;
}

void sword_growth_reset(void) {
    Item *item;
    sound_play(0xaa10, 0, 0);
    item = bag_find(0x119, 1);
    item->bonus = 0;
    item->flags &= ~1;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x83a), 3, 18, 0, 0);
    text_draw(TEXT(0x2ac), 3, 20, 0, 0);
    text_flush();
    g_use_wait = 100;
}

void coat_growth_reset(void) {
    Item *item;
    sound_play(0xaa10, 0, 0);
    item = bag_find(0x30f, 1);
    item->bonus = 0;
    item->flags &= ~1;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0xb7c), 3, 18, 0, 0);
    text_draw(TEXT(0x2ac), 3, 20, 0, 0);
    text_flush();
    g_use_wait = 100;
}

/* An item breaks when it is taken off. */
void bag_break(u16 id) {
    u16 at;
    sound_play(0x11c, 0, 0);
    at = bag_take(id, 0);
    if (at < g_bag_place) {
        at = g_bag_place;
        at--;
        if ((at & 0xff) == 0xff) {
            if ((g_bag_place & 0xff00) == 0xa00) {
                at = 9;
            } else {
                at = 10;
            }
        }
        g_bag_place = at;
    }
}

void sword_glass_break(void) {
    u16 x;
    bag_break(0x11a);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(0x920), 3, 18, 0, 0);
    text_draw(TEXT(0x28e), x, 18, 0, 0);
    text_flush();
    g_use_wait = 100;
}

void coat_glass_break(void) {
    u16 x;
    bag_break(0x312);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(0xc2a), 3, 18, 0, 0);
    text_draw(TEXT(0x28e), x, 18, 0, 0);
    text_flush();
    g_use_wait = 100;
}

void wing_glass_break(void) {
    u16 x;
    bag_break(0x40d);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(0xe76), 3, 18, 0, 0);
    text_draw(TEXT(0x28e), x, 18, 0, 0);
    text_flush();
    g_use_wait = 100;
}

void wear_say_full(void) {
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x3ee), 3, 18, 0, 0);
    text_flush();
}

/* Hearts give vitality; 0x503 all of it, but takes nearly all health. */
void heart_eat(void) {
    ItemInfo *info;
    u16 x, amount;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    info = item_info(g_chosen_id);
    bag_item_remove();
    player_values_update();
    if (g_chosen_id == 0x503) {
        if (g_vt != g_vt_max) {
            x = text_draw(TEXT(8), 3, 18, 0, 0);
            amount = g_vt_max - g_vt;
            text_amount(999, x, 18);
            vt_change(amount);
        }
        x = text_draw(TEXT(4), 3, 20, 0, 0);
        text_draw(TEXT(0x34), x, 20, 0, 0);
        heal(g_actors, -0x8000);
    } else if (g_vt < 999 || g_vt_max < 999) {
        x = text_draw(TEXT(8), 3, 18, 0, 0);
        if (g_vt == g_vt_max) {
            amount = info->values[1];
            g_base_vt += amount;
            text_set_number(amount);
            text_draw(TEXT(0x2ea), x, 18, 0, 0);
        } else {
            amount = info->values[0];
            text_amount(amount, x, 18);
        }
        heal(g_actors, 10);
        vt_change(amount);
    } else {
        text_draw(TEXT(0x2c4), 3, 18, 0, 0);
    }
    text_flush();
    g_use_wait = 100;
}

/* Flesh gives health; 0x604 all of it, for some vitality. */
void flesh_eat(void) {
    ItemInfo *info;
    u16 x, amount;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    info = item_info(g_chosen_id);
    bag_item_remove();
    player_values_update();
    if (g_chosen_id == 0x604) {
        if (g_hp != g_hp_max) {
            x = text_draw(TEXT(4), 3, 18, 0, 0);
            amount = g_hp_max - g_hp;
            text_amount(999, x, 18);
            heal(g_actors, (s16)amount);
        }
        if (g_vt) {
            x = text_draw(TEXT(8), 3, 20, 0, 0);
            text_set_number(50);
            text_draw(TEXT(0x42), x, 20, 0, 0);
            vt_change(-50);
        }
    } else {
        if (g_hp < 999 || g_hp_max < 999) {
            x = text_draw(TEXT(4), 3, 18, 0, 0);
            if (g_hp == g_hp_max) {
                amount = info->values[1];
                g_base_hp += amount;
                text_set_number(amount);
                text_draw(TEXT(0x2ea), x, 18, 0, 0);
            } else {
                amount = info->values[0];
                text_amount(amount, x, 18);
            }
            heal(g_actors, (s16)amount);
        } else {
            text_draw(TEXT(0x2c4), 3, 18, 0, 0);
        }
        vt_change(10);
    }
    text_flush();
    g_use_wait = 100;
}

void box_effect(void) {
    Item *item = bag_item(g_bag_place);
    void (*effect)(Item *item) = g_box_effects[g_use_choice];
    if (effect == (void (*)(Item *))bag_item_gone) {
        bag_item_gone();
    } else if (effect == (void (*)(Item *))box_parasitic) {
        box_parasitic();
    } else {
        effect(item);
    }
    if (g_brand == 4) {
        if (item->id != 0x702 && item->id != 0x710 && item->id != 0x713) {
            heal(g_actors, 10);
        }
        if (item->id != 0x710) {
            vt_change(10);
        }
    }
    g_use_wait = 100;
}

/* A brand that bursts. */
void box_burst_add(void) {
    Item *item = bag_item(g_bag_place);
    ItemInfo *info = item_info(g_chosen_id);
    Actor *actor = item_put_down(box_burst, g_bag_place);
    if (actor) {
        actor->x = g_player.x;
        actor->y = 0;
        actor->z = g_player.z;
        actor->angle = g_shake_angle;
        actor->power = info->values[1];
        actor->own6c = item->id;
        actor->step = g_effect_step;
        bag_item_remove();
    }
}

void states_change_first(void) {
    states_change(0, 1, 0);
}

void larva_break(void) {
    u16 x;
    sound_play(0x11c, 0, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(0x1570), 3, 18, 0, 0);
    text_draw(TEXT(0x28e), x, 18, 0, 0);
    text_flush();
    g_use_wait = 100;
}

void bag_box_open(void) {
    box_open(bag_item(g_bag_place));
}

void effect_nothing(void) {
    g_use_wait = 1;
}

void fluid_effect(void) {
    g_fluid_effects[g_use_choice](bag_item(g_bag_place));
}

/* Ends one state after the other. */
void states_end_step(void) {
    u32 states = (long)g_player.flags & g_states_ending;
    if (states || (g_states_all && (g_game_flags & 4))) {
        states_change(states, g_states_all, 1);
        g_use_choice = 0;
        g_use_wait = 100;
    } else {
        g_use_choice = 1;
        g_use_wait = 1;
    }
}

void parasite_say_name(void) {
    Item *item;
    ItemInfo *info;
    u16 x;
    sound_play(0xaa0e, 0, 0);
    item = bag_item(g_bag_place);
    info = item_info(item->id);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(0x136), 3, 18, 0, 0);
    x = text_draw(TEXT(*info->text), x, 18, 0, 0);
    text_draw(TEXT(0x13c), x, 18, 0, 0);
    text_flush();
    g_use_wait = 100;
}

void bag_remove_and_next(void) {
    bag_item_remove();
    bag_place_after(1);
}

void bag_next(void) {
    bag_place_after(1);
}

void bag_remove_a(void) {
    bag_item_remove();
}

void bag_remove_b(void) {
    bag_item_remove();
}
