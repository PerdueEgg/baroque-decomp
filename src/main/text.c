#include "globals.h"

/* Text: glyphs are drawn into GLYPHS, and TILE_MAP says where each one goes on the screen. */

extern u16 g_text_tile;             /* 0x80068de6 */
extern u8 *g_text;                  /* 0x80068de8: what is being written; 0 = nothing */
extern u16 g_text_blank;            /* 0x80068de4: the empty tile */
extern u16 g_text_wait, g_text_left_wait, g_text_speed;
extern u16 g_text_x, g_text_y, g_text_left;     /* 0x80068df8, f6, fa */
extern s32 g_text_number;
extern u16 g_text_color;
extern s32 g_glyph;                 /* 0x80068e08: where the next letter is drawn, */
extern u16 g_glyph_tile;            /* 0x80068e02: and the number of its tile */
extern u16 g_text_digits, g_digits;    /* 0x80068e06 */
extern s32 g_text_shown;
extern __declspec(data) u16 g_glyph_numbers[], g_glyph_tiles[], g_message_fonts[];
extern __declspec(data) Pad g_pad;
extern void colors_load(s32 a0, void *a1, s32 a2, s32 a3);
void changes_make();
void talk_end(void);
void text_write(s32 flags);
u16 text_next_tile(s32 keep);
extern void glyph_draw(s32 letter);
extern void number_to_digits(u32 number, u8 *digits, s32 count);
extern u16 g_message_x;             /* 0x80068e0c .. e10; names not certain */
extern u16 g_message_y;
extern u16 g_message_wait;

void message_clear(void) {
    u16 n;
    u16 *map;
    map = MESSAGE_MAP;
    n = 0x200;
    do {
        *map++ = 0;
    } while (--n);
    g_message_wait = 0;
    g_message_y = 0;
    g_message_x = 0;
}

u16 text_get_tile(void) {
    return g_text_tile;
}

void text_set_speed(s16 a0) {
    g_text_speed = a0;
    g_text_left_wait = 0;
}

void text_set_wait(u16 a0) {
    g_text_wait = a0;
}

u16 text_waiting(void) {
    return g_text_wait;
}

void text_erase(u16 x0, u16 y0, u16 x1, u16 y1) {
    text_clear(x0, y0, x1, y1);
    vram_copy(0x25e40000, TILE_MAP, 0x2000);
    g_text_tile = 0;
}

void message_update(void) {
    if (g_message_wait != 0) {
        g_message_wait--;
        if (g_message_wait == 0) {
            message_scroll();
            vram_copy(0x25e48400, MESSAGE_MAP, 0x400);
        }
    }
}

void text_flush(void) {
    vram_copy(0x25e00000, GLYPHS, 0x5400);
    vram_copy(0x25e40000, TILE_MAP, 0x2000);
}

/* Moves the lines of the message window up by one (two rows of tiles) and empties the last. */
void message_scroll(void) {
    u16 n;
    u16 *to = MESSAGE_MAP;
    u16 *from = MESSAGE_MAP + 0x80;
    for (n = 0; n < 0x180; n++) {
        *to = *from;
        to++;
        from++;
    }
    for (n = 0; n < 0x80; n++) {
        *to++ = 0;
    }
    if (g_message_x != 0) {
        g_message_x -= 2;
        g_message_wait = 15;
    }
}

/* Empties the glyphs and the map. */
void text_init(void) {
    u16 i;
    s32 *glyph, *p;
    g_text = 0;
    g_text_tile = 0;
    g_text_blank = 0;
    glyph = (s32 *)GLYPHS;
    for (i = 0; i < 8; i++) {
        p = glyph;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p = 0;
        glyph += 32;
    }
    text_clear(0, 0, 0x3f, 0x3f);
    g_glyph_numbers[0] = 0;
    g_glyph_tiles[0] = g_text_blank;
    for (i = 1; i < 0x100; i++) {
        g_glyph_tiles[i] = 0xffff;
        g_glyph_numbers[i] = 0xffff;
    }
    g_text_shown = 0;
    vram_copy(0x25e00000, GLYPHS, 0x5400);
    vram_copy(0x25e40000, TILE_MAP, 0x2000);
    colors_load(0, (void *)0x801ad400, 16, 1);
    message_clear();
}

void text_clear(u16 x0, u16 y0, u16 x1, u16 y1) {
    u16 *tile;
    u16 y;
    u16 x;
    for (y = y0; y <= y1; y++) {
        tile = (u16 *)TILE_MAP;
        tile += (y << 6) + x0;
        for (x = x0; x <= x1; x++) {
            *tile = g_text_blank;
            tile++;
        }
    }
}

void text_set_font(s32 font) {
    font = (u16)(font + 1u);
    font = (u16)(font << 2);
    g_glyph = font;
    g_glyph_tile = g_text_blank + font;
}

/* One frame of a text that writes itself letter by letter. */
void text_update(void) {
    long saved;
    message_update();
    if (g_text_tile) {
        if (g_text == 0) {
            changes_make(g_text_tile);
            if (g_text_wait) {
                g_text_wait--;
                if ((g_pad.pressed & g_state.buttons[0]) && !(g_text_tile & 0x20)) {
                    g_text_wait = 0;
                }
                if (g_text_wait == 0) {
                    if (!(g_text_tile & 0x10)) {
                        text_erase(0, 0, 0x3f, 0x3f);
                        talk_end();
                    } else {
                        saved = g_text_shown;
                        talk_end();
                        g_text_shown = saved;
                    }
                }
            } else if ((g_pad.pressed & g_state.buttons[0]) && !(g_text_tile & 0x20)) {
                if (!(g_text_tile & 0x10)) {
                    text_erase(0, 0, 0x3f, 0x3f);
                    talk_end();
                } else {
                    saved = g_text_shown;
                    talk_end();
                    g_text_shown = saved;
                }
            }
        } else {
            if ((g_pad.pressed & g_state.buttons[0]) && !(g_text_tile & 0x20)) {
                text_set_speed(0);
            }
            if (g_text_left_wait == 0 || (g_text_left_wait--, g_text_left_wait == 0)) {
                g_text_left_wait = g_text_speed;
                if (g_text_tile & 6) {
                    text_write((u16)(g_text_tile & 8));
                }
                if (*g_text == 0xff) {
                    g_text = 0;
                }
                text_flush();
            }
        }
    }
}

/* Writes a text at once. x or y below 0: go on where the last one ended. */
u16 text_draw(u8 *text, s16 x, s16 y, s32 color, u16 flags) {
    g_text_color = color & 0xf000;
    g_text_color >>= 10;
    g_text = text;
    g_text_number = 0;
    if (x >= 0) {
        g_text_x = g_text_left = x;
    }
    if (y >= 0) {
        g_text_y = y;
    }
    g_text_tile = 2;
    g_text_speed = 0;
    text_write(flags);
    g_text = 0;
    return g_text_x;
}

/* Turns a number into what text_write writes for the number sign: 4 digits, 0xf = nothing. */
void text_set_number(u16 number) {
    u8 digits[4];
    number_to_digits(number, digits, 4);
    g_digits = 0xffff;
    if (digits[0]) {
        g_digits &= 0x0fff;
        g_digits |= digits[0] << 12;
    }
    if (digits[1] || g_digits != 0xffff) {
        g_digits &= 0xf0ff;
        g_digits |= digits[1] << 8;
    }
    if (digits[2] || g_digits != 0xffff) {
        g_digits &= 0xff0f;
        g_digits |= digits[2] << 4;
    }
    g_digits &= 0xfff0;
    g_digits |= digits[3];
    g_text_digits = g_digits;
}

/* Copies a rectangle of tiles into a map 64 wide. */
void tiles_copy(u16 *map, u16 *from, s32 add, s32 x, u16 y, u16 width, u16 height) {
    u16 i;
    map = &map[(y << 6) + x];
    do {
        for (i = 0; i < width; i++) {
            map[i] = *from++ + add;
        }
        map += 64;
    } while (--height);
}

/* Unpacks letters of 16 x 8 dots, two bits each, into tiles of the Saturn's order. */
void glyphs_unpack(u32 tile, u16 *from, u16 color, u16 count) {
    u32 *column;
    u32 dots;
    u32 bits;
    u32 ink;
    long row;
    u16 i;
    column = (u32 *)GLYPHS;
    column += ((long)(tile & ~0x1f) << 3) + (tile & 0x1f);
    do {
        row = (s32)column;
        for (i = 0; i < 8; i++) {
            bits = *from;
            dots = (u32)(bits & 0xc000) >> 14;
            dots |= (u32)(bits & 0x3000) >> 8;
            dots |= (u32)(bits & 0xc00) >> 2;
            dots |= (bits & 0x300) << 4;
            dots |= (bits & 0xc0) << 10;
            dots |= (bits & 0x30) << 16;
            dots |= (bits & 0xc) << 22;
            dots |= (bits & 3) << 28;
            ink = color;
            bits = 0xf;
            do {
                if (dots & bits) {
                    dots |= ink;
                }
                bits <<= 4;
                ink <<= 4;
            } while (bits);
            *(u32 *)row = (dots >> 16 & 0xffff) | (dots << 16 & 0xffff0000);
            row += 0x80;
            from++;
        }
        column++;
    } while (--count);
}

/* What a conversation changes in the game. One change comes with every text; the others are in a list. */
typedef struct { u16 what; s32 value; void *at; } Change;
extern u16 g_change_count;                              /* 0x80068eda: of the list */
extern s32 g_change_value;                              /* 0x80068edc */
extern void *g_change_at;                               /* 0x80068ee0 */
extern s32 g_change_actor;
extern void (*g_change_call)(s32 a0, s32 flags);
extern u16 g_change_flags;                              /* 0x80068eec: 0x8000 = it has been made */
extern u16 g_talk;                                      /* 0x80068eee: the number of the conversation */
extern __declspec(data) Change g_changes[];             /* 0x800c69ec */
typedef struct { u16 flags, part; u8 now[32], before[32]; } Talk;
extern __declspec(data) Talk g_talks[];                 /* 0x800bf6c0 */
extern __declspec(data) u16 g_talk_part_set;
extern __declspec(data) s32 g_talk_part;
void change_make(s32 what, s32 value, void *at);

/* The high byte says what is done, the sizes are 1, 2 and 4 bytes in turn. */
void change_make(s32 what, s32 value, void *at) {
    switch (what & 0xff00) {
    case 0x300: ++*(u8 *)at; break;
    case 0x400: ++*(u16 *)at; break;
    case 0x500: ++*(u32 *)at; break;
    case 0x600: *(u8 *)at = value; break;
    case 0x700: *(u16 *)at = value; break;
    case 0x800: *(s32 *)at = value; break;
    case 0x900: *(u8 *)at = *(u8 *)value; break;
    case 0xa00: *(u16 *)at = *(u16 *)value; break;
    case 0xb00: *(s32 *)at = *(s32 *)value; break;
    case 0xc00: *(u8 *)at |= (u16)(value & 0xff); break;
    case 0xd00: *(u16 *)at |= (u32)(value & 0xffff); break;
    case 0xe00: *(s32 *)at |= value; break;
    case 0xf00: *(u8 *)at &= ~((u8)(u16)(value & 0xff)); break;
    case 0x1000: *(u16 *)at &= ~((u16)(u32)(value & 0xffff)); break;
    case 0x1100: *(s32 *)at &= ~value; break;
    }
}

void changes_make(void) {
    s32 n;
    if (g_text_shown == g_text_number && !(g_change_flags & 0x8000)) {
        change_make(g_change_flags, g_change_value, g_change_at);
        for (n = 0; n < g_change_count; n++) {
            change_make(g_changes[n].what, g_changes[n].value, g_changes[n].at);
        }
        if (g_change_flags & 8) {
            g_talks[g_talk].flags = 0x8000;
        }
        if (g_change_flags & 4) {
            g_change_call(g_change_actor, g_change_flags);
        }
        if (g_change_flags & 2) {
            g_talks[g_talk].flags |= 0x8000;
        }
        g_change_flags |= 0x8000;
    }
}

/* When the text is over: how the conversation goes on next time. */
void talk_end(void) {
    if (g_text_shown == g_text_number) {
        if (g_talk_part_set) {
            g_talks[g_talk].part = g_talk_part;
        }
        switch (g_change_flags & 0x7f00) {
        case 0x100:
            g_talks[g_talk].part &= 0x7fff;
            g_talks[g_talk].part++;
            break;
        case 0x200:
            g_talks[g_talk].part = g_change_value;
            break;
        }
        if (g_change_flags & 1) {
            g_talks[g_talk].flags++;
        }
        g_change_flags = 0;
        g_change_count = 0;
        g_talk_part_set = 0;
        g_text_shown = 0;
    }
}

/* Writes the text as far as it goes: 0xfe = a new line, 0xff = the end. g_text_tile: bit 1 = from left to right,
 * otherwise from top to bottom. */
void text_write(s32 flags) {
    u16 tile;
    u16 *at;
    u16 *map;
    if (flags & 0x40) {
        map = MESSAGE_MAP;
    } else {
        map = (u16 *)TILE_MAP;
    }
    flags = (u16)(flags & 0xffbf);
    do {
        if (*g_text == 0xfe) {
            if (g_text_tile & 2) {
                g_text_x = g_text_left;
                g_text_y += 2;
            } else {
                g_text_y = g_text_left;
                g_text_x -= 2;
            }
            g_text++;
        } else {
            tile = text_next_tile(flags);
            if ((u32)tile != 0xffff) {
                at = map;
                at += (g_text_y << 6) + g_text_x;
                at[0] = tile;
                at[1] = tile + 1;
                at[64] = tile + 2;
                at[65] = tile + 3;
                if (g_text_tile & 2) {
                    g_text_x += 2;
                } else {
                    g_text_y += 2;
                }
            }
        }
    } while (g_text_speed == 0 && *g_text != 0xff);
}

/* The next letter: draws it if needed, and returns its first tile. 0xffff = nothing to show. 0xfc = a number that is
 * put in (four digits in g_text_digits, leading ones left out), 0xfd = a color, 0xf8 to 0xff = the high byte of a letter. */
u16 text_next_tile(s32 keep) {
    u16 letter, digit;
    u16 n;                      /* first the digit's place, then the letter's place in the list, then its tile */
    letter = 0;
    if (*g_text == 0xfd) {
        g_text++;
        g_text_color = *g_text * 4;
        g_text++;
    }
    if (*g_text == 0xfc) {
        for (n = 0xf000; n; n >>= 4) {
            digit = g_text_digits & n;
            if (digit != n) {
                g_text_digits |= n;
                while (1) {
                    if (n & 0xf) {
                        break;
                    }
                    digit >>= 4;
                    n >>= 4;
                }
                letter = digit + 0xa2;
                break;
            }
        }
        if (n == 0) {
            g_text++;
            g_text_digits = g_digits;
            return 0xffff;
        }
    } else {
        if ((*g_text & 0xf8) == 0xf8) {
            letter = *g_text & 7;
            g_text++;
            letter = letter + 1;
            letter <<= 8;
            letter |= *g_text;
        } else {
            letter = *g_text;
        }
        g_text++;
    }
    if (keep) {
        for (n = 0; ; n++) {
            if (g_glyph_numbers[(u32)n] == 0xffff) {
                g_glyph_numbers[(u32)n] = letter;
                g_glyph_tiles[(u32)n] = g_glyph_tile;
                glyph_draw(letter);
                g_glyph_tile += 4;
                break;
            }
            if (letter == g_glyph_numbers[(u32)n]) {
                break;
            }
        }
        return g_glyph_tiles[(u32)n];
    }
    if (letter == 0) {
        return g_text_blank;
    }
    n = g_glyph_tile;
    glyph_draw(letter);
    g_glyph_tile += 4;
    return n;
}

/* Starts a text. x, y: 0xffff = in the middle. mode: bit 0 = keep what is there, bit 1 = from left to right, bit 2 = from
 * top to bottom, bits 12-15 = the color. window: 0 = none, else its size. */
extern u16 g_text_lines;                                /* 0x80068518 */
typedef struct { u16 letters, longest; } TextSize;
extern TextSize g_text_size;                            /* 0x80068dec */
extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_game_flags;
extern void layers_nothing_a(u16 a0, s32 a1, s32 a2);
extern void layers_set_window(u16 layers, s32 a1, s32 a2, s32 a3, s16 a4);

void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6) {
    g_text_lines = 1;
    g_text_size.letters = 0;
    g_text_size.longest = 0;
    if ((g_region & 0xff00) != 0x200) {
        g_game_flags |= 0x10;
    }
    layers_nothing_a(1, 0x10000, 0x10000);
    g_text_color = (mode & 0xf000) >> 10;
    g_text_number = (s32)text;
    g_text = text;
    do {
        if (*g_text == 0xfe) {
            if (g_text_size.letters > g_text_size.longest) {
                g_text_size.longest = g_text_size.letters;
            }
            g_text_size.letters = 0;
            g_text_lines++;
        } else {
            g_text_size.letters++;
            if ((*g_text & 0xf8) == 0xf8) {
                g_text++;
            }
        }
        g_text++;
    } while (*g_text != 0xff);
    if (g_text_size.letters > g_text_size.longest) {
        g_text_size.longest = g_text_size.letters;
    }
    if (mode & 4) {
        g_text_size.letters = g_text_size.longest;
        g_text_size.longest = g_text_lines;
        g_text_lines = g_text_size.letters;
    }
    if (x == 0xffff) {
        g_text_x = 24 - g_text_size.longest;
    } else {
        g_text_x = x;
    }
    if (y == 0xffff) {
        g_text_y = 14 - g_text_lines;
    } else {
        g_text_y = y;
    }
    if (mode & 2) {
        g_text_left = g_text_x;
    } else {
        g_text_left = g_text_y;
    }
    if (window) {
        if (x == 0xffff) {
            g_text_size.longest = (g_text_x + (g_text_x + g_text_size.longest)) * 8 - (g_text_size.longest & 1) * 8;
        } else {
            g_text_size.longest = (g_text_x + (g_text_x + g_text_size.longest)) * 8;
        }
        if (y == 0xffff) {
            g_text_lines = (g_text_y + (g_text_y + g_text_lines)) * 8 - (g_text_lines & 1) * 8;
        } else {
            g_text_lines = (g_text_y + (g_text_y + g_text_lines)) * 8;
        }
        layers_set_window(1, (u32)(window & 0xffff0000) >> 8, (window & 0xffff) << 8, (s16)g_text_size.longest, (s16)g_text_lines);
    }
    g_text_tile = mode & 0x3e;
    g_text = text;
    g_text_speed = speed;
    g_text_left_wait = 0;
    g_text_wait = a6;
    if (!(mode & 1)) {
        text_set_font(0);
        text_clear(0, 0, 0x3f, 0x3f);
    }
}
