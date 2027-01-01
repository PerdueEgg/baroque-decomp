#include "creature.h"
#include "frame.h"
#include "saves.h"

/* The title program (MOVIE), second part: the menus, the lists of what has been seen, the scores, the memory card's screens,
 * the name, the settings, and how text and pictures get to the screen. A screen is a task that says itself which one comes next
 * (own->next). */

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
typedef struct { s32 run, w04; u16 h08; u8 pad0a[0x1a]; u16 h24; s32 w28, w2c, w30, w34, w38, w3c, w40[8]; } TaskFields;
typedef struct { u16 letters[4]; } Letters4;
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

extern __declspec(data) u16 gallery_items[];
extern __declspec(data) s32 gallery_extra_films_first;
extern __declspec(data) s32 gallery_extra_films_played;
extern __declspec(data) s32 gallery_extra_films_next;
extern __declspec(data) s32 title_ending_pictures[];
extern __declspec(data) u8 title_gallery_shown;
extern __declspec(data) u8 title_busy;
extern __declspec(data) u8 title_number_100;
extern __declspec(data) u8 title_number_10;
extern __declspec(data) u8 title_number_1;
extern __declspec(data) u8 title_numbers_shown;
extern u16 g_text_unknown;
extern __declspec(data) s32 title_menu_steps[];
extern u16 g_title_place;
extern s8 g_letter_high;
extern __declspec(data) u8 title_letter_none[];
extern __declspec(data) u8 title_letter_a[];
extern __declspec(data) u8 title_line_name[];
typedef struct { u16 *lines; s32 more; } Page;
extern __declspec(data) Page gallery_cards[];
extern __declspec(data) s32 gallery_card_files[];
extern __declspec(data) u16 title_task_flags;
extern __declspec(data) u8 title_checks_stopped;
extern u16 g_text_none_a;
extern u16 g_text_none_b;
extern __declspec(data) u16 g_shared_last_ending;
extern __declspec(data) u16 title_name_texts[];
extern __declspec(data) u8 title_letter_b[];
extern __declspec(data) Actor title_name_task;
extern __declspec(data) u16 title_name_step;
extern __declspec(data) u8 title_name_changed;
extern u8 g_letter_low;
extern s32 g_menu_before;
extern __declspec(data) u8 name_letters_first;
extern __declspec(data) u8 title_save_b[];
extern u16 g_save_choice;
extern s16 g_save_kind;
#define g_shared_light (*(volatile s32 *)0x8010b808)
#define g_save_number (*(volatile u16 *)0x8010c7d2)
extern __declspec(data) s32 title_start_steps[];
extern u16 g_title_repeated;
extern __declspec(data) u8 title_colors[];
extern s32 g_card_files;
extern __declspec(data) u16 title_buttons[];
extern __declspec(data) u16 title_buttons_1;
extern __declspec(data) u16 title_buttons_2;
extern __declspec(data) u16 title_buttons_3;
extern __declspec(data) u16 title_buttons_4;
extern u16 g_start_place;
extern __declspec(data) u8 title_pieces[];
extern __declspec(data) u8 title_name[];
extern __declspec(data) u16 gallery_film_texts[];
extern __declspec(data) s32 gallery_films[];
extern __declspec(data) u8 title_layer_times[];
extern __declspec(data) u8 title_layer_numbers[];
extern s32 g_film_file_place;
extern u8 g_music_setting;
extern u8 g_effects_setting;
extern u16 g_card_from_menu;
extern u16 g_title_end;
extern u16 g_name_length;
extern u16 g_buttons_kind;
extern u16 g_last_ending;
extern s32 g_fade_light;
extern u16 g_title_colors_256;
extern u16 g_title_held;
extern u16 g_title_pressed;
extern u16 g_picture_next;
extern s32 g_dust_x;
extern s32 g_title_page;
extern u16 g_title_abort;
extern __declspec(data) u16 g_pad_pressed;
extern u8 g_mono;
extern __declspec(data) u8 title_choice_a[];
extern __declspec(data) u8 title_option_shown[];
extern __declspec(data) u8 title_option_plain[];
extern __declspec(data) u8 title_layer_a[];
extern __declspec(data) u8 title_layer_b[];
extern __declspec(data) u8 title_line_long[];
extern __declspec(data) u8 title_line_unused[];
extern __declspec(data) u8 title_line_a[];
extern __declspec(data) u8 title_line_b[];
extern __declspec(data) u8 title_task_unused;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Piece;
extern __declspec(data) Piece title_dust[];
typedef struct { u8 tag[3], length; u32 code; } DrawMode;
typedef struct { u16 r : 5, g : 5, b : 5, a : 1; } Color15;
#define g_pieces title_dust
extern __declspec(data) u8 title_fade_mode_length;
extern __declspec(data) s32 title_fade_mode_code;
extern __declspec(data) u8 title_fade_box_length;
extern __declspec(data) u8 title_fade_box_r;
extern __declspec(data) u8 title_fade_box_g;
extern __declspec(data) u8 title_fade_box_b;
extern __declspec(data) u8 title_fade_box_code;
extern __declspec(data) u16 title_fade_box_x;
extern __declspec(data) u16 title_fade_box_y;
extern __declspec(data) u16 title_fade_box_w;
extern __declspec(data) u16 title_fade_box_h;
extern u32 *g_order_drawn;
extern __declspec(data) Frame g_frames[2];
extern __declspec(data) u8 title_dust_modes[];
extern __declspec(data) u8 title_fade_mode[];
extern __declspec(data) u8 title_fade_box[];
extern __declspec(data) u8 gallery_card_pictures[];
extern __declspec(data) s16 title_glow_a[], title_glow_b[], title_glow_c[];
extern __declspec(data) Letters4 name_key_places;
typedef struct { s32 texts[4]; } Names4;
typedef struct { s32 texts[3]; } Kinds3;
extern __declspec(data) Names4 name_key_texts;
extern __declspec(data) Kinds3 name_letter_set_texts;
#define g_light_changed (*(volatile u16 *)0x8010b80e)
extern u16 g_task_number;
extern void (*g_task_run)(Task *);
extern __declspec(data) u16 title_choice_texts[];
extern __declspec(data) s32 title_button_sets[];
extern __declspec(data) u8 title_choice_b[];
extern u16 g_options_place;
extern __declspec(data) u8 gallery_item_pictures[];
typedef struct { s32 v[2]; } Pair;
extern __declspec(data) Pair gallery_extra_films_drawn;
extern u16 g_title_light;
extern __declspec(data) s16 start_menu_texts;
extern __declspec(data) u8 title_menu_texts[];
extern __declspec(data) u8 title_pack_window[];
extern u32 g_pack_size;
extern u32 g_pack_to;
extern u32 g_pack_from;
extern s32 g_pack_runs;
extern s32 g_pack_to_start;
extern s32 g_pack_from_start;
extern __declspec(data) u16 title_option_texts[];
extern s8 g_letter_code;
extern __declspec(data) s16 title_option_places[];
extern __declspec(data) u8 title_save_a[];
extern __declspec(data) u16 title_save_faults_a[];
extern __declspec(data) u16 title_save_faults_b[];
extern __declspec(data) u16 title_save_state[];
extern __declspec(data) u16 title_state_a;
extern __declspec(data) u16 title_state_b;
extern __declspec(data) u16 title_state_c;
extern __declspec(data) u16 title_state_d;
extern __declspec(data) u8 title_letter_colors[];
extern __declspec(data) Task title_tasks[];
extern __declspec(data) u16 g_buttons_first;
extern __declspec(data) u16 g_buttons_first_1;
extern __declspec(data) u16 g_buttons_first_2;
extern __declspec(data) u16 g_buttons_first_3;
extern __declspec(data) u16 g_buttons_first_4;
extern s16 g_title_unused_a;
extern s16 g_title_unused_b;
extern u16 g_card_rows_full;
extern u16 g_card_faults;
extern u16 g_frame_kept;
extern s16 g_title_stick_a;
extern s16 g_title_stick_b;
extern s32 g_letter_colors_from;
extern __declspec(data) u16 g_pad_stick_held;
extern __declspec(data) u16 g_pad_stick_pressed;
extern __declspec(data) u16 g_pad_stick_repeated;
extern u16 g_frame_index;
extern __declspec(data) Pad g_pad;
extern __declspec(data) u8 title_letter_dots[];
extern __declspec(data) u8 title_picture_header[];
extern __declspec(data) u16 title_picture_width;
extern __declspec(data) u16 title_picture_height;
typedef struct { s32 v[4]; } Colors4;
extern __declspec(data) Colors4 letter_row_places;
extern s32 g_text_shades;
extern u16 g_letter_x;
extern u16 g_letter_y;
extern u16 g_letter_left;
extern s16 g_letter_top;
extern s16 g_letter_right;
extern s16 g_letter_gap;
extern s16 g_line_gap;
extern s32 card_is_done(s32 mode, s32 *result, s32 a2);
extern s32 card_format(s32 slot);
extern s32 card_write_done(s32 slot);
extern s32 card_make_scores(void);
extern s32 card_write_scores(void *to);
extern s32 card_delete_go_on(void);
extern void ClearImage(RECT *area, u8 r, u8 g, u8 b);
extern s32 DrawSync(s32 mode);
extern void LoadImage(RECT *area, void *data);
extern void PutDispEnv(DISPENV *env);
extern void PutDrawEnv(DRAWENV *env);
extern void ResetGraph(s32 mode);
extern void SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern void SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern void bzero(void *to, s32 size);
extern void frame_wait(void);
extern s32 card_files(s32 slot);
extern void images_forget(s16 first);
extern void screen_read_pad(void);
extern void sound_settings_apply(s32 quiet);
extern void file_read(u16 id, void *to);
extern void ClearOTag(u32 *table, s32 count);
extern void AddPrim(void *order, void *primitive);
extern s32 rand(void);
extern s32 rsin(s32 angle);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 mode, s32 blend, s32 x, s32 y);
extern void cd_music_stop(void);
extern void DrawOTag(u32 *order);
extern void SetDispMask(s32 on);

s32 title_frame(void);
void digit_draw(u16 which, s32 x, u16 y);
void digit_copy(u16 which, s32 layer, s32 line_size, u16 x, u16 y);
void number_write(u32 number, u16 digits, u16 x, u16 y);
void number_write_signed(s32 layer, s32 line_size, s32 number, u16 digits, u16 x, u16 y);
void scores_draw(u16 place, u16 times);
void score_take_out(u16 unused);
void text_write_all(s32 font, u8 *text, u8 *layer, s32 line_size, u16 shade);
void text_show_all(s32 font, s32 text, u16 shade);
void title_frame_wait(void);
void card_checks_stop(void);
void card_checks_go_on(void);
void save_clear(Actor *self);
void bytes_copy(s8 *to, s8 *from, u16 count);
void save_begin(void);
void gallery_draw_numbers(Actor *self);
void start_menu(Actor *self);
void title_menu(Actor *self);
void title_leave(void);
void films_gallery(Actor *self);
void items_gallery(Actor *self);
void cards_gallery(Actor *self);
void scores_screen(Actor *self);
void save_copy_screen(Actor *self);
void save_check_screen(Actor *self);
void save_load_screen(Actor *self);
void save_make_screen(Actor *self);
void save_before_name_screen(Actor *self);
void save_say(Actor *self, s32 text);
void save_say_long(Actor *self, s32 text);
void save_choice_draw(Actor *self, s32 text_yes, s32 text_no);
void save_ask(Actor *self, s32 text, s32 text_yes, s32 text_no);
void yes_no_draw(Actor *self);
void yes_no_ask(Actor *self, s32 text);
void name_screen(Actor *self);
void name_letters_update(Actor *self);
s32 name_shortcuts(Actor *self);
s32 name_delete_letter(void);
void gallery_draw_frame(Actor *self);
void options_draw(u16 place);
u8 bits_get_from_top(u8 *bits, u16 which);
u8 bits_get(u8 *bits, u16 which);
s32 bits_all_set(u8 *bits, s32 count);
u8 half_get_bit(u16 *half, u16 bit);
void half_flip_bit(u16 *half, u16 which);
void cards_find_full_rows(void);
u8 cards_row_is_full(u8 row);
void cursor_glow(u32 *colors);
void cards_draw(Actor *self);
void gallery_text_a(s32 text, s16 x, u16 y, s16 right, u16 gap, u16 line_gap, u16 shade);
void gallery_text_b(s32 self, s16 arg1, u16 arg2, s16 arg3, u16 arg4, u16 arg5, u16 arg6);   /* gallery_text_a once more */
void items_draw(Actor *self);
void gallery_text_revealed(s32 offset, s32 x, s32 y, s32 right, u16 gap, u16 line_gap);
void films_draw(Actor *self);
void lzss_unpack(u32 size, u8 *from, u8 *to);
s32 word_read(Actor *self);
s32 film_file_read_packed(s32 to, s32 file);
void *file_read_to(void *to, s32 file);
void title_fade_layer(s32 layer, s16 speed);
void save_copies_clear(void);
void title_state_reset(s32 keep);
void title_choices_reset(void);
void title_settings_load(void);
void title_settings_store(void);
void start_prompt_update(Actor *self);
u16 title_run(void);
typedef struct { s16 at[6]; } Texts6;
typedef struct { s16 at[4]; } Texts4;
void title_menu_draw(u16 change);
void start_menu_draw(u16 change);
u8 menu_repeat(Actor *self);
void options_screen(Actor *self);
void name_keys_draw(Actor *self, u16 lit);
void title_tasks_clear(void);
void title_tasks_run(void);
void title_read_pad(void);
void halves_swap(Actor *self);
void word_swap(Actor *self);
void title_light_set(s32 layer, u32 dark);
void hokori(void);
void title_pieces_draw(void);
void title_colors_load(void);
void frame_order_begin(void);
void frame_order_end(void);
void frame_flip(void);
void title_frame_show(void);
void title_screen_setup(u16 colors_256);
s32 title_frame_plain(void);
void title_fade(s32 unused_too, s32 unused, s32 speed);
void colors_from_file(s32 file, s16 *to, u16 count, s32 fill);
void colors_store(u16 *from, s32 bank, s32 banks);
void colors_to_vram(u16 first, u16 *from, u16 count, s32 unused);
void letter_unpack(u16 *letters, s32 code);
void text_place(s32 x, s32 y, s32 right, s32 gap, u16 line_gap);
void letter_draw(s32 font, u16 code, s32 x, s32 y);
u8 *text_show_line(s32 font, u8 *text, u8 shade);
void title_area_clear(s32 x, s16 y, s32 w, s16 h, s32 rgb);
void picture_to_vram(Actor *from, u32 place, s32 w, u16 h, u16 colors_256);
void picture_header_read(u8 *file, s16 *header);
void picture_dots_copy(s32 file, u8 *layer, u16 *header, s32 colors_256);
void picture_convert(s32 file, s32 to, u16 *header, s32 colors_256);
void picture_show_packed(u32 file);
void letter_put(u16 *font, s32 code, s32 layer, s32 line_size, u16 x, u16 y);
u8 *text_write_line(u16 *font, u8 *text, u8 *layer, u16 line_size, u8 shade);
void text_show_at(s32 offset, s16 x, u16 y, s16 right, u16 gap, u16 line_gap, u16 shade);
void text_write_at(u8 *from, u8 *layer, u16 line_size, s32 x, u16 y, u16 gap, u16 shade);
void picture_put(s32 unused_too, u8 *from, u32 place, s32 unused, u16 w, u16 h);
void buttons_screen(Actor *self);
void frame_draw_box(u16 x, u16 y, u16 across, u16 down);
void image_layer_set(s16 layer);
s32 images_load_tim(u32 *from);
s32 image_draw_turned(Actor *self);
s32 image_draw_colored(Actor *self, CVECTOR *colors);
void film_show(s32 number);

/* One of the small pictures for numbers and words of the scores (title_pieces: x, y, width, height), straight to the screen.
 * */
void digit_draw(u16 which, s32 x, u16 y) {
    u8 *from;
    u16 width, height, line;
    RECT area;
    from = (u8 *)g_film_file_place + (title_pieces[which * 4 + 1] << 7) + title_pieces[which * 4];
    width = title_pieces[which * 4 + 2];
    height = title_pieces[which * 4 + 3];
    if (g_title_colors_256 == 1) {
        area.x = x / 2 + 0x180;
        area.y = y;
        area.w = width / 2;
        area.h = 1;
    } else {
        area.x = x / 4 + 0x180;
        area.y = y;
        area.w = width / 4;
        area.h = 1;
    }
    for (line = 0; line < height; line++) {
        LoadImage(&area, from);
        from += 0x80;
        area.y++;
    }
    DrawSync(0);
}

/* The same into a layer in memory. */
void digit_copy(u16 which, s32 layer, s32 line_size, u16 x, u16 y) {
    s32 *to, *from, *line_to, *line_from;
    u16 width, height, row, column;
    line_from = (s32 *)((u8 *)g_film_file_place + (title_pieces[which * 4 + 1] << 7) + title_pieces[which * 4]);
    from = line_from;
    line_to = (s32 *)((u8 *)layer + y * line_size + x);
    to = line_to;
    width = title_pieces[which * 4 + 2];
    height = title_pieces[which * 4 + 3];
    for (row = 0; row < height; row++) {
        for (column = 0; column < width / 4; column++) {
            *to++ = *from++;
        }
        from = (s32 *)((s32)line_from + 128);
        line_from = from;
        to = (s32 *)((s32)line_to + line_size / 4 * 4);
        do {
            line_to = to;
        } while (0);
    }
}

/* digits: how many; + 0x80 = with zeros in front. */
void number_write(u32 number, u16 digits, u16 x, u16 y) {
    u32 divider;
    u16 shown, digit;
    switch (digits & 0x7f) {
    case 1:
        divider = 1;
        break;
    case 2:
        if (number > 100) {
            number %= 100;
        }
        divider = 10;
        break;
    case 3:
        divider = 100;
        break;
    case 8:
        divider = 10000000;
        break;
    default:
        return;
    }
    shown = digits & 0x80;
    while (divider != 0) {
        digit = number / divider;
        if (shown || divider == 1) {
            shown++;
            digit_draw(digit + 0x13, x, y);
        } else if (digit) {
            shown++;
            digit_draw(digit + 0x13, x, y);
        } else {
            digit_draw(0x1d, x, y);
        }
        x += 8;
        number %= divider;
        divider /= 10;
    }
}

void number_write_signed(s32 layer, s32 line_size, s32 number, u16 digits, u16 x, u16 y) {
    u32 divider;
    s32 minus;
    u16 shown, digit;
    switch (digits & 0x7f) {
    case 1:
        divider = 1;
        break;
    case 2:
        if (number > 100) {
            number %= 100;
        }
        divider = 10;
        break;
    case 3:
        divider = 100;
        break;
    case 8:
        divider = 10000000;
        break;
    default:
        return;
    }
    shown = digits & 0x80;
    if (number < 0) {
        number = -number;
        minus = 1;
    } else {
        minus = 0;
    }
    while (divider != 0) {
        digit = (u32)number / divider;
        if (shown || divider == 1) {
            shown++;
            digit_copy(digit + 0x13, layer, line_size, x, y);
        } else if (digit) {
            shown++;
            digit_copy(digit + 0x13, layer, line_size, x, y);
        } else {
            digit_copy(0x1d, layer, line_size, x, y);
        }
        x += 8;
        number = (u32)number % divider;
        divider /= 10;
    }
    if (minus) {
        digit_copy(0x26, layer, line_size, x - 0x10, y);
    }
}

/* Ten places from this one on. Tries and place of death are one layer, the times another; the player changes between them. */
void scores_draw(u16 place, u16 times) {
    Score *score;
    s32 *to;
    u32 hours;
    s32 high, shade;
    s32 row, under, line;
    u16 n, y, last;
    u8 *text, *next;
    high = g_title_page;
    g_title_page = 0;
    title_area_clear(0x18, 0x30, 0x100, 0xa0, 0);
    score = SCORES->scores;
    score += place - 1;
    last = SCORES->last_place;
    to = (s32 *)title_layer_numbers;
    for (n = 0xc80; n != 0; n--) {
        *to++ = 0;
    }
    to = (s32 *)title_layer_times;
    for (n = 0xc80; n != 0; n--) {
        *to++ = 0;
    }
    y = 40;
    for (n = 0, line = 0x30, under = 0x2f, row = 0; n < 10; n++) {
        if (place >= 10) {
            number_write(place, 2, 0x28, line);
        } else {
            number_write(place, 1, 0x2c, line);
        }
        if (place == last) {
            shade = 2;
        } else {
            shade = 0;
        }
        if (score->fate != 0xff) {
            text_place(0x44, line, 0x14, 0, 0);
            text = score->name;
            do {
                next = text_show_line(0x801c6800, text, shade);
                text = next;
            } while (next != 0);
            number_write(score->level, 2, 0x98, under);
            number_write(score->experience, 8, 0xb0, under);
            number_write_signed((s32)title_layer_numbers, 0x50, score->tries - 1, 3, 0, row);
            switch (score->region & 0xf00) {
            case 0:
                digit_copy(0x1e, (s32)title_layer_numbers, 0x50, 0x30, row);
                break;
            case 0x100:
                if (score->region & 0xff) {
                    digit_copy(0x1f, (s32)title_layer_numbers, 0x50, 0x28, row);
                    number_write_signed((s32)title_layer_numbers, 0x50, score->region & 0xff, 2, 60, row);
                } else {
                    digit_copy(0x20, (s32)title_layer_numbers, 0x50, 0x2c, row);
                }
                break;
            case 0x200:
                if ((score->region & 0xff) >= 100) {
                    digit_copy(0x24, (s32)title_layer_numbers, 0x50, 0x2c, row);
                } else {
                    digit_copy(0x22, (s32)title_layer_numbers, 0x50, 0x28, row);
                    number_write_signed((s32)title_layer_numbers, 0x50, score->region & 0xff, 2, 0x40, row);
                }
                break;
            case 0x300:
                digit_copy(0x25, (s32)title_layer_numbers, 0x50, 0x2c, row);
                break;
            }
            hours = score->time / 216000;
            number_write_signed((s32)title_layer_times, 0x50, hours, 0x82, 0, row);
            digit_copy(0x21, (s32)title_layer_times, 0x50, 0x10, row);
            hours = score->time / 3600 % 60;
            number_write_signed((s32)title_layer_times, 0x50, hours, 0x82, 0x18, row);
            if (score->fate) {
                if (score->fate == 1) {
                    digit_copy(0x23, (s32)title_layer_times, 0x50, 0x30, row);
                }
            } else {
                digit_copy(0x24, (s32)title_layer_times, 0x50, 0x30, row);
            }
        }
        y += 0x10;
        place++;
        row += 0x10;
        under += 0x10;
        line += 0x10;
        score++;
    }
    if (times == 0) {
        picture_put(1, title_layer_numbers, 0xbcf8, 0, 0x50, 160);
    } else {
        picture_put(1, title_layer_times, 0xbcf8, 0, 0x50, 160);
    }
    g_title_page = high;
}

/* A saved game that is played on gives its place in the list back. */
void score_take_out(u16 unused) {
    Score *score;
    u8 *a;
    GameState *state;
    u8 left;
    u8 *b;
    SaveFile *save;
    u8 letters;
    Score *first;
    u32 bytes;
    u16 place;
    score = SHARED;
    score = (Score *)((u8 *)score + SCORES_AT + 0x228);
    first = score;
    save = SHARED;
    save = (SaveFile *)((u8 *)save + SAVE_AT);
    state = &save->state;
    place = 0;
    score += place;
    for (left = 50, save = (SaveFile *)save->name; left != 0; score++, left--, place++) {
        a = score->name;
        b = (u8 *)save;             /* its name: that is where it points by now */
        for (letters = 6; letters != 0; letters--) {
            if (*a++ != *b++) {
                break;
            }
        }
        if (letters == 0 && score->fate == 2 && state->result.level == score->level && state->result.experience == score->experience && state->time == score->time) {
            for (bytes = (49 - place) * sizeof(Score), a = (u8 *)score, b = (u8 *)(score + 1); bytes != 0; bytes--) {
                *a++ = *b++;
            }
            score = first;
            score += 49;
            score->fate = 0xff;
            if (SCORES->last_place == place + 1) {
                SCORES->last_place = 0;
            } else if (SCORES->last_place > place + 1) {
                SCORES->last_place--;
            }
            return;
        }
    }
}

void text_write_all(s32 font, u8 *text, u8 *layer, s32 line_size, u16 shade) {
    while (1) {
        if (text == 0) {
            break;
        }
        text = text_write_line((u16 *)font, text, layer, line_size, shade);
    }
}

void text_show_all(s32 font, s32 text, u16 shade) {
    while (1) {
        if (text == 0) {
            break;
        }
        text = (s32)text_show_line(font, (u8 *)text, shade);
    }
}

void title_frame_wait(void) {
    frame_wait();
}

void card_checks_stop(void) {
    title_checks_stopped = 1;
}

void card_checks_go_on(void) {
    title_checks_stopped = 0;
}

void save_clear(Actor *self) {
    bzero(self, 0x1518);
}

void bytes_copy(s8 *to, s8 *from, u16 count) {
    while (count != 0) {
        *to++ = *from++;
        count--;
    }
}

/* A new game: the name, and nothing in it yet. */
void save_begin(void) {
    SaveFile *save = SHARED;
    ScoreFile *scores = SHARED;
    u16 *state;
    save = (SaveFile *)((u8 *)save + SAVE_AT);
    scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
    save_clear((Actor *)save);
    if (!(g_flags_c7d0 & 0x200)) {
        if (g_save_choice & 1) {
            g_save_kind = 2;
        } else {
            g_save_kind = 1;
        }
        bytes_copy((s8 *)save->name, (s8 *)title_name, 6);
    }
    state = (u16 *)((u8 *)save + 0xa10);
    state[0] = state[6] = state[7] = state[8] = state[9] = 0;
    save->size = 0x1518;
    save->time = 0;
    *(s32 *)&save->light = g_shared_light;
    *(u16 *)((u8 *)save + 0x240) = 0;
    save->checksum = checksum(&save->checksum, 0x1318);
    if (g_save_choice & 2) {
        g_flags_c7d0 = 0x101;
    } else {
        g_flags_c7d0 = 0x100;
    }
    g_save_number = (g_save_choice & 1) + 0x31;
    if (!(g_flags_c7d0 & 0x200)) {
        scores->checksum = checksum(&scores->checksum, 0xdc0);
    }
}

void gallery_draw_numbers(Actor *self) {
    own->depth_s16 = 0x300;
    own->x = 0x84000;
    own->y = 0xa8000;
    own->picture = own->digit_100;
    image_draw_turned(self);
    own->x = 0xac000;
    own->picture = own->digit_10;
    image_draw_turned(self);
    own->x = 0xd4000;
    own->picture = own->digit_1;
    image_draw_turned(self);
}

void start_menu(Actor *self) {
    u16 before, old, move;
    move = 0;
    if (own->begins & 1) {
        title_fade_layer(1, -4);
        title_area_clear(0, 0, 0x160, 0x200, 0);
        g_title_page = 0;
        start_menu_draw(0);
        title_frame_wait();
        title_fade_layer(1, 4);
        g_menu_before = (s32)start_menu;
        own->begins = 0;
        my->key_wait = 0;
        my->key_held = 0;
    }
    if (title_busy == 0) {
        if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            own->next = title_start_steps[g_start_place];
            if (own->next == 0) {
                g_title_end = 0xff;
            } else {
                own->is_set_up = 0;
                own->begins = 1;
            }
        } else if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            g_title_end = 4;
            own->next = 0;
        } else if (menu_repeat(self) == 0) {
            before = g_start_place;
            if (g_title_repeated & 0x1000) {
                old = g_start_place;
                if (old) {
                    g_start_place--;
                } else {
                    g_start_place = 3;
                }
                move = (g_start_place << 4) | old;
            }
            if (g_title_repeated & 0x4000) {
                old = g_start_place;
                if (g_start_place != 3) {
                    g_start_place++;
                } else {
                    g_start_place = 0;
                }
                move = (g_start_place << 4) | old;
            }
            if (before != g_start_place) {
                start_menu_draw(move);
                sound_play(0xaa09, 0, 0);
                if (my->key_held == 0) {
                    my->key_wait = 0xe;
                    my->key_held = 1;
                } else {
                    my->key_wait = 7;
                }
            }
        }
    }
}

void title_menu(Actor *self) {
    u16 before, old, move;
    move = 0;
    if (own->begins) {
        title_fade_layer(1, -4);
        title_area_clear(0, 0, 0x160, 0x200, 0);
        g_title_page = 0;
        title_menu_draw(0);
        title_frame_wait();
        own->begins = 0;
        my->key_wait = 0;
        my->key_held = 0;
        title_fade_layer(1, 4);
        card_checks_go_on();
    }
    if (title_busy == 0) {
        if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            if (g_title_place != 4) {
                own->after_check = title_menu_steps[g_title_place];
                own->next = (s32)save_check_screen;
                own->is_set_up = 0;
                own->begins = 1;
            } else {
                own->next = title_menu_steps[g_title_place];
            }
            if (own->next == 0) {
                g_title_end = 0xff;
            }
        } else if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)save_copy_screen;
            own->begins = 1;
        } else if (menu_repeat(self) == 0) {
            before = g_title_place;
            if (g_title_repeated & 0x1000) {
                old = g_title_place;
                if (old) {
                    g_title_place--;
                } else {
                    g_title_place = 5;
                }
                move = (g_title_place << 4) | old;
            }
            if (g_title_repeated & 0x4000) {
                old = g_title_place;
                if (g_title_place != 5) {
                    g_title_place++;
                } else {
                    g_title_place = 0;
                }
                move = (g_title_place << 4) | old;
            }
            if (before != g_title_place) {
                title_menu_draw(move);
                sound_play(0xaa09, 0, 0);
                if (my->key_held == 0) {
                    my->key_wait = 0xe;
                    my->key_held = 1;
                } else {
                    my->key_wait = 7;
                }
            }
        }
    }
}

void title_leave(void) {
    g_title_end = 8;
    title_fade(0, 0x41, -0x20);
}

u8 half_get_bit(u16 *half, u16 bit) {
    u8 v = *half >> bit;
    return v & 1;
}

void half_flip_bit(u16 *half, u16 which) {
    u16 bit;
    bit = 1;
    bit <<= which;
    *half ^= bit;
}

/* Twelve films, four in a row; those that have been seen can be seen again. (When it opens, the first text is shown without
 * the right test: the place is compared with itself. Harmless, the first films always count as seen.) */
void films_gallery(Actor *self) {
    s32 here, next;
    RECT area;
    s16 unused_a;
    s16 unused_b;
    s16 unused_c;
    s16 unused_d;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        title_fade(0, 0x41, -0x20);
        file_read_to((void *)(0x80141800), 0x109);
        if (g_title_abort == 0) {
            images_forget(0x300);
            g_picture_next = 0;
            images_load_tim((u32 *)(0x80141800));
            file_read_to((void *)(0x80136000), 0xe1);
            own->step = 0;
            own->look = 0x20;
            own->depth = 0x200;
            own->scale = 0x64;
            own->corner = 1;
            title_area_clear(0, 0, 0x160, 0x200, 0);
            g_title_page = 0;
            own->column = 0;
            own->row = 0;
            own->repeat_wait = 0;
            films_draw(self);
            title_gallery_shown = 1;
        }
    } else {
        here = own->column + own->row * 4;
        switch (own->step) {
        case 0:
            if (here == (SCORES->marks[0] & here)) {
                if (here < 3) {
                    gallery_text_b(gallery_film_texts[here], 0x19, 0xbc, 0x14, 0, 0, 0);
                } else {
                    gallery_text_b(gallery_film_texts[here], 0x19, 0xc4, 0x14, 0, 0, 0);
                }
            }
            films_draw(self);
            title_fade(0, 0x41, 0x20);
            own->step++;
            return;
        case 1:
            if (title_busy == 0) {
                if (g_title_pressed & 0x40) {
                    sound_play(0xaa06, 0, 0);
                    own->step = 5;
                } else if (g_title_pressed & 0x20) {
                    if (half_get_bit(SCORES->marks, gallery_films[here])) {
                        sound_play(0xaa05, 0, 0);
                        own->step = 10;
                    }
                } else {
                    if (g_title_pressed & 0x1000) {
                        own->row--;
                    } else if (g_title_pressed & 0x4000) {
                        own->row++;
                    } else if (g_title_pressed & 0x8000) {
                        own->column--;
                    } else if (g_title_pressed & 0x2000) {
                        own->column++;
                    } else if (g_title_held & 0x1000) {
                        if (own->repeat_wait >= 9) {
                            own->row--;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x4000) {
                        if (own->repeat_wait >= 9) {
                            own->row++;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x8000) {
                        if (own->repeat_wait >= 9) {
                            own->column--;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x2000) {
                        if (own->repeat_wait >= 9) {
                            own->column++;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else {
                        own->repeat_wait = 0;
                    }
                    if (own->column < 0) {
                        if (own->row == 0) {
                            own->column = 0;
                        } else {
                            own->row--;
                            own->column = 3;
                        }
                    }
                    if (own->column >= 4) {
                        if (own->row == 2) {
                            own->column = 3;
                        } else {
                            own->row++;
                            own->column = 0;
                        }
                    }
                    if (own->row < 0) {
                        own->row = 0;
                    }
                    if (own->row >= 3) {
                        own->row = 2;
                    }
                    if (here != (next = own->column + own->row * 4)) {
                        sound_play(0xaa09, 0, 0);
                        title_area_clear(0x18, 0xac, 0x154, 0x64, 0);
                        if (half_get_bit(SCORES->marks, gallery_films[next])) {
                            if (next < 3) {
                                gallery_text_b(gallery_film_texts[next], 0x19, 0xbc, 0x14, 0, 0, 0);
                            } else {
                                gallery_text_b(gallery_film_texts[next], 0x19, 0xc4, 0x14, 0, 0, 0);
                            }
                        }
                    }
                }
            break;
            }
            return;
        case 5:
            films_draw(self);
            title_fade(0, 0x41, -0x20);
            g_last_ending = g_shared_last_ending;
            file_read_to((void *)(0x80141800), title_ending_pictures[g_last_ending]);
            if (g_title_abort == 0) {
                g_picture_next = 0;
                images_forget(0x300);
                images_load_tim((u32 *)(0x80141800));
                title_area_clear(0, 0, 0x160, 0x200, 0);
                title_gallery_shown = 0;
                file_read(208, (void *)0x801b6800);
                film_file_read_packed(g_film_file_place, 0xd5);
                own->step++;
                return;
            }
            return;
        case 6:
            title_fade(0, 0x41, 0x20);
            own->next = (s32)title_menu;
            own->step = 255;
            own->is_set_up = 0;
            return;
        case 10:
            films_draw(self);
            title_fade(0, 0x41, -0x20);
            film_show(gallery_films[here] | 0x8000);
            area.x = 0;
            area.y = 0;
            area.w = 0x400;
            area.h = 0x200;
            ClearImage(&area, 0, 0, 0);
            file_read(0x33, (void *)0x801c6800);
            title_fade(0, 0x41, -0x20);
            file_read_to((void *)(0x80141800), 0x109);
            if (g_title_abort == 0) {
                images_forget(0x300);
                g_picture_next = 0;
                images_load_tim((u32 *)(0x80141800));
                file_read_to((void *)(0x80136000), 0xe1);
                own->step = 0;
                return;
            }
            return;
        }
        films_draw(self);
    }
}

/* All 242 items and two films, thirteen in a row, six rows at a time. */
void items_gallery(Actor *self) {
    s32 here, next, turned, film;
    u16 *first, *marks;
    u32 unused;
    turned = 0;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        title_fade(0, 0x41, -0x20);
        file_read_to((void *)0x80151800, 0xdd);
        if (g_title_abort == 0) {
            images_forget(0x300);
            g_picture_next = 0;
            images_load_tim((u32 *)0x80151800);
            file_read_to((void *)0x801c1000, 0xe1);
            own->step = 0;
            own->film_shown = 0;
            own->look = 0x20;
            own->depth = 0x200;
            own->scale = 0x64;
            own->corner = 1;
            title_area_clear(0, 0, 0x160, 0x200, 0);
            g_title_page = 0;
            own->column = 0;
            own->row = 0;
            own->repeat_wait = 0;
            own->top = 0;
            items_draw(self);
            title_number_100 = 0x15;
            title_number_10 = 0x15;
            title_number_1 = 0x16;
            title_numbers_shown = 1;
            title_gallery_shown = 1;
            if (bits_all_set((u8 *)0x8010c7a8, 0xf2)) {
                marks = SHARED;
                marks = (u16 *)((u8 *)marks + 0x708);
                first = SHARED;
                first = (u16 *)((u8 *)first + 0x708);
            if (half_get_bit(first, 4) == 0) {
                half_flip_bit(marks, 4);
            }
            if (half_get_bit(marks, 0xd) == 0) {
                half_flip_bit(marks, 0xd);
            }
            }
        }
    } else {
        here = own->column + (own->row + own->top) * 13;
        if ((own->top == 0xd) && (own->step != 6)) {
            image_layer_set(1);
            own->x = 0x108000;
            own->y = 0x88000;
            own->picture = 0x1f;
            own->depth = 0x100;
            image_draw_turned(self);
            own->depth = 0x200;
            image_layer_set(0);
        }
        switch (own->step) {
            case 0:
            if ((here == 0xf2) || (here == 0xf3)) {
                Pair marks = *(Pair *)&gallery_extra_films_first;
                if (half_get_bit(SCORES->marks, marks.v[here - 0xf2])) {
                    gallery_text_revealed((s32)gallery_items[here * 2], 0x19, 0xac, 0x14, 0, 0);
                } else {
                    gallery_text_revealed((s32)g_text_unknown, 0x19, 0xac, 0x14, 0, 0);
                }
            } else if (bits_get((u8 *)0x8010c7a8, here)) {
                gallery_text_revealed((s32)gallery_items[here * 2], 0x19, 0xac, 0x14, 0, 0);
            } else {
                gallery_text_revealed((s32)g_text_unknown, 0x19, 0xac, 0x14, 0, 0);
            }
            items_draw(self);
            title_fade(0, 0x41, 0x20);
            own->step++;
            return;
            case 1:
            if (title_busy == 0) {
                if (g_title_pressed & 0x20) {
                    if ((here == 0xf2) || (here == 0xf3)) {
                        Pair films = *(Pair *)&gallery_extra_films_played;
                        if (half_get_bit(SCORES->marks, film = films.v[here - 0xf2])) {
                            own->film = film;
                            sound_play(0xaa05, 0, 0);
                            own->step = 10;
                        }
                    }
                } else if (g_title_pressed & 0x40) {
                    sound_play(0xaa06, 0, 0);
                    own->step = 5;
                } else {
                    if (g_title_pressed & 0x1000) {
                        own->row--;
                    } else if (g_title_pressed & 0x4000) {
                        own->row++;
                    } else if (g_title_pressed & 0x8000) {
                        own->column--;
                    } else if (g_title_pressed & 0x2000) {
                        own->column++;
                    } else if (g_title_held & 0x1000) {
                        if (own->repeat_wait >= 9) {
                            own->row--;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x4000) {
                        if (own->repeat_wait >= 9) {
                            own->row++;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x8000) {
                        if (own->repeat_wait >= 9) {
                            own->column--;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x2000) {
                        if (own->repeat_wait >= 9) {
                            own->column++;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else {
                        if (g_title_pressed & 4) {
                            own->top -= 6;
                            turned = 1;
                            if (own->top < 0) {
                                own->top = 0;
                            }
                        } else if (g_title_pressed & 8) {
                            own->top += 6;
                            turned = 1;
                            if (own->top >= 0xe) {
                                own->top = 0xd;
                            }
                        }
                        own->repeat_wait = 0;
                    }
                    if (own->column < 0) {
                        if ((own->top == 0) && (own->row == 0)) {
                            own->column = 0;
                        } else {
                            own->row--;
                            own->column = 0xc;
                        }
                    }
                    if (own->column >= 0xd) {
                        if ((own->top == 0xd) && (own->row == 5)) {
                            own->column = 0xc;
                        } else {
                            own->row++;
                            own->column = 0;
                        }
                    }
                    if (own->row < 0) {
                        own->row = 0;
                        if (own->top > 0) {
                            own->top--;
                        }
                    }
                    if (own->row >= 6) {
                        own->row = 5;
                        if (own->top < 0xd) {
                            own->top++;
                        }
                    }
                    if ((own->column + ((own->row + own->top) * 0xd)) >= 0xf4) {
                        own->column = 9;
                        own->row = 5;
                    }
                    if (here != (next = own->column + ((own->row + own->top) * 0xd))) {
                        if (turned) {
                            sound_play(0xaa0a, 0, 0);
                        } else {
                            sound_play(0xaa09, 0, 0);
                        }
                        title_area_clear(0x18, 0xac, 0x154, 0x64, 0);
                        if ((next == 0xf2) || (next == 0xf3)) {
                            Pair marks = *(Pair *)&gallery_extra_films_next;
                            if (half_get_bit(SCORES->marks, marks.v[next - 0xf2])) {
                                gallery_text_revealed((s32)gallery_items[next * 2], 0x19, 0xac, 0x14, 0, 0);
                            } else {
                                gallery_text_revealed((s32)g_text_unknown, 0x19, 0xac, 0x14, 0, 0);
                            }
                        } else if (bits_get((u8 *)0x8010c7a8, next)) {
                            gallery_text_revealed((s32)gallery_items[next * 2], 0x19, 0xac, 0x14, 0, 0);
                        } else {
                            gallery_text_revealed((s32)g_text_unknown, 0x19, 0xac, 0x14, 0, 0);
                        }
                    }
                    here = own->column + (own->row + own->top) * 13 + 1;
                    title_number_100 = here / 100 + 0x15;
                    here %= 100;
                    title_number_10 = here / 10 + 0x15;
                    here %= 10;
                    title_number_1 = here + 0x15;
                }
                break;
            }
            return;
            case 5:
            items_draw(self);
            title_fade(0, 0x41, -0x20);
            g_last_ending = g_shared_last_ending;
            file_read_to((void *)0x80151800, title_ending_pictures[g_last_ending]);
            if (g_title_abort == 0) {
                g_picture_next = 0;
                images_forget(0x300);
                images_load_tim((u32 *)0x80151800);
                title_area_clear(0, 0, 0x160, 0x200, 0);
                title_numbers_shown = 0;
                title_gallery_shown = 0;
                if (own->film_shown != 0) {
                    file_read(208, (void *)0x801b6800);
                    film_file_read_packed(g_film_file_place, 0xd5);
                }
                own->step++;
                return;
            }
            return;
            case 6:
            title_fade(0, 0x41, 0x20);
            own->next = (s32)title_menu;
            own->step = 255;
            own->is_set_up = 0;
            return;
            case 10:
            own->film_shown = 1;
            items_draw(self);
            title_fade(0, 0x41, -0x20);
            film_show(own->film | 0x8000);
            {
            RECT area;
            area.x = 0;
            area.y = 0;
            area.w = 0x400;
            area.h = 0x200;
            ClearImage(&area, 0, 0, 0);
            }
            file_read(0x33, (void *)0x801c6800);
            title_fade(0, 0x41, -0x20);
            file_read_to((void *)0x80151800, 0xdd);
            if (g_title_abort == 0) {
                images_forget(0x300);
                g_picture_next = 0;
                images_load_tim((u32 *)0x80151800);
                file_read_to((void *)0x801c1000, 0xe1);
                own->step = 0;
                return;
            }
            return;
        }
        items_draw(self);
    }
}

/* The texts that have been heard, twelve in a row; when a row is full its thirteenth place shows a picture. */
void cards_gallery(Actor *self) {
    s32 here, before;
    s32 turned;
    u32 unused;
    turned = 0;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        title_fade(0, 0x41, -0x20);
        file_read_to((void *)0x80141800, 0xe0);
        if (g_title_abort == 0) {
            images_forget(0x300);
            g_picture_next = 0;
            images_load_tim((u32 *)0x80141800);
            file_read_to((void *)0x80136000, 0x30);
            own->step = 0;
            own->look = 0x20;
            own->depth = 0x200;
            own->scale = 0x64;
            own->corner = 1;
            title_area_clear(0, 0, 0x160, 0x200, 0);
            g_title_page = 0;
            own->column = 0;
            own->row = 0;
            own->repeat_wait = 0;
            own->top = 0;
            own->page = 0;
            own->blink = 0;
            cards_find_full_rows();
            cards_draw(self);
            title_number_100 = 0x1f;
            title_number_10 = 0x1f;
            title_number_1 = 0x20;
            title_numbers_shown = 1;
            title_gallery_shown = 1;
        }
    } else {
        here = own->column + (own->row + own->top) * 12;
        before = own->column + (own->row + own->top) * 13;
        switch (own->step) {
            case 0:
            own->page = 0;
            if (own->column != 0xc) {
                if (bits_get_from_top((u8 *)0x8010bee8, here)) {
                    gallery_text_a(gallery_cards[here].lines[own->page], 0x11, 0xac, 0x14, 0, 0, 0);
                } else {
                    gallery_text_a((s32)g_text_none_b, 0x11, 0xac, 0x14, 0, 0, 0);
                }
            } else if (cards_row_is_full(own->row + own->top)) {
                gallery_text_a((s32)g_text_none_a, 0x11, 0xac, 0x14, 0, 0, 2);
            } else {
                gallery_text_a((s32)g_text_none_b, 0x11, 0xac, 0x14, 0, 0, 0);
            }
            cards_draw(self);
            title_fade(0, 0x41, 0x20);
            own->step++;
            return;
            case 1:
            if (title_busy == 0) {
                if (g_title_pressed & 0x40) {
                    sound_play(0xaa06, 0, 0);
                    own->step = 5;
                } else if (g_title_pressed & 0x20) {
                    if (own->column != 0xc) {
                        if (bits_get_from_top((u8 *)0x8010bee8, here)) {
                            if (gallery_cards[here].lines[own->page + 1]) {
                                own->page++;
                                title_area_clear(0x10, 0xac, 0x154, 0x64, 0);
                                gallery_text_a(gallery_cards[here].lines[own->page], 0x11, 0xac, 0x14, 0, 0, 0);
                                goto move;
                            }
                        }
                    } else if (cards_row_is_full(own->row + own->top)) {
                        sound_play(0xaa05, 0, 0);
                        own->step = 10;
                        title_checks_stopped = 1;
                    } else {
                        goto move;
                    }
                } else {
                    move:
                    if (g_title_pressed & 0x1000) {
                        own->row--;
                    } else if (g_title_pressed & 0x4000) {
                        own->row++;
                    } else if (g_title_pressed & 0x8000) {
                        own->column--;
                    } else if (g_title_pressed & 0x2000) {
                        own->column++;
                    } else if (g_title_held & 0x1000) {
                        if (own->repeat_wait >= 9) {
                            own->row--;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x4000) {
                        if (own->repeat_wait >= 9) {
                            own->row++;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x8000) {
                        if (own->repeat_wait >= 9) {
                            own->column--;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else if (g_title_held & 0x2000) {
                        if (own->repeat_wait >= 9) {
                            own->column++;
                            own->repeat_wait = 7;
                        } else {
                            own->repeat_wait++;
                        }
                    } else {
                        if (g_title_pressed & 4) {
                            own->top -= 6;
                            turned = 1;
                            if (own->top < 0) {
                                own->top = 0;
                            }
                        } else if (g_title_pressed & 8) {
                            own->top += 6;
                            turned = 1;
                            if (own->top >= 0xa) {
                                own->top = 9;
                            }
                        }
                        own->repeat_wait = 0;
                    }
                    if (own->column < 0) {
                        if ((own->top == 0) && (own->row == 0)) {
                            own->column = 0;
                        } else {
                            own->row--;
                            own->column = 0xc;
                        }
                    }
                    if (own->column >= 0xd) {
                        if ((own->top == 9) && (own->row == 5)) {
                            own->column = 0xc;
                        } else {
                            own->row++;
                            own->column = 0;
                        }
                    }
                    if (own->row < 0) {
                        own->row = 0;
                        if (own->top > 0) {
                            own->top--;
                        }
                    }
                    if (own->row >= 6) {
                        own->row = 5;
                        if (own->top < 9) {
                            own->top++;
                        }
                    }
                    if (before != own->column + (own->row + own->top) * 13) {
                        here = own->column + (own->row + own->top) * 12;
                        if (turned) {
                            sound_play(0xaa0a, 0, 0);
                        } else {
                            sound_play(0xaa09, 0, 0);
                        }
                        title_area_clear(0x10, 0xac, 0x154, 0x64, 0);
                        own->page = 0;
                        if (own->column != 0xc) {
                            if (bits_get_from_top((u8 *)0x8010bee8, here)) {
                                gallery_text_a(gallery_cards[here].lines[own->page], 0x11, 0xac, 0x14, 0, 0, 0);
                            } else {
                                gallery_text_a((s32)g_text_none_b, 0x11, 0xac, 0x14, 0, 0, 0);
                            }
                        } else if (cards_row_is_full(own->row + own->top)) {
                            gallery_text_a((s32)g_text_none_a, 0x11, 0xac, 0x14, 0, 0, 2);
                        } else {
                            gallery_text_a((s32)g_text_none_b, 0x11, 0xac, 0x14, 0, 0, 0);
                        }
                    }
                    title_numbers_shown = 1;
                    here = own->column + (own->row + own->top) * 13 + 1;
                    title_number_100 = here / 100 + 0x1f;
                    here %= 100;
                    title_number_10 = here / 10 + 0x1f;
                    here %= 10;
                    title_number_1 = here + 0x1f;
                }
                break;
            }
            return;
            case 5:
            cards_draw(self);
            title_fade(0, 0x41, -0x20);
            g_last_ending = g_shared_last_ending;
            file_read_to((void *)0x80141800, title_ending_pictures[g_last_ending]);
            if (g_title_abort == 0) {
                g_picture_next = 0;
                images_forget(0x300);
                images_load_tim((u32 *)0x80141800);
                title_area_clear(0, 0, 0x160, 0x200, 0);
                title_numbers_shown = 0;
                title_gallery_shown = 0;
                own->step++;
                return;
            }
            return;
            case 6:
            title_fade(0, 0x41, 0x20);
            own->next = (s32)title_menu;
            own->step = 255;
            own->is_set_up = 0;
            return;
            case 10:
            cards_draw(self);
            title_fade(0, 0x41, -0x20);
            file_read_to((void *)0x80141800, gallery_card_files[(own->row + own->top)]);
            if (g_title_abort == 0) {
                title_numbers_shown = 0;
                title_task_flags = 0x10;
                g_picture_next = 0;
                images_forget(0x300);
                images_load_tim((u32 *)0x80141800);
                title_area_clear(0, 0, 0x160, 0x200, 0);
                own->step++;
                return;
            }
            return;
            case 11:
            title_fade(0, 0x41, 0x20);
            own->step++;
            return;
            case 12:
            if (g_title_pressed & 0x40) {
                sound_play(0xaa06, 0, 0);
                title_fade(0, 0x41, -0x20);
                title_task_flags = 0x1020;
                title_numbers_shown = 1;
                title_checks_stopped = 0;
                SetDispMask(0);
                title_screen_setup(1);
                g_fade_light = -0xff;
                hokori();
                title_pieces_draw();
                SetDispMask(1);
                file_read_to((void *)0x80141800, 0xe0);
                if (g_title_abort == 0) {
                    images_forget(0x300);
                    g_picture_next = 0;
                    images_load_tim((u32 *)0x80141800);
                    own->step = 0;
                    return;
                }
            }
            return;
        }
        cards_draw(self);
    }
}

/* step 2 to 4: turns a page down, 20 to 22: up. */
void scores_screen(Actor *self) {
    ScoreFile *scores;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        title_fade(0, 0x41, -0x20);
        file_read_to((void *)0x80151800, 0xda);
        if (g_title_abort == 0) {
            images_forget(0x300);
            g_picture_next = 0;
            images_load_tim((u32 *)0x80151800);
            own->step = 0;
            own->shows_times = 0;
            scores = SHARED;
            scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
            if (scores->last_place == 0) {
                own->first_place = 1;
            } else if (scores->last_place <= 10) {
                own->first_place = 1;
            } else if (scores->last_place <= 20) {
                own->first_place = 11;
            } else if (scores->last_place <= 30) {
                own->first_place = 21;
            } else if (scores->last_place <= 40) {
                own->first_place = 31;
            } else {
                own->first_place = 41;
            }
            own->unused_48 = 0;
            own->unused_49 = 8;
            own->look = 0x20;
            own->depth = 0x100;
            own->scale = 100;
            own->corner = 1;
            own->picture_u16 = 3;
            title_area_clear(0, 0, 0x160, 0x200, 0);
            g_title_page = 0;
            gallery_draw_frame(self);
        }
    } else {
        switch (own->step) {
        case 0:
            scores_draw(own->first_place, own->shows_times);
            gallery_draw_frame(self);
            title_fade(0, 0x41, 0x20);
            own->step = 1;
            return;
        case 1:
            if (title_busy) {
                image_layer_set(1);
                own->x = 0x6c000;
                own->y = 0x16000;
                own->picture_u16 = 15;
                image_draw_turned(self);
                image_layer_set(0);
                return;
            }
            if (g_title_pressed & 0x40) {
                sound_play(0xaa06, 0, 0);
                own->step = 5;
                break;
            }
            if (g_title_pressed & 0x8000) {
                if (own->shows_times) {
                    sound_play(0xaa09, 0, 0);
                    own->shows_times--;
                    picture_put(1, title_layer_numbers, 0xbcf8, 0, 0x50, 160);
                }
            } else if (g_title_pressed & 0x2000) {
                if (own->shows_times == 0) {
                    sound_play(0xaa09, 0, 0);
                    own->shows_times++;
                    picture_put(1, title_layer_times, 0xbcf8, 0, 0x50, 160);
                }
            }
            if (g_title_pressed & 0x1000) {
                if (own->first_place != 1) {
                    own->first_place -= 10;
                    own->dark = 0;
                    own->step = 20;
                    sound_play(0xaa0a, 0, 0);
                }
            } else if (g_title_pressed & 0x4000) {
                if (own->first_place != 41) {
                    own->first_place += 10;
                    own->dark = 0;
                    own->step = 2;
                    sound_play(0xaa0a, 0, 0);
                }
            }
            break;
        case 2:
            title_light_set(1, own->dark >> 8);
            if (own->dark < 0x1f00) {
                own->dark += 0x180;
            }
            g_title_page += 0x8000;
            if (g_title_page == 0x100000) {
                own->step = 3;
            }
            break;
        case 3:
            scores_draw(own->first_place, own->shows_times);
            own->step = 4;
            g_title_page = -0x100000;
            break;
        case 4:
            title_light_set(1, own->dark >> 8);
            if (g_title_page > -0xa0000 && (own->dark_s16 & 0xff00)) {
                own->dark_s16 -= 0x200;
                if (own->dark_s16 < 0) {
                    own->dark_s16 = 0;
                }
            }
            g_title_page += 0x8000;
            if (g_title_page == 0) {
                own->step = 1;
            }
            break;
        case 20:
            title_light_set(1, own->dark >> 8);
            if (own->dark < 0x1f00) {
                own->dark += 0x180;
            }
            g_title_page -= 0x8000;
            if (g_title_page == -0x100000) {
                own->step = 21;
            }
            break;
        case 21:
            scores_draw(own->first_place, own->shows_times);
            own->step = 22;
            g_title_page = 0x100000;
            break;
        case 22:
            title_light_set(1, own->dark >> 8);
            if (g_title_page < 0xa0000 && (own->dark_s16 & 0xff00)) {
                own->dark_s16 -= 0x200;
                if (own->dark_s16 < 0) {
                    own->dark_s16 = 0;
                }
            }
            g_title_page -= 0x8000;
            if (g_title_page == 0) {
                own->step = 1;
            }
            break;
        case 5:
            gallery_draw_frame(self);
            title_fade(0, 0x41, -0x20);
            g_last_ending = g_shared_last_ending;
            file_read_to((void *)0x80151800, title_ending_pictures[g_last_ending]);
            if (g_title_abort == 0) {
                g_picture_next = 0;
                images_forget(0x300);
                images_load_tim((u32 *)0x80151800);
                title_area_clear(0, 0, 0x160, 0x200, 0);
                own->step++;
            }
            return;
        case 6:
            title_fade(0, 0x41, 0x20);
            own->next = (s32)title_menu;
            own->step = 0xff;
            own->is_set_up = 0;
            return;
        }
        gallery_draw_frame(self);
    }
}

/* Leaving the title menu: writes the settings to the card when they were changed. card_step: 2 what is on the card, 4 makes
 * the file, 5 and 6 write; 50 to 53 formats the card; 111 = a message to be confirmed. */
void save_copy_screen(Actor *self) {
    s32 result;
    ScoreFile *file, *card;
    file = SHARED;
    file = (ScoreFile *)((u8 *)file + SCORES_AT);
    card = SHARED;
    card = (ScoreFile *)((u8 *)card + SCORES_AT);
    if (own->begins & 1) {
        own->card_step = 0;
        own->unused_45 = 0;
        own->unused_46 = 0;
        own->unused_47 = 0;
        own->box_s8 = 0;
        own->says_no = 0;
        own->begins = 0;
        card_checks_stop();
    }
    switch (own->card_step) {
        case 0:
        if (g_scores_state & 2) {
            own->says_no = 1;
            yes_no_ask(self, 0x9b6);
            own->card_step++;
            return;
        }
        own->next = (s32)start_menu;
        own->begins = 1;
        return;
        case 1:
        if (g_title_pressed & 0x8000) {
            sound_play(0xaa09, 0, 0);
            if (own->says_no & 0x7f) {
                own->says_no = 0;
            }
        } else if (g_title_pressed & 0x2000) {
            sound_play(0xaa09, 0, 0);
            if ((own->says_no & 0x7f) != 1) {
                own->says_no = 1;
            }
        } else if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            if (!(own->says_no & 0x7f)) {
                save_say(self, 0x3a6);
                card->checksum = checksum(&card->checksum, 0xdc0);
                own->card_step++;
            } else {
                own->next = (s32)start_menu;
                own->begins = 1;
            }
        } else if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)title_menu;
            own->begins = 1;
        }
        yes_no_draw(self);
        return;
        case 2:
        switch (result = card_files(0)) {
            case -1:
            save_say(self, 0x4f6);
            own->card_step = 111;
            own->unused_47 = 0;
            return;
            case -3:
            own->unused_46 = 1;
            own->card_step = 0x32;
            own->says_no = 1;
            return;
            case -2:
            save_say(self, 0x516);
            own->card_step = 111;
            return;
            default:
            if (result & 1) {
                save_say_long(self, 0x46c);
                own->card_step = 0x96;
                return;
            }
            own->says_no = 1;
            own->unused_46 = 0;
            own->unused_47 = 1;
            own->card_step++;
            yes_no_ask(self, 0x9c8);
            return;
        }
        break;
        case 3:
        if (g_title_pressed & 0x8000) {
            sound_play(0xaa09, 0, 0);
            if (own->says_no & 0x7f) {
                own->says_no = 0;
            }
        } else if (g_title_pressed & 0x2000) {
            sound_play(0xaa09, 0, 0);
            if ((own->says_no & 0x7f) != 1) {
                own->says_no = 1;
            }
        } else if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            if (!(own->says_no & 0x7f)) {
                own->card_step = 230;
            } else {
                own->card_step = 0;
            }
        } else if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->card_step = 0;
        }
        yes_no_draw(self);
        return;
        case 230:
        if (card_is_done(0, &result, 1)) {
            if (result == 3) {
                save_say(self, 0xa0c);
                own->card_step = 2;
                return;
            }
            save_say_long(self, 0x9e6);
            own->card_step = 4;
            return;
        }
        default:
        return;
        case 4:
        switch (card_make_scores()) {
            case 0:
            own->card_step++;
            return;
            case 2:
            own->card_step = 0x32;
            return;
            case 3:
            own->card_step++;
            return;
            case 1:
            save_say(self, 0x4f6);
            own->card_step = 111;
            return;
            case 4:
            save_say_long(self, 0x8e6);
            own->card_step = 111;
            return;
        }
        break;
        case 5:
        switch (card_write_scores(file)) {
            case 0:
            own->card_step++;
            return;
            case 1:
            save_say(self, 0x796);
            own->card_step = 111;
            return;
        }
        break;
        case 6:
        switch (card_write_done(0)) {
            case 0:
            g_scores_state = 1;
            own->next = (s32)start_menu;
            own->begins = 1;
            return;
            case 1:
            save_say(self, 0x796);
            own->card_step = 111;
            return;
        }
        break;
        case 30:
        if (g_title_pressed & 0x8000) {
            sound_play(0xaa09, 0, 0);
            if (own->says_no & 0x7f) {
                own->says_no = 0;
            }
        } else if (g_title_pressed & 0x2000) {
            sound_play(0xaa09, 0, 0);
            if ((own->says_no & 0x7f) != 1) {
                own->says_no = 1;
            }
        } else if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            if (!(own->says_no & 0x7f)) {
                own->card_step = 5;
            } else {
                own->card_step = 0;
            }
        } else if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->card_step = 0;
        }
        yes_no_draw(self);
        return;
        case 50:
        own->says_no = 1;
        save_ask(self, 0x5f0, 0x608, 0x614);
        own->card_step++;
        return;
        case 51:
        if (g_title_pressed & 0x1000) {
            sound_play(0xaa09, 0, 0);
            if (own->says_no & 0x7f) {
                own->says_no = 0;
            }
        } else if (g_title_pressed & 0x4000) {
            sound_play(0xaa09, 0, 0);
            if ((own->says_no & 0x7f) != 1) {
                own->says_no = 1;
            }
        } else if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            if (!(own->says_no & 0x7f)) {
                own->card_step++;
            } else {
                own->card_step = 0;
            }
        } else if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->card_step = 0;
        }
        save_choice_draw(self, 0x608, 0x614);
        return;
        case 52:
        if (card_is_done(0, &result, 1)) {
            if (result == 3) {
                save_say(self, 0xa0c);
                own->card_step = 2;
                return;
            }
            save_say_long(self, 0x620);
            own->card_step++;
            return;
        }
        break;
        case 53:
        switch (card_format(0)) {
            case 0:
            own->says_no = 1;
            own->unused_46 = 0;
            own->unused_47 = 1;
            own->card_step++;
            yes_no_ask(self, 0x9c8);
            own->card_step = 3;
            return;
            case 1:
            case -1:
            save_say(self, 0x64a);
            own->card_step = 111;
            return;
        }
        break;
        case 150:
        own->card_step = 5;
        return;
        case 111:
        if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            own->says_no = 0;
            own->card_step = 0;
        }
        break;
    }
}

/* Before anything that needs the scores file: it is read once, or made new. */
void save_check_screen(Actor *self) {
    ScoreFile *file, *scores;
    s32 cards;
    if (own->begins & 1) {
        own->card_step = 0;
        own->unused_45 = 0;
        own->unused_46 = 0;
        own->unused_47 = 0;
        own->box_s8 = 0;
        own->says_no_s8 = 0;
        own->begins = 0;
        card_checks_stop();
    }
    switch (own->card_step) {
    case 0:
        if (g_scores_state & 1) {
            g_menu_before = (s32)title_menu;
            own->next = own->after_check;
            own->is_set_up = 0;
            own->begins = 0;
            card_checks_go_on();
            return;
        }
        save_say(self, 0x3a6);
        own->card_step++;
        return;
    case 1:
        switch (cards = card_files(0)) {
        case -1:
            save_say(self, 0x506);
            own->card_step = 140;
            own->unused_47 = 0;
            return;
        case -3:
            save_say_long(self, 0x95c);
            own->card_step = 141;
            return;
        case -2:
            save_say(self, 0x516);
            own->card_step = 140;
            return;
        default:
            if (cards & 1) {
                own->card_step = 0x64;
                return;
            }
            save_say_long(self, 0x95c);
            own->unused_46 = 0;
            own->unused_47 = 1;
            own->card_step = 141;
            return;
        }
        break;
    case 100:
        save_say_long(self, 0x4d2);
        own->card_step++;
        return;
    case 101:
        switch (card_read_scores(SCORES)) {
        case 0:
            own->card_step++;
            return;
        case 1:
            own->card_step = 110;
            return;
        }
        break;
    case 102:
        switch (card_read_done(0)) {
        case 0:
            scores = SHARED;
            scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
            file = SHARED;
            file = (ScoreFile *)((u8 *)file + SCORES_AT);
            if (card_check_scores(file) == 0) {
                g_scores_state = 1;
                g_menu_before = (s32)title_menu;
                own->next = own->after_check;
                own->is_set_up = 0;
                own->begins = 0;
                card_checks_go_on();
                g_mono = (u8)scores->mono;
                g_effects_setting = scores->effects_volume;
                g_music_setting = scores->music_volume;
                sound_settings_apply(0);
                g_buttons_kind = scores->buttons_kind;
                if (g_buttons_kind == 3) {
                    title_buttons[0] = scores->buttons[0];
                    title_buttons_1 = scores->buttons[1];
                    title_buttons_2 = scores->buttons[2];
                    title_buttons_3 = scores->buttons[3];
                    title_buttons_4 = scores->buttons[4];
                    return;
                }
            } else {
                save_say_long(self, 0x6e0);
                own->card_step = 141;
                return;
            }
            break;
        case 1:
            own->card_step = 110;
            return;
        }
        break;
    case 110:
        save_say(self, 0x68a);
        own->card_step++;
        return;
    case 111:
        if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    case 140:
        if (g_title_pressed & 0x8a0) {
            save_say_long(self, 0x95c);
            own->card_step++;
            return;
        }
        if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    case 141:
        if (g_title_pressed & 0x8a0) {
            scores_file_new();
            g_scores_state = 1;
            g_menu_before = (s32)title_menu;
            own->next = own->after_check;
            own->is_set_up = 0;
            own->begins = 0;
            return;
        }
        if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    }
}

/* Reads the saved game (SAVE). */
void save_load_screen(Actor *self) {
    ScoreFile *file, *scores;
    s32 cards;
    if (own->begins & 1) {
        own->card_step = 240;
        own->unused_45 = 0;
        own->unused_46 = 0;
        own->unused_47 = 0;
        own->box_s8 = 0;
        own->says_no = 0;
        own->begins = 0;
        card_checks_stop();
    }
    switch (own->card_step) {
    case 240:
        own->says_no = 0;
        yes_no_ask(self, 0x5c6);
        own->card_step++;
        return;
    case 241:
        if (g_title_pressed & 0x8000) {
            sound_play(0xaa09, 0, 0);
            if (own->says_no & 0x7f) {
                own->says_no = 0;
            }
        } else if (g_title_pressed & 0x2000) {
            sound_play(0xaa09, 0, 0);
            if ((own->says_no & 0x7f) != 1) {
                own->says_no = 1;
            }
        } else if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            if (!(own->says_no & 0x7f)) {
                own->card_step = 0;
            } else {
                own->next = (s32)start_menu;
                own->begins = 1;
            }
        } else if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        yes_no_draw(self);
        return;
    case 0:
        save_say(self, 0x3a6);
        own->card_step++;
        return;
    case 1:
        switch (cards = card_files(0)) {
        case -1:
            save_say(self, 0x4f6);
            own->card_step = 111;
            own->unused_47 = 0;
            return;
        case -3:
            save_say(self, 0x6b8);
            own->card_step = 111;
            return;
        case -2:
            save_say(self, 0x516);
            own->card_step = 111;
            return;
        default:
            if (cards & 2) {
                if (g_scores_state & 1) {
                    own->card_step = 4;
                    return;
                }
                if (cards & 1) {
                    save_say_long(self, 0x4d2);
                    own->card_step++;
                    return;
                }
                save_say_long(self, 0x938);
                own->card_step = 141;
                return;
            }
            save_say(self, 0x6b8);
            own->card_step = 111;
            return;
        }
        break;
    case 2:
        switch (card_read_scores(SCORES)) {
        case 0:
            own->card_step++;
            return;
        case 1:
            save_say(self, 0x68a);
            own->card_step = 140;
            return;
        }
        break;
    case 3:
        switch (card_read_done(0)) {
        case 0:
            scores = SHARED;
            scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
            file = SHARED;
            file = (ScoreFile *)((u8 *)file + SCORES_AT);
            if (card_check_scores(file) == 0) {
                g_scores_state = 1;
                own->card_step++;
                g_mono = (u8)scores->mono;
                g_effects_setting = scores->effects_volume;
                g_music_setting = scores->music_volume;
                sound_settings_apply(0);
                g_buttons_kind = scores->buttons_kind;
                if (g_buttons_kind == 3) {
                    title_buttons[0] = scores->buttons[0];
                    title_buttons_1 = scores->buttons[1];
                    title_buttons_2 = scores->buttons[2];
                    title_buttons_3 = scores->buttons[3];
                    title_buttons_4 = scores->buttons[4];
                    return;
                }
            } else {
                save_say(self, 0x980);
                own->card_step = 140;
                return;
            }
            break;
        case 1:
            save_say(self, 0x68a);
            own->card_step = 140;
            return;
        }
        break;
    case 4:
        save_say_long(self, 0x3b8);
        own->card_step++;
        return;
    case 5:
        switch (card_read_game(SAVE)) {
        case 0:
            own->card_step++;
            return;
        case 1:
            save_say(self, 0x68a);
            own->card_step = 111;
            return;
        }
        break;
    case 6:
        switch (card_read_done(0)) {
        case 0:
            if (card_check_game(SAVE) == 0) {
                own->card_step = 250;
                return;
            }
            save_say(self, 0x9a4);
            own->card_step = 111;
            return;
        case 1:
            save_say(self, 0x68a);
            own->card_step = 111;
            return;
        }
        break;
    case 111:
        if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    case 250:
        own->next = 0;
        g_title_end = 2;
        g_card_from_menu = 1;
        title_fade(0, 0x41, -0x20);
        return;
    case 140:
        if (g_title_pressed & 0x8a0) {
            save_say_long(self, 0x938);
            own->card_step++;
            return;
        }
        if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    case 141:
        if (g_title_pressed & 0x8a0) {
            scores_file_new();
            own->card_step = 4;
            g_scores_state = 1;
            return;
        }
        if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    }
}

/* Reads the game to go on with (CONT), and deletes it from the card. */
void save_make_screen(Actor *self) {
    ScoreFile *file, *scores;
    s32 cards;
    if (own->begins & 1) {
        own->card_step = 240;
        own->unused_45 = 0;
        own->unused_46 = 0;
        own->unused_47 = 0;
        own->box_s8 = 0;
        own->says_no = 0;
        own->begins = 0;
        card_checks_stop();
    }
    switch (own->card_step) {
    case 240:
        own->says_no = 0;
        yes_no_ask(self, 0x5a0);
        own->card_step++;
        return;
    case 241:
        if (g_title_pressed & 0x8000) {
            sound_play(0xaa09, 0, 0);
            if (own->says_no & 0x7f) {
                own->says_no = 0;
            }
        } else if (g_title_pressed & 0x2000) {
            sound_play(0xaa09, 0, 0);
            if ((own->says_no & 0x7f) != 1) {
                own->says_no = 1;
            }
        } else if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            if (!(own->says_no & 0x7f)) {
                own->card_step = 0;
            } else {
                own->next = (s32)start_menu;
                own->begins = 1;
            }
        } else if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        yes_no_draw(self);
        return;
    case 0:
        save_say(self, 0x3a6);
        own->card_step++;
        return;
    case 1:
        switch (cards = card_files(0)) {
        case -1:
            save_say(self, 0x4f6);
            own->card_step = 111;
            own->unused_47 = 0;
            return;
        case -3:
            save_say(self, 0x6cc);
            g_start_place = 0;
            own->card_step = 111;
            return;
        case -2:
            save_say(self, 0x516);
            own->card_step = 111;
            return;
        default:
            if (cards & 4) {
                if (g_scores_state & 1) {
                    own->card_step = 4;
                    return;
                }
                if (cards & 1) {
                    save_say_long(self, 0x4d2);
                    own->card_step++;
                    return;
                }
                save_say_long(self, 0x938);
                own->card_step = 141;
                return;
            }
            save_say(self, 0x6cc);
            g_start_place = 0;
            own->card_step = 111;
            return;
        }
        break;
    case 2:
        switch (card_read_scores(SCORES)) {
        case 0:
            own->card_step++;
            return;
        case 1:
            save_say(self, 0x68a);
            own->card_step = 140;
            return;
        }
        break;
    case 3:
        switch (card_read_done(0)) {
        case 0:
            scores = SHARED;
            scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
            file = SHARED;
            file = (ScoreFile *)((u8 *)file + SCORES_AT);
            if (card_check_scores(file) == 0) {
                g_scores_state = 1;
                own->card_step++;
                g_mono = (u8)scores->mono;
                g_effects_setting = scores->effects_volume;
                g_music_setting = scores->music_volume;
                sound_settings_apply(0);
                g_buttons_kind = scores->buttons_kind;
                if (g_buttons_kind == 3) {
                    title_buttons[0] = scores->buttons[0];
                    title_buttons_1 = scores->buttons[1];
                    title_buttons_2 = scores->buttons[2];
                    title_buttons_3 = scores->buttons[3];
                    title_buttons_4 = scores->buttons[4];
                    return;
                }
            } else {
                save_say(self, 0x980);
                own->card_step = 140;
                return;
            }
            break;
        case 1:
            save_say(self, 0x68a);
            own->card_step = 140;
            return;
        }
        break;
    case 4:
        save_say_long(self, 0x3e4);
        own->card_step++;
        return;
    case 5:
        switch (card_read_go_on(SAVE)) {
        case 0:
            own->card_step++;
            return;
        case 1:
            save_say(self, 0x4f6);
            own->card_step = 111;
            return;
        }
        break;
    case 6:
        switch (card_read_done(0)) {
        case 0:
            if (card_check_game(SAVE) == 0) {
                own->card_step = 250;
                return;
            }
            save_say(self, 0x992);
            own->card_step = 111;
            return;
        case 1:
            save_say(self, 0x68a);
            own->card_step = 111;
            return;
        }
        break;
    case 111:
        if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    case 250:
        if (card_delete_go_on()) {
            save_say(self, 0x68a);
            own->card_step = 111;
            return;
        }
        own->next = 0;
        g_title_end = 2;
        g_card_from_menu = 0;
        title_fade(0, 0x41, -0x20);
        return;
    case 140:
        if (g_title_pressed & 0x8a0) {
            save_say_long(self, 0x938);
            own->card_step++;
            return;
        }
        if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    case 141:
        if (g_title_pressed & 0x8a0) {
            scores_file_new();
            own->card_step = 4;
            g_scores_state = 1;
            return;
        }
        if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    }
}

void save_before_name_screen(Actor *self) {
    ScoreFile *file, *scores;
    s32 cards;
    if (own->begins & 1) {
        own->card_step = 0;
        own->unused_45 = 0;
        own->unused_46 = 0;
        own->unused_47 = 0;
        own->box_s8 = 0;
        own->says_no_s8 = 0;
        own->begins = 0;
        card_checks_stop();
    }
    switch (own->card_step) {
    case 0:
        if (g_scores_state & 1) {
            g_menu_before = (s32)start_menu;
            own->next = (s32)name_screen;
            card_checks_go_on();
            return;
        }
        save_say(self, 0x3a6);
        own->card_step++;
        return;
    case 1:
        switch (cards = card_files(0)) {
        case -1:
            save_say(self, 0x506);
            own->card_step = 140;
            own->unused_47 = 0;
            return;
        case -3:
            save_say_long(self, 0x914);
            own->unused_46 = 0;
            own->unused_47 = 1;
            own->card_step = 141;
            return;
        case -2:
            save_say(self, 0x516);
            own->card_step = 140;
            return;
        default:
            if (cards & 1) {
                own->card_step = 0x64;
                return;
            }
            save_say_long(self, 0x914);
            own->unused_46 = 0;
            own->unused_47 = 1;
            own->card_step = 141;
            return;
        }
        break;
    case 100:
        save_say_long(self, 0x4d2);
        own->card_step++;
        return;
    case 101:
        switch (card_read_scores(SCORES)) {
        case 0:
            own->card_step++;
            return;
        case 1:
            own->card_step = 110;
            return;
        }
        break;
    case 102:
        switch (card_read_done(0)) {
        case 0:
            scores = SHARED;
            scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
            file = SHARED;
            file = (ScoreFile *)((u8 *)file + SCORES_AT);
            if (card_check_scores(file) == 0) {
                g_scores_state = 1;
                g_menu_before = (s32)start_menu;
                own->next = (s32)name_screen;
                card_checks_go_on();
                g_mono = (u8)scores->mono;
                g_effects_setting = scores->effects_volume;
                g_music_setting = scores->music_volume;
                sound_settings_apply(0);
                g_buttons_kind = scores->buttons_kind;
                if (g_buttons_kind == 3) {
                    title_buttons[0] = scores->buttons[0];
                    title_buttons_1 = scores->buttons[1];
                    title_buttons_2 = scores->buttons[2];
                    title_buttons_3 = scores->buttons[3];
                    title_buttons_4 = scores->buttons[4];
                    return;
                }
            } else {
                save_say_long(self, 0x6e0);
                own->card_step = 141;
                return;
            }
            break;
        case 1:
            own->card_step = 110;
            return;
        }
        break;
    case 110:
        save_say(self, 0x68a);
        own->card_step++;
        return;
    case 111:
        if (g_title_pressed & 0x8a0) {
            sound_play(0xaa05, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    case 140:
        if (g_title_pressed & 0x8a0) {
            save_say_long(self, 0x914);
            own->card_step++;
            return;
        }
        if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    case 141:
        if (g_title_pressed & 0x8a0) {
            scores_file_new();
            g_scores_state = 1;
            g_menu_before = (s32)start_menu;
            own->next = (s32)name_screen;
            card_checks_go_on();
            return;
        }
        if (g_title_pressed & 0x40) {
            sound_play(0xaa06, 0, 0);
            own->next = (s32)start_menu;
            own->begins = 1;
        }
        break;
    }
}

void save_say(Actor *self, s32 text) {
    if (own->box != 1) {
        title_fade_layer(1, -4);
        title_area_clear(0, 0, 0x160, 0x200, 0);
        g_title_page = 0;
        frame_draw_box(0x38, 0x48, 0x22, 4);
    }
    text_place(0x40, 0x50, 1, 0, 0);
    text_show_all(0x801c6800, (s32)((u8 *)0x801b6800 + text), 0);
    title_frame_wait();
    if (own->box == 0) {
        title_fade_layer(1, 4);
    }
    own->box = 1;
}

void save_say_long(Actor *self, s32 text) {
    if (own->box != 2) {
        title_fade_layer(1, -4);
        title_area_clear(0, 0, 0x160, 0x200, 0);
        g_title_page = 0;
        frame_draw_box(0x38, 0x48, 0x22, 8);
    } else {
        title_area_clear(0x40, 0x50, 0x100, 0x30, 0);
    }
    text_place(0x40, 0x50, 3, 0, 0);
    text_show_all(0x801c6800, (s32)((u8 *)0x801b6800 + text), 0);
    title_frame_wait();
    if (own->box == 0) {
        title_fade_layer(1, 4);
    }
    own->box = 2;
}

void save_choice_draw(Actor *self, s32 text_yes, s32 text_no) {
    u8 no;
    if (!((no = own->says_no) & 0x80)) {
        if (no == 0) {
            text_place(0x58, 0x78, 1, 0, 0);
            text_show_all(0x801c6800, (s32)((u8 *)0x801b6800 + text_yes), 1);
            text_place(0x50, 0x88, 1, 0, 0);
            text_show_all(0x801c6800, (s32)((u8 *)0x801b6800 + text_no), 0);
        } else {
            text_place(0x58, 0x78, 1, 0, 0);
            text_show_all(0x801c6800, (s32)((u8 *)0x801b6800 + text_yes), 0);
            text_place(0x50, 0x88, 1, 0, 0);
            text_show_all(0x801c6800, (s32)((u8 *)0x801b6800 + text_no), 1);
        }
        own->says_no |= 0x80;
    }
}

void save_ask(Actor *self, s32 text, s32 text_yes, s32 text_no) {
    title_fade_layer(1, -4);
    title_area_clear(0, 0, 0x160, 0x200, 0);
    g_title_page = 0;
    frame_draw_box(0x38, 0x40, 0x20, 12);
    text_place(0x40, 0x48, 2, 0, 0);
    text_show_all(0x801c6800, (s32)((u8 *)0x801b6800 + text), 0);
    save_choice_draw((Actor *)self, (s32)text_yes, (s32)text_no);
    title_frame_wait();
    title_fade_layer(1, 4);
    (*(s8 *)((u8 *)self + 0x48)) = 0;
}

void yes_no_draw(Actor *self) {
    u8 no;
    if (!((no = own->says_no) & 0x80)) {
        if (no == 0) {
            text_place(0x60, 0x80, 1, 0, 0);
            text_show_all(0x801c6800, 0x801b6d98, 1);
            text_place(0xe0, 0x80, 1, 0, 0);
            text_show_all(0x801c6800, 0x801b6d9c, 0);
        } else {
            text_place(0x60, 0x80, 1, 0, 0);
            text_show_all(0x801c6800, 0x801b6d98, 0);
            text_place(0xe0, 0x80, 1, 0, 0);
            text_show_all(0x801c6800, 0x801b6d9c, 1);
        }
        own->says_no |= 0x80;
    }
}

void yes_no_ask(Actor *self, s32 text) {
    title_fade_layer(1, -4);
    title_area_clear(0, 0, 0x160, 0x200, 0);
    g_title_page = 0;
    frame_draw_box(0x28, 0x48, 0x24, 10);
    text_place(0x30, 0x50, 2, 0, 0);
    text_show_all(0x801c6800, (s32)((u8 *)0x801b6800 + text), 0);
    yes_no_draw((Actor *)self);
    title_frame_wait();
    title_fade_layer(1, 4);
    (*(s8 *)((u8 *)self + 0x48)) = 0;
}

/* Five letters out of three sets of 17 by 6, and four keys above them: other letters, forward, back, done. */
void name_screen(Actor *self) {
    s32 text;
    u32 high;
    u16 x, y;
    u16 x0, y0;
    u16 n;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        my->key_wait = 0;
        my->key_held = 0;
        title_fade_layer(1, -4);
        title_area_clear(0, 0, 0x160, 0x200, 0);
        g_title_page = 0;
        if (g_menu_before != (s32)start_menu) {
            title_name_changed = 1;
        } else {
            title_name_changed = 0;
        }
        title_name_task.update = (void *)name_letters_update;
        title_name_step = 0;
        name_letters_update(&title_name_task);
        own->letter_set = 0;
        own->in_letters = 1;
        frame_draw_box(0x28, 0x40, 0x24, 0x84);
        name_keys_draw(self, 0x10);
        frame_draw_box(0x20, 0x68, 0x26, 0x8e);
        text_place(0, 0, 0x14, 0, 0);
        text_write_all(0x801c6800, (u8 *)0x801b6882, (u8 *)0x8012e000, 0x110, 0);
        g_letter_high = name_letters_first;
        text_place(0, 0, 1, 0, 0);
        text_write_line((u16 *)0x801c6800, (u8 *)&g_letter_high, (u8 *)0x8012e000, 0x110, 1);
        picture_to_vram((Actor *)0x8012e000, 0x1a028, 0x110, 0x60, 1);
        title_frame_wait();
        title_fade_layer(1, 4);
        own->letters = 0x801b6882;
        own->x = 0;
        own->y = 0;
    }
    if (title_busy == 0) {
        x = own->x;
        x0 = own->x;
        y = own->y;
        y0 = own->y;
        if (my->key_wait) {
            if (g_title_repeated & 0xf000) {
                my->key_wait--;
            } else {
                my->key_wait = 0;
                my->key_held = 0;
            }
        } else if (!(g_title_repeated & 0xf000)) {
            my->key_held = 0;
        }
        switch (own->in_letters) {
        case 0:
            if (name_shortcuts(self)) {
                break;
            }
            if (g_title_pressed & 0x8a0) {
                switch (x) {
                case 0:
                    if (g_title_pressed & 0x800) {
                        break;
                    }
                    sound_play(0xaa24, 0, 0);
                    if (own->letter_set == 2) {
                        own->letter_set = 0;
                    } else {
                        own->letter_set++;
                    }
                    text = title_name_texts[own->letter_set] + 0x801b6800;
                    own->letters = text;
                    name_keys_draw(self, x);
                    picture_to_vram((Actor *)title_line_name, 0x6088, 0x50, 0x20, 1);
                    text_place(0, 0, 0x14, 0, 0);
                    text_write_all(0x801c6800, (u8 *)text, (u8 *)0x8012e000, 0x110, 0);
                    picture_to_vram((Actor *)0x8012e000, 0x1a028, 0x110, 0x60, 1);
                    title_frame_wait();
                    return;
                case 1:
                    if (!(g_title_pressed & 0x800) && g_name_length != 4) {
                        sound_play(0xaa24, 0, 0);
                        g_name_length++;
                    }
                    break;
                case 2:
                    if (!(g_title_pressed & 0x800) && g_name_length) {
                        sound_play(0xaa24, 0, 0);
                        g_name_length--;
                    }
                    break;
                case 3:
                    sound_play(0xaa05, 0, 0);
                    for (n = 0; n < 5; n++) {
                        if (title_name[n]) {
                            if (g_menu_before == (s32)start_menu) {
                                own->next = 0;
                                g_title_end = 1;
                                g_card_from_menu = 0;
                                title_fade(0, 0x41, -0x20);
                            } else {
                                own->next = g_menu_before;
                                own->begins = 0;
                            }
                            title_name_task.update = 0;
                            return;
                        }
                    }
                    own->next = g_menu_before;
                    own->is_set_up = 0;
                    own->begins = 0xff;
                    title_name_task.update = 0;
                    return;
                }
            } else if ((g_title_pressed & 0x40) && name_delete_letter()) {
                own->next = g_menu_before;
                own->is_set_up = 0;
                own->begins = 0xff;
                title_name_task.update = 0;
                return;
            }
            if (my->key_wait == 0) {
                if (g_title_repeated & 0x8000) {
                    if (x) {
                        x--;
                    } else {
                        x = 3;
                    }
                }
                if (g_title_repeated & 0x2000) {
                    if (x != 3) {
                        x++;
                    } else {
                        x = 0;
                    }
                }
                if (g_title_repeated & 0x5000) {
                    sound_play(0xaa09, 0, 0);
                    own->in_letters = 1;
                    sound_play(0xaa09, 0, 0);
                    my->key_wait = 7;
                    my->key_held = 1;
                    name_keys_draw(self, 0x10);
                    x = own->column_kept;
                    own->x = x;
                    if (g_title_repeated & 0x4000) {
                        y = 0;
                    } else {
                        y = 5;
                    }
                    own->y = y;
                    text = own->letters;
                    text += (long)x + (long)y * 18;
                    g_letter_high = *(u8 *)text;
                    text_place((long)x * 0x10 + 0x30, (long)y * 0x10 + 0x70, 1, 0, 0);
                    if (g_letter_high) {
                        text_show_line(0x801c6800, (u8 *)&g_letter_high, 1);
                    } else {
                        high = g_title_page >> 12;
                        picture_put(1, title_letter_none, (long)x * 0x10 + (((high + 0x70U + (long)y * 0x10) << 10) + 0x30), 0, 0x10, 0x10);
                    }
                    return;
                }
                if (x0 != x) {
                    name_keys_draw(self, x);
                    sound_play(0xaa09, 0, 0);
                    if (my->key_held == 0) {
                        my->key_wait = 14;
                        my->key_held = 1;
                    } else {
                        my->key_wait = 7;
                    }
                    own->x = x;
                }
            }
            break;
        case 1:
            if (my->key_wait == 0) {
                if (g_title_repeated & 0x8000) {
                    if (x) {
                        if (x == 6) {
                            x = 4;
                        } else if (x == 12) {
                            x = 10;
                        } else {
                            x--;
                        }
                    } else {
                        x = 16;
                    }
                }
                if (g_title_repeated & 0x2000) {
                    if (x != 16) {
                        if (x == 4) {
                            x = 6;
                        } else if (x == 10) {
                            x = 12;
                        } else {
                            x++;
                        }
                    } else {
                        x = 0;
                    }
                }
                if (g_title_repeated & 0x1000) {
                    if (y) {
                        y--;
                    } else {
                        own->column_kept = x;
                        own->in_letters = 0;
                        sound_play(0xaa09, 0, 0);
                        text_place(x0 * 0x10 + 0x30, y0 * 0x10 + 0x70, 1, 0, 0);
                        text_show_line(0x801c6800, (u8 *)&g_letter_high, 0);
                        if (x < 5) {
                            x = 0;
                        } else if (x < 9) {
                            x = 1;
                        } else if (x < 13) {
                            x = 2;
                        } else {
                            x = 3;
                        }
                        name_keys_draw(self, x);
                        own->x = x;
                        if (my->key_held == 0) {
                            my->key_wait = 14;
                            my->key_held = 1;
                        } else {
                            my->key_wait = 7;
                        }
                        return;
                    }
                }
                if (g_title_repeated & 0x4000) {
                    y++;
                }
                if (y >= 6) {
                    own->column_kept = x;
                    switch (own->letter_set) {
                    case 0:
                        if (x0 == 10 && x == 12) {
                            x = 0;
                        } else if (x0 == 0 && x == 16) {
                            x = 10;
                        } else {
                            x = x0;
                        }
                        break;
                    case 1:
                        if (x0 == 12 && x == 13) {
                            x = 0;
                        } else if (x0 == 0 && x == 16) {
                            x = 12;
                        } else {
                            x = x0;
                        }
                        break;
                    default:
                        x = x0;
                        break;
                    }
                    own->in_letters = 0;
                    sound_play(0xaa09, 0, 0);
                    text_place(x0 * 0x10 + 0x30, y0 * 0x10 + 0x70, 1, 0, 0);
                    text_show_line(0x801c6800, (u8 *)&g_letter_high, 0);
                    if (x < 5) {
                        x = 0;
                    } else if (x < 9) {
                        x = 1;
                    } else if (x < 13) {
                        x = 2;
                    } else {
                        x = 3;
                    }
                    name_keys_draw(self, x);
                    own->x = x;
                    if (my->key_held == 0) {
                        my->key_wait = 14;
                        my->key_held = 1;
                    } else {
                        my->key_wait = 7;
                    }
                    return;
                }
                if (x0 != x || y0 != y) {
                    text = own->letters;
                    text += x0 + y0 * 18;
                    g_letter_low = *(u8 *)text;
                    text_place(0, 0, 1, 0, 0);
                    text_write_line((u16 *)0x801c6800, &g_letter_low, title_letter_b, 0x10, 0);
                    high = g_title_page >> 12;
                    picture_put(1, title_letter_b, x0 * 0x10 + (((high + 0x70U + y0 * 0x10) << 10) + 0x30), 0, 0x10, 0x10);
                    text = own->letters;
                    text += x + y * 18;
                    g_letter_high = *(u8 *)text;
                    text_place(0, 0, 1, 0, 0);
                    text_write_line((u16 *)0x801c6800, (u8 *)&g_letter_high, title_letter_a, 0x10, 1);
                    high = g_title_page >> 12;
                    if (g_letter_high) {
                        picture_put(1, title_letter_a, x * 0x10 + (((high + 0x70U + y * 0x10) << 10) + 0x30), 0, 0x10, 0x10);
                    } else {
                        picture_put(1, title_letter_none, x * 0x10 + (((high + 0x70U + y * 0x10) << 10) + 0x30), 0, 0x10, 0x10);
                    }
                    sound_play(0xaa09, 0, 0);
                    if (my->key_held == 0) {
                        my->key_wait = 14;
                        my->key_held = 1;
                    } else {
                        my->key_wait = 7;
                    }
                    own->x = (long)x;
                    own->y = (long)y;
                }
            }
            if (name_shortcuts(self) == 0) {
                if (g_title_pressed & 0xa0) {
                    sound_play(0xaa0a, 0, 0);
                    text = own->letters;
                    text += x + y * 18;
                    title_name[g_name_length] = *(u8 *)text;
                    if (g_name_length != 4) {
                        g_name_length++;
                    } else {
                        g_name_length |= 0x80;
                    }
                } else if ((g_title_pressed & 0x40) && name_delete_letter()) {
                    own->next = g_menu_before;
                    own->is_set_up = 0;
                    own->begins = 0xff;
                    title_name_task.update = 0;
                }
            }
            break;
        }
    }
}

/* A task of its own that shows the name so far. */
void name_letters_update(Actor *self) {
    u16 n;
    s32 shade;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        if (own->length_shown == 0) {
            title_name[0] = title_name[1] = title_name[2] = title_name[3] = title_name[4] = 0;
            g_name_length = 0;
        } else {
            bytes_copy((s8 *)title_name, (s8 *)(title_save_b + g_save_choice * 0x1518 + 0x20a), 6);
            for (n = 4; n != 0; n--) {
                if (title_name[n]) {
                    if (n != 4) {
                        break;
                    }
                    break;
                }
            }
            g_name_length = 0;
        }
        own->length_shown = 0xff;
    }
    if (own->length_shown != g_name_length) {
        g_name_length &= 0xf;
        for (n = 0; n < 5; n++) {
            text_place(n * 0x10, 3, 1, 0, 0);
            if (n == g_name_length) {
                shade = 1;
            } else {
                shade = 0;
            }
            text_write_line((u16 *)0x801c6800, (u8 *)0x801b685c, title_line_name, 0x50, shade);
        }
        own->length_shown = g_name_length;
        text_place(0, 0, 0x14, 0, 0);
        text_write_all(0x801c6800, title_name, title_line_name, 0x50, 0);
        picture_put(1, title_line_name, (((g_title_page >> 12) + 0x20U) << 0xa) + 0x90U, 0, 0x50, 0x20);
    }
}

/* The shoulder buttons and start do what the keys do. 1 = something has been done. */
s32 name_shortcuts(Actor *self) {
    s32 text, high;
    u16 before;
    if (g_title_pressed & 0x800) {
        if (own->x == 3 && own->in_letters == 0) {
            return 0;
        }
        sound_play(0xaa09, 0, 0);
        name_keys_draw(self, 3);
        if (own->in_letters) {
            text_place(own->x * 0x10 + 0x30, own->y * 0x10 + 0x70, 1, 0, 0);
            text_show_line(0x801c6800, (u8 *)&g_letter_high, 0);
        }
        own->x = 3;
        own->in_letters = 0;
        if (my->key_held == 0) {
            my->key_wait = 14;
            my->key_held = 1;
        } else {
            my->key_wait = 7;
        }
    }
    if (g_title_pressed & 2) {
        if (g_name_length != 4) {
            sound_play(0xaa24, 0, 0);
            g_name_length++;
        }
        return 1;
    }
    if (g_title_pressed & 1) {
        if (g_name_length) {
            sound_play(0xaa24, 0, 0);
            g_name_length--;
        }
        return 1;
    }
    before = own->letter_set;
    if (g_title_pressed & 8) {
        if (own->letter_set == 2) {
            own->letter_set = 0;
        } else {
            own->letter_set++;
        }
    } else if (g_title_pressed & 4) {
        if (own->letter_set == 0) {
            own->letter_set = 2;
        } else {
            own->letter_set--;
        }
    }
    if (before != own->letter_set) {
        sound_play(0xaa24, 0, 0);
        text = title_name_texts[own->letter_set] + 0x801b6800;
        own->letters = text;
        if (own->in_letters == 0) {
            name_keys_draw(self, (u16)own->x);
        } else {
            name_keys_draw(self, 0xff);
        }
        picture_to_vram((Actor *)title_line_name, 0x6088, 0x50, 0x20, 1);
        text_place(0, 0, 0x14, 0, 0);
        text_write_all(0x801c6800, (u8 *)text, (u8 *)0x8012e000, 0x110, 0);
        picture_to_vram((Actor *)0x8012e000, 0x1a028, 0x110, 0x60, 1);
        if (own->in_letters) {
            text = own->letters;
            text += own->x + own->y * 18;
            g_letter_high = *(u8 *)text;
            text_place(0, 0, 1, 0, 0);
            text_write_line((u16 *)0x801c6800, (u8 *)&g_letter_high, title_letter_a, 0x10, 1);
            high = g_title_page >> 12;
            if (g_letter_high) {
                picture_put(1, title_letter_a, own->x * 0x10 + (((high + 0x70 + own->y * 0x10) << 10) + 0x30), 0, 0x10, 0x10);
            } else {
                picture_put(1, title_letter_none, own->x * 0x10 + (((high + 0x70 + own->y * 0x10) << 10) + 0x30), 0, 0x10, 0x10);
            }
        }
        title_frame_wait();
        return 1;
    }
    return 0;
}

/* 1 = there was nothing to delete: leave. */
s32 name_delete_letter(void) {
    u16 n, sum;
    sound_play(0xaa23, 0, 0);
    if (g_name_length != 4) {
        if (g_name_length) {
            g_name_length--;
            title_name[g_name_length] = 0;
        } else if (title_name[g_name_length]) {
            title_name[g_name_length] = 0;
            g_name_length |= 0x80;
        } else {
            sum = 0;
            for (n = 0; n < 5; n++) {
                sum += title_name[n];
            }
            if (sum == 0) {
                return 1;
            }
        }
    } else {
        if (title_name[g_name_length] == 0) {
            g_name_length--;
            title_name[g_name_length] = 0;
        } else {
            title_name[g_name_length] = 0;
            g_name_length |= 0x80;
        }
    }
    return 0;
}

void gallery_draw_frame(Actor *self) {
    u16 n;
    image_layer_set(1);
    own->x = 0x6c000;
    own->y = 0xc000;
    own->picture_u16 = 0x10;
    image_draw_turned(self);
    if (own->first_place != 0x29) {
        own->x = 0x30000;
        own->y = 0xd2000;
        own->picture_u16 = 13;
        image_draw_turned(self);
    }
    if (own->first_place != 1) {
        own->x = 0x30000;
        own->y = 0x1c000;
        own->picture_u16 = 12;
        image_draw_turned(self);
    }
    own->y = 0x26000;
    switch (own->shows_times) {
    case 0:
        own->x = 0x104000;
        own->picture_u16 = 7;
        image_draw_turned(self);
        own->x = 0x128000;
        own->picture_u16++;
        image_draw_turned(self);
        own->x = 0x148000;
        own->y = 0x1c000;
        own->picture_u16 = 11;
        image_draw_turned(self);
        break;
    case 1:
        own->x = 0x104000;
        own->picture_u16 = 9;
        image_draw_turned(self);
        own->x = 0x12c000;
        own->picture_u16 = 14;
        image_draw_turned(self);
        own->x = 0x148000;
        own->y = 0x1c000;
        own->picture_u16 = 10;
        image_draw_turned(self);
        break;
    }
    own->picture_u16 = 3;
    own->y = 0x26000;
    for (n = 0; n < 4; n++) {
        own->x = (title_option_places[n] + 0x10) << 0xc;
        image_draw_turned(self);
        own->picture_u16++;
    }
    image_layer_set(0);
}

/* place: which one is lit; + 0x80 = only this one and the one before (high digit now, low digit before). */
void options_draw(u16 place) {
    u16 y, n;
    u16 left;
    s32 text;
    if (place & 0x80) {
        left = place & 7;
        place = (place & 0x70) >> 4;
        text = title_option_texts[left] + 0x801b6800;
        text_write_at((u8 *)text, title_option_plain, 0x70, 0, 0, 0, 0);
        text = title_option_texts[place] + 0x801b6800;
        text_write_at((u8 *)text, title_option_shown, 0x70, 0, 0, 0, 1);
        picture_put(1, title_option_plain, ((left * 0x18 + 0x38) << 0xa) + 0x28, 0, 0x70, 0x10);
        picture_put(1, title_option_shown, ((place * 0x18 + 0x38) << 0xa) + 0x28, 0, 0x70, 0x10);
        return;
    }
    g_title_page = 0;
    text_show_at(0x36, 0x88, 0x18, 0x14, 0, 0, 0);
    for (y = 0x38, n = 0; n < 6; y += 0x18, n++) {
        if (n != place) {
            text_show_at(title_option_texts[n], 0x28, y, 0x14, 0, 0, 0);
        } else {
            text_show_at(title_option_texts[n], 0x28, y, 0x14, 0, 0, 1);
        }
    }
    if (SCORES->remember_place == 0) {
        left = 1;
        place = 0;
    } else {
        place = 1;
        left = 0;
    }
    text_show_at(0x28c, 0xa0, 0x38, 0x14, 0, 0, left);
    text_show_at(0x294, 0xf8, 0x38, 0x14, 0, 0, place);
    if (SCORES->mono == 0) {
        left = 1;
        place = 0;
    } else {
        place = 1;
        left = 0;
    }
    text_show_at(0x29e, 0xa0, 0x50, 0x14, 0, 0, left);
    text_show_at(0x2a4, 0xf8, 0x50, 0x14, 0, 0, place);
    if (SCORES->motor_off == 0) {
        left = 1;
        place = 0;
    } else {
        place = 1;
        left = 0;
    }
    text_show_at(0x37a, 0xa0, 0xb0, 0x14, 0, 0, left);
    text_show_at(0x380, 0xf8, 0xb0, 0x14, 0, 0, place);
    left = SCORES->music_volume;
    place = SCORES->effects_volume;
    for (y = 0xa0, n = 0; n < 8; y += 0x14, n++) {
        g_letter_code = 0xa2 + n;
        text_place(y, 0x68, 1, 0, 0);
        if (n == left) {
            text_show_line(0x801c6800, (u8 *)&g_letter_code, 1);
        } else {
            text_show_line(0x801c6800, (u8 *)&g_letter_code, 0);
        }
        text_place(y, 0x80, 1, 0, 0);
        if (n == place) {
            text_show_line(0x801c6800, (u8 *)&g_letter_code, 1);
        } else {
            text_show_line(0x801c6800, (u8 *)&g_letter_code, 0);
        }
    }
}

u8 bits_get_from_top(u8 *bits, u16 which) {
    u8 v = *(bits + ((which / 8) & 0xff)) >> ((7 - (which % 8)) & 0xff);
    return v & 1;
}

u8 bits_get(u8 *bits, u16 which) {
    u8 v = *(bits + ((which / 8) & 0xff)) >> ((which % 8) & 0xff);
    return v & 1;
}

s32 bits_all_set(u8 *bits, s32 count) {
    s32 whole, i;
    u8 mask;
    s32 left = (long)count;
    whole = count / 8;
    do {
        count = left % 8;
    } while (0);
    for (i = 0; i < whole; i++) {
        if (*bits != 0xff) {
            return 0;
        }
        bits++;
    }
    mask = 0xff >> (8 - count) & 0xff;
    do {
        if (*bits != mask) {
            return 0;
        }
    } while (0);
    return 1;
}

void cards_find_full_rows(void) {
    ScoreFile *scores = SCORES;
    s32 i, j, n;
    for (i = 0; i < 0xf; i++) {
        n = 0;
        for (j = 0; j < 0xc; j++) {
            n += bits_get_from_top(scores->cards_seen, i * 0xc + j);
        }
        if (n == 0xc) {
            g_card_rows_full |= 1 << i;
        }
    }
}

u8 cards_row_is_full(u8 row) {
    u8 v = g_card_rows_full >> row;
    return v & 1;
}

void cursor_glow(u32 *colors) {
    s32 n;
    for (n = 0; n < 4; n++) {
        colors[n] = ((rsin((title_glow_c[n] << 12) / 511) * 127 / 4096 + 128) & 0xff) | (((rsin((title_glow_b[n] << 12) / 511) * 127 / 4096 + 128) & 0xff) << 8) | (((rsin((title_glow_a[n] << 12) / 511) * 127 / 4096 + 128) & 0xff) << 16);
    }
    title_glow_c[0] += rand() % 8;
    title_glow_c[0] %= 512;
    title_glow_c[1] += rand() % 8;
    title_glow_c[1] %= 512;
    title_glow_c[2] += rand() % 8;
    title_glow_c[2] %= 512;
    title_glow_c[3] += rand() % 8;
    title_glow_c[3] %= 512;
    title_glow_b[0] += rand() % 8;
    title_glow_b[0] %= 512;
    title_glow_b[1] += rand() % 8;
    title_glow_b[1] %= 512;
    title_glow_b[2] += rand() % 8;
    title_glow_b[2] %= 512;
    title_glow_b[3] += rand() % 8;
    title_glow_b[3] %= 512;
    title_glow_a[0] += rand() % 8;
    title_glow_a[0] %= 512;
    title_glow_a[1] += rand() % 8;
    title_glow_a[1] %= 512;
    title_glow_a[2] += rand() % 8;
    title_glow_a[2] %= 512;
    title_glow_a[3] += rand() % 8;
    title_glow_a[3] %= 512;
}

void cards_draw(Actor *self) {
    ScoreFile *scores = SCORES;
    CVECTOR colors[4];
    s32 row, column, n;
    image_layer_set(1);
    cursor_glow((u32 *)colors);
    own->x = ((own->column + 1) * 0x18 + 0x18) << 0xc;
    own->y = (own->row * 0x18 + 0xf) << 0xc;
    own->picture = 3;
    image_draw_colored(self, colors);
    for (row = 0; row < 6; row++) {
        for (column = 0; column < 0xd; column++) {
            if (column == 0xc) {
                if (cards_row_is_full(row + own->top) == 0) {
                    own->look |= 0x1040;
                }
                own->x = ((column + 1) * 0x18 + 0x1a) << 0xc;
                own->y = (row * 0x18 + 0x12) << 0xc;
                own->picture = 0x1c;
                image_draw_turned(self);
                own->look &= 0xefbf;
            } else {
                n = column + (row + own->top) * 0xc;
                if (bits_get_from_top(scores->cards_seen, n) == 0) {
                    own->look |= 0x1040;
                }
                own->x = ((column + 1) * 0x18 + 0x1a) << 0xc;
                own->y = (row * 0x18 + 0x12) << 0xc;
                own->picture = gallery_card_pictures[n * 8] + 6;
                image_draw_turned(self);
                own->look &= 0xefbf;
            }
        }
    }
    if (own->column != 0xc) {
        n = own->column + (own->row + own->top) * 0xc;
        if (bits_get_from_top(scores->cards_seen, n) && gallery_cards[n].lines[own->page + 1]) {
            own->x = 0x15e000;
            own->y = 0xd7000;
            own->picture = own->blink / 8 + 0x1d;
            image_draw_turned(self);
            own->blink = ++own->blink & 0xf;
        }
    }
    own->depth_s16 = 0x100;
    if (own->top > 0) {
        own->x = 0x10000;
        own->y = 0x8000;
        own->picture = 4;
        image_draw_turned(self);
    }
    if (own->top < 9) {
        own->x = 0x10000;
        own->y = 0x80000;
        own->picture = 5;
        image_draw_turned(self);
    }
    own->depth_s16 = 0x200;
    image_layer_set(0);
}

void gallery_text_a(s32 text, s16 x, u16 y, s16 right, u16 gap, u16 line_gap, u16 shade) {
    s32 at;
    text_place(x, y, right, gap, (s32)line_gap);
    at = text + 0x80136000;
again:
    if (at) {
        at = (s32)text_show_line(0x801c6800, (u8 *)at, shade);
        goto again;
    }
}

void items_draw(Actor *self) {
    ScoreFile *scores = SCORES;
    CVECTOR colors[4];
    s32 row, column, n;
    image_layer_set(1);
    cursor_glow((u32 *)colors);
    own->x = (own->column * 0x18 + 0x16) << 0xc;
    own->y = (own->row * 0x18 + 0xf) << 0xc;
    own->picture = 3;
    image_draw_colored(self, colors);
    for (row = 0; row < 6; row++) {
        for (column = 0; column < 0xd; column++) {
            n = column + (row + own->top) * 0xd;
            if (n >= 0xf4) {
                break;
            }
            if (n == 0xf2 || n == 0xf3) {
                Pair kinds = gallery_extra_films_drawn;
                if (half_get_bit(scores->marks, kinds.v[n - 0xf2]) == 0) {
                    own->look |= 0x1040;
                }
            } else if (bits_get(scores->things_seen, n) == 0) {
                own->look |= 0x1040;
            }
            own->x = (column * 0x18 + 0x19) << 0xc;
            own->y = (row * 0x18 + 0x12) << 0xc;
            own->picture = gallery_item_pictures[n * 4] + 6;
            image_draw_turned(self);
            own->look &= 0xefbf;
        }
    }
    own->depth_s16 = 0x100;
    if (own->top > 0) {
        own->x = 0x150000;
        own->y = 0x8000;
        own->picture = 4;
        image_draw_turned(self);
    }
    if (own->top < 0xd) {
        own->x = 0x150000;
        own->y = 0x80000;
        own->picture = 5;
        image_draw_turned(self);
    }
    own->depth_s16 = 0x200;
    image_layer_set(0);
}

/* The text of an item: 0xfd and a digit in it choose the color. */
void gallery_text_revealed(s32 offset, s32 x, s32 y, s32 right, u16 gap, u16 line_gap) {
    u8 *text;
    u16 show, seen;
    show = 2;
    seen = 0;
    text_place(x, y, right, gap, line_gap);
    text = (u8 *)(offset + 0x801c1000);
    while (1) {
        if (*text == 0xfd) {
            text++;
            show = *text - 0x30;
            text++;
        } else {
            if (text == 0) {
                break;
            }
            if (*text == 0xfe && seen == 0) {
                show = 0;
                seen++;
            }
            text = text_show_line(0x801c6800, text, show);
        }
    }
}

void films_draw(Actor *self) {
    ScoreFile *scores = SCORES;
    CVECTOR colors[4];
    s32 row, column, n, here;
    image_layer_set(1);
    here = own->column + own->row * 4;
    own->x = (own->column * 0x50 + 0x28) << 0xc;
    own->y = (own->row * 0x36 + 0x15) << 0xc;
    own->depth_s16 = 0x400;
    own->picture = 0x10;
    cursor_glow((u32 *)colors);
    image_draw_colored(self, colors);
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 4; column++) {
            n = row * 4 + column;
            own->x = (column * 0x50 + 0x28) << 0xc;
            own->y = (row * 0x36 + 0x15) << 0xc;
            if (half_get_bit(scores->marks, gallery_films[n])) {
                if (n == here) {
                    own->depth_s16 = 0x200;
                    own->picture = n + 3;
                    image_draw_turned(self);
                } else {
                    own->depth_s16 = 0x300;
                    own->look |= 0x40;
                    own->picture = n + 3;
                    image_draw_turned(self);
                    own->look &= 0xefbf;
                }
            } else {
                own->depth_s16 = 0x300;
                own->picture = 0xf;
                image_draw_turned(self);
            }
        }
    }
    image_layer_set(0);
}

/* Okumura's LZSS, with a window of 1 KB. */
void lzss_unpack(u32 size, u8 *from, u8 *to) {
    u32 i, j, k, r, c;
    u32 flags;
    g_pack_size = size;
    g_pack_from_start = (s32)from;
    g_pack_to_start = (s32)to;
    g_pack_from = 0;
    g_pack_to = 0;
    if (*(s32 *)&g_pack_size >= 0x40000U) {
        while (1) {
            g_pack_runs++;
        }
    }
    for (i = 0; i < 0x411; i++) {
        title_pack_window[i] = 0;
    }
    r = 0x3ee;
    flags = 0;
    while (1) {
        if (!((flags >>= 1) & 0x100)) {
            flags = from[g_pack_from++] | 0xff00;
        }
        if (flags & 1) {
            c = from[g_pack_from++];
            to[g_pack_to++] = c;
            title_pack_window[r++] = c;
            r &= 0x3ff;
            if (g_pack_to > g_pack_size) {
                return;
            }
        } else {
            i = from[g_pack_from++];
            j = from[g_pack_from++];
            i |= (j & 0xf0) << 4;
            j = (j & 0xf) + 2;
            for (k = 0; k <= j; k++) {
                c = title_pack_window[(i + k) & 0x3ff];
                to[g_pack_to++] = c;
                title_pack_window[r++] = c;
                r &= 0x3ff;
                if (g_pack_to > g_pack_size) {
                    return;
                }
            }
        }
    }
}

s32 word_read(Actor *self) {
    return (own->byte_b << 0x18) | ((own->byte_a << 0x10) | (own->byte_8 | (own->byte_9 << 8)));
}

s32 film_file_read_packed(s32 to, s32 file) {
    file_read(file, (void *)0x80151800);
    lzss_unpack((u32)(word_read((Actor *)0x80151800)), (u8 *)0x8015180c, (u8 *)to);
    return to;
}

void *file_read_to(void *to, s32 file) {
    file_read(file, to);
    return to;
}

/* The same for the text only. */
void title_fade_layer(s32 layer, s16 speed) {
    s16 light, done;
    done = 0;
    if (speed > 0) {
        light = 0x1f;
    } else {
        light = 0;
    }
    speed = -speed;
    frame_order_begin();
    do {
        if (done == 0) {
            if (speed > 0) {
                light += speed;
                if (light >= 0x1f) {
                    light = 0x1f;
                    done++;
                }
            } else {
                light += speed;
                if (light <= 0) {
                    light = 0;
                    done++;
                }
            }
            title_light_set(layer, light);
        }
        title_frame_plain();
    } while (done == 0);
    title_frame_plain();
    title_frame_plain();
    title_frame_plain();
    title_frame_plain();
    title_frame_plain();
}

void save_copies_clear(void) {
    u16 i;
    u8 *to;
    g_title_unused_a = g_title_unused_b = 0;
    for (i = 0; i < 9; i++) {
        title_save_state[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        title_save_faults_a[i] = title_save_faults_b[i] = 0;
    }
    to = title_save_b;
    for (i = 0; i < 0x1518; i++) {
        *to++ = 0;
    }
    to = title_save_a;
    for (i = 0; i < 0x1ac0; i++) {
        *to++ = 0;
    }
}

void title_state_reset(s32 keep) {
    s32 sum;
    if (!(g_mode & 0x20)) {
        title_state_a = g_card_faults = title_state_b = title_state_c = title_state_d = 0;
        save_copies_clear();
        if (keep == 0) {
            g_card_files = 0;
        } else {
            g_card_files &= 0x80000600;
        }
        g_card_files |= 0x8000;
        if (!(g_card_files & 0x200) && !(g_card_files & 3)) {
            g_card_files |= 0x6000;
        } else if (!(g_card_files & 0x200)) {
            g_card_files |= 0x2000;
        } else if (!(g_card_files & 3)) {
            g_card_files |= 0x4000;
        }
        if ((keep == 0) && (g_card_files & 0x200)) {
            sum = checksum(&SCORES->checksum, 0xdc0);
            if (sum != SCORES->checksum) {
                g_card_files |= 0x100;
                g_card_faults |= 2;
            } else if (SCORES->version != 0x323) {
                g_card_files |= 0x100;
                if (SCORES->version != 0x323) {
                    g_card_faults |= 4;
                }
            }
        }
        title_choices_reset();
    }
}

void title_choices_reset(void) {
    g_start_place = 1;
    g_title_place = 0;
}

/* From the scores file, or, on a first start, as they are at the beginning. */
void title_settings_load(void) {
    ScoreFile *scores = SHARED;
    scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
    if (g_mode) {
        g_mono = scores->mono;
        g_effects_setting = scores->effects_volume;
        g_music_setting = scores->music_volume;
        g_last_ending = *(u16 *)&scores->last_ending;
        if (g_mode == 1) {
            g_light_changed = 1;
        } else {
            g_light_changed = 0;
        }
        sound_settings_apply(1);
        g_buttons_kind = scores->buttons_kind;
        if (g_buttons_kind == 3) {
            title_buttons[0] = scores->buttons[0];
            title_buttons_1 = scores->buttons[1];
            title_buttons_2 = scores->buttons[2];
            title_buttons_3 = scores->buttons[3];
            title_buttons_4 = scores->buttons[4];
        }
    } else if ((g_card_files & 0x40000000) || !(g_card_files & 0x200)) {
        scores->mono = g_mono;
        scores->effects_volume = g_effects_setting = 6;
        scores->music_volume = g_music_setting = 6;
        scores->last_ending = g_last_ending = 0;
        scores->motor_off = g_light_changed = 0;
        sound_settings_apply(1);
        g_buttons_kind = 0;
        scores->buttons[0] = g_buttons_first;
        scores->buttons[1] = g_buttons_first_1;
        scores->buttons[2] = g_buttons_first_2;
        scores->buttons[3] = g_buttons_first_3;
        scores->buttons[4] = g_buttons_first_4;
        *(s32 *)0x8010c9e8 = g_shared_light = 5038;
    } else {
        g_mono = scores->mono;
        g_effects_setting = scores->effects_volume;
        g_music_setting = scores->music_volume;
        g_last_ending = *(u16 *)&scores->last_ending;
        g_light_changed = 0;
        sound_settings_apply(1);
        g_shared_light = 5038;
        g_buttons_kind = scores->buttons_kind;
        if (g_buttons_kind == 3) {
            title_buttons[0] = scores->buttons[0];
            title_buttons_1 = scores->buttons[1];
            title_buttons_2 = scores->buttons[2];
            title_buttons_3 = scores->buttons[3];
            title_buttons_4 = scores->buttons[4];
        }
    }
}

void title_settings_store(void) {
    SaveFile *save = SHARED;
    ScoreFile *scores;
    save = (SaveFile *)((u8 *)save + SAVE_AT);
    if (g_light_changed) {
        *(s32 *)&save->light = g_shared_light;
        save->checksum = checksum(&save->checksum, 0x1318);
    }
    if (save->place) {
        score_take_out(save->place - 1);
        save->place = 0;
        save->checksum = checksum(&save->checksum, 0x1318);
    }
    scores = SHARED;
    scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
    scores->checksum = checksum(&scores->checksum, 0xdc0);
    if (save->after_ending) {
        save->after_ending = 0;
        g_mode = 0x40;
    }
    if (g_save_choice & 2) {
        g_flags_c7d0 = 1;
    } else {
        g_flags_c7d0 = 0;
    }
}

/* The picture behind the menus, and the numbers of the lists. */
void start_prompt_update(Actor *self) {
    u16 n;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        own->look = 0x1020;
        own->depth = 0x100;
        own->scale = 0x64;
        own->corner = 1;
        own->unused_40 = 0;
        own->always_shown = 0;
        own->is_shown = 0;
        own->gallery_shown = 0;
        own->numbers_shown = 0;
    }
    if (own->gallery_shown == 0) {
        if (g_title_held & 0x10) {
            if (own->is_shown == 0) {
                own->look &= 0xefff;
            }
            title_light_set(1, 0x1f);
            own->is_shown = 1;
        } else {
            title_light_set(1, 0);
            own->look |= 0x1000;
            own->is_shown = 0;
        }
    } else {
        title_light_set(1, 0);
        own->look |= 0x1000;
        own->is_shown = 0;
    }
    if (own->always_shown) {
        own->look &= 0xefff;
    }
    if (own->numbers_shown) {
        gallery_draw_numbers(self);
    }
    own->x = own->y = 0;
    own->depth = 0x100;
    for (n = 0; n < 3; n++) {
        own->picture_u16 = n;
        image_draw_turned(self);
        own->x += 0x80000;
    }
}

/* Title and menus, until something is chosen: 1 new game, 2 go on, 4 leave, 8 a film, 16 and 32 settings. */
u16 title_run(void) {
    g_title_page = 0;
    title_screen_setup(1);
    title_area_clear(0, 0, 0x190, 0x200, 0);
    file_read_to((void *)0x80151800, title_ending_pictures[g_last_ending]);
    images_forget(0x300);
    g_picture_next = 0;
    images_load_tim((u32 *)0x80151800);
    file_read(51, (void *)0x801c6800);
    file_read(208, (void *)0x801b6800);
    bzero(title_line_b, 0x700);
    bzero(title_line_a, 0x700);
    bzero((void *)0x8012e000, 0x6600);
    bzero(title_line_name, 0xa00);
    bzero(title_line_unused, 0xa00);
    bzero(title_line_long, 0x1000);
    bzero(title_letter_b, 0x100);
    bzero(title_letter_a, 0x100);
    bzero(title_layer_b, 0x3300);
    bzero(title_layer_a, 0x700);
    bzero(title_option_plain, 0x700);
    bzero(title_option_shown, 0x700);
    bzero(title_choice_a, 0x800);
    bzero(title_layer_numbers, 0x3200);
    bzero(title_layer_times, 0x3200);
    film_file_read_packed(g_film_file_place, 0xd5);
    g_mode = 0;
    title_tasks_clear();
    g_save_choice = 0;
    title_tasks[0].run = (void *)start_prompt_update;
    title_tasks_run();
    colors_store((u16 *)title_colors, 0, 3);
    if (g_title_end == 8) {
        g_start_place = 3;
        g_title_place = 4;
        title_menu_draw(0);
        SetDispMask(1);
        title_fade(0, 0x41, 0x20);
        title_tasks[1].run = (void *)title_menu;
    } else {
        g_start_place = 1;
        g_title_place = 0;
        start_menu_draw(0);
        SetDispMask(1);
        title_fade(0, 0x41, 0x20);
        title_tasks[1].run = (void *)start_menu;
    }
    title_task_unused = 0;
    g_title_end = 0;
    while (1) {
        title_tasks_run();
        if (title_frame() == 0) {
            if (g_title_end == 0) {
                continue;
            }
            switch (g_title_end) {
            case 1:
                save_begin();
                break;
            case 2:
                title_settings_store();
                break;
            case 4:
                g_title_end = 0;
                break;
            case 8:
            case 16:
            case 32:
                break;
            default:
                save_begin();
                g_flags_c7d0 |= 0x200;
                g_title_end = 1;
                break;
            }
        } else {
            g_title_end = 0;
        }
        break;
    }
    return g_title_end;
}

/* change: 0 = the whole menu, else the high digit is the place now, the low one the place before. */
void title_menu_draw(u16 change) {
    s32 tx;
    Texts6 texts = *(Texts6 *)title_menu_texts;
    u16 y, n, there;
    u16 show;
    s32 text;
    if (change == 0) {
        frame_draw_box(0x6c, 0x38, 0x12, 0x11);
        for (y = 0x40, n = 0; n < 6; y += 0x14, n++) {
            text_place(0x7c, y, 6, 0, 0);
            tx = texts.at[n] + 0x801b6800;
            text = tx;
            if (n == g_title_place) {
                show = 1;
            } else {
                show = 0;
            }
            text_show_all(0x801c6800, text, show);
        }
    } else {
        n = change >> 4;
        there = change & 0xf;
        y = n * 0x14 + 0x40;
        text_place(0, 0, 6, 0, 0);
        text = texts.at[n] + 0x801b6800;
        text_write_all(0x801c6800, (u8 *)text, title_line_b, 0x70, 1);
        picture_put(1, title_line_b, (y << 0xa) + 0x7c, 0, 0x70, 0x10);
        text_place(0, 0, 6, 0, 0);
        text = texts.at[there];
        text_write_all(0x801c6800, (u8 *)text + 0x801b6800, title_line_a, 0x70, 0);
        y = there * 0x14 + 0x40;
        picture_put(1, title_line_a, (y << 0xa) + 0x7c, 0, 0x70, 0x10);
    }
}

/* change: like title_menu_draw. */
void start_menu_draw(u16 change) {
    s32 tx;
    Texts4 texts = *(Texts4 *)&start_menu_texts;
    u16 y, n, there;
    u16 show;
    s32 text;
    if (change == 0) {
        frame_draw_box(0x74, 0x40, 0x10, 12);
        for (y = 0x48, n = 0; n < 4; y += 0x14, n++) {
            text_place(0x84, y, 5, 0, 0);
            tx = texts.at[n] + 0x801b6800;
            text = tx;
            if (n == g_start_place) {
                show = 1;
            } else {
                show = 0;
            }
            text_show_all(0x801c6800, text, show);
        }
        card_checks_go_on();
    } else {
        n = change >> 4;
        there = change & 0xf;
        y = n * 0x14 + 0x48;
        text_place(0, 0, 5, 0, 0);
        text = texts.at[n] + 0x801b6800;
        text_write_all(0x801c6800, (u8 *)text, title_line_b, 0x60, 1);
        picture_put(1, title_line_b, (y << 0xa) + 0x84, 0, 0x60, 0x10);
        text_place(0, 0, 5, 0, 0);
        text = texts.at[there];
        text_write_all(0x801c6800, (u8 *)text + 0x801b6800, title_line_a, 0x60, 0);
        y = there * 0x14 + 0x48;
        picture_put(1, title_line_a, (y << 0xa) + 0x84, 0, 0x60, 0x10);
    }
}

/* How long until a key that is held counts again. */
u8 menu_repeat(Actor *self) {
    if (my->key_wait) {
        if (g_title_repeated & 0xf000) {
            my->key_wait--;
        } else {
            my->key_wait = 0;
            my->key_held = 0;
        }
    } else if (!(g_title_repeated & 0xf000)) {
        my->key_held = 0;
    }
    return my->key_wait;
}

/* Remembers the place, stereo, music, effects, buttons, motor. */
void options_screen(Actor *self) {
    ScoreFile *scores;
    s32 n;
    u16 was;
    u16 changed;
    u16 before;
    u16 no;
    u16 yes;
    u16 y;
    u16 *from;
    s32 text;
    u8 *to;
    u8 *second;
    was = 0;
    if (!(own->is_set_up & 1)) {
        own->is_set_up = 1;
        sound_play(0x31cd, 0, 0);
        title_fade_layer(1, -4);
        if (g_title_abort == 0) {
            title_area_clear(0, 0, 0x160, 0x200, 0);
            frame_draw_box(0x18, 0x30, 0x26, 0x13);
            own->begins = 0;
            own->unused_41 = 0;
            own->unused_44 = 0;
            options_draw(g_options_place);
            title_fade_layer(1, 4);
            return;
        }
    } else if (menu_repeat(self) == 0) {
        scores = SHARED;
        scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
        if (title_busy == 0) {
            if ((g_title_pressed & 0x8a0) && g_options_place == 4) {
                sound_play(0xaa05, 0, 0);
                title_checks_stopped = 1;
                own->next = (s32)buttons_screen;
                own->begins = 0xff;
                own->is_set_up = 0;
                return;
            }
            if (g_title_pressed & 0x40) {
                sound_play(0, 0, 0);
                cd_music_stop();
                sound_play(0xaa06, 0, 0);
                *(volatile u16 *)0x8010b80c |= 2;
                g_mono = scores->mono;
                from = (u16 *)title_button_sets[g_buttons_kind];
                scores->buttons_kind = g_buttons_kind;
                scores->buttons[0] = *from++;
                scores->buttons[1] = *from++;
                scores->buttons[2] = *from++;
                scores->buttons[3] = *from++;
                scores->buttons[4] = *from;
                own->next = (s32)title_menu;
                own->begins = 0xff;
                own->is_set_up = 0;
                return;
            }
            changed = 0;
            if (g_title_repeated & 0x8000) {
                switch (g_options_place) {
                case 0:
                    if (scores->remember_place) {
                        scores->remember_place = 0;
                        changed = g_options_place | 0x80;
                    }
                    break;
                case 1:
                    if (scores->mono) {
                        scores->mono = 0;
                        changed = g_options_place | 0x80;
                    }
                    break;
                case 2:
                    if (scores->music_volume != 0) {
                        was = scores->music_volume;
                        scores->music_volume--;
                        changed = g_options_place | 0x80;
                    }
                    break;
                case 3:
                    if (scores->effects_volume != 0) {
                        was = scores->effects_volume;
                        scores->effects_volume--;
                        changed = g_options_place | 0x80;
                    }
                    break;
                case 5:
                    if (scores->motor_off) {
                        scores->motor_off = 0;
                        changed = g_options_place | 0x80;
                    }
                    break;
                }
            } else if (g_title_repeated & 0x2000) {
                switch (g_options_place) {
                case 0:
                    if (scores->remember_place == 0) {
                        scores->remember_place = 1;
                        changed = g_options_place | 0x90;
                    }
                    break;
                case 1:
                    if (scores->mono == 0) {
                        scores->mono = 1;
                        changed = g_options_place | 0x90;
                    }
                    break;
                case 2:
                    if (scores->music_volume != 7) {
                        was = scores->music_volume;
                        scores->music_volume++;
                        changed = g_options_place | 0x80;
                    }
                    break;
                case 3:
                    if (scores->effects_volume != 7) {
                        was = scores->effects_volume;
                        scores->effects_volume++;
                        changed = g_options_place | 0x80;
                    }
                    break;
                case 5:
                    if (scores->motor_off == 0) {
                        scores->motor_off = 1;
                        changed = g_options_place | 0x90;
                    }
                    break;
                }
            }
            before = g_options_place;
            if (g_title_repeated & 0x1000) {
                if (g_options_place) {
                    g_options_place--;
                } else {
                    g_options_place = 5;
                }
            } else if (g_title_repeated & 0x4000) {
                if (g_options_place != 5) {
                    g_options_place++;
                } else {
                    g_options_place = 0;
                }
            }
            if (before != g_options_place) {
                options_draw((g_options_place << 4) | before | 0x80);
                sound_play(0xaa09, 0, 0);
                if (my->key_held == 0) {
                    my->key_wait = 0xe;
                    my->key_held = 1;
                } else {
                    my->key_wait = 7;
                }
            }
            if (changed) {
                switch (n = changed & 7) {
                case 0:
                case 1:
                case 5:
                    if (!(changed & 0x10)) {
                        no = 1;
                        yes = 0;
                    } else {
                        no = 0;
                        yes = 1;
                    }
                    text = title_choice_texts[n * 2] + 0x801b6800;
                    text_write_at((u8 *)text, title_choice_a, 0x40, 0, 0, 0, no);
                    text = title_choice_texts[n * 2 + 1];
                    text_write_at((u8 *)text + 0x801b6800, second = to = title_choice_b, 0x40, 0, 0, 0, yes);
                    y = n * 0x18 + 0x38;
                    picture_put(1, title_choice_a, (y << 10) + 0xa0, 0, 0x40, 0x10);
                    picture_put(1, second, (y << 10) + 0xf8, 0, 0x40, 0x10);
                    break;
                case 2:
                    g_letter_code = was + 0xa2;
                    text_write_at((u8 *)&g_letter_code, title_letter_b, 0x10, 0, 0, 0, 0);
                    g_letter_code = scores->music_volume + 0xa2;
                    text_write_at((u8 *)&g_letter_code, title_letter_a, 0x10, 0, 0, 0, 1);
                    y = was * 0x14 + 0xa0;
                    picture_put(1, title_letter_b, y + 0x1a000, 0, 0x10, 0x10);
                    y = scores->music_volume * 0x14 + 0xa0;
                    picture_put(1, title_letter_a, y + 0x1a000, 0, 0x10, 0x10);
                    g_music_setting = scores->music_volume;
                    sound_settings_apply(0);
                    break;
                case 3:
                    g_letter_code = was + 0xa2;
                    text_write_at((u8 *)&g_letter_code, title_letter_b, 0x10, 0, 0, 0, 0);
                    g_letter_code = scores->effects_volume + 0xa2;
                    text_write_at((u8 *)&g_letter_code, title_letter_a, 0x10, 0, 0, 0, 1);
                    y = was * 0x14 + 0xa0;
                    picture_put(1, title_letter_b, y + 0x20000, 0, 0x10, 0x10);
                    y = scores->effects_volume * 0x14 + 0xa0;
                    picture_put(1, title_letter_a, y + 0x20000, 0, 0x10, 0x10);
                    g_effects_setting = scores->effects_volume;
                    sound_settings_apply(0);
                    break;
                }
                sound_play(0xaa24, 0, 0);
                if (my->key_held == 0) {
                    my->key_wait = 0xe;
                    my->key_held = 1;
                } else {
                    my->key_wait = 7;
                }
            }
        }
    }
}

void name_keys_draw(Actor *self, u16 lit) {
    Letters4 letters = name_key_places;
    Names4 texts = name_key_texts;
    Kinds3 kinds = name_letter_set_texts;
    u16 n;
    u16 show;
    u8 *text;
    for (n = 0; n < 4; n++) {
        text_place(letters.letters[n] - 0x30, 0, 0x14, 0, 0);
        if (n == lit) {
            show = 1;
        } else {
            show = 0;
        }
        if (n) {
            text = (u8 *)(texts.texts[n] + 0x801b6800);
        } else {
            text = (u8 *)(kinds.texts[own->letter_set] + 0x801b6800);
        }
        text_write_all(0x801c6800, text, title_line_long, 0x100, show);
        picture_put(1, title_line_long, (((g_title_page >> 12) + 0x48U) << 0xa) + 0x38U, 0, 0x100, 0x10);
    }
}

void title_tasks_clear(void) {
    TaskFields *task;
    u16 n, k;
    for (task = (TaskFields *)title_tasks, n = 0; n < 8; task++, n++) {
        task->run = 0;
        task->w04 = 0;
        task->h08 = 0;
        task->h24 = 0;
        task->w28 = 0;
        task->w2c = 0;
        task->w30 = 0;
        task->w34 = 0;
        task->w38 = 0;
        task->w3c = 0;
        for (k = 0; k < 8; k++) {
            task->w40[k] = 0;
        }
    }
}

void title_tasks_run(void) {
    Task *task;
    g_task_number = 0;
    task = title_tasks;
    while (g_task_number < 8) {
        g_task_run = task->run;
        if (g_task_run) {
            g_task_run(task);
        }
        task++;
        g_task_number++;
    }
}

void title_read_pad(void) {
    screen_read_pad();
    g_title_held = (g_pad.held | g_pad_stick_held);
    g_title_repeated = (g_pad.held | g_pad_stick_held);
    g_title_pressed = g_pad_pressed | g_pad_stick_pressed;
    g_title_stick_a = (g_pad_stick_repeated | g_pad_stick_held);
    g_title_stick_b = (g_pad_stick_repeated | g_pad_stick_held);
}

void halves_swap(Actor *self) {
    u8 temp_v1;
    u8 temp_v1_2;
    temp_v1 = own->byte_0;
    own->byte_0 = own->byte_1;
    own->byte_1 = temp_v1;
    temp_v1_2 = own->byte_3;
    own->byte_3 = (u8)own->byte_2;
    own->byte_2 = temp_v1_2;
}

void word_swap(Actor *self) {
    u8 temp_v1;
    u8 temp_v1_2;
    temp_v1 = own->byte_0;
    own->byte_0 = own->byte_3;
    own->byte_3 = temp_v1;
    temp_v1_2 = own->byte_1;
    own->byte_1 = (u8)own->byte_2;
    own->byte_2 = temp_v1_2;
}

void title_light_set(s32 layer, u32 dark) {
    s32 limited;
    limited = dark;
    if (limited >= 0x20) {
        limited = 0x1f;
    }
    if (limited < 0) {
        limited = 0;
    }
    g_title_light = limited;
}

/* hokori */
/* hokori ("dust"). Puts the picture (16 pieces of 128 by 128) and the fade over it into the list of what is drawn. */
void hokori(void) {
    s16 n;
    Piece *piece;
    s32 column;
    s32 row;
    g_frame_index ^= 1;
    ClearOTag(g_frames[g_frame_index].order, 0x11);
    g_frames[g_frame_index].used = 0;
    g_frame = &g_frames[g_frame_index];
    if (g_fade_light >= 0x100) {
        g_fade_light = 0xff;
    }
    if (g_fade_light < -0xff) {
        g_fade_light = -0xff;
    }
    title_fade_box_length = 3;
    title_fade_box_code = 0x60;
    title_fade_box_y = 0;
    title_fade_box_x = 0;
    title_fade_box_w = 0x180;
    title_fade_box_h = 0xf0;
    if (g_fade_light <= 0) {
        title_fade_box_r = title_fade_box_g = title_fade_box_b = -*(s32 *)&g_fade_light;
        title_fade_box_code |= 2;
        title_fade_mode_length = 1;
        title_fade_mode_code = 0xe1000040;
    } else if (g_fade_light > 0) {
        title_fade_box_r = title_fade_box_g = title_fade_box_b = *(s32 *)&g_fade_light;
        title_fade_box_code |= 2;
        title_fade_mode_length = 1;
        title_fade_mode_code = 0xe1000020;
    }
    AddPrim(&g_frame->order[0x10], title_fade_box);
    AddPrim(&g_frame->order[0x10], title_fade_mode);
    piece = title_dust;
    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            piece->x0 = (column << 7) - (g_dust_x >> 0xc) + 8;
            piece->y0 = (row << 7) - (g_title_page >> 0xc);
            piece++;
        }
    }
    for (n = 0; n < 0x10; n++) {
        AddPrim(&g_frame->order[1], (u8 *)title_dust + n * 0x14);
        AddPrim(&g_frame->order[1], title_dust_modes + n * 8);
    }
}

void title_pieces_draw(void) {
    s16 n;
    s16 light;
    Piece *piece;
    if (g_title_light == 0) {
        light = 0x80;
    } else {
        light = (0x1f - g_title_light) << 2;
    }
    for (n = 0; n < 0x10; n++) {
        g_pieces[n].r0 = light;
        g_pieces[n].g0 = light;
        g_pieces[n].b0 = light;
        piece = &g_pieces[n];
        if (g_title_light) {
            piece->code |= 2;
        } else {
            piece->code = piece->code & ~2;
        }
    }
    ResetGraph(1);
    PutDispEnv(&g_frames[g_frame_index].display);
    PutDrawEnv(&g_frames[g_frame_index].draw);
    ClearImage(&g_frames[g_frame_index].area, 0, 0, 0);
    title_colors_load();
    DrawOTag(g_frames[g_frame_index].order);
}

void title_colors_load(void) {
    colors_to_vram(0, (u16 *)title_letter_colors, g_letter_colors_from, 0);
}

void frame_order_begin(void) {
    g_order_drawn = g_frames[g_frame_index].order;
    g_frame_kept = g_frame_index;
}

void frame_order_end(void) {
    g_frame_index = g_frame_kept;
}

void frame_flip(void) {
    g_frame_index ^= 1;
}

void title_frame_show(void) {
    s16 n;
    s16 light;
    Piece *piece;
    if (g_fade_light > 0xff) {
        g_fade_light = 0xff;
    }
    if (g_fade_light < -0xff) {
        g_fade_light = -0xff;
    }
    ResetGraph(1);
    PutDispEnv(&g_frames[g_frame_index].display);
    PutDrawEnv(&g_frames[g_frame_index].draw);
    g_frames[g_frame_index].draw.draw_shown = 1;
    ClearImage(&g_frames[g_frame_index].area, 0, 0, 0);
    title_colors_load();
    title_fade_box_length = 3;
    title_fade_box_code = 0x60;
    title_fade_box_y = 0;
    title_fade_box_x = 0;
    title_fade_box_w = 0x180;
    title_fade_box_h = 0xf0;
    if (*(s32 *)&g_fade_light <= 0) {
        title_fade_box_r = title_fade_box_g = title_fade_box_b = -g_fade_light;
        title_fade_box_code |= 2;
        title_fade_mode_length = 1;
        title_fade_mode_code = 0xe1000040;
    } else {
        title_fade_box_r = title_fade_box_g = title_fade_box_b = g_fade_light;
        title_fade_box_code |= 2;
        title_fade_mode_length = 1;
        title_fade_mode_code = 0xe1000020;
    }
    if (g_title_light == 0) {
        light = 0x80;
    } else {
        light = (0x1f - g_title_light) << 2;
    }
    for (n = 0; n < 0x10; n++) {
        g_pieces[n].r0 = light;
        g_pieces[n].g0 = light;
        g_pieces[n].b0 = light;
        piece = &g_pieces[n];
        if (g_title_light) {
            piece->code |= 2;
        } else {
            piece->code = piece->code & ~2;
        }
    }
    DrawOTag(g_order_drawn);
}

void title_screen_setup(u16 colors_256) {
    RECT area;
    Piece *piece;
    DrawMode *mode;
    s32 top;
    s16 row, column, x, y;
    s16 step, unit, shift, line;
    DrawSync(0);
    ResetGraph(1);
    frame_wait();
    g_title_light = 0;
    SetDefDrawEnv(&g_frames[0].draw, 0, 0, 384, 240);
    SetDefDrawEnv(&g_frames[1].draw, 0, 256, 384, 240);
    SetDefDispEnv(&g_frames[0].display, 0, 256, 384, 240);
    SetDefDispEnv(&g_frames[1].display, 0, 0, 384, 240);
    g_frames[0].area.x = 0;
    g_frames[0].area.y = 0;
    g_frames[0].area.w = 384;
    g_frames[0].area.h = 240;
    g_frames[1].area.x = 0;
    g_frames[1].area.y = 256;
    g_frames[1].area.w = 384;
    g_frames[1].area.h = 240;
    area.x = 0;
    area.y = 0;
    area.w = 1024;
    area.h = 512;
    ClearImage(&area, 0, 0, 0);
    g_frame_index = 0;
    g_title_colors_256 = colors_256;
    if ((colors_256 & 0xffff) == 1) {
        unit = 128;
        step = 64;
        shift = 2;
    } else {
        unit = 64;
        step = 32;
        shift = 4;
    }
    piece = title_dust;
    mode = (DrawMode *)title_dust_modes;
    for (row = 0, top = 0; row < 4; row++, top += 128) {
        line = top;
        for (column = 0; column < 4; column++) {
            SetSprt(piece);
            piece->w = piece->h = 128;
            piece->r0 = 128;
            piece->g0 = 128;
            piece->b0 = 128;
            piece->clut = GetClut(0, 0x1f0);
            x = (s16)(column * step) + 0x180;
            y = line;
            if (g_title_colors_256 == 1) {
                mode->length = 1;
                mode->code = (GetTPage(1, 3, x - x % unit, y - y % 256) & 0x9ff) | 0xe1000600;
            } else {
                mode->length = 1;
                mode->code = (GetTPage(1, 3, x - x % unit, y - y % 256) & 0x9ff) | 0xe1000200;
            }
            piece->code = piece->code & ~2;
            piece->u0 = (s16)(shift * (x % unit));
            piece->v0 = (s16)(y % 256);
            piece++;
            mode++;
        }
    }
    g_fade_light = 0xff;
    hokori();
    frame_wait();
    title_pieces_draw();
}

s32 title_frame_plain(void) {
    frame_wait();
    title_frame_show();
    title_read_pad();
    DrawSync(0);
    frame_flip();
    return 0;
}

/* speed: 0x20 = gets light, -0x20 = dark. */
void title_fade(s32 unused_too, s32 unused, s32 speed) {
    s32 light;
    s32 n;
    n = 0;
    if (speed > 0) {
        light = -0xff;
    } else {
        light = 0;
    }
    SetDispMask(1);
    frame_order_begin();
    do {
        if (speed > 0) {
            light += speed;
            if (light >= 0) {
                light = 0;
                n++;
            }
        } else {
            light += speed;
            if (light < -0xfe) {
                light = -0xff;
                n++;
            }
        }
        g_fade_light = light;
        title_frame_plain();
    } while (n == 0);
    if (g_fade_light == -0xff) {
        SetDispMask(0);
    }
    frame_order_end();
}

void colors_from_file(s32 file, s16 *to, u16 count, s32 fill) {
    u16 blue;
    u16 n;
    u8 *from;
    u16 green;
    u16 red;
    from = (u8 *)(file + 0x36);
    for (n = 0; n < count; n++) {
        blue = *from++;
        green = *from++;
        green = (green >> 3) & 0x1f;
        blue = (blue >> 3) & 0x1f;
        red = *from++;
        red = (red >> 3) & 0x1f;
        *to++ = (u16)(blue << 10) + (red + (u16)(green << 5));
        from++;
    }
    if (fill == 1 || fill == 0) {
        for (n = 0x100 - count; n != 0; n--) {
            *to++ = 0;
        }
    }
}

void colors_store(u16 *from, s32 bank, s32 banks) {
    u16 *to;
    u16 n, color;
    to = (u16 *)(title_letter_colors + (bank << 5));
    for (n = banks << 4; n != 0; n--) {
        color = *from++;
        if (color) {
            *to++ = color | 0x8000;
        } else {
            *to++ = color;
        }
    }
    g_letter_colors_from = 0x100;
}

void colors_to_vram(u16 first, u16 *from, u16 count, s32 unused) {
    RECT area;
    s32 data = (s32)from;
    s32 size;
    u16 x;
    s32 y, at;
    x = first % 256;
    y = (u16)(first / 256);
    if (x) {
        if (0x100 - x >= count) {
            at = x;
            area.x = at;
            area.y = y + 0x1f0;
            area.w = count;
            area.h = 1;
            LoadImage(&area, (u16 *)data);
            return;
        }
        size = 0x100 - x;
        at = x;
        area.x = at;
        area.y = y + 0x1f0;
        area.w = size;
        area.h = 1;
        LoadImage(&area, (u16 *)data);
        data += size * 2;
        count -= (u16)size;
        first += (u16)size;
    }
    size = (u16)(count / 256);
    y = (u16)(first / 256);
    if (count >= 256) {
        area.x = 0;
        area.y = y + 0x1f0;
        area.w = 256;
        area.h = size;
        LoadImage(&area, (u16 *)data);
        data += size << 9;
        y = (u16)((u32)y + size);
    }
    count &= 0xff;
    if (count) {
        area.x = 0;
        area.y = y + 0x1f0;
        area.w = count;
        area.h = 1;
        LoadImage(&area, (u16 *)data);
    }
}

/* A letter is 16 by 16 with two bits a dot; it becomes one byte a dot. g_text_shades = which colors. */
void letter_unpack(u16 *letters, s32 code) {
    u32 four;
    u32 dots;
    Colors4 bank = letter_row_places;
    s32 add;
    s32 *to;
    u32 place;
    u16 row, column;
    letters += code << 5;
    for (row = 0; row < 4; row++) {
        place = (u32)title_letter_dots;
        place += bank.v[row] * 4;
        to = (s32 *)place;
        for (column = 0; column < 8; column++) {
            dots = *letters;
            halves_swap((Actor *)&dots);
            four = (dots & 0xc000) << 10;
            four |= (dots & 0x3000) << 4;
            four |= (dots & 0xc00) >> 2;
            four |= (dots & 0x300) >> 8;
            add = 0;
            if (four & 0xf) {
                add |= g_text_shades & 0xff;
            }
            if (four & 0xf00) {
                add |= g_text_shades & 0xff00;
            }
            if (four & 0xf0000) {
                add |= g_text_shades & 0xff0000;
            }
            if (four & 0xf000000) {
                add |= g_text_shades & 0xff000000;
            }
            four += add;
            word_swap((Actor *)&four);
            *to++ = four;
            four = (dots & 0xc0) << 18;
            four |= (dots & 0x30) << 12;
            four |= (dots & 0xc) << 6;
            four |= dots & 3;
            add = 0;
            if (four & 0xf) {
                add |= g_text_shades & 0xff;
            }
            if (four & 0xf00) {
                add |= g_text_shades & 0xff00;
            }
            if (four & 0xf0000) {
                add |= g_text_shades & 0xff0000;
            }
            if (four & 0xf000000) {
                add |= g_text_shades & 0xff000000;
            }
            four += add;
            word_swap((Actor *)&four);
            *to++ = four;
            to += 2;
            letters++;
        }
    }
}

/* Where the next text goes. digits: how many letters fit; gap and line_gap in dots. */
void text_place(s32 x, s32 y, s32 right, s32 gap, u16 line_gap) {
    g_letter_x = x;
    g_letter_left = x;
    g_letter_y = y;
    g_letter_top = y;
    g_letter_right = right;
    g_letter_gap = gap;
    g_line_gap = line_gap;
}

void letter_draw(s32 font, u16 code, s32 x, s32 y) {
    RECT area;
    letter_unpack((u16 *)font,  code);
    if (g_title_colors_256 == 1) {
        area.x = x / 2 + 0x180;
        area.y = y;
        area.w = 8;
        area.h = 16;
    } else {
        area.x = x / 4 + 0x180;
        area.y = y;
        area.w = 4;
        area.h = 16;
    }
    DrawSync(0);
    LoadImage(&area, title_letter_dots);
    DrawSync(0);
}

/* Up to 0xfe (new line) or 0xff (the end). Two bytes from 0xf8 on. Gives where it goes on, 0 = the end. */
u8 *text_show_line(s32 font, u8 *text, u8 shade) {
    u8 c;
    s32 n;
    u16 again, code;
    again = shade & 0x80;
    shade = (shade & 0xf) << 2;
    g_text_shades = (shade << 24) | ((shade << 16) | (shade | (shade << 8)));
    while (1) {
        c = *text++;
        code = 0;
        n = c;
        if (c == 0xff) {
            break;
        }
        if (c == 0xfe) {
            g_letter_x = g_letter_left;
            g_letter_y += (u16)(g_line_gap + 0x10);
            continue;
        }
        if (c >= 0xf8) {
            code = (n - 0xf7) << 8;
            code |= *text++;
            letter_draw(font, code, g_letter_x, g_letter_y);
            if (again) {
                letter_draw(font, code, g_letter_x, (u16)(g_letter_y ^ 0x100));
            }
            g_letter_x += (u16)(g_letter_gap + 0x10);
        } else {
            code |= c;
            letter_draw(font, code, g_letter_x, g_letter_y);
            if (again) {
                letter_draw(font, code, g_letter_x, (u16)(g_letter_y ^ 0x100));
            }
            g_letter_x += (u16)(g_letter_gap + 0x10);
        }
        break;
    }
    if (c == 0xff) {
        return 0;
    }
    return text;
}

void title_area_clear(s32 x, s16 y, s32 w, s16 h, s32 rgb) {
    Color15 color;
    RECT area;
    *(u16 *)&color = rgb;
    if (g_title_colors_256 == 1) {
        area.x = x / 2 + 0x180;
        area.y = y;
        area.w = w / 2;
        area.h = h;
    } else {
        area.x = x / 4 + 0x180;
        area.y = y;
        area.w = w / 4;
        area.h = h;
    }
    DrawSync(0);
    ClearImage(&area, color.r, color.g, color.b);
    DrawSync(0);
}

void picture_to_vram(Actor *from, u32 place, s32 w, u16 h, u16 colors_256) {
    RECT area;
    u16 x, y;
    x = (place & 0x3ff) + 8;
    y = (place >> 10) + 8;
    if (colors_256 == 1) {
        area.x = x / 2 + 0x180;
        area.y = y;
        area.w = w / 2;
        area.h = h;
    } else {
        area.x = x / 4 + 0x180;
        area.y = y;
        area.w = w / 4;
        area.h = h;
    }
    DrawSync(0);
    ClearImage(&area, 8, 8, 8);
    DrawSync(0);
    LoadImage(&area, from);
    DrawSync(0);
}

void picture_header_read(u8 *file, s16 *header) {
    union { s16 whole; u8 half[2]; s32 all; } word[4];
    header[0] = file[0x2e];
    word[1].half[0] = file[0x12];
    word[1].half[1] = file[0x13];
    word[2].half[0] = file[0x16];
    word[2].half[1] = file[0x17];
    word[3].half[0] = file[0xa];
    word[3].half[1] = file[0xb];
    header[1] = word[1].whole;
    header[2] = word[2].whole;
    header[4] = word[3].whole;
}

void picture_dots_copy(s32 file, u8 *layer, u16 *header, s32 colors_256) {
    u8 *from = (u8 *)file;
    u8 *to = layer;
    u32 n, size;
    from += header[4];
    size = header[1] * header[2];
    switch (colors_256 & 1) {
    case 1:
        for (n = 0; n < size; n++) {
            *to++ = *from++;
        }
        break;
    case 0:
        for (n = 0; n < size / 2; n++) {
            *to++ = *from++;
        }
        break;
    }
}

void picture_convert(s32 file, s32 to, u16 *header, s32 colors_256) {
    picture_dots_copy(file, (u8 *)to, header, colors_256);
    if (*header) {
        colors_from_file(file, (s16 *)title_letter_colors, *header, 1);
    } else {
        colors_from_file(file, (s16 *)title_letter_colors, 0x100, 1);
    }
    g_letter_colors_from = 0x100;
}

void picture_show_packed(u32 file) {
    lzss_unpack(word_read((Actor *)( file)), (u8 *)(file + 0xc), (u8 *)0x80155800);
    picture_header_read((u8 *)0x80155800, (s16 *)title_picture_header);
    picture_convert(0x80155800, 0x80175800, (u16 *)title_picture_header, 1);
    picture_to_vram((Actor *)0x80175800, 0, title_picture_width, title_picture_height, 1);
}

void letter_put(u16 *font, s32 code, s32 layer, s32 line_size, u16 x, u16 y) {
    u16 row, column;
    letter_unpack(font, code);
    if (g_letter_gap >= 0) {
        s32 *from, *to;
        to = (s32 *)(layer + (x + y * line_size) / 4 * 4);
        layer = (s32)to;
        from = (s32 *)title_letter_dots;
        for (row = 0; row < 16; row++) {
            *to++ = *from++;
            *to++ = *from++;
            *to++ = *from++;
            *to = *from++;
            to = (s32 *)(layer + line_size / 4 * 4);
            layer = (s32)to;
        }
    } else {
        u16 *from, *to;
        s32 from_line;
        from = (u16 *)title_letter_dots;
        from_line = (s32)from;
        to = (u16 *)(layer + (x + y * line_size) / 2 * 2);
        layer = (s32)to;
        for (row = 0; row < 16; row++) {
            for (column = 0; column < 8; column++) {
                *to++ = *from++;
            }
            from = (u16 *)((s32)from_line + 16);
            from_line = (s32)from;
            to = (u16 *)(layer + line_size / 2 * 2);
            layer = (s32)to;
        }
    }
}

/* The same into a layer in memory. */
u8 *text_write_line(u16 *font, u8 *text, u8 *layer, u16 line_size, u8 shade) {
    u8 c;
    s32 n;
    u16 code;
    shade <<= 2;
    g_text_shades = (shade << 24) | ((shade << 16) | (shade | (shade << 8)));
    while (1) {
        c = *text++;
        code = 0;
        n = c;
        if (c == 0xff) {
            break;
        }
        if (c == 0xfe) {
            g_letter_x = g_letter_left;
            g_letter_y += (u16)(g_line_gap + 0x10);
            continue;
        }
        if (c >= 0xf8) {
            code = (n - 0xf7) << 8;
            code |= *text++;
            letter_put(font, code, (s32)layer, line_size, g_letter_x, g_letter_y);
            g_letter_x += (u16)(g_letter_gap + 0x10);
        } else {
            code |= c;
            letter_put(font, code, (s32)layer, line_size, g_letter_x, g_letter_y);
            g_letter_x += (u16)(g_letter_gap + 0x10);
        }
        break;
    }
    if (c == 0xff) {
        return 0;
    }
    return text;
}

void text_show_at(s32 offset, s16 x, u16 y, s16 right, u16 gap, u16 line_gap, u16 shade) {
    u8 *text;
    text_place(x, y, right, gap, line_gap);
    text = (u8 *)(offset + 0x801b6800);
    while (1) {
        if (text == 0) {
            break;
        }
        text = text_show_line(0x801c6800, text, shade);
    }
}

void text_write_at(u8 *from, u8 *layer, u16 line_size, s32 x, u16 y, u16 gap, u16 shade) {
    u8 *text;
    text_place(x, y, 0x14, gap, 0);
    text = from;
    while (1) {
        if (text == 0) {
            break;
        }
        text = text_write_line((u16 *)0x801c6800, text, layer, line_size, shade);
    }
}

/* place: x in the low ten bits, y above them. */
void picture_put(s32 unused_too, u8 *from, u32 place, s32 unused, u16 w, u16 h) {
    RECT area;
    u16 x, y;
    x = place & 0x3ff;
    y = place >> 10;
    if (g_title_colors_256 == 1) {
        area.x = x / 2 + 0x180;
        area.y = y;
        area.w = w / 2;
        area.h = h;
    } else {
        area.x = x / 4 + 0x180;
        area.y = y;
        area.w = w / 4;
        area.h = h;
    }
    DrawSync(0);
    ClearImage(&area, 8, 8, 8);
    DrawSync(0);
    LoadImage(&area, from);
    DrawSync(0);
}

