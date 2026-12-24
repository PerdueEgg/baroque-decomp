#include "globals.h"

/* The bottom of the screen: level, health (HP) and vitality (VT), as numbers and as bars drawn into tiles.
 * Vitality goes down all the time; without any, health does. */

#define GAUGE_MAP ((u16 *)0x801d7800)
#define HP_TILES 0x801acc00
#define VT_TILES 0x801ad000

extern __declspec(data) s16 g_hp, g_hp_max, g_vt, g_vt_max;
extern __declspec(data) u16 g_level;
extern u16 g_gauge_place, g_gauge_time, g_gauge_state;
extern u16 g_vt_before, g_hp_before;
extern u16 g_frames_to_check, g_recovery_part, g_vt_part, g_hunger_part;
extern __declspec(data) u16 g_recovery, g_coat, g_wing;
extern __declspec(data) u8 g_brand;
extern __declspec(data) s32 g_level_tiles[], g_level_digit_tiles[];
extern __declspec(data) u16 g_gauge_digit_tiles[];
extern u8 g_level_frame_tiles[];
extern void bag_tiles_copy(s32 tiles, s32 x, s32 y, s32 w, u16 h);
extern void number_to_digits(u32 number, u8 *digits, s32 count);
extern void bars_draw_picture(void);
extern void vt_tell(void);
extern void health_check(Actor *actor);
extern void vt_change(s16 amount);          /* 0x800e880c */

void bar_position(u32 **tiles, u16 *bit, u16 value);
void gauge_draw_number(u16 now, u16 most, u16 place, u16 color);
void hp_bar_trim(void);
void vt_bar_trim(void);
void bar_draw(u32 *tiles, u16 from, u16 to, u16 how);
void bar_get_color(u32 *rows, u16 how);

void gauge_draw_level(s32 a0, u16 level);
/* Turns the bytes of a word round: the Saturn's numbers are the other way about. */
void swap_bytes(u8 *p) {
    u8 t = p[0];
    p[0] = p[3];
    p[3] = t;
    t = p[1];
    p[1] = p[2];
    p[2] = t;
}

/* The words "HP" and "VT". */
void gauge_draw_names(u16 hp_color, u16 vt_color) {
    u16 *map = GAUGE_MAP;
    map += 0x89;
    map[0] = hp_color + 0x420;
    map[1] = hp_color + 0x421;
    map[2] = hp_color + 0x440;
    map[6] = hp_color + 0x441;
    map = GAUGE_MAP;
    map += 0x109;
    map[0] = vt_color + 0x430;
    map[1] = vt_color + 0x431;
    map[2] = vt_color + 0x440;
    map[6] = vt_color + 0x441;
}

void gauge_draw_level(s32 a0, u16 level) {
    u8 digits[4];
    bag_tiles_copy(a0, 3, 2, 6, 6);
    if (level < 10) {
        bag_tiles_copy(*(g_level_tiles + (level - 1)), 4, 4, 4, 2);
    } else {
        number_to_digits(level, digits, 2);
        bag_tiles_copy(g_level_digit_tiles[digits[0] + 9], 4, 4, 2, 2);
        bag_tiles_copy(g_level_digit_tiles[digits[1]], 6, 4, 2, 2);
    }
}

void hp_add(u16 amount) {
    hp_bar_trim();
    bar_draw((u32 *)HP_TILES, 0, g_hp, 0x80);
    g_hp_before = g_hp;
    heal(g_actors, (s16)amount);
    g_gauge_state &= ~2;
    g_gauge_state |= 5;
}

void hp_take(u16 amount) {
    u32 *tiles;
    u16 bit;
    hp_bar_trim();
    if (g_gauge_state & 1) {
        bar_draw((u32 *)HP_TILES, 0, g_hp, 0x80);
    }
    g_hp_before = g_hp;
    heal(g_actors, (s16)(amount * -1));
    if (amount >= 5) {
        tiles = (u32 *)HP_TILES;
        bar_position(&tiles, &bit, g_hp);
        bar_draw(tiles, g_hp, g_hp_before, bit | 0x200);
        g_hp_before |= 0x8000;
    }
    g_gauge_state &= ~1;
    g_gauge_state |= 6;
}

void vt_add(u16 amount) {
    vt_bar_trim();
    bar_draw((u32 *)VT_TILES, 0, g_vt, 0x80);
    g_vt_before = g_vt;
    vt_change(amount);
    g_gauge_state &= ~0x10;
    g_gauge_state |= 0x28;
}

void vt_take(u16 amount) {
    vt_bar_trim();
    if (g_gauge_state & 8) {
        bar_draw((u32 *)VT_TILES, 0, g_vt, 0x80);
    }
    g_vt_before = g_vt;
    vt_change(amount * -1);
    g_gauge_state &= ~8;
    g_gauge_state |= 0x30;
}

/* Clears the part of the bar above the present value. */
void hp_bar_trim(void) {
    u16 bit;
    u32 *tiles = (u32 *)HP_TILES;
    bar_position(&tiles, &bit, (u16)g_hp);
    bar_draw(tiles, g_hp, g_hp_max, bit | 0x400);
}

void vt_bar_trim(void) {
    u16 bit;
    u32 *tiles = (u32 *)VT_TILES;
    bar_position(&tiles, &bit, (u16)g_vt);
    bar_draw(tiles, g_vt, g_vt_max, bit | 0x400);
}

/* The tile and the bit in it for a value: four points are one dot. */
void bar_position(u32 **tiles, u16 *bit, u16 value) {
    u16 n;
    value >>= 2;
    *tiles += value & 0xfff8;
    value &= 7;
    for (n = 0x80; value; value--) {
        n >>= 1;
    }
    *bit = n;
}

/* Hunger, so to speak: every frame. */
void vitality_update(void) {
    u16 rate;
    s32 second;
    if (!(g_player.flags & 0x1000) && g_frames_to_check == 0) {
        g_recovery_part += g_recovery;
        if (g_recovery_part >= 0x40) {
            g_recovery_part -= 0x40;
            second = 1;
        } else {
            second = 0;
        }
        if (g_wing == 13) {
            if (second) {
                vt_add(1);
            }
        } else if (g_vt != 0) {
            rate = 0x100;
            if (g_coat == 12) {
                rate += 0x80;
            }
            if (g_wing == 1) {
                rate -= rate >> 2;
            }
            if (g_brand == 2) {
                rate >>= 1;
            }
            if ((s16)rate < 0) {
                rate = 0;
            }
            g_vt_part += rate;
            if ((s16)g_vt_part >= 0x300) {
                g_vt_part -= 0x300;
                vt_take(1);
                vt_tell();
            }
        }
        if (g_vt != 0) {
            if (second && !(g_player.flags & POISONED)) {
                hp_add(1);
            }
        } else {
            g_hunger_part += 0x100;
            if (g_hunger_part >= 0x200) {
                g_hunger_part -= 0x200;
                hp_take(1);
                if (g_hp == 0) {
                    g_player.flags |= 0x1000;
                    health_check(g_actors);
                }
            }
        }
    }
}

void gauge_draw_all(void) {
    u16 n;
    u16 *map = GAUGE_MAP;
    u16 tile;
    u32 *hp;
    u32 *vt;
    for (n = 0; n < 0x1000; n++) {
        *map++ = 0x400;
    }
    map = GAUGE_MAP;
    map += 0x94;
    tile = 0x25a0;
    for (n = 0; n < 0x20; n++) {
        *map++ = tile++;
    }
    map = GAUGE_MAP;
    map += 0x114;
    tile = 0x35c0;
    for (n = 0; n < 0x20; n++) {
        *map++ = tile++;
    }
    gauge_draw_level((s32)g_level_frame_tiles, g_level);
    gauge_draw_names(0x2000, 0x2000);
    gauge_draw_number(g_hp, g_hp_max, 0x80, 0x2000);
    gauge_draw_number(g_vt, g_vt_max, 0x100, 0x3000);
    hp = (u32 *)HP_TILES;
    vt = (u32 *)VT_TILES;
    for (n = 0; n < 0x100; n++) {
        *hp++ = 0;
        *vt++ = 0;
    }
    bar_draw((u32 *)HP_TILES, 0, g_hp_max, 0x480);
    bar_draw((u32 *)HP_TILES, 0, g_hp, 0x80);
    bar_draw((u32 *)VT_TILES, 0, g_vt_max, 0x480);
    bar_draw((u32 *)VT_TILES, 0, g_vt, 0x80);
    vram_copy(0x25e08000, (void *)0x801a9800, 0x4000);
    colors_load(0x10, (void *)0x801ad420, 0x50, 2);
    bars_draw_picture();
    g_gauge_state = 0;
    g_gauge_time = 60;
    g_gauge_place = 0;
}

/* "now / most", three figures each. */
void gauge_draw_number(u16 now, u16 most, u16 place, u16 color) {
    u8 digits[4];
    s32 shown;
    u16 *map;
    if (place == 0x80) {
        if (g_player.flags & POISONED) {
            color = 0x5000;
        } else if (now < 34) {
            color = 0x4000;
        }
        gauge_draw_names(color, 0x2000);
    }
    map = GAUGE_MAP;
    map += place + 12;
    number_to_digits(now, digits, 3);
    shown = 0;
    if (digits[0]) {
        shown = 1;
        map[0] = color + 0x400 + g_gauge_digit_tiles[digits[0]];
    } else {
        map[0] = 0x400;
    }
    if (digits[1] || shown) {
        map[1] = color + 0x400 + g_gauge_digit_tiles[digits[1]];
    } else {
        map[1] = 0x400;
    }
    map[2] = color + 0x400 + g_gauge_digit_tiles[digits[2]];
    number_to_digits(most, digits, 3);
    shown = 0;
    if (digits[0]) {
        shown = 1;
        map[4] = color + 0x400 + g_gauge_digit_tiles[digits[0]];
    } else {
        map[4] = 0x400;
    }
    if (digits[1] || shown) {
        map[5] = color + 0x400 + g_gauge_digit_tiles[digits[1]];
    } else {
        map[5] = 0x400;
    }
    map[6] = color + 0x400 + g_gauge_digit_tiles[digits[2]];
}

#define SWAP_HALVES(n) ((((n) << 4) & 0xf0f0f0f0) | (((n) >> 4) & 0x0f0f0f0f))

/* Colors the bar from one value to another. how: the first dot (0x80 = the leftmost of a tile), the color (0x600)
 * and 0x100 = from right to left. A tile has eight rows of eight dots, four bits each. */
void bar_draw(u32 *tiles, u16 from, u16 to, u16 how) {
    u32 rows[8];
    u32 row;
    u32 keep;
    u16 bit;
    u16 n;
    from >>= 2;
    to >>= 2;
    if (from >= to) {
        return;
    }
    bar_get_color(rows, how);
    bit = 0x80;
    keep = 0xf0000000;
    while (!(how & bit)) {
        keep >>= 4;
        for (n = 0; n < 8; n++) {
            rows[n] >>= 4;
        }
        bit >>= 1;
    }
    keep = ~keep;
    while (from <= to) {
        for (n = 0; n < 8; n++) {
            row = tiles[n];
            swap_bytes((u8 *)&row);
            row = SWAP_HALVES(row);
            row = (row & keep) | rows[n];
            swap_bytes((u8 *)&row);
            tiles[n] = SWAP_HALVES(row);
        }
        if (how & 0x100) {
            for (n = 0; n < 8; n++) {
                rows[n] <<= 4;
            }
            keep = (keep << 4) | 0xf;
        } else {
            for (n = 0; n < 8; n++) {
                rows[n] >>= 4;
            }
            keep = (keep >> 4) | 0xf0000000;
        }
        if (keep == 0xffffffff) {
            bar_get_color(rows, how);
            if (how & 0x100) {
                tiles -= 8;
                keep = 0xfffffff0;
                for (n = 0; n < 8; n++) {
                    rows[n] >>= 28;
                }
            } else {
                tiles += 8;
                keep = 0x0fffffff;
            }
        }
        from++;
    }
}

/* The eight rows of a tile in one of the bar's three colors. */
void bar_get_color(u32 *rows, u16 how) {
    u32 row;
    u16 n;
    switch (how & 0x600) {
    case 0:
        for (n = 0; n < 8; n++) {
            row = *(u32 *)(n * 4 + 0x801a9a00);
            swap_bytes((u8 *)&row);
            rows[n] = SWAP_HALVES(row);
        }
        break;
    case 0x200:
        for (n = 0; n < 8; n++) {
            row = *(u32 *)(n * 4 + 0x801a9a20);
            swap_bytes((u8 *)&row);
            rows[n] = SWAP_HALVES(row);
        }
        break;
    case 0x400:
        for (n = 0; n < 8; n++) {
            row = *(u32 *)(n * 4 + 0x801a9820);
            swap_bytes((u8 *)&row);
            rows[n] = SWAP_HALVES(row);
        }
        break;
    }
}

extern __declspec(data) u16 g_region;
extern __declspec(data) Pad g_pad;
extern u8 g_big_letters[];                              /* 0x80063dbc */
extern s32 g_flip_to_level[], g_flip_to_floor[];        /* 0x8006428c, 0x800642a0: the pictures in between */
extern void vitality_update(void);
extern void bars_draw_hp(void);
extern void bars_draw_vt(void);

/* Everything at the bottom of the screen, once a frame. The bars go towards their values bit by bit; the number on the
 * left turns over between the level and the floor when no button has been pressed for a second. */
void gauge_update(void) {
    u32 *tiles;
    u16 bit;
    s32 changed = 0;
    u16 before;
    if (g_gauge_state & 0x1024) {
        if (g_gauge_state & 0x1004) {
            gauge_draw_number(g_hp, g_hp_max, 0x80, 0x2000);
        }
        if (g_gauge_state & 0x1020) {
            gauge_draw_number(g_vt, g_vt_max, 0x100, 0x3000);
        }
        changed = 1;
        g_gauge_state &= ~0x24;
    }
    if (!(g_gauge_state & 0x80)) {
        before = g_region & 0xff;
        if (before && before < 100) {
            if (g_pad.held | g_pad.stick_held) {
                if (g_gauge_state & 0x40) {
                    g_gauge_state |= 0x80;
                }
                g_gauge_time = 60;
            } else if (!(g_gauge_state & 0x40)) {
                g_gauge_time--;
                if (g_gauge_time == 0) {
                    g_gauge_state |= 0x80;
                    g_gauge_time = 60;
                }
            }
        }
    } else {
        if (g_gauge_place >= 5) {
            g_gauge_state ^= 0xc0;
            g_gauge_place = 0;
            if (g_gauge_state & 0x40) {
                if (g_gauge_state & 0x1000) {
                    g_gauge_state &= ~0x1000;
                    g_gauge_state |= 0x80;
                    bag_tiles_copy((s32)g_big_letters, 3, 2, 6, 6);
                } else {
                    gauge_draw_level((s32)g_big_letters, g_region & 0xff);
                }
            } else {
                gauge_draw_level((s32)g_level_frame_tiles, g_level);
            }
        } else {
            bag_tiles_copy(g_gauge_state & 0x40 ? g_flip_to_floor[g_gauge_place] : g_flip_to_level[g_gauge_place], 3, 2, 6, 6);
            g_gauge_place++;
        }
        changed = 1;
    }
    if (changed) {
        bars_draw_picture();
    }
    vitality_update();
    if (g_gauge_state & 1) {
        tiles = (u32 *)HP_TILES;
        bar_position(&tiles, &bit, g_hp_before);
        before = g_hp_before;
        g_hp_before += 16;
        if ((s16)g_hp_before > g_hp) {
            g_hp_before = g_hp;
            g_gauge_state &= ~1;
        }
        bar_draw(tiles, before, g_hp_before, bit);
        bars_draw_hp();
    } else if (g_gauge_state & 2) {
        if (g_hp_before & 0xf000) {
            g_hp_before -= 0x1000;
        } else {
            tiles = (u32 *)HP_TILES;
            bar_position(&tiles, &bit, g_hp_before);
            before = g_hp_before;
            g_hp_before -= 8;
            if ((s16)g_hp_before < g_hp) {
                g_hp_before = g_hp;
                g_gauge_state &= ~2;
            }
            bar_draw(tiles, g_hp_before, before, bit | 0x500);
        }
        bars_draw_hp();
    }
    if (g_gauge_state & 8) {
        tiles = (u32 *)VT_TILES;
        bar_position(&tiles, &bit, g_vt_before);
        before = g_vt_before;
        g_vt_before += 16;
        if ((s16)g_vt_before > g_vt) {
            g_vt_before = g_vt;
            g_gauge_state &= ~8;
        }
        bar_draw(tiles, before, g_vt_before, bit);
        bars_draw_vt();
    } else if (g_gauge_state & 0x10) {
        tiles = (u32 *)VT_TILES;
        bar_position(&tiles, &bit, g_vt_before);
        before = g_vt_before;
        g_vt_before -= 8;
        if ((s16)g_vt_before < g_vt) {
            g_vt_before = g_vt;
            g_gauge_state &= ~0x10;
        }
        bar_draw(tiles, g_vt_before, before, bit | 0x500);
        bars_draw_vt();
    }
}
