#include "creature.h"
#include "frame.h"
#include "saves.h"

/* The title program (MOVIE): the screen on which the player chooses what each button does, and the frames around texts. (A file of
 * its own, because the original's compiler could not have seen the text functions while it worked on this one.) */

CREATURE(Thing, s32 pad58; u8 key_wait; u8 key_held;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 byte_0; u8 byte_1; u8 byte_2; u8 byte_3; s32 w04; u8 byte_8; u8 byte_9; u8 byte_a; u8 byte_b; s16 depth_s16; u16
        look; u16 scale; u16 corner; u8 pad0_14[0x10]; u16 h24; u8 pad0_26[0x2]; s32 w28; s32 w2c; s32 w30; s32 w34; s32 w38;
        s32 w3c; u8 begins; u8 film_shown; u8 always_shown; u8 in_letters; s8 column; s8 row; s8 top; s8 unused_47; s8 box_s8;
        s8 says_no_s8; u8 column_kept; u8 pad0_4b[0xd]; s32 after_check; };
    struct { s32 next; u8 pad1_04[0x4]; u16 h08; s16 picture; u16 depth; u8 pad1_0e[0x16]; u16 is_set_up; u8 pad1_26[0x2]; s32 x;
        s32 y; u8 pad1_30[0x10]; u8 length_shown; u8 held; u8 blink; u8 is_shown; u8 card_step; s8 unused_45; s8 unused_46; u8
        numbers_shown; u8 box; u8 says_no; };
    struct { u8 pad2_00[0xa]; u16 picture_u16; u8 pad2_0c[0x34]; u8 step; u8 page; u8 film; u8 pad2_43[0x1]; u8 digit_100; u8
        digit_10; u8 digit_1; u8 pad2_47[0x1]; u8 gallery_shown; u8 unused_49; };
    struct { u8 pad3_00[0x40]; u8 unused_40; u8 shows_times; u8 first_place; u8 pad3_43[0x1]; u8 place; u8 pad3_45[0x3]; u8
        unused_48; };
    struct { u8 pad4_00[0x40]; s32 w40; u8 unused_44; u8 pad4_45[0x3]; u16 repeat_wait; };
    struct { u8 pad5_00[0x41]; u8 unused_41; u8 letter_set; u8 pad5_43[0x1]; s16 dark_s16; };
    struct { u8 pad6_00[0x44]; u16 dark; };
    struct { u8 pad7_00[0x44]; s32 letters; };
} Own;
#define own ((Own *)self)

typedef struct Task { void (*run)(struct Task *self); s32 words[23]; } Task;
typedef struct { u16 at[8]; } Texts8;
typedef struct {
    u32 *packed[2];             /* 0x00: the two buffers for what comes from the disc, */
    s32 packed_now;
    u16 *dots[2];               /* 0x0c: and for strips of the picture */
    s32 dots_now;
    RECT place[2];              /* 0x18: the two places on the screen */
    s32 place_now;              /* 0x28 */
    RECT strip;                 /* 0x2c */
    s32 done;                   /* 0x34 */
    s32 full_color;             /* 0x38 */
} FilmFrame;

extern __declspec(data) u8 title_checks_stopped;
extern u16 g_title_repeated;
extern __declspec(data) u16 title_buttons[];
extern u16 g_buttons_kind;
extern u16 g_title_pressed;
extern s32 g_title_page;
extern u16 g_title_abort;
typedef struct { u16 at[18]; } Pieces;
extern void (*g_task_run)(Task *);
extern __declspec(data) u8 title_button_texts[];
extern __declspec(data) u8 title_button_letters[];
extern __declspec(data) u16 title_button_bits[];
extern __declspec(data) u8 title_button_set_texts[];
extern __declspec(data) u8 title_button_names[];
extern __declspec(data) u8 title_button_shown[];
extern __declspec(data) u8 title_button_plain[];
extern __declspec(data) u8 title_button_pictures[];
extern __declspec(data) u8 title_button_pieces[];
extern s16 g_film_depth;
extern void LoadImage(RECT *area, void *data);

void title_fade_layer(s32 layer, s16 speed);
u8 menu_repeat(Actor *self);
void options_screen(Actor *self);
void text_place(s32 x, s32 y, s32 right, s32 gap, u16 line_gap);
void title_area_clear(s32 x, s16 y, s32 w, s16 h, s32 rgb);
u8 *text_write_line(u16 *font, u8 *text, u8 *layer, u16 line_size, u8 shade);
void text_show_at(s32 offset, s16 x, u16 y, s16 right, u16 gap, u16 line_gap, u16 shade);
void text_write_at(u8 *from, u8 *layer, u16 line_size, s32 x, u16 y, u16 gap, u16 shade);
void picture_put(s32 unused_too, u8 *from, u32 place, s32 unused, u16 w, u16 h);
void buttons_screen(Actor *self);
void buttons_draw(u16 change);
void frame_piece_put(u32 place, s32 kind);
void frame_draw_box(u16 x, u16 y, u16 across, u32 down);
void image_layer_set(s16 layer);

/* Three fixed sets and one that the player makes himself. When a button is taken from another use, the two are exchanged; a
 * few uses may share one. */
void buttons_screen(Actor *self) {
    u16 done;
    u16 n;
    u16 button;
    u16 slot;
    u16 line;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        title_fade_layer(1, -4);
        if (g_title_abort == 0) {
            g_title_page = 0;
            title_area_clear(0, 0, 0x160, 0x100, 0);
            frame_draw_box(0x30, 0x38, 0x20, 15);
            own->begins = 0;
            own->held = 0;
            own->place = 0;
            for (n = 0; n < 448; n++) {
                ((s32 *)title_button_plain)[n] = 0;
                ((s32 *)title_button_shown)[n] = 0;
            }
            for (n = 0; n < 1200; n++) {
                ((s32 *)title_button_names)[n] = 0;
            }
            buttons_draw(g_buttons_kind);
            title_fade_layer(1, 4);
            return;
        }
    } else if (g_title_pressed & 0x800) {
        sound_play(0xaa06, 0, 0);
        own->next = (s32)options_screen;
        own->begins = 0xff;
        own->is_set_up = 0;
        title_checks_stopped = 0;
    } else if (menu_repeat(self) == 0) {
        if (own->place == 0) {
            done = 0;
            if (g_title_pressed & 0x8000) {
                g_buttons_kind = (g_buttons_kind - 1) & 3;
                done++;
            } else if (g_title_pressed & 0x2000) {
                g_buttons_kind = (g_buttons_kind + 1) & 3;
                done++;
            }
            if (done) {
                sound_play(0xaa24, 0, 0);
                buttons_draw(g_buttons_kind | 0x80);
                return;
            }
        }
        if (g_buttons_kind == 3) {
            done = own->place;
            if (g_title_repeated & 0x1000) {
                if (own->place) {
                    own->place--;
                }
            } else if (g_title_repeated & 0x4000) {
                if (own->place != 5) {
                    own->place++;
                }
            }
            if (done != own->place) {
                if (done) {
                    text_write_at((u8 *)(((u16 *)title_button_texts)[done - 1] + 0x801b6800), title_button_plain, 0x70, 0, 0, 0, 0);
                    line = (done - 1) * 0x14 + 0x44;
                    picture_put(1, title_button_plain, (line << 10) + 0x40, 0, 0x70, 0x10);
                } else {
                    text_show_at(0x2c8, 0x90, 0x20, 0x14, 0, 0, 0);
                }
                if (own->place) {
                    text_write_at((u8 *)(((u16 *)title_button_texts)[own->place - 1] + 0x801b6800), title_button_shown, 0x70, 0, 0, 0, 1);
                    line = (own->place - 1) * 0x14 + 0x44;
 picture_put(1, title_button_shown, (line << 10) + 0x40, 0, 0x70, 0x10);
                } else {
                    text_show_at(0x2c8, 0x90, 0x20, 0x14, 0, 0, 1);
                }
                sound_play(0xaa09, 0, 0);
                if (own->held == 0) {
                    my->key_wait = 0xb;
                    my->key_held = 1;
                } else {
                    my->key_wait = 6;
                }
            } else if (own->place) {
                button = g_title_pressed & 0xf3;
                if (button == 2 || button == 0x10 || button == 1 || button == 0x20 || button == 0x40 || button == 0x80) {
                    done = 0;
                    slot = own->place - 1;
                    for (n = 0; n < 6; n++) {
                        if (button == title_buttons[n]) {
                            if (slot == 3) {
                                if (n == 2 || n == 4) {
                                    title_buttons[slot] = button;
                                    done++;
                                    break;
                                } else if (title_buttons[2] == title_buttons[3]) {
                                    title_buttons[n] = title_buttons[slot];
                                    title_buttons[2] = title_buttons[3] = button;
                                    done++;
                                    break;
                                } else if (title_buttons[3] == title_buttons[4]) {
                                    title_buttons[n] = title_buttons[slot];
                                    title_buttons[3] = title_buttons[4] = button;
                                    done++;
                                    break;
                                }
                            }
                            if (slot == 4) {
                                if (n == 2 || n == 3) {
                                    if (title_buttons[2] == title_buttons[3]) {
                                        title_buttons[2] = title_buttons[slot];
                                        title_buttons[slot] = button;
                                        done++;
                                        break;
                                    }
                                } else if (title_buttons[3] == title_buttons[4]) {
                                    title_buttons[n] = title_buttons[slot];
                                    title_buttons[3] = title_buttons[4] = button;
                                    done++;
                                    break;
                                }
                            }
                            if (n == 2 && title_buttons[2] == title_buttons[3]) {
                                if (slot == 4) {
                                    title_buttons[2] = title_buttons[slot];
                                    title_buttons[slot] = button;
                                } else {
                                    title_buttons[2] = title_buttons[3] = title_buttons[slot];
                                    title_buttons[slot] = button;
                                }
                                done++;
                                break;
                            }
                            if (n == 3 && title_buttons[3] == title_buttons[4]) {
                                if (slot == 2) {
                                    title_buttons[4] = title_buttons[slot];
                                    title_buttons[slot] = button;
                                } else {
                                    title_buttons[3] = title_buttons[4] = title_buttons[slot];
                                    title_buttons[slot] = button;
                                }
                                done++;
                                break;
                            }
                            if (title_buttons[2] == title_buttons[3] && (title_buttons[2] == button || title_buttons[3] == button)) {
                                title_buttons[n] = title_buttons[2];
                                title_buttons[2] = title_buttons[3] = button;
                                done++;
                                break;
                            }
                            if (n != 2 && n != 3 && (slot == 2 || slot == 3) && title_buttons[2] == title_buttons[3]) {
                                title_buttons[n] = title_buttons[2];
                                title_buttons[2] = title_buttons[3] = button;
                                done++;
                                break;
                            }
                            if ((n == 2 && slot == 3) || (n == 3 && slot == 2)) {
                                break;
                            }
                            title_buttons[n] = title_buttons[slot];
                            title_buttons[slot] = button;
                            done++;
                        }
                    }
                    if (done == 0) {
                        title_buttons[own->place - 1] = button;
                    }
                    sound_play(0xaa0a, 0, 0);
                    buttons_draw(g_buttons_kind | 0xc0);
                }
            }
        }
    }
}

void buttons_draw(u16 change) {
    Texts8 texts = *(Texts8 *)title_button_set_texts;
    u16 y, n, k;
    u8 *text, *next;
    if (!(change & 0x80)) {
        text_show_at(texts.at[change], 0x90, 0x20, 0x14, 0, 0, 1);
        for (y = 0x44, n = 0; n < 5; y += 0x14, n++) {
            text_show_at(((u16 *)title_button_texts)[n], 0x40, y, 0x14, 0, 0, 0);
        }
        text_show_at(texts.at[change + 4], 0xe0, 0x44, 0x14, 0, 4, 0);
        text_show_at(0x348, 0x30, 0xb8, 0x14, 0, 0, 2);
    }
    if (!(change & 0x40)) {
        text_show_at(texts.at[change & 3], 0x90, 0x20, 0x14, 0, 0, 1);
    }
    change &= 3;
    for (n = 0; n < 1200; n++) {
        ((s32 *)title_button_names)[n] = 0;
    }
    if (change == 3) {
        for (y = 0, n = 0; n < 5; y += 0x14, n++) {
            text_place(0x10, y, 0x14, 0, 4);
            for (k = 0; k < 6; k++) {
                if (title_buttons[n] == title_button_bits[k]) {
                    if (k == 3 || k == 5) {
                        text_place(8, y, 0x14, 0, 4);
                        text_write_line((u16 *)0x801c6800, &title_button_letters[k], title_button_names, 0x30, 0);
                        text_place(0x18, y, 0x14, 0, 4);
                        text_write_line((u16 *)0x801c6800, &title_button_letters[6], title_button_names, 0x30, 0);
                    } else {
                        text_write_line((u16 *)0x801c6800, &title_button_letters[k], title_button_names, 0x30, 0);
                    }
                }
            }
        }
        picture_put(1, title_button_names, 0x110e0, 0, 0x30, 100);
    } else {
        text = (u8 *)(texts.at[change + 4] + 0x801b6800);
        text_place(0, 0, 0x14, 0, 4);
        do {
            next = text_write_line((u16 *)0x801c6800, text, title_button_names, 0x30, 0);
            text = next;
        } while (next);
        picture_put(1, title_button_names, 0x110e0, 0, 0x30, 100);
    }
}

void frame_piece_put(u32 place, s32 kind) {
    Pieces places = *(Pieces *)title_button_pieces;
    RECT area;
    u8 *from;
    u16 n;
    from = places.at[kind * 2 + 1] * 0x30 + (title_button_pictures + places.at[kind * 2]);
    area.x = (u16)(place & 0x3ff) / 2 + 0x180;
    area.y = place >> 10;
    area.w = 4;
    area.h = 1;
    for (n = 0; n < 8; n++) {
        LoadImage(&area, from);
        from += 0x30;
        area.y++;
    }
}

/* A frame of 8 by 8 pieces, width and height in pieces. */
void frame_draw_box(u16 x, u16 y, u16 across, u32 down) {
    s32 start;
    s32 flags;
    u16 row;
    u16 column;
    s32 kind;
    s32 rows;
    s32 width;
    start = x & 0xffff;
    flags = down & 0xffff;
    down = (u16)(down & 0x7f);
    width = across;
    rows = down;
    for (row = 0; row < down; row++) {
        for (column = 0; column < across; column++) {
            if (row == 0) {
                if (column == 0) {
                    kind = 0;
                } else if (column == width - 1) {
                    kind = 2;
                } else {
                    kind = 1;
                }
            } else if (row == rows - 1) {
                if (column == 0) {
                    kind = 6;
                } else if (column == width - 1) {
                    kind = 8;
                } else {
                    kind = 7;
                }
            } else {
                if (column == 0) {
                    kind = 3;
                } else if (column == width - 1) {
                    kind = 5;
                } else {
                    kind = 4;
                }
            }
            frame_piece_put(x + (((g_title_page >> 12) + y) << 10), kind);
            if (flags & 0x80) {
                frame_piece_put(x + ((((g_title_page >> 12) ^ 0x100) + y) << 10), kind);
            }
            x += 8;
        }
        x = start;
        y += 8;
    }
}

void image_layer_set(s16 layer) {
    g_film_depth = layer;
}
