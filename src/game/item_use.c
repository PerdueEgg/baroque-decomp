#include "bag.h"

/* What happens when the player uses, eats, drinks or opens something. */

extern __declspec(data) Actor g_actors[];
extern u16 g_shield_time;
extern void use_effect_start(u16 a0);                   /* 0x800d6438 */
extern void text_amount(s32 amount, u16 x, u16 y);
extern s32 states_change(u32 states, s32 all, s32 how);
extern void enemies_wake(u16 which);
extern s32 actor_hit(Actor *from, Actor *to, s32 reach, s16 angle, s32 speed);
extern s32 experience_for_level(u16 level);
extern s32 map_room_at(Actor *actor);
extern void actor_set_attack(Actor *actor, u16 power, u16 a2);
extern void *effect_add(void *owner, void *update);
extern void fire_pillar(Actor *actor);
extern void explode(Actor *actor);
extern void wave(BigEffect *effect);
extern void hp_take(u16 amount);
extern void fluid_cure(Item *item, s32 states, s16 all);
extern void fluid_raise(Item *item, u16 which);
extern void fluid_iron_bones_step(void);

/* What can be done with the item that was chosen: three lines. */
void item_menu_draw(s32 chosen) {
    u8 **lines;
    u16 n, kind, place;
    s32 color;
    bag_draw(g_bag_place, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    item_name_draw(bag_item(g_bag_place), 4, 14, 0x1000);
    n = ((g_chosen_id & 0xff00) >> 8) - 1;
    lines = g_item_menus[n];
    place = (g_bag_place & 0xff) + (g_bag_place >> 8);
    kind = g_bag[place].id & 0xff00;
    for (n = 0; n < 3; n++) {
        if (chosen == n) {
            color = 0x1000;
        } else {
            color = 0;
        }
        if (n == 0 && (kind == SWORD || kind == RIFLE || kind == COAT || kind == WING)) {
            if (g_bag[place].flags & 1) {
                text_draw(lines[3], 6, 17, color, 0);
            } else {
                text_draw(lines[0], 6, 17, color, 0);
            }
        } else {
            text_draw(lines[n], 6, n * 2 + 17, color, 0);
        }
    }
}

void item_message(u32 at) {
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    at += 0x801c1000;
    text_draw((u8 *)at, 3, 18, 0, 0);
    text_flush();
}

void item_use_nothing(void) {
}

/* hearts and flesh */
void item_eat(void) {
    Item *item;
    g_use_changed = 0;
    g_use_choice = 0;
    sound_play(0x10e, 0, 0);
    item = bag_item(g_bag_place);
    if (item->flags & 0x8000) {
        g_use_changed = 1;
    }
    if ((g_chosen_id & 0xff00) == HEART) {
        g_use_step = 0;
    } else {
        g_use_step = 1;
    }
    if (item->flags & 0x1000) {
        g_use_choice = 1;
    }
}

void eat_say_bad(void) {
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x2d6), 3, 18, 0, 0);
    text_flush();
    g_use_wait = 100;
}

void eat_stomach_ache(void) {
    states_change(0x10000000, 0, 0);
    g_use_wait = 100;
}

/* ---- boxes; bonus = the number of what is in it, or how often it still works ---- */

void box_open(Item *box) {
    item_make(box, box->bonus);
    bag_item_show(box);
    g_effect_step = 0;
}

/* One more thing each time, until it becomes the last one itself. */
void box_open_many(Item *box) {
    Item *to;
    u16 id = item_pick();
    box->bonus--;
    if (box->bonus) {
        to = g_bag;
        do {
            if (to->id == 0) {
                item_make(to, id);
                bag_item_show(to);
                return;
            }
        } while (++to < &g_bag[20]);
    }
    item_make(box, id);
    bag_item_show(box);
    g_effect_step = 1;
}

void box_open_grown(Item *box) {
    if (box->kills < 6) {
        box->bonus = 0x90a;
    } else if (box->kills < 11) {
        box->bonus = 0x601;
    } else if (box->kills < 21) {
        box->bonus = 0x602;
    } else if (box->kills < 31) {
        box->bonus = 0x603;
    } else {
        box->bonus = 0x906;
    }
    box_open(box);
    g_effect_step = 0;
}

void box_parasitic(void) {
    sound_play(0x11f, 0, 0);
    item_message(0x4e4);
}

void box_laughing(void) {
    sound_play(0x131, 0, 0);
    enemies_wake(1);
    bag_item_remove();
    g_effect_step = 0;
}

/* Gives back what has been put in. */
void box_open_kept(Item *box) {
    if (box->bonus) {
        box->flags = box->kept_flags;
        box->id = box->kept_id;
        box->bonus = box->kept_bonus;
        box->kills = 0;
        box->brand = box->kept_brand;
        box->parasite = box->kept_parasite;
        bag_item_show(box);
    } else {
        bag_item_gone();
    }
    g_effect_step = 0;
}

void box_stomach_ache(Item *box) {
    item_make(box, box->bonus);
    bag_item_show(box);
    g_effect_step = 4;
}

void box_double_edged(Item *box) {
    item_make(box, box->bonus);
    bag_item_show(box);
    g_effect_step = 3;
}

/* Rarely all items that lie about become traps. */
void box_open_traps(Item *box) {
    Actor *actor;
    ActorInfo *info;
    if ((u16)random_range(0, 15) == 0) {
        actor = &g_actors[1];
        do {
            info = actor_info(actor);
            if (actor->model && info->id == 0) {
                item_make(actor, item_pick_kind(TRAP));
                actor->scale_x = actor->scale_y = actor->scale_z = 0;
            }
        } while (++actor < &g_actors[65]);
        sound_play(0x11e, 0, 0);
        bag_item_remove();
        screen_clear(1, 12, 23, 26);
        text_set_font(62);
        text_draw(TEXT(0x11a), 3, 18, 0, 0);
        text_flush();
    } else {
        box_open(box);
    }
    g_effect_step = 0;
}

void box_defenceless(Item *box) {
    u16 luck;
    item_make(box, box->bonus);
    bag_item_show(box);
    luck = random_range(0, 15);
    if ((g_coat && g_coat == 17) || (g_wing && g_wing == 11) || g_overcharged || g_shield_time) {
        g_effect_step = 2;
    } else if (luck < 9) {
        if (g_weapon || g_coat || g_wing) {
            g_effect_step = 6;
        } else {
            g_effect_step = 2;
        }
    } else {
        g_effect_step = 0;
    }
}

/* Heals who is nearly dead, and nearly kills everybody else. */
void box_music(void) {
    u16 x;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(0xc), 3, 18, 0, 0);
    player_values_update();
    if (g_hp <= g_hp_max / 3) {
        sound_play(0xaa29, 0, 0);
        text_draw(TEXT(0x2c), x, 18, 0, 0);
        heal(g_actors, 999);
        vt_change(999);
    } else {
        sound_play(0xaa2a, 0, 0);
        text_draw(TEXT(0x34), x, 18, 0, 0);
        heal(g_actors, -0x8000);
        vt_change(-0x8000);
    }
    status_draw();
    bag_item_remove();
    text_flush();
    g_effect_step = 0;
}

/* Something that is not in the bag yet. */
void box_open_new(Item *box) {
    Item *item;
    u16 n, id;
    for (n = 0; n < 100; n++) {
        id = item_pick();
        item = g_bag;
        do {
            if (item->id == id) {
                break;
            }
        } while (++item < &g_bag[20]);
        if (item == &g_bag[20]) {
            item_make(box, id);
            bag_item_show(box);
            g_effect_step = 0;
            return;
        }
    }
    bag_item_gone();
    g_effect_step = 0;
}

void box_open_other(Item *box) {
    u16 n;
    if (g_bag[20].id) {
        for (n = 0; n < sizeof(Item); n++) {
            ((u8 *)box)[n] = ((u8 *)&g_bag[20])[n];
        }
        bag_item_show(box);
    } else {
        bag_item_gone();
    }
    g_effect_step = 0;
}

/* Two that belong together: opens the other one too. */
void box_open_twin(Item *box) {
    Item *item = g_bag;
    do {
        if (item != box && item->id == 0x704 && item->bonus == box->bonus) {
            item_make(item, item->bonus);
            item->flags |= 0x8000;
            bag_item_show(item);
            break;
        }
    } while (++item < &g_bag[20]);
    g_effect_step = 5;
}

void box_recovery(Item *box) {
    u16 amount, x;
    sound_play(0xaa29, 0, 0);
    player_values_update();
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    if (g_hp_max == g_hp) {
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
    } else {
        amount = box->bonus;
        heal(g_actors, (s16)amount);
        x = text_draw(TEXT(4), 3, 18, 0, 0);
        text_amount(amount, x, 18);
    }
    status_draw();
    text_flush();
    bag_item_remove();
    g_effect_step = 0;
}

void bag_item_gone(void) {
    sound_play(0x11e, 0, 0);
    bag_item_remove();
    item_message(0x4fa);
}

void box_use(void) {
    Item *item, *other;
    ItemInfo *info;
    g_effect_step = 0;
    g_use_step = 0;
    g_use_changed = 0;
    item = bag_item(g_bag_place);
    if (item->flags & 0x8000) {
        g_use_changed = 1;
    }
    info = item_info(g_chosen_id);
    g_use_choice = (item->id & 0xff) - 1;
    if (info->values) {
        if (item->trapped && g_brand != 4) {
            g_use_step = 1;
            g_effect_step = item->trapped - 1;
        }
    } else {
        if (item->id == 0x704) {
            g_use_step = 2;
            other = g_bag;
            do {
                if (other != item && other->id == 0x704 && other->bonus == item->bonus) {
                    g_use_step = 0;
                    break;
                }
            } while (++other < &g_bag[20]);
        } else if (item->id == 0x705) {
            player_values_update();
            if (g_attack - g_attack_grown < 30) {
                g_use_step = 2;
            }
        } else if (item->id == 0x717) {
            g_use_step = 2;
        }
    }
}

/* A brand that bursts in the hands: hurts everybody near, or everybody in the room. */
void box_burst(Actor *item) {
    Actor *actor;
    s32 room;
    u16 hurt;
    if (item->own6c == 0x70b && (u16)item->step >= 3) {
        fire_pillar(item);
        actor_set_attack(item, 80, 1);
        actor = &g_actors[1];
        if ((u16)item->step < 8) {
            do {
                if (actor->model && !(actor->flags & 0x1000) && actor_distance(item, actor) < 0x82000) {
                    actor_hit(item, actor, 0, -0x1000, 0);
                }
            } while (++actor < &g_actors[15]);
        } else {
            effect_add(item, wave);
            sound_play(0x126, 0, 0);
            room = map_room_at(g_actors) & 0xffff;
            if (room != 0xff) {
                do {
                    if (actor->model && !(actor->flags & 0x1000) && room == map_room_at(actor)) {
                        actor_hit(item, actor, 0, -0x1000, 0);
                    }
                } while (++actor < &g_actors[15]);
            } else {
                do {
                    if (actor->model && !(actor->flags & 0x1000) && map_room_at(actor) == 0xff
                        && actor_distance(item, actor) < 0x82000) {
                        actor_hit(item, actor, 0, -0x1000, 0);
                    }
                } while (++actor < &g_actors[15]);
            }
        }
    }
    explode(item);
    if (g_overcharged == 0) {
        hurt = item->power;
        if (hurt >= g_hp) {
            hurt = g_hp - 1;
        }
        hp_take(hurt);
        actor_set_attack(item, 0, 1);
        actor_hit(item, g_actors, 0, -0x3000, 0);
    }
    actor_remove(item);
}

/* Now the item is known: says what it is. */
void bag_item_show(Item *item) {
    item->flags |= 0x8000;
    sound_play(0x11e, 0, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x4ea), 3, 16, 0, 0);
    item_name_draw(item, 3, 18, 0);
    text_draw(TEXT(0x4f2), 3, 20, 0, 0);
    text_flush();
}

/* ---- what eating does ---- */

void fluid_insect(Item *item) {
    item_make(item, item->bonus);
    item->flags |= 0x8000;
    g_list_place = 10;
    g_chosen_other = 0;
    use_effect_start(3);
    g_use_step = 6;
    g_use_wait = 1;
}

/* Takes two thirds of the health. */
void fluid_waste(void) {
    s16 lost;
    u16 x;
    sound_play(0xaa2a, 0, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    lost = g_hp;
    g_hp /= 3;
    if (g_hp == 0) {
        g_hp = 1;
    }
    lost -= g_hp;
    x = text_draw(TEXT(4), 3, 18, 0, 0);
    text_set_number((u16)lost);
    text_draw(TEXT(0x42), x, 18, 0, 0);
    status_draw();
    text_flush();
    bag_item_remove();
    g_use_step = 0;
}

void fluid_culture(void) {
    sound_play(0x121, 0, 0);
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    text_draw(TEXT(0x2bc), 3, 18, 0, 0);
    status_draw();
    text_flush();
    bag_item_remove();
    use_effect_start(3);
    g_use_step = 0;
}

/* Health and vitality change places with what is missing of them. */
void fluid_revolution(void) {
    s16 change;
    u16 x, y;
    player_values_update();
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    y = 18;
    change = g_hp_max - g_hp;
    if (change == 0) {
        change = 1;
    }
    change -= g_hp;
    if (change > 0) {
        x = text_draw(TEXT(4), 3, y, 0, 0);
        text_set_number((u16)change);
        x = text_draw(TEXT(0x52), x, y, 0, 0);
        text_draw(TEXT(0x3e), x, y, 0, 0);
        y += 2;
    } else if (change < 0) {
        x = text_draw(TEXT(4), 3, y, 0, 0);
        text_set_number((u16)-change);
        x = text_draw(TEXT(0x52), x, y, 0, 0);
        text_draw(TEXT(0x42), x, y, 0, 0);
        y += 2;
    } else {
        y -= 2;
    }
    change = g_vt_max - g_vt;
    if (change == 0) {
        change = 1;
    }
    change -= g_vt;
    if (change > 0) {
        x = text_draw(TEXT(8), 3, y, 0, 0);
        text_set_number((u16)change);
        x = text_draw(TEXT(0x52), x, y, 0, 0);
        text_draw(TEXT(0x3e), x, y, 0, 0);
        y += 2;
    } else if (change < 0) {
        x = text_draw(TEXT(8), 3, y, 0, 0);
        text_set_number((u16)-change);
        x = text_draw(TEXT(0x52), x, y, 0, 0);
        text_draw(TEXT(0x42), x, y, 0, 0);
        y += 2;
    } else {
        y -= 2;
    }
    if (y == 14) {
        sound_play(0x121, 0, 0);
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
    } else {
        sound_play(0xaa1b, 0, 0);
        heal(g_actors, -0x7fff);
        vt_change(-0x7fff);
    }
    status_draw();
    text_flush();
    bag_item_remove();
    g_use_step = 0;
}

/* Something for bones; useless without one. */
void fluid_iron_bones(void) {
    Item *item = g_bag;
    use_effect_start(3);
    do {
        if ((item->id & 0xff00) == BONE) {
            *(Item **)&g_list_place = g_bag;
            fluid_iron_bones_step();
            g_use_step = 5;
            return;
        }
    } while (++item < &g_bag[20]);
    sound_play(0x121, 0, 0);
    item_message(0x2bc);
    bag_item_remove();
    g_use_step = 0;
}

void fluid_preserving(void) {
    Item *item = g_bag;
    u16 kind;
    use_effect_start(3);
    do {
        kind = item->id & 0xff00;
        if (((kind == HEART && item->id != 0x503) || (kind == FLESH && item->id != 0x604) || kind == SWORD || kind == COAT)
            && !(item->flags & 0x2000)) {
            g_use_step = 4;
            g_use_wait = 1;
            return;
        }
    } while (++item < &g_bag[20]);
    sound_play(0x121, 0, 0);
    item_message(0x2bc);
    bag_item_remove();
    g_use_step = 0;
    g_use_wait = 100;
}

/* Something to find out what an item is; useless when all are known. */
void fluid_identify(Item *used) {
    Item *item = g_bag;
    use_effect_start(3);
    do {
        if (item->id && item != used && !(item->flags & 0x8000)) {
            g_use_step = 3;
            g_use_wait = 1;
            return;
        }
    } while (++item < &g_bag[20]);
    sound_play(0x121, 0, 0);
    item_message(0x2ca);
    bag_item_remove();
    g_use_step = 0;
    g_use_wait = 100;
}

/* Everything goes up. */
void fluid_hope(Item *item) {
    u16 amount;
    u16 x;
    sound_play(0xaa2b, 0, 0);
    amount = *item_info(item->id)->values;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    x = text_draw(TEXT(4), 3, 16, 0, 0);
    text_draw(TEXT(0x2c), x, 16, 0, 0);
    x = text_draw(TEXT(8), 3, 18, 0, 0);
    text_draw(TEXT(0x2c), x, 18, 0, 0);
    x = text_draw(TEXT(0x12), 3, 20, 0, 0);
    text_draw(TEXT(0x2c), x, 20, 0, 0);
    x = text_draw(TEXT(0x16), 3, 22, 0, 0);
    text_draw(TEXT(0x2c), x, 22, 0, 0);
    heal(g_actors, (s16)amount);
    vt_change(amount);
    g_player_attack += 999;
    g_player_defence += 999;
    status_draw();
    text_flush();
    use_effect_start(3);
    g_use_step = 2;
}

void fluid_special(Item *item) {
    fluid_cure(item, 0x7f000000, 1);
    use_effect_start(3);
}

void fluid_liveliness(Item *item) {
    fluid_cure(item, 0x40000000, 0);
    use_effect_start(3);
}

void fluid_eyeball(Item *item) {
    fluid_cure(item, 0x28000000, 0);
    use_effect_start(3);
}

void fluid_antidote(Item *item) {
    fluid_cure(item, 0x5000000, 0);
    use_effect_start(3);
}

void fluid_calming(Item *item) {
    fluid_cure(item, 0x22000000, 0);
    use_effect_start(3);
}

void fluid_recovery_dx(Item *item) {
    fluid_raise(item, 4);
}

void fluid_recovery_ad(Item *item) {
    fluid_raise(item, 3);
}

void fluid_recovery_d(Item *item) {
    fluid_raise(item, 2);
}

void fluid_recovery_a(Item *item) {
    fluid_raise(item, 1);
}

/* One level down. */
void fluid_degeneration(void) {
    u16 luck;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    if (g_level == 1) {
        sound_play(0xaa11, 0, 0);
        text_draw(TEXT(0x2bc), 3, 18, 0, 0);
    } else {
        sound_play(0xaa2a, 0, 0);
        if (!(g_level & 1)) {
            g_attack_grown--;
        }
        if (!(g_level & 3)) {
            g_defence_grown--;
        }
        g_level--;
        g_next_level = experience_for_level(g_level);
        g_experience = g_next_level - 1;
        luck = random_range(0, 0xffff);
        luck = ((luck & 0x3000) >> 12) + 5 - ((luck & 0x30) >> 4);
        g_base_hp -= luck;
        if (g_hp > g_base_hp) {
            g_hp = g_base_hp;
        }
        text_draw(TEXT(0x2fa), 3, 18, 0, 0);
    }
    status_draw();
    text_flush();
    bag_item_remove();
    use_effect_start(3);
    g_use_step = 0;
}
