#include "creature.h"
#include "frame.h"
#include "saves.h"

/* The title program (MOVIE), last part: pictures with corners, the film player (after the example of Sony's library), and the
 * memory card menu after a game. */

CREATURE(Thing, s32 pad58; u8 key_wait; u8 key_held;)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 pad0_00[0x4]; u16 h04; u16 h06; u8 pad0_08[0xa]; u16 corner; u8 pad0_14[0x14]; s32 x; s32 y; };
    struct { u8 pad1_00[0x4]; s32 corners; };
} Own;
#define own ((Own *)self)

typedef struct Task { void (*run)(struct Task *self); s32 words[23]; } Task;
typedef struct { void (*run)(); s32 words[15]; u16 step, choice; s16 cards, cards_before; } SaveMenu;
typedef struct { u32 mode; RECT *cluts_at; u32 *cluts; RECT *at; u32 *dots; } TIM_IMAGE;
typedef struct { s32 by[3]; } Widths;
typedef struct { u16 id, type, sector, sectors; s32 frame; s32 bytes; u16 width, height; } FilmHeader;
typedef struct { s8 *name; s32 full_color, first; u32 last; s32 x, y, w, h; } FilmInfo;
typedef struct { u16 index, frame, h04, h06; u16 scale; u16 flags; } DrawnImage;
typedef struct { u8 pad00[2]; struct { u16 w, h; u8 pad04[0x24]; } at[1]; } ImageSizes;
extern __declspec(data) ImageSizes g_image_places;
#define SIZE(n) g_image_places.at[n]
typedef struct { s32 last, full_color; s32 unused_08[4]; } Film;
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

extern u16 g_picture_next;
extern __declspec(data) u16 g_pad_pressed;
extern void (*g_task_run)(Task *);
extern __declspec(data) u16 g_pad_stick_pressed;
extern __declspec(data) FilmFrame film_state;
#define FILM film_state
extern s32 g_film_packed_a, g_film_packed_b, g_film_dots_a, g_film_dots_b;
extern s32 g_film_width, g_film_height, g_film_ended;
extern __declspec(data) Widths film_widths;
extern __declspec(data) u16 film_depths[];
extern u16 g_film_over;
extern __declspec(data) u8 film_list[];
extern s32 g_film_work;
extern u16 g_film_depth;
extern void image_draw(u16 depth, u16 a1, u16 mode, u32 clut, u16 image, Point *at, CVECTOR *colors);
extern void color_draw(s32 depth, u16 a1, u32 color, Point *at, CVECTOR *colors);
extern s16 g_film_keys;
extern s32 g_film_first;
extern __declspec(data) s32 g_film_slice_done;
extern s32 card_is_done(s32 mode, s32 *result, s32 a2);
extern s32 card_format(s32 slot);
extern s32 card_write_done(s32 slot);
extern s32 card_make_scores(void);
extern s32 card_write_scores(void *to);
extern void ClearImage(RECT *area, u8 r, u8 g, u8 b);
extern s32 DrawSync(s32 mode);
extern void LoadImage(RECT *area, void *data);
extern void PutDispEnv(DISPENV *env);
extern void ResetGraph(s32 mode);
extern void SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern s32 card_files(s32 slot);
extern void screen_read_pad(void);
extern s32 StGetNext();
extern void OpenTIM(u32 *tim);
extern s32 ReadTIM(TIM_IMAGE *image);
extern s32 card_delete_game(void);
extern s32 card_make_game(void);
extern s32 card_write_game(void *from);
extern void play_time_update(void);
extern s32 save_store(GameState *game, s32 a1);
extern s32 scores_update(GameState *game);
extern void DecDCTin();
extern void DecDCTout();
extern void DecDCToutCallback(s32 when_done);
extern s32 CdControl(u8 com, u8 *param, u8 *result);
extern s32 CdControlB(u8 com, u8 *param, u8 *result);
extern void SsSetMVol(s16 left, s16 right);
extern void SsSetSerialAttr(s8 s_num, s8 attr, s8 mode);
extern void SsSetSerialVol(s16 s_num, s16 left, s16 right);
extern s32 VSync(s32 mode);
extern void DecDCTReset(s32 mode);
extern s32 DecDCTvlc(Actor *from, s32 *to);
extern void SetDispMask(s32 on);

void colors_to_vram(s32 first, u8 *from, u16 count, s32 unused);
void title_area_clear(s32 x, s16 y, s32 w, s16 h, s32 rgb);
void text_show_at(s32 offset, s16 x, u16 y, s16 right, u16 gap, u16 line_gap, u16 shade);
void image_layer_set(s16 layer);
s32 images_load_tim(u32 *from);
u16 percent_of(u16 number, u16 percent);
s32 image_draw_turned(Actor *self);
s32 image_draw_colored(Actor *self, CVECTOR *colors);
void film_sound_set(s16 volume);
s32 film_play(Actor *self);
void film_strip_done(void);
void film_begin(s32 x, s32 y, s32 x2, s32 y2, Film *film);
void film_stream_start(Actor *self, s32 when_done, Actor *film);
void film_next_picture(s32 film);
u32 *film_next_data(s32 *film);
void film_show(u16 number);
void save_menu_run(SaveMenu *self);

/* Several pictures in Sony's TIM format, one behind the other. */
s32 images_load_tim(u32 *from) {
    TIM_IMAGE tim;
    Widths widths = film_widths;
    s32 n, width;
    s32 w, h;
    s8 mode;
    n = 0;
    while (1) {
        if (*from != 0x10) {
            break;
        }
        OpenTIM(from);
        if (ReadTIM(&tim) == 0) {
            break;
        }
        from++;
        from += (w = tim.at->w) * (h = tim.at->h) / 2 + 4;
        mode = tim.mode & 7;
        if (mode < 3) {
            width = w * widths.by[mode];
        } else {
            width = w / 3 * 2;
        }
        image_load(g_picture_next, tim.dots, film_depths[mode], width, h);
        if ((tim.mode >> 3) & 1) {
            if (n < 4) {
                if (mode) {
                    colors_to_vram(n * 0x100 + 0x100, (u8 *)(tim.cluts), 0x100, 0);
                } else {
                    colors_to_vram(0x200, (u8 *)(tim.cluts), 0x10, 0);
                }
            }
            from += tim.cluts_at->w * tim.cluts_at->h / 2 + 3;
            n++;
            }
        g_picture_next++;
    }
    image_layer_set(0);
    return 0;
}

u16 percent_of(u16 number, u16 percent) {
    number = (number * percent) / 100;
    return number;
}

/* Draws a picture around a point; flags say which corner or the middle. */
s32 image_draw_turned(Actor *self) {
    Point at[4];
    DrawnImage *image = (DrawnImage *)((u8 *)self + 8);
    s16 *from;
    u16 w, h;
    s16 x, y;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    if (image->flags & 0x10) {
        from = (s16 *)own->corners;
        at[0].x = *from++;
        at[0].y = *from++;
        at[1].x = *from++;
        at[1].y = *from++;
        at[3].x = *from++;
        at[3].y = *from++;
        at[2].x = *from++;
        at[2].y = *from;
        color_draw(0, image->h06, image->h04, at, 0);
        return 0;
    }
    if (image->index == 6) {
        return 0;
    }
    switch (image->flags & 0xd) {
    case 1:
        w = SIZE(image->frame).w;
        h = SIZE(image->frame).h;
        break;
    case 0:
        w = SIZE(image->frame).w / 2;
        h = SIZE(image->frame).h / 2;
        break;
    case 4:
    case 8:
        w = SIZE(image->frame).w;
        h = SIZE(image->frame).h / 2;
        break;
    default:
        w = h = 0;
        break;
    }
    w = percent_of(w, image->scale);
    h = percent_of(h, image->scale);
    x = own->x >> 12;
    y = own->y >> 12;
    switch (image->flags & 0xd) {
    case 1:
        x2 = x0 = x;
        y0 = y1 = y;
        if (own->corner & 2) {
            x3 = x1 = x + w / 2;
        } else {
            x3 = x1 = x + w;
        }
        y2 = y3 = y + h - 1;
        break;
    case 0:
    default:
        x0 = x - w;
        x2 = x - w;
        y0 = y - h;
        y1 = y - h;
        x1 = x + w;
        x3 = x + w;
        y3 = y + h;
        y2 = y + h;
        break;
    case 4:
        x2 = x0 = x - w;
        x3 = x1 = x;
        y1 = y0 = y - h;
        y2 = y3 = y + h;
        break;
    case 8:
        x2 = x0 = x;
        x3 = x1 = x + w;
        y1 = y0 = y - h;
        y2 = y3 = y + h;
        break;
    }
    at[0].x = x0;
    at[0].y = y0;
    at[1].x = x1;
    at[1].y = y1;
    at[3].x = x3;
    at[3].y = y3;
    at[2].x = x2;
    at[2].y = y2;
    image_draw(g_film_depth, image->index, image->h06, image->h04 / 16, image->frame, at, 0);
    return 0;
}

s32 image_draw_colored(Actor *self, CVECTOR *colors) {
    Point at[4];
    DrawnImage *image = (DrawnImage *)((u8 *)self + 8);
    s16 *from;
    u16 w, h;
    s16 x, y;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    if (image->flags & 0x10) {
        from = (s16 *)own->corners;
        at[0].x = *from++;
        at[0].y = *from++;
        at[1].x = *from++;
        at[1].y = *from++;
        at[3].x = *from++;
        at[3].y = *from++;
        at[2].x = *from++;
        at[2].y = *from;
        color_draw(0, image->h06, image->h04, at, colors);
        return 0;
    }
    if (image->index == 6) {
        return 0;
    }
    switch (image->flags & 0xd) {
    case 1:
        w = SIZE(image->frame).w;
        h = SIZE(image->frame).h;
        break;
    case 0:
        w = SIZE(image->frame).w / 2;
        h = SIZE(image->frame).h / 2;
        break;
    case 4:
    case 8:
        w = SIZE(image->frame).w;
        h = SIZE(image->frame).h / 2;
        break;
    default:
        w = h = 0;
        break;
    }
    w = percent_of(w, image->scale);
    h = percent_of(h, image->scale);
    x = own->x >> 12;
    y = own->y >> 12;
    switch (image->flags & 0xd) {
    case 1:
        x2 = x0 = x;
        y0 = y1 = y;
        if (own->corner & 2) {
            x3 = x1 = x + w / 2;
        } else {
            x3 = x1 = x + w;
        }
        y2 = y3 = y + h - 1;
        break;
    case 0:
    default:
        x0 = x - w;
        x2 = x - w;
        y0 = y - h;
        y1 = y - h;
        x1 = x + w;
        x3 = x + w;
        y3 = y + h;
        y2 = y + h;
        break;
    case 4:
        x2 = x0 = x - w;
        x3 = x1 = x;
        y1 = y0 = y - h;
        y2 = y3 = y + h;
        break;
    case 8:
        x2 = x0 = x;
        x3 = x1 = x + w;
        y1 = y0 = y - h;
        y2 = y3 = y + h;
        break;
    }
    at[0].x = x0;
    at[0].y = y0;
    at[1].x = x1;
    at[1].y = y1;
    at[3].x = x3;
    at[3].y = y3;
    at[2].x = x2;
    at[2].y = y2;
    image_draw(g_film_depth, image->index, image->h06, image->h04 / 16, image->frame, at, colors);
    return 0;
}

void film_sound_set(s16 volume) {
    s32 loud;
    loud = volume;
    SsSetMVol(0x7f, 0x7f);
    if (loud) {
        if (loud == 1) {
            loud = 0x60;
        }
        SsSetSerialVol(0, loud, loud);
        SsSetSerialAttr(0, 0, 1);
        return;
    }
    SsSetSerialVol(0, 0, 0);
    SsSetSerialAttr(0, 0, 0);
}

s32 film_play(Actor *self) {
    DISPENV env;
    CdlFILE file;
    RECT area;
    s32 n;
    g_film_first = 1;
    if (CdSearchFile(&file, (void *)((FilmInfo *)self)->name) == 0) {
        CdFlush();
        ResetGraph(3);
        StopCallback();
        return 0;
    }
    area.x = 0;
    area.y = 0;
    area.w = 1024;
    area.h = 512;
    if (((FilmInfo *)self)->full_color) {
        ClearImage(&area, 0, 0, 0);
    } else {
        ClearImage(&area, 0x40, 0x40, 0x40);
    }
    DrawSync(0);
    film_begin(((FilmInfo *)self)->full_color ? ((FilmInfo *)self)->x * 3 / 2 : ((FilmInfo *)self)->x, ((FilmInfo *)self)->y, ((FilmInfo *)self)->full_color ? ((FilmInfo *)self)->x * 3 / 2 : ((FilmInfo *)self)->x, ((FilmInfo *)self)->y + ((FilmInfo *)self)->h + 16, (Film *)self);
    film_stream_start((Actor *)&file, (s32)film_strip_done, self);
    film_next_picture((s32)self);
    g_film_ended = 0;
    SetDispMask(0);
    do {
        pad_update();
        DecDCTin(FILM.packed[FILM.packed_now], ((FilmInfo *)self)->full_color ? 3 : 2);
        DecDCTout(FILM.dots[FILM.dots_now], FILM.strip.w * (((FILM.strip.h - 1) / 16 + 1) * 16) / 2);
        film_next_picture((s32)self);
        VSync(0);
        screen_read_pad();
        n = FILM.place_now ? 0 : 1;
        SetDefDispEnv(&env, FILM.place[n].x - (((FilmInfo *)self)->full_color ? ((FilmInfo *)self)->x * 3 / 2 : ((FilmInfo *)self)->x), FILM.place[n].y - ((FilmInfo *)self)->y, ((FilmInfo *)self)->full_color ? ((FilmInfo *)self)->w * 3 / 2 : ((FilmInfo *)self)->w, ((FilmInfo *)self)->h);
        if (((FilmInfo *)self)->full_color) {
            env.rgb24 = ((FilmInfo *)self)->full_color;
            env.shown.w = env.shown.w * 2 / 3;
        }
        PutDispEnv(&env);
        SetDispMask(1);
        if (((g_film_keys & 1) && (g_pad_pressed & 0x40)) || ((g_film_keys & 2) && (g_pad_pressed & 0x800))) {
            VSync(0);
            SetDispMask(0);
            break;
        }
    } while (g_film_ended == 0);
    DecDCToutCallback(0);
    StUnSetRing();
    CdControlB(9, 0, 0);
    return g_film_ended == 0 ? 0 : 1;
}

/* Called by the hardware when a strip of the picture is ready: puts it on the screen and asks for the next. */
void film_strip_done(void) {
    RECT area;
    s32 now;
    s32 rest;
    if (FILM.full_color && g_film_slice_done) {
        StCdInterrupt();
        g_film_slice_done = 0;
    }
    now = FILM.dots_now;
    area = FILM.strip;
    FILM.dots_now = FILM.dots_now ? 0 : 1;
    rest = FILM.place[FILM.place_now].w % FILM.strip.w;
    if (g_film_first && rest) {
        FILM.strip.x += (s16)rest;
        g_film_first = 0;
    } else {
        FILM.strip.x += FILM.strip.w;
    }
    if (FILM.strip.x < FILM.place[FILM.place_now].x + FILM.place[FILM.place_now].w) {
        DecDCTout(FILM.dots[FILM.dots_now], FILM.strip.w * (((FILM.strip.h - 1) / 16 + 1) * 16) / 2);
    } else {
        FILM.done = 1;
        g_film_first = 1;
        FILM.place_now = FILM.place_now ? 0 : 1;
        FILM.strip.x = FILM.place[FILM.place_now].x;
        FILM.strip.y = FILM.place[FILM.place_now].y;
    }
    LoadImage(&area, FILM.dots[now]);
}

void film_begin(s32 x, s32 y, s32 x2, s32 y2, Film *film) {
    s32 wide;
    FILM.packed[0] = (u32 *)g_film_packed_a;
    FILM.packed[1] = (u32 *)g_film_packed_b;
    FILM.packed_now = 0;
    FILM.dots[0] = (u16 *)g_film_dots_a;
    FILM.dots[1] = (u16 *)g_film_dots_b;
    FILM.dots_now = 0;
    FILM.place_now = 0;
    FILM.done = 0;
    FILM.place[0].x = x;
    FILM.place[0].y = y;
    FILM.place[1].x = x2;
    FILM.place[1].y = y2;
    if (film->full_color) {
        wide = 24;
    } else {
        wide = 16;
    }
    FILM.strip.w = wide;
    FILM.full_color = film->full_color;
    if (FILM.place_now == 0) {
        FILM.strip.x = x;
        FILM.strip.y = y;
    } else {
        FILM.strip.x = x2;
        FILM.strip.y = y2;
    }
}

void film_stream_start(Actor *self, s32 when_done, Actor *film) {
    u8 mode[4];
    mode[0] = 0x80;
    CdControlB(14, mode, 0);
    VSync(3);
    DecDCTReset(0);
    DecDCToutCallback(when_done);
    StSetRing(g_film_work, 0x18);
    StSetStream(((FilmInfo *)film)->full_color, ((FilmInfo *)film)->first, -1, 0, 0);
    do {
        while (CdControl(2, (void *)(self), (void *)(0)) == 0) {
        }
    } while (CdRead2(0x1c0) == 0);
}

void film_next_picture(s32 film) {
    u32 *frame;
    s32 tries;
    tries = 0x800000;
    while ((frame = film_next_data((s32 *)film)) == 0) {
        if (--tries == 0) {
            return;
        }
    }
    FILM.packed_now = FILM.packed_now ? 0 : 1;
    DecDCTvlc((void *)frame, (void *)FILM.packed[FILM.packed_now]);
    StFreeRing(frame);
}

/* The next picture from the disc, 0 = it takes too long. */
u32 *film_next_data(s32 *film) {
    u32 *frame;
    FilmHeader *header;
    RECT area;
    s32 tries;
    tries = 0x800000;
    while (StGetNext(&frame, &header)) {
        if (--tries == 0) {
            return 0;
        }
    }
    if (header->frame >= (u32)film[3]) {
        g_film_ended = 1;
    }
    if (g_film_width != header->width || g_film_height != header->height) {
        area.x = 0;
        area.y = 0;
        area.w = film[1] ? film[6] * 3 / 2 : film[6];
        area.h = 512;
        if (film[1]) {
            ClearImage(&area, 0, 0, 0);
        } else {
            ClearImage(&area, 64, 64, 64);
        }
        g_film_width = header->width;
        g_film_height = header->height;
    }
    FILM.place[0].w = FILM.place[1].w = film[1] ? g_film_width * 3 / 2 : g_film_width;
    FILM.place[0].h = FILM.place[1].h = g_film_height;
    FILM.strip.h = g_film_height;
    return frame;
}

/* number, + 0x8000 = can be left with one button, + 0x4000 = with start. A film that has been seen before can always be left.
 * Notes that it has been seen. */
void film_show(u16 number) {
    RECT area;
    film_sound_set(0x7000);
    ResetGraph(1);
    VSync(0);
    area.x = 0;
    area.y = 0;
    area.w = 0x400;
    area.h = 0x200;
    ClearImage(&area, 0, 0, 0);
    DrawSync(0);
    ResetGraph(1);
    VSync(0);
    g_film_keys = 0;
    if (number & 0x8000) {
        g_film_keys |= 1;
    }
    if (number & 0x4000) {
        g_film_keys |= 2;
    }
    if (*(u16 *)SCORES->marks & (1 << number)) {
        g_film_keys |= 2;
    }
    number &= 0x3fff;
    if (number != 4) {
        *(u16 *)SCORES->marks |= 1 << number;
    }
    film_play((Actor *)(film_list + (number << 5)));
    film_sound_set(0);
}

void save_menu_run(SaveMenu *self) {
    ScoreFile *card, *file;
    s32 result;
    file = SHARED;
    file = (ScoreFile *)((u8 *)file + SCORES_AT);
    card = SHARED;
    card = (ScoreFile *)((u8 *)card + SCORES_AT);
    switch (self->step) {
    case 0:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x7ca, 0x30, 0x20, 0x14, 0, 0, 0);
        text_show_at(0x816, 0x30, 0xa0, 0x14, 0, 0, 1);
        text_show_at(0x82e, 0x30, 0xb4, 0x14, 0, 0, 0);
        g_film_over = 0;
        self->choice = 0;
        self->step++;
        return;
    case 1:
        if (((g_pad_pressed & 0x4000) || (g_pad_stick_pressed & 0x4000)) && (self->choice == 0)) {
            sound_play(0xaa09, 0, 0);
            self->choice = 1;
            title_area_clear(0, 0xa0, 0x180, 0x28, 0);
            text_show_at(0x816, 0x30, 0xa0, 0x14, 0, 0, 0);
            text_show_at(0x82e, 0x30, 0xb4, 0x14, 0, 0, 1);
        } else if (((g_pad_pressed & 0x1000) || (g_pad_stick_pressed & 0x1000)) && (self->choice != 0)) {
            sound_play(0xaa09, 0, 0);
            self->choice = 0;
            title_area_clear(0, 0xa0, 0x180, 0x28, 0);
            text_show_at(0x816, 0x30, 0xa0, 0x14, 0, 0, 1);
            text_show_at(0x82e, 0x30, 0xb4, 0x14, 0, 0, 0);
        }
        if (g_pad_pressed & 0xa0) {
            sound_play(0xaa05, 0, 0);
            if (self->choice == 0) {
                title_area_clear(0, 0, 0x180, 0xf0, 0);
                text_show_at(0x3a6, 0x30, 0x80, 0x14, 0, 0, 0);
                self->step = 300;
                return;
            }
            self->step = 0x64;
            return;
        }
        return;
    case 300:
        self->step = 2;
        return;
    case 2:
        switch (self->cards = card_files(0)) {
        case -1:
            self->step = 1500;
            return;
        case -3:
            self->step = 0x32;
            return;
        case -2:
            self->step = 0x640;
            return;
        default:
            title_area_clear(0, 0, 0x180, 0xf0, 0);
            if (self->cards & 2) {
                if (self->cards & 1) {
                    text_show_at(0xa54, 0x50, 0x50, 0x14, 0, 0, 0);
                } else {
                    text_show_at(0xa1e, 0x50, 0x50, 0x14, 0, 0, 0);
                }
            } else if (self->cards & 1) {
                text_show_at(0xa7c, 0x50, 0x50, 0x14, 0, 0, 0);
            } else {
                text_show_at(0xab2, 0x50, 0x50, 0x14, 0, 0, 0);
            }
            text_show_at(0x598, 0x60, 0xa0, 0x14, 0, 0, 0);
            text_show_at(0x59c, 0xe8, 0xa0, 0x14, 0, 0, 1);
            self->cards_before = (s16)self->cards;
            self->choice = 1;
            self->step++;
            return;
        }
        break;
    case 3:
    case 101:
        if (((g_pad_pressed & 0x2000) || (g_pad_stick_pressed & 0x2000)) && (self->choice == 0)) {
            sound_play(0xaa09, 0, 0);
            self->choice = 1;
            title_area_clear(0, 0xa0, 0x180, 0x14, 0);
            text_show_at(0x598, 0x60, 0xa0, 0x14, 0, 0, 0);
            text_show_at(0x59c, 0xe8, 0xa0, 0x14, 0, 0, 1);
        } else if (((g_pad_pressed & 0x8000) || (g_pad_stick_pressed & 0x8000)) && (self->choice != 0)) {
            sound_play(0xaa09, 0, 0);
            self->choice = 0;
            title_area_clear(0, 0xa0, 0x180, 0x14, 0);
            text_show_at(0x598, 0x60, 0xa0, 0x14, 0, 0, 1);
            text_show_at(0x59c, 0xe8, 0xa0, 0x14, 0, 0, 0);
        }
        if (g_pad_pressed & 0xa0) {
            sound_play(0xaa05, 0, 0);
            if (self->step == 3) {
                if (self->choice == 0) {
                    title_area_clear(0, 0, 0x180, 0xf0, 0);
                    self->step = 200;
                } else {
                    self->step = 0;
                }
            } else if (self->choice == 0) {
                g_film_over = 1;
            } else {
                self->step = 0;
            }
        }
        if (g_pad_pressed & 0x40) {
            if (self->step == 3) {
                sound_play(0xaa05, 0, 0);
                self->step = 0;
                return;
            }
            if (self->step == 0x65) {
                sound_play(0xaa05, 0, 0);
                self->step = 0;
            }
        }
        break;
    case 200:
        if (card_is_done(0, &result, 1)) {
            if (result == 3) {
                title_area_clear(0, 0, 0x180, 0xf0, 0);
                text_show_at(0xa0c, 0x30, 0x80, 0x14, 0, 0, 0);
                self->step++;
                return;
            }
            text_show_at(0x880, 0x50, 0x60, 0x14, 0, 0, 0);
            if (self->cards & 2) {
                self->step = 0x14;
                return;
            }
            self->step = 10;
            return;
        }
        break;
    case 201:
        self->step = 2;
        return;
    case 10:
        result = card_make_game();
        switch (result) {
        case 0:
            play_time_update();
            scores_update(&g_state);
            save_store(&g_state, 1);
            self->step = 0x14;
            return;
        case 2:
            self->step = 2;
            return;
        case 3:
            self->step = 2;
            return;
        case 1:
            self->step = 2;
            return;
        case 4:
            if (self->cards_before & 1) {
                self->step = 1000;
                return;
            }
            self->step = 1100;
            return;
        }
        break;
    case 20:
        result = card_write_game(SAVE);
        switch (result) {
        case 0:
            self->step++;
            return;
        case 1:
            self->step = 2000;
            return;
        }
        break;
    case 21:
        switch (card_write_done(0)) {
        case 0:
            switch (self->cards = card_files(0)) {
            case -3:
                self->step = 2000;
                return;
            case -2:
                self->step = 0x640;
                return;
            case -1:
                self->step = 1500;
                return;
            default:
                if (self->cards & 1) {
                    card->checksum = checksum(&card->checksum, 0xdc0);
                    title_area_clear(0, 0, 0x180, 0xf0, 0);
                    text_show_at(0x8a4, 0x50, 0x60, 0x14, 0, 0, 0);
                    self->step = 0x28;
                    return;
                }
                self->choice = 0;
                self->step = 0x22;
                return;
            }
            break;
        case 1:
            self->step = 2;
            return;
        }
        break;
    case 30:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x528, 0x50, 0x50, 0x14, 0, 0, 0);
        text_show_at(0x598, 0x60, 0xa0, 0x14, 0, 0, 1);
        text_show_at(0x59c, 0xe8, 0xa0, 0x14, 0, 0, 0);
        self->choice = 0;
        self->step++;
        return;
    case 32:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x568, 0x50, 0x50, 0x14, 0, 0, 0);
        text_show_at(0x598, 0x60, 0xa0, 0x14, 0, 0, 1);
        text_show_at(0x59c, 0xe8, 0xa0, 0x14, 0, 0, 0);
        self->choice = 0;
        self->step++;
        return;
    case 34:
        switch (card_make_scores()) {
        case 0:
            card->checksum = checksum(&card->checksum, 0xdc0);
            title_area_clear(0, 0, 0x180, 0xf0, 0);
            text_show_at(0x8a4, 0x50, 0x60, 0x14, 0, 0, 0);
            self->step = 0x28;
            return;
        case 2:
            self->step = 60;
            return;
        case 3:
            self->step = 0x28;
            return;
        case 1:
            self->step = 2000;
            return;
        case 4:
            if (self->cards_before & 2) {
                self->step = 1000;
                return;
            }
            card_delete_game();
            self->step = 1100;
            return;
        }
        break;
    case 40:
        switch (card_write_scores(file)) {
        case 0:
            self->step++;
            return;
        case 1:
            self->step = 2000;
            return;
        }
        break;
    case 41:
        switch (card_write_done(0)) {
        case 0:
            g_film_over = 1;
            return;
        case 1:
            self->step = 2000;
            return;
        }
        break;
    case 60:
    case 50:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x5f0, 0x50, 0x50, 0x14, 0, 0, 0);
        text_show_at(0x608, 0x50, 0x90, 0x14, 0, 0, 0);
        text_show_at(0x614, 0x50, 0xa0, 0x14, 0, 0, 1);
        self->choice = 1;
        self->step++;
        return;
    case 51:
    case 61:
        if (((g_pad_pressed & 0x4000) || (g_pad_stick_pressed & 0x4000)) && (self->choice == 0)) {
            sound_play(0xaa09, 0, 0);
            self->choice = 1;
            title_area_clear(0, 0x90, 0x180, 0x28, 0);
            text_show_at(0x608, 0x50, 0x90, 0x14, 0, 0, 0);
            text_show_at(0x614, 0x50, 0xa0, 0x14, 0, 0, 1);
        } else if (((g_pad_pressed & 0x1000) || (g_pad_stick_pressed & 0x1000)) && (self->choice != 0)) {
            sound_play(0xaa09, 0, 0);
            self->choice = 0;
            title_area_clear(0, 0x90, 0x180, 0x28, 0);
            text_show_at(0x608, 0x50, 0x90, 0x14, 0, 0, 1);
            text_show_at(0x614, 0x50, 0xa0, 0x14, 0, 0, 0);
        }
        if (g_pad_pressed & 0xa0) {
            sound_play(0xaa05, 0, 0);
            if (self->choice == 0) {
                title_area_clear(0, 0, 0x180, 0xf0, 0);
                text_show_at(0x620, 0x30, 0x50, 0x14, 0, 0, 0);
                self->step = 700;
                return;
            }
            self->step = 0;
            return;
        }
        break;
    case 700:
        if (card_is_done(0, &result, 1)) {
            if (result == 3) {
                title_area_clear(0, 0, 0x180, 0xf0, 0);
                text_show_at(0xa0c, 0x30, 0x80, 0x14, 0, 0, 0);
                self->step = 201;
                return;
            }
            self->step = 0x46;
            return;
        }
        break;
    case 70:
        switch (card_format(0)) {
        case 0:
            title_area_clear(0, 0, 0x180, 0xf0, 0);
            self->step = 201;
            return;
        case 1:
        case -1:
            self->step = 1700;
            return;
        }
        break;
    case 100:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x862, 0x50, 0x50, 0x14, 0, 0, 0);
        text_show_at(0x598, 0x60, 0xa0, 0x14, 0, 0, 0);
        text_show_at(0x59c, 0xe8, 0xa0, 0x14, 0, 0, 1);
        self->choice = 1;
        self->step++;
        return;
    case 1000:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x734, 0x50, 0x50, 0x14, 0, 0, 0);
        self->step++;
        return;
    case 1100:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x764, 0x50, 0x50, 0x14, 0, 0, 0);
        self->step++;
        return;
    case 1500:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x4f6, 0x50, 0x50, 0x14, 0, 0, 0);
        self->step++;
        return;
    case 1600:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x516, 0x50, 0x50, 0x14, 0, 0, 0);
        self->step++;
        return;
    case 1700:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x64a, 0x50, 0x50, 0x14, 0, 0, 0);
        self->step++;
        return;
    case 2000:
        title_area_clear(0, 0, 0x190, 0x200, 0);
        text_show_at(0x796, 0x50, 0x50, 0x14, 0, 0, 0);
        self->step++;
        return;
    case 1001:
    case 1101:
    case 1501:
    case 1601:
    case 1701:
    case 2001:
        if (g_pad_pressed & 0xa0) {
            self->step = 0;
            return;
        }
        break;
    }
}
