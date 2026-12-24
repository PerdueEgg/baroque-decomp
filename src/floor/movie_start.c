#include "creature.h"
#include "frame.h"
#include "saves.h"

/* The title program (MOVIE), first part: the warning, the maker's logo, which film comes, and the loop around films and
 * title. */

CREATURE(Thing, s32 pad58; u8 key_wait; u8 key_held;)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 b00; u8 b01; u8 b02; u8 b03; u8 padb04[0x4]; u8 b08; u8 b09; u8 b0a; u8 b0b; u8 padb0c[0x34];
        u8 b40; u8 b41; u8 b42; u8 b43; u8 b44; u8 b45; u8 b46; u8 b47; u8 b48; u8 b49; };
    struct { u8 padc00[0x44]; s8 c44; s8 c45; s8 c46; };
    struct { u8 padh00[0xa]; u16 h0a; u16 h0c; u16 h0e; u16 h10; u16 h12; u8 padh14[0x10]; u16 h24; };
    struct { u8 pads00[0xa]; s16 s0a; s16 s0c; };
    struct { u8 padw00[0x28]; s32 w28; s32 w2c; };
} Own;

typedef struct Task { void (*run)(struct Task *self); s32 words[23]; } Task;
typedef struct { s32 by[3]; } Widths;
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

extern u8 *g_unpack_from, *g_unpack_start, *g_unpack_again;
extern u8 g_unpack_code;
extern __declspec(data) u8 title_colors[];
extern s32 g_card_files;
extern s16 g_start_unused;
extern u16 g_frame_time;
extern __declspec(data) s32 maker_logo_sizes;
extern u16 g_start_place;
/* What the programs leave for each other, at 0x8010b800. */
typedef struct {
    u16 last, mode;             /* names not certain */
    s32 place;
    u8 pad08[0xfc8];
    u16 flags;                  /* 0xfd0 */
    u8 padfd2[0x21e];
    s32 seen;                   /* 0x11f0 */
} Shared;
extern Shared *g_shared_files;
extern u8 g_unpack_count;
extern u16 g_start_state;
extern s32 g_start_step;
extern s32 g_fade_light;
extern s32 g_dust_x;
extern s32 g_title_page;
extern u16 g_title_abort;
extern __declspec(data) u16 g_pad_pressed;
extern u16 g_card_state;
extern void (*g_task_run)(Task *);
extern void card_start(), card_stop();
extern void card_stop(void);
/* Where something for the makers stood, no doubt; the compiler knows that it does nothing. */
void do_nothing(void) {
}
extern void movie_7bd0(void);
extern void ClearImage(RECT *area, u8 r, u8 g, u8 b);
extern s32 DrawSync(s32 mode);
extern void LoadImage(RECT *area, void *data);
extern void PutDispEnv(DISPENV *env);
extern void PutDrawEnv(DRAWENV *env);
extern void ResetGraph(s32 mode);
extern void SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern void SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern void frame_wait(void);
extern void images_forget(s16 first);
extern void screen_read_pad(void);
extern s32 file_read(u32 id, void *dest);
extern void SetDispMask(s32 on);

void maker_logo_source(s32 from);
u32 maker_logo_unpack(u8 *to, u32 limit);
void warning_screen_show(void);
void maker_logos_show(void);
s32 title_frame(void);
void end_picture_show(void);
s32 film_choose(void);
void film_program(void);
void title_state_reset(s32 keep);
void title_settings_load(void);
u16 title_run(void);
void title_read_pad(void);
void title_light_set(s32 layer, u32 dark);
void hokori(void);
void title_pieces_draw(void);
void title_screen_setup(u16 colors_256);
void title_fade(s32 unused_too, s32 unused, s32 speed);
void colors_store(u16 *from, s32 bank, s32 banks);
void title_area_clear(s32 x, s16 y, s32 w, s16 h, s32 rgb);
void picture_show_packed(u32 file);
void film_show(s32 number);

void maker_logo_source(s32 from) {
    g_unpack_from = (void *)(from);
    g_unpack_count = 0;
}

/* Runs: a byte with bit 7 = copy from so far back, without = that many bytes as they are. */
u32 maker_logo_unpack(u8 *to, u32 limit) {
    u32 n = 0;
    g_unpack_start = to;
    while (*g_unpack_from == 0) {
        g_unpack_from++;
    }
    while ((g_unpack_code = *g_unpack_from) != 0) {
        g_unpack_from++;
        if (g_unpack_code & 0x80) {
            g_unpack_count = (g_unpack_code & 0x7f) + 3;
            g_unpack_again = to - *g_unpack_from++ - 1;
            do {
                n++;
                *to++ = *g_unpack_again++;
                if (n >= limit) {
                    g_unpack_count--;
                    return n;
                }
            } while (--g_unpack_count);
        } else {
            g_unpack_count = g_unpack_code & 0x7f;
            do {
                n++;
                *to++ = *g_unpack_from++;
                if (n >= limit) {
                    return n;
                }
            } while (--g_unpack_count);
        }
    }
    return (u32)to - (u32)g_unpack_start;
}

void warning_screen_show(void) {
    s32 left;
    RECT area;
    DISPENV display;
    DRAWENV draw;
    struct { u8 tag0[3], tag3; u8 r0, g0, b0, code; s16 x0, y0, w, h; } tile;
    struct { u8 tag0[3], tag3; u32 code; } mode;
    left = 0x4b0;
    SetDispMask(0);
    file_read(207, (void *)0x80159000);
    maker_logo_source(0x80159000);
    maker_logo_unpack((u8 *)0x8010e000, 307200);
    area.x = 0;
    area.y = 0;
    area.w = 0x280;
    area.h = 0xf0;
    LoadImage(&area, (void *)0x8010e000);
    maker_logo_unpack((u8 *)0x8010e000, 307200);
    area.x = 0;
    area.y = 0xf0;
    area.w = 0x280;
    area.h = 0xf0;
    DrawSync(0);
    LoadImage(&area, (void *)0x8010e000);
    DrawSync(0);
    SetDefDispEnv(&display, 0, 0, 0x280, 0x1e0);
    SetDefDrawEnv(&draw, 0, 0, 0x280, 0x1e0);
    g_draw_shown = draw.draw_shown = 1;
    frame_wait();
    PutDispEnv(&display);
    PutDrawEnv(&draw);
    SetDispMask(1);
    while (1) {
        sequences_follow(65535);
        frame_wait();
        screen_read_pad();
        if (g_pad_pressed & 0x800) {
            sound_play(0xaa8b, 0, 0);
            tile.tag3 = 3;
            tile.code = 0x60;
            tile.x0 = tile.y0 = 0;
            tile.w = 0x280;
            tile.h = 0x1e0;
            tile.r0 = tile.g0 = tile.b0 = 0x10;
            mode.tag3 = 1;
            mode.code = 0xe1000040;
            tile.code |= 2;
            DrawPrim(&mode);
            for (left = 0; left < 0x20; left++) {
                DrawPrim(&tile);
                frame_wait();
            }
            SetDispMask(0);
            g_start_state = 1;
            break;
        }
        left--;
        if (left < 0) {
            tile.tag3 = 3;
            tile.code = 0x60;
            tile.x0 = tile.y0 = 0;
            tile.w = 0x280;
            tile.h = 0x1e0;
            tile.r0 = tile.g0 = tile.b0 = 0x10;
            mode.tag3 = 1;
            mode.code = 0xe1000040;
            tile.code |= 2;
            DrawPrim(&mode);
            for (left = 0; left < 0x20; left++) {
                DrawPrim(&tile);
                frame_wait();
            }
            SetDispMask(0);
            g_start_state = 0;
            break;
        }
    }
    ResetGraph(0);
    area.x = 0;
    area.y = 0;
    area.w = 0x400;
    area.h = 0x200;
    ClearImage(&area, 0, 0, 0);
    DrawSync(0);
    frame_wait();
}

void maker_logos_show(void) {
    Widths sizes = *(Widths *)&maker_logo_sizes;
    s32 at;
    u16 n, wait;
    title_screen_setup(1);
    title_area_clear(0, 0, 0x190, 0x200, 0);
    SetDispMask(1);
    file_read(219, (void *)0x8010e000);
    at = 0;
    for (n = 0; n < 1; n++) {
        at += sizes.by[n];
        g_fade_light = -0xff;
        picture_show_packed(at + 0x8010e000);
        title_fade(0, 0x41, 0x20);
        for (wait = 0x78; --wait != 0;) {
            title_frame();
        }
        title_fade(0, 0x41, -0x20);
    }
    SetDispMask(0);
}

/* One frame of the title: 0 = go on. */
s32 title_frame(void) {
    frame_wait();
    title_pieces_draw();
    sequences_follow(65535);
    title_read_pad();
    DrawSync(0);
    hokori();
    return 0;
}

/* The two pictures after the last film. */
void end_picture_show(void) {
    u16 left, leave;
    g_title_page = 0;
    g_dust_x = 0;
    movie_7bd0();
    title_screen_setup(1);
    title_area_clear(0, 0, 0x190, 0x200, 0);
    file_read(220, (void *)0x8010e000);
    g_fade_light = -0xff;
    title_light_set(0, 0xf);
    picture_show_packed(0x8010e000);
    title_fade(0, 1, 6);
    if (g_title_abort == 0) {
        left = 0x708;
        leave = 0;
        while (--left) {
            if (title_frame()) {
                return;
            }
            if (g_pad_pressed & 0x800) {
                leave++;
                break;
            }
        }
        title_fade(0, 1, -6);
        if ((g_title_abort == 0) && (leave == 0)) {
            g_fade_light = -0xff;
            title_light_set(0, 0xf);
            picture_show_packed(0x80111406);
            title_fade(0, 1, 6);
            if (g_title_abort == 0) {
                do {
                    frame_wait();
                    screen_read_pad();
                } while (!(g_pad_pressed & 0x800));
                title_fade(0, 1, -6);
            }
        }
    }
}

/* What to show goes by what the game has left in g_shared_files: mode 0 = just switched on, 0x10 = the opening, 0x20 = back
 * from the game, and then the place is the story's flag for the film. 0 = go on to the title, 1 = back to the game. */
s32 film_choose(void) {
    s32 film;
    s32 way = 0;
    switch (g_shared_files->mode & 0x7f) {
    case 0:
        if (g_shared_files->last != 0x4000) {
            g_shared_files->last = 0x4000;
            g_start_step = 0;
            film_show(0x4000);
            do_nothing();
            switch (g_start_step) {
            case 0:
                g_start_step = 1;
                break;
            case 1:
                g_start_step = 2;
                break;
            case 2:
                g_start_step = 0;
                break;
            }
        }
        way = 0;
        break;
    case 16:
        film_show(6);
        way = 1;
        break;
    case 32:
        if (g_shared_files->place != 0xffff) {
            g_shared_files->flags &= 1;
            switch (g_shared_files->place & 0x2ff) {
            case 1:
                film = 5;
                break;
            case 2:
                film = 6;
                break;
            case 4:
                if (g_shared_files->place & 0x100) {
                    film = 7;
                } else {
                    film = 8;
                }
                break;
            case 8:
                film = 9;
                break;
            case 0x10:
                film = 0xa;
                break;
            case 0x20:
                film = 9;
                break;
            case 0x40:
                film = 0xb;
                break;
            case 0x80:
                film = 0xb;
                break;
            case 0x200:
                film = 0xc;
                break;
            default:
                film = 7;
                break;
            }
            film_show(film);
            if ((film == 0xb) || (film == 0xc)) {
                if (film != 0xc) {
                    film_show(0x400c);
                }
                end_picture_show();
                g_mode = 0;
                do_nothing();
                g_shared_files->last = 0x4000;
                g_card_state = 0;
                film_program_setup();
                maker_logos_show();
                return 0;
            }
            if (g_shared_files->seen & g_shared_files->place) {
                film_show(4);
            } else {
                g_shared_files->seen |= g_shared_files->place;
            }
        }
        way = 1;
        break;
    }
    return way;
}

/* The whole program. */
void film_program(void) {
    s32 chosen;
    u32 way;
    s32 now;
    title_state_reset(0);
    title_settings_load();
    if (!(g_card_files & 0x200) && !(g_card_files & 0x400) && (g_shared_files->mode == 0) && (g_shared_files->last == 0)) {
        g_card_files |= 0x400;
        scores_file_new(g_shared_files);
    }
    g_draw_shown = 1;
    if (film_choose()) {
        g_shared_files->mode = 0x40;
        g_next_program = 0;
        return;
    }
    g_start_state = 0;
    g_start_unused = 0;
    g_title_abort = 0;
    do {
        if (g_shared_files->mode == 1 || g_shared_files->mode == 4) {
            g_start_state = 1;
            g_start_place = 6;
        } else {
            g_shared_files->mode = 0;
            warning_screen_show();
        }
        while (1) {
            switch (g_start_state) {
            case 0:
                film_show(g_start_step | 0x4000);
                do_nothing();
                switch (g_start_step) {
                case 0:
                    g_start_step = 1;
                    break;
                case 1:
                    g_start_step = 2;
                    break;
                case 2:
                    g_start_step = 0;
                    break;
                }
                break;
            case 1:
                card_start();
                chosen = title_run() & 0xffff;
                card_stop();
                do_nothing();
                if (chosen == 1) {
                    film_show(3);
                } else if (chosen == 8) {
                    g_start_state = 8;
                } else if (chosen == 2) {
                    g_start_state = 1;
                } else if (chosen == 16) {
                    g_start_state = 0x10;
                } else if (chosen == 32) {
                    g_start_state = 0x20;
                } else {
                    g_start_state = 0;
                }
                break;
            }
            now = g_start_state;
            way = now;
            if (now == 0x10) {
                title_screen_setup(1);
                title_area_clear(0, 0, 0x190, 0x200, 0);
                images_forget(0x300);
                file_read(0x33, (void *)0x801c6800);
                file_read(208, (void *)0x801b6800);
                colors_store((u16 *)title_colors, 0, 3);
                g_fade_light = -0xff;
                SetDispMask(1);
                title_fade(0, 0x41, 0x20);
                g_frame_time = 3;
                g_frame_time = 0;
                g_start_state = 1;
                title_fade(0, 0x41, -0x20);
                SetDispMask(0);
                g_shared_files->mode = 0;
                title_settings_load();
                continue;
            }
            if (way == 0x20) {
                title_screen_setup(1);
                title_area_clear(0, 0, 0x190, 0x200, 0);
                images_forget(0x300);
                file_read(0x33, (void *)0x801c6800);
                file_read(208, (void *)0x801b6800);
                colors_store((u16 *)title_colors, 0, 3);
                g_fade_light = -0xff;
                SetDispMask(1);
                title_fade(0, 0x41, 0x20);
                SetDispMask(1);
                g_frame_time = 3;
                g_frame_time = 0;
                g_start_state = 1;
                title_fade(0, 0x41, -0x20);
                SetDispMask(0);
                continue;
            }
            break;
        }
    } while (g_title_abort || way == 0);
    if (g_start_state == 8) {
        g_next_program = 1;
    } else {
        if (g_shared_files->mode != 0x40) {
            g_shared_files->mode = 8;
        }
        g_next_program = 0;
    }
}
