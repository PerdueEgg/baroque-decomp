#include "globals.h"
#include "item.h"
#define g_chest_size (*(u16 *)0x8010bf0c)              /* how many of its places can be used; a fixed place that all programs share */

/* The screen with the player's values and belongings. */

/* Pieces of the screen's own letters: numbers of tiles for tiles_copy. */
extern __declspec(data) u16 g_digits_tall[10][2];       /* 0x800f3708: two high */
extern __declspec(data) u16 g_digits_big[10][4];        /* 0x800f3798: two by two */
extern __declspec(data) u16 g_digits[20];               /* 0x800f37e8: the small digits and then the signs */
enum { NO_DIGIT = 10, PLUS = 12, MINUS, TIMES, UNKNOWN_SIGN, MINUS_SMALL, ATTACK_MARK, DEFENCE_MARK, SLASH };
extern __declspec(data) u16 g_arrow_up[4], g_arrow_down[4], g_mark_worn[4], g_mark_worn_cursed[4], g_mark_cursed[4],
    g_arrow_left[4], g_arrow_right[4], g_no_mark[4];    /* 0x800f3810 to 48 */

extern __declspec(data) s16 g_hp, g_hp_max, g_vt, g_vt_max, g_player_attack, g_player_defence;
extern __declspec(data) u16 g_base_attack, g_base_defence;
extern __declspec(data) s16 g_attack_more, g_defence_more;
extern __declspec(data) u32 g_experience, g_next_level;
extern __declspec(data) u16 g_level;
extern u16 g_bag_place;
extern void tiles_copy(u16 *map, u16 *from, s32 add, s32 x, u16 y, u16 width, u16 height);
extern void number_to_digits(u32 number, u8 *digits, s32 count);
extern void sound_play(s32 id, s32 a1, s32 a2);
extern u16 bag_remove(u16 which, s32 any, Item *items, s32 count, u16 *place);
extern u16 player_values_update(void);
extern void text_set_font(s32 font);
extern void text_set_number(u16 number);
u16 item_use_bits(Item *item);
s32 item_use_kinds(Item *item);
s32 list_can_choose(u16 place, u16 how);
extern u16 parasite_is_mixed(Item *parasite);                    /* is it one of those made of two? */
extern u16 item_bit(u16 id);
extern s32 item_kind_bit(u16 id);
extern s32 item_two_ids(Item *parasite);                    /* the numbers of both */

#include "bag_item.h"

extern __declspec(data) u8 g_brand, g_parasite;      /* the brand on the player, and the parasite */
extern __declspec(data) s32 g_parasite_kinds;                 /* which parasites are in it */
extern __declspec(data) u16 g_parasite_hp, g_parasite_vt;
extern __declspec(data) u8 g_parasite_attack, g_parasite_defence, g_parasite_critical;
extern __declspec(data) u8 g_scene_fade;                /* here: the time until a held button counts again; 0x80 = is held */
extern __declspec(data) u8 g_about_page;                /* 0x800c6ab9: which of the names on an item is explained; 0 = the item */
extern __declspec(data) Pad g_pad;
extern __declspec(data) s32 g_game_flags;
extern u8 g_number_text[4];                             /* 0x8006874c: the number of text_set_number */
extern u16 g_held_way;                                  /* 0x80069048 */
extern u8 item_is_known(u16 id);
extern u16 parasite_of_bit(s32 kind);
u16 item_part_at(Item *item, s32 n);
extern __declspec(data) u8 *g_unknown_names[13];        /* 0x800f3a30: for each kind, what it is called before it is known */

void screen_clear(s32 x, s32 y, u16 x_end, u16 y_end);
void item_list_draw(u16 place, s32 how, Item *items, Item *with);
u16 item_name_draw(Item *item, u16 x, u16 y, s32 look);
void item_about_draw(Item *item, s32 how);
u16 brand_fits(Item *with, Item *item);
s32 parasite_takes(Item *parasite, Item *item);
#define ITEMS_SPACE ((Item *)0x801eb800)
#define SCREEN ((u16 *)0x801d9800)

/* Puts items in order: those in use first, then the identified ones, by kind; and what can be stacked together. */
void items_sort(Item *items, s32 count, u16 *cursor) {
    Item *end;
    u16 place;
    Item *best;
    u16 best_first;
    u16 n;
    Item *to;
    u16 size;
    Item *from;
    u16 best_kind;
    u16 first;
    u16 other;
    u16 kind;
    sound_play(0xaa43, 0, 0);
    end = items + count;
    size = (u32)end - (u32)items;
    for (n = 0; n < size; n++) {
        ((u8 *)ITEMS_SPACE)[n] = ((u8 *)items)[n];
        ((u8 *)items)[n] = 0;
    }
    to = items;
    do {
        best = 0;
        from = ITEMS_SPACE;
        do {
            if (from->id) {
                if (best == 0) {
                    best = from;
                } else {
                    best_first = first = 0;
                    if (best->flags & 1) {
                        best_first = 1;
                    }
                    if (from->flags & 1) {
                        first = 1;
                    }
                    if ((best_first == 0 && first) || ((best_first & (long)first) && from->id < best->id)) {
                        best = from;
                    } else if ((best_first | (long)first) == 0) {
                        if (best->flags & 0x8000) {
                            best_first = 1;
                        }
                        if (from->flags & 0x8000) {
                            first = 1;
                        }
                        best_kind = best->id & 0xff00;
                        kind = from->id & 0xff00;
                        if (kind < best_kind || ((best_first & first) && from->id < best->id)
                            || (kind == best_kind && best_first == 0 && first)) {
                            best = from;
                        }
                    }
                }
            }
        } while (++from < ITEMS_SPACE + count);
        if (best == 0 || best->id == 0) {
            break;
        }
        for (n = 0; n < sizeof(Item); n++) {
            ((u8 *)to)[n] = ((u8 *)best)[n];
        }
        best->id = 0;
    } while (++to < end);
    place = 0;
    to = items;
    do {
        if ((to->id & 0xff00) == BONE && (to->flags & 0x8000) && to != end - 1) {
            from = to + 1;
            other = place + 1;
            do {
                if ((from->flags & 0x8000) && to->id == from->id && from->brand == to->brand) {
                    while (1) {
                        to->bonus += from->bonus;
                        break;
                    }
                    if (to->bonus >= 100) {
                        from->bonus = to->bonus - 99;
                        to->bonus = 99;
                        break;
                    }
                    bag_remove(other, 0, items, count, cursor);
                } else {
                    other++;
                    from++;
                }
            } while (from < end);
        }
        place++;
    } while (++to < end);
}

void bag_sort(void) {
    items_sort(g_bag, 20, &g_bag_place);
}

/* A piece of the screen's own letters. look: bits 0-1 = how high, 0x1000, 0x2000 or 0x3000 = another color. */
void label_draw(u16 *label, u16 x, u16 y, u16 width, u16 look) {
    u16 to, add;
    switch (look & 0x3000) {
    case 0:
        add = 0x3000;
        break;
    case 0x1000:
        add = 0x4000;
        break;
    case 0x2000:
        add = 0x5000;
        break;
    default:
        add = 0x6000;
        break;
    }
    look &= 0xcfff;
    if (label == g_arrow_down || label == g_arrow_up || label == g_mark_worn || label == g_mark_worn_cursed || label == g_mark_cursed
        || label == g_arrow_left || label == g_arrow_right) {
        to = 0x1400;
    } else {
        to = add + 0x400;
    }
    tiles_copy(SCREEN, label, to, x, y, width, look);
}

/* Up to three digits, two tiles high. */
void number_draw(s32 number, u16 x, u16 y, s32 look) {
    u8 digits[3];
    number_to_digits(number, digits, 3);
    if (digits[0]) {
        label_draw(g_digits_tall[digits[0]], x, y, 1, look | 2);
        x++;
    }
    if (digits[0] || digits[1]) {
        label_draw(g_digits_tall[digits[1]], x, y, 1, look | 2);
        x++;
    }
    label_draw(g_digits_tall[digits[2]], x, y, 1, look | 2);
}

void level_draw(void) {
    u8 digits[2];
    u16 x = 14;
    number_to_digits(g_level, digits, 2);
    if (digits[0]) {
        label_draw(g_digits_big[digits[0]], x, 3, 2, 2);
        x += 2;
    } else {
        label_draw(g_no_mark, x + 2, 3, 2, 2);
    }
    label_draw(g_digits_big[digits[1]], x, 3, 2, 2);
}

/* A small number. how & 0xff = how many digits; & 0xf00 = always as wide. Returns where it ends. */
u16 value_draw(s32 value, u16 x, u16 y, u16 how) {
    u8 digits[8];
    u16 n, begun;
    u16 count, look;
    number_to_digits(value, digits, 8);
    count = how & 0xff;
    look = how & 0x3000;
    how &= 0xf00;
    n = 8 - count;
    begun = 0;
    for (; n < 8; n++) {
        if (digits[n] || begun || n == 7) {
            label_draw(&g_digits[digits[n]], x, y, 1, look | 1);
            begun = 1;
            if (how == 0) {
                x++;
            }
        } else {
            label_draw(&g_digits[NO_DIGIT], x, y, 1, 1);
        }
        if (how) {
            x++;
        }
    }
    return x;
}

void status_draw(void) {
    u16 x;
    level_draw();
    screen_clear(6, 5, 23, 6);
    x = value_draw(g_experience, 6, 5, 8);
    label_draw(&g_digits[SLASH], x, 5, 1, 1);
    x++;
    if (g_level == 99) {
        label_draw(&g_digits[TIMES], x + 1, 5, 1, 1);
        label_draw(&g_digits[TIMES], x + 2, 5, 1, 1);
        label_draw(&g_digits[TIMES], x + 3, 5, 1, 1);
    } else {
        value_draw(g_next_level, x, 5, 8);
    }
    player_values_update();
    value_draw(g_hp, 9, 7, 0x103);
    value_draw(g_hp_max, 13, 7, 0x103);
    value_draw(g_vt, 9, 8, 0x103);
    value_draw(g_vt_max, 13, 8, 0x103);
    value_draw(g_player_attack, 9, 9, 0x103);
    value_draw(g_base_attack, 13, 9, 0x103);
    label_draw(&g_digits[NO_DIGIT], 16, 9, 1, 1);
    label_draw(&g_digits[NO_DIGIT], 17, 9, 1, 1);
    label_draw(&g_digits[NO_DIGIT], 18, 9, 1, 1);
    if (g_attack_more > 0) {
        label_draw(&g_digits[PLUS], 16, 9, 1, 1);
        value_draw(g_attack_more, 17, 9, 2);
    } else if (g_attack_more < 0) {
        label_draw(&g_digits[MINUS], 16, 9, 1, 1);
        value_draw(-g_attack_more, 17, 9, 2);
    }
    value_draw(g_player_defence, 9, 10, 0x103);
    value_draw(g_base_defence, 13, 10, 0x103);
    label_draw(&g_digits[NO_DIGIT], 16, 10, 1, 1);
    label_draw(&g_digits[NO_DIGIT], 17, 10, 1, 1);
    label_draw(&g_digits[NO_DIGIT], 18, 10, 1, 1);
    if (g_defence_more > 0) {
        label_draw(&g_digits[PLUS], 16, 10, 1, 1);
        value_draw(g_defence_more, 17, 10, 2);
    } else if (g_defence_more < 0) {
        label_draw(&g_digits[MINUS], 16, 10, 1, 1);
        value_draw(-g_defence_more, 17, 10, 2);
    }
}

void screen_clear(s32 x, s32 y, u16 x_end, u16 y_end) {
    u16 at_x, at_y;
    s32 at;
    for (at_y = y; at_y < y_end; at_y++) {
        for (at_x = x, at = (at_y << 6) + x; at_x < x_end; at_x++, at++) {
            for (;;) {
                SCREEN[at] = 0;
                break;
            }
        }
    }
}

/* The list on the right. place: low byte = which line is pointed at, high byte = how far it has been moved up. how: 0x4000 =
 * for burning a brand in and 0x8000 = for using a parasite: what does not go with "with" is dark; the high half = a chest. */
void item_list_draw(u16 place, s32 how, Item *bag, Item *with) {
    Item *items;
    ItemPower power;
    s16 value;
    s32 look;
    u16 first, number, x, y, cursor;
    text_set_font(0);
    screen_clear(23, 3, 42, 23);
    cursor = (place & 0xff) * 2 + 3;
    first = place >> 8;
    number = first + 1;
    if (how & 0xffff0000) {
        if (first == 0) {
            if (g_chest_size >= 11) {
                label_draw(g_arrow_down, 35, 1, 2, 2);
            } else {
                label_draw(g_no_mark, 35, 1, 2, 2);
            }
            label_draw(g_no_mark, 25, 1, 2, 2);
        } else if (first < g_chest_size - 10) {
            label_draw(g_arrow_up, 25, 1, 2, 2);
            label_draw(g_arrow_down, 35, 1, 2, 2);
        } else {
            label_draw(g_arrow_up, 25, 1, 2, 2);
            label_draw(g_no_mark, 35, 1, 2, 2);
        }
    } else if (first == 0) {
        if (bag[10].id) {
            label_draw(g_arrow_down, 35, 1, 2, 2);
        } else {
            label_draw(g_no_mark, 35, 1, 2, 2);
        }
        label_draw(g_no_mark, 25, 1, 2, 2);
    } else {
        label_draw(g_arrow_up, 25, 1, 2, 2);
        label_draw(g_no_mark, 35, 1, 2, 2);
    }
    items = bag + first;
    for (y = 3; y < 23; y += 2) {
        if (items->id) {
            if (items->flags & 1) {
                if (items->flags & 0x2000) {
                    label_draw(g_mark_worn_cursed, 23, y, 2, 2);
                } else {
                    label_draw(g_mark_worn, 23, y, 2, 2);
                }
            } else if (items->flags & 0x2000) {
                label_draw(g_mark_cursed, 23, y, 2, 2);
            }
            item_info(items->id);
            if (cursor == y) {
                look = 0x1000;
            } else {
                switch (how & 0xc000) {
                case 0x4000:
                    if (brand_fits(with, items)) {
                        look = 0;
                    } else {
                        look = 0x3000;
                    }
                    break;
                case 0x8000:
                    if (parasite_takes(with, items)) {
                        look = 0;
                    } else {
                        look = 0x3000;
                    }
                    break;
                default:
                    look = 0;
                    break;
                }
            }
            item_name_draw(items, 25, y, look);
            switch (items->id & 0xff00) {
            case SWORD:
                power.power = 0;
                power.attack = 0;
                weapon_power(&power, items, 1);
                value = power.power + power.attack;
                if (value > 99) {
                    value = 99;
                }
                if (value < -99) {
                    value = -99;
                }
                label_draw(&g_digits[ATTACK_MARK], 38, y + 1, 1, look | 1);
                if (value < 0) {
                    label_draw(&g_digits[MINUS_SMALL], 39, y + 1, 1, look | 1);
                    number_draw((u16)-value, 40, y, look);
                } else {
                    number_draw((u16)value, 39, y, look);
                }
                break;
            case RIFLE:
                break;
            case COAT:
                power.power = 0;
                power.defence = 0;
                coat_power(&power, items, 1);
                value = power.power + power.defence;
                if (value > 99) {
                    value = 99;
                }
                if (value < -99) {
                    value = -99;
                }
                label_draw(&g_digits[DEFENCE_MARK], 38, y + 1, 1, look | 1);
                if (value < 0) {
                    label_draw(&g_digits[MINUS_SMALL], 39, y + 1, 1, look | 1);
                    number_draw((u16)-value, 40, y, look);
                } else {
                    number_draw((u16)value, 39, y, look);
                }
                break;
            }
        } else {
            if ((how & 0xffff0000) == 0 || g_chest_size < number) {
                break;
            }
            x = number < 10 ? 30 : 29;
            if (cursor == y) {
                number_draw(number, x, y, 0x1000);
            } else {
                number_draw(number, x, y, 0);
            }
        }
        number++;
        items++;
    }
    if ((how & 0xffff0000) == 0) {
        if (cursor == 23) {
            look = 0x1000;
        } else {
            switch (how & 0xc000) {
            case 0x4000:
                if (brand_fits(with, 0)) {
                    look = 0;
                } else {
                    look = 0x3000;
                }
                break;
            case 0x8000:
                if (parasite_takes(with, 0)) {
                    look = 0;
                } else {
                    look = 0x3000;
                }
                break;
            default:
                look = 0;
                break;
            }
        }
        text_draw(TEXT(0x5a6), 25, 24, look, 0);
    }
}

/* Can the brand "with" be used on this item (0 = on the player)? The brand 0x90c takes a brand off again. */
u16 brand_fits(Item *with, Item *item) {
    u16 on, bit;
    s32 brand;
    if (with == 0 || with == item) {
        return 0;
    }
    if (with->id == 0x90c) {
        if (item == 0) {
            brand = g_brand;
            return brand;
        }
        brand = item->brand;
        return brand;
    }
    on = *item_info(with->id)->values;
    if (item == 0) {
        brand = !g_brand;
        return brand && (on & 0x2000);
    }
    if (item->id == 0x201) {
        return 0;
    }
    bit = item_bit(item->id);
    brand = !item->brand;
    return brand && (on & bit);
}

/* Can the parasite live on this item (0 = the player)? */
s32 parasite_takes(Item *parasite, Item *item) {
    u16 bits = item_use_bits(parasite);
    u16 bit;
    s32 made, result;
    u16 *values;
    if (parasite == item) {
        return 0;
    }
    if (parasite->id == 0xd17) {
        bits &= 0x1000;
    }
    if (item == 0) {
        result = bits & 0x2000;
    } else {
    switch (parasite->id) {
    case 0xd15:
        if ((item->id & 0xff00) == PARASITE && item->id != 0xd17) {
            return 1;
        }
        break;
    case 0xd14:
        if ((item->id & 0xff00) == PARASITE) {
            return 1;
        }
        break;
    case 0xd16:
        if (item->id == 0xd17) {
            return 1;
        }
        break;
    case 0xd17:
        if (item->id == 0xd16 || item->id == 0xd14) {
            return 1;
        }
        return 0;
    case 0xd12:
        if (item->flags & 0x8000) {
            return 0;
        }
        return 1;
    case 0xd13:
        if ((values = item_info(item->id)->values) == 0 || *values == 0) {
            return 0;
        }
        break;
    }
    if ((item->id & 0xff00) == PARASITE) {
        if (parasite_is_mixed(parasite) && parasite_is_mixed(item)) {
            s32 other, both;
            both = item_two_ids(parasite);
            other = item_two_ids(item);
            if (both == other) {
                return 1;
            }
            /* the two ids the other way round */
            result = other << 16;
            other = ((u32)other >> 16) | result;
            if (both == other) {
                return 1;
            }
            return 0;
        }
        if (parasite_is_mixed(parasite) || parasite_is_mixed(item)) {
            if (((parasite->kinds & item->kinds) && item->id != 0xd17) || item->id == 0xd14 || item->id == 0xd15) {
                return 1;
            }
            return 0;
        }
    }
    bit = item_bit(item->id);
    made = item_use_kinds(parasite);
    if ((bit & 0x1000) && (bits & 0x1000) && made) {
        result = made & item_kind_bit(item->id);
    } else {
        result = bits & bit;
    }
    }
    return result;
}

/* An item's name, and how many or how good. Returns where it ends. */
u16 item_name_draw(Item *item, u16 x, u16 y, s32 look) {
    s32 both;
    if (item->flags & 0x8000) {
        if ((item->id & 0xff00) == PARASITE && item->id != 0xd17 && parasite_is_mixed(item)) {
            both = item_two_ids(item);
            x = text_draw(item_text((u16)(both & 0xffff)), x, y, look, 0);
            x -= 2;
            return text_draw(item_text((u16)((u32)both >> 16 & 0xffff)), x, y, look, 0);
        }
        x = text_draw(item_text(item->id), x, y, look, 0);
        switch (item->id & 0xff00) {
        case RIFLE:
            text_set_number((u16)item->bonus);
            x = text_draw(TEXT(0x9be), x, y, look, 0);
            break;
        case HEART:
        case FLESH:
            if (item->flags & 0x1000) {
                x = text_draw(TEXT(0x1014), x, y, look, 0);
            }
            break;
        case BONE:
            label_draw(&g_digits[TIMES], x, y + 1, 1, look | 1);
            x++;
            number_draw((u16)item->bonus, x, y, look);
            x += 2;
            break;
        case PARASITE:
            if (item->id == 0xd14) {
                label_draw(&g_digits[UNKNOWN_SIGN], x, y + 1, 1, look | 1);
                x++;
                number_draw((u16)item->bonus, x, y, look);
                x += 2;
            }
            break;
        }
        return x;
    }
    return text_draw(g_unknown_names[(u16)(((item->id & 0xff00) >> 8) - 1)], x, y, look, 0);
}

void bag_draw(u16 place, s32 how) {
    Item *with;
    if (how & 0xc000) {
        with = bag_item(g_bag_place);
    } else {
        with = 0;
    }
    item_list_draw(place, how, g_bag, with);
}

/* What is said below about the item that is pointed at; how: 0xd12 = open it?, 0x4000 = burn a brand in, 0x8000 = use a parasite. */
void item_line_draw(u16 place, u16 how) {
    Item *item;
    s32 what;
    u16 x;
    screen_clear(1, 12, 23, 26);
    text_set_font(62);
    if (how & 0xc000) {
        x = item_name_draw(bag_item(g_bag_place), 3, 12, 0);
        text_draw(TEXT(0xaa), x, 12, 0, 0);
    }
    if ((place & 0xff) != 0xff) {
        item = bag_item(place);
        if (how == 0xd12) {
            what = 1;
        } else if (how & 0x4000) {
            what = 2;
        } else if (how & 0x8000) {
            what = 3;
        } else {
            what = 0;
        }
        item_about_draw(item, what);
    }
}

/* What is said about an item, or with item 0 about the player. how: 0x8000 = only its values. */
void item_about_draw(Item *item, s32 how) {
    ItemPower power;
    ItemInfo *info;
    u16 part;
    u16 x;
    u16 y;
    u16 id;
    u16 number;
    if (item) {
        if (how == 0) {
            if (item_is_known(item->id) && (item->flags & 0x8000)) {
                text_draw(TEXT(0xa4), 3, 14, 0x1000, 0);
                x = 5;
            } else {
                x = 4;
            }
        } else {
            x = 3;
        }
        x = item_name_draw(item, x, 14, 0x1000);
        if ((how & 0x7fff) == 1) {
            text_draw(TEXT(0x2b6), x, 14, 0x1000, 0);
        } else if ((how & 0x7fff) == 2) {
            text_draw(TEXT(0x502), x, 14, 0, 0);
        } else if ((how & 0x7fff) == 3) {
            text_draw(TEXT(0x404), x, 14, 0, 0);
        }
        if (item->flags & 0x8000) {
            number = 1;
        } else {
            number = 0;
        }
    } else {
        if ((how & 0x7fff) == 2 || (how & 0x7fff) == 3) {
            text_draw(TEXT(0x5a6), 4, 14, 0x1000, 0);
            if ((how & 0x7fff) == 2) {
                text_draw(TEXT(0x502), 8, 14, 0, 0);
            } else if ((how & 0x7fff) == 3) {
                text_draw(TEXT(0x404), 8, 14, 0, 0);
            }
        } else if (g_about_page == 0) {
            x = text_draw(TEXT(0x5c), 3, 16, 0, 0);
            x = text_draw(TEXT(0xa0), x, 16, 0, 0);
            y = 16;
            number = (u32)g_player.flags >> 16;
            number &= 0xfff8;
            id = 0;         /* here: 1 after a word, 2 when a dot is due before the next */
            while (number) {
                if (number & 0x100) {
                    x = text_draw(TEXT(0x62), x, y, 0, 0);
                    number &= 0xfeff;
                    id = 1;
                } else if (number & 0x200) {
                    if (id & 1) {
                        id = 2;
                    } else {
                        x = text_draw(TEXT(0x66), x, y, 0, 0);
                        number &= 0xfdff;
                        id = 1;
                    }
                } else if (number & 0x400) {
                    if (id & 1) {
                        id = 2;
                    } else {
                        x = text_draw(TEXT(0x6c), x, y, 0, 0);
                        number &= 0xfbff;
                        id = 1;
                    }
                } else if (number & 0x800) {
                    if (id & 1) {
                        id = 2;
                    } else {
                        x = text_draw(TEXT(0x70), x, y, 0, 0);
                        number &= 0xf7ff;
                        id = 1;
                    }
                } else if (number & 0x1000) {
                    if (id & 1) {
                        id = 2;
                    } else {
                        x = text_draw(TEXT(0x82), x, y, 0, 0);
                        number &= 0xefff;
                        id = 1;
                    }
                } else if (number & 0x2000) {
                    if (id & 1) {
                        id = 2;
                    } else {
                        x = text_draw(TEXT(0x76), x, y, 0, 0);
                        number &= 0xdfff;
                        id = 1;
                    }
                } else if (number & 0x4000) {
                    if (id & 1) {
                        id = 2;
                    } else {
                        x = text_draw(TEXT(0x7c), x, y, 0, 0);
                        number &= 0xbfff;
                        id = 1;
                    }
                }
                if (id == 2) {
                    x = text_draw(TEXT(0xa4), x, y, 0, 0);
                    id = 0;
                }
                if (x > 16) {
                    x = 3;
                    y += 2;
                }
            }
            if (g_game_flags & 4) {
                if (id == 1) {
                    x = text_draw(TEXT(0xa4), x, y, 0, 0);
                }
                if (x > 16) {
                    x = 3;
                    y += 2;
                }
                x = text_draw(TEXT(0x92), x, y, 0, 0);
            }
            if (x == 9 && y == 16) {
                text_draw(TEXT(0x9a), x, y, 0, 0);
            }
            number = g_progress.tries - 1;
            if ((s16)number < 0) {
                text_draw(TEXT(0xa8), 15, 22, 0, 0);
                text_set_number((u16)-number);
            } else {
                if (number) {
                    text_draw(TEXT(0xa6), 15, 22, 0, 0);
                }
                text_set_number(number);
            }
            text_draw(g_number_text, 17, 22, 0, 0);
        }
        number = 1;
    }
    if (number) {
        if (g_about_page) {
            if ((part = item_part_at(item, g_about_page)) != 0) {
                info = item_info(part);
                text_draw(TEXT(*info->text), 4, 16, 0x1000, 0);
                y = 18;
            } else {
                info = 0;
            }
        } else {
            part = 0;
            if (item) {
                part = item->id;
                info = item_info(part);
            } else {
                info = 0;
            }
            y = 16;
        }
        id = part;
        switch (part & 0xff00) {
        case SWORD:
            power.power = 0;
            power.attack = 0;
            weapon_power(&power, item, 0);
            x = text_draw(TEXT(0x5c4), 3, 16, 0, 0);
            text_set_number(power.power);
            x = text_draw(g_number_text, x, 16, 0, 0);
            if (power.attack > 0) {
                x = text_draw(TEXT(0x5c8), x, 16, 0, 0);
                text_set_number((u16)power.attack);
                text_draw(g_number_text, x, 16, 0, 0);
            } else if (power.attack < 0) {
                x = text_draw(TEXT(0x5ca), x, 16, 0, 0);
                text_set_number((u16)-power.attack);
                text_draw(g_number_text, x, 16, 0, 0);
            }
            y += 2;
            break;
        case COAT:
            power.power = 0;
            power.defence = 0;
            coat_power(&power, item, 0);
            x = text_draw(TEXT(0x9c6), 3, 16, 0, 0);
            text_set_number(power.power);
            x = text_draw(g_number_text, x, 16, 0, 0);
            if (power.defence > 0) {
                x = text_draw(TEXT(0x5c8), x, 16, 0, 0);
                text_set_number((u16)power.defence);
                text_draw(g_number_text, x, 16, 0, 0);
            } else if (power.defence < 0) {
                x = text_draw(TEXT(0x5ca), x, 16, 0, 0);
                text_set_number((u16)-power.defence);
                text_draw(g_number_text, x, 16, 0, 0);
            }
            y += 2;
            break;
        }
        if (!(how & 0x8000)) {
            if (info) {
                if (g_about_page == 0) {
                    if ((item->id & 0xff00) == PARASITE && item->id != 0xd17 && parasite_is_mixed(item)) {
                        text_draw(TEXT(*info->text), 4, y, 0x1000, 0);
                        y += 2;
                    }
                }
                switch (part) {
                case 0x108:
                case 0x109:
                case 0x10a:
                    number = (u16)((s16 *)info->values)[5];
                    break;
                case 0x307:
                case 0x308:
                case 0x309:
                    number = (u16)((s16 *)info->values)[3];
                    break;
                case 0x402:
                case 0x403:
                case 0x405:
                    number = item->bonus;
                    break;
                case 0x501:
                    number = info->values[0];
                    break;
                case 0x601:
                case 0x602:
                case 0x604:
                    number = info->values[0];
                    break;
                case 0xd05:
                    if (item) {
                        number = item->hp_more;
                    } else {
                        number = g_parasite_hp;
                    }
                    break;
                case 0xd06:
                    if (item) {
                        number = item->vt_more;
                    } else {
                        number = g_parasite_vt;
                    }
                    break;
                case 0xd07:
                    if (item) {
                        number = item->attack_more;
                    } else {
                        number = g_parasite_attack;
                    }
                    break;
                case 0xd08:
                    if (item) {
                        number = item->defence_more;
                    } else {
                        number = g_parasite_defence;
                    }
                    break;
                case 0xd09:
                    if (item) {
                        number = item->critical_more;
                    } else {
                        number = g_parasite_critical;
                    }
                    break;
                case 0xd17:
                    id = item->real_id | 0xd00;
                    info = item_info(id);
                    x = text_draw(TEXT(*info->text), 3, y, 0, 0);
                    x -= 2;
                    if (parasite_is_mixed(item)) {
                        number = item->id;
                        item->id = id;
                        info = item_info((u16)((u32)item_two_ids(item) >> 16 & 0xffff));
                        item->id = number;
                        x = text_draw(TEXT(*info->text), x, y, 0, 0);
                        x -= 2;
                    }
                    info = item_info(0xd17);
                    text_draw(TEXT(*info->text), x, y, 0, 0);
                    number = 0xffff;
                    break;
                default:
                    number = 0;
                    break;
                }
                if (number != 0xffff) {
                    text_set_number(number);
                    text_draw(TEXT(info->text[1]), 3, y, 0, 0);
                }
            }
            number = item_part_at(item, 0);
            if (number) {
                if (g_about_page) {
                    label_draw(g_arrow_left, 1, 14, 2, 2);
                    if (g_about_page == number) {
                        label_draw(g_no_mark, 21, 14, 2, 2);
                    } else {
                        label_draw(g_arrow_right, 21, 14, 2, 2);
                        if (g_pad.pressed == 8) {
                            sound_play(0xaa09, 0, 0);
                            g_about_page++;
                        }
                    }
                    if (g_pad.pressed == 4) {
                        sound_play(0xaa09, 0, 0);
                        g_about_page--;
                    }
                } else {
                    label_draw(g_no_mark, 1, 14, 2, 2);
                    label_draw(g_arrow_right, 21, 14, 2, 2);
                    if (g_pad.pressed == 8) {
                        sound_play(0xaa09, 0, 0);
                        g_about_page++;
                    }
                }
            } else {
                label_draw(g_no_mark, 1, 14, 2, 2);
                label_draw(g_no_mark, 21, 14, 2, 2);
            }
        }
    } else if (!(how & 0x8000)) {
        text_draw(TEXT(0x5ba), 3, 16, 0, 0);
    }
}

/* The n-th thing that is on an item or the player: the number of its brand, or of what has been added to it. If there are
 * fewer (n = 0): how many. */
u16 item_part_at(Item *item, s32 n) {
    u16 count = 0;
    u16 brand;
    s32 own, bit, kinds;
    u16 some;
    if (item) {
        brand = item->brand;
    } else {
        brand = g_brand;
    }
    if (brand) {
        count++;
        if (count == n) {
            return brand | 0x900;
        }
    }
    if (item) {
        if (item->id == 0xd17) {
            return count;
        }
        own = item_kind_bit(item->id);
        some = item->parasite;
        kinds = item->kinds;
    } else {
        own = 0;
        some = g_parasite;
        kinds = g_parasite_kinds;
    }
    if (some) {
        for (bit = 1;; bit <<= 1) {
            if ((kinds & bit) && bit != own) {
                count++;
                if (count == n) {
                    return parasite_of_bit(bit);
                }
            }
            if (bit & 0x400000) {
                break;
            }
        }
    }
    return count;
}

/* The first line of the list that can be chosen; 0xff = none. */
void list_first(u16 *place, u16 how) {
    u16 at = 0;
    u16 up = 0;
    u16 n, line;
    for (n = 0; n < 11; n++) {
        if (list_can_choose(n, how)) {
            at = n;
            break;
        }
    }
    if (n == 11) {
        for (n = 0; n < 11; n++) {
            if (list_can_choose(n + 0xa00, how)) {
                at = n;
                up = 10;
                break;
            }
        }
        if (n == 11) {
            at = 0xff;
        }
    }
    *place = at | (up << 8);
}

s32 list_can_choose(u16 place, u16 how) {
    Item *item = bag_item(place);
    Item *with;
    if (item && item->id == 0) {
        return 0;
    }
    with = bag_item(g_bag_place);
    if (how & 0x4000) {
        return brand_fits(with, item);
    }
    if (how & 0x8000) {
        return parasite_takes(with, item);
    }
    return 1;
}

/* Moves the pointer in the list by the buttons and draws the list. 1 = there is nothing to choose. */
s32 list_move(u16 *place, u16 how) {
    u16 line = *place & 0xff;
    u16 up = *place >> 8;
    u16 way, n, base, held;
    if (g_pad.pressed == 0x8000 || g_pad.stick_pressed == 0x8000) {
        if (up) {
            sound_play(0xaa09, 0, 0);
            g_scene_fade = 0;
            up = 0;
            line = 0;
            g_about_page = 0;
        }
    } else if (g_pad.pressed == 0x2000 || g_pad.stick_pressed == 0x2000) {
        if (up == 0 && g_bag[10].id) {
            sound_play(0xaa09, 0, 0);
            g_scene_fade = 0;
            up = 10;
            line = 0;
            g_about_page = 0;
        }
    }
    n = 0;
    way = (g_pad.pressed | g_pad.stick_pressed) & 0x5000;
    held = (g_pad.held | g_pad.stick_held) & 0x5000;
    if (held == g_held_way && (g_scene_fade & 0x80)) {
        if (g_scene_fade & 0x7f) {
            g_scene_fade--;
        }
    } else {
        g_scene_fade = 0;
    }
    if ((way & 0x5000) || g_scene_fade == 0x80) {
        g_about_page = 0;
        if (way & 0x5000) {
            g_held_way = way;
            g_scene_fade = 0x85;
        } else {
            way = g_held_way;
        }
        if (way & 0x1000) {
            for (n = 0; n < 11; n++) {
                if (line == 0) {
                    line = 10;
                } else {
                    line--;
                }
                if (list_can_choose(line + (up << 8), how)) {
                    break;
                }
            }
        } else if (way & 0x4000) {
            for (n = 0; n < 11; n++) {
                if (line == 10) {
                    line = 0;
                } else {
                    line++;
                }
                if (list_can_choose(line + (up << 8), how)) {
                    break;
                }
            }
        }
        if (n < 11) {
            sound_play(0xaa09, 0, 0);
        }
    } else {
        base = up << 8;
        if (list_can_choose(line + base, how) == 0) {
            for (n = 0; n < 11; n++) {
                if (list_can_choose(n + base, how)) {
                    line = n;
                    break;
                }
            }
        }
    }
    if (n == 11 || line >= 11) {
        n = 1;
        line = 0xff;
    } else {
        n = 0;
    }
    *place = line | (up << 8);
    bag_draw(*place, how);
    return n;
}

/* Which items a parasite takes, or a brand goes on: one bit for each kind of item. */
u16 item_use_bits(Item *item) {
    s32 both;
    u16 bits;
    if (parasite_is_mixed(item)) {
        both = item_two_ids(item);
        bits = *item_info((u16)(both & 0xffff))->values;
        bits |= *item_info((u16)((u32)both >> 16 & 0xffff))->values;
    } else {
        bits = *item_info(item->id)->values;
    }
    return bits;
}

s32 item_use_kinds(Item *item) {
    s32 both, bits;
    if (parasite_is_mixed(item)) {
        both = item_two_ids(item);
        bits = ((s32 *)item_info((u16)(both & 0xffff))->values)[1];
        bits |= ((s32 *)item_info((u16)((u32)both >> 16 & 0xffff))->values)[1];
    } else {
        bits = ((s32 *)item_info(item->id)->values)[1];
    }
    return bits;
}
