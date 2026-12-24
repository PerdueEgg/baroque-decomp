#ifndef MAIN_H
#define MAIN_H

/* What the main program (SLPM_863.41) offers to the overlays. */

#include "types.h"
#include "sdk/psx.h"

typedef struct { s16 x, y; } Point;
typedef struct { s32 x, y, z; } Vec3;
typedef struct { s16 x, y, z, pad; } SVec3;

typedef struct {
    u16 held;       /* 0x00 */
    u16 pressed;    /* 0x02 */
    u16 repeated;   /* 0x04 */
    u8 x, y;        /* 0x06: the left stick, 0x80 = middle */
    u8 right_x, right_y;    /* always 0; by their place the right stick */
    u16 stick_held; /* 0x0a: the d-pad as pushed by an analog stick */
    u16 stick_pressed;
    u16 stick_repeated;
    u8 type;        /* 0x10 */
    u8 unused_11;
    u16 unused_12;
} Pad;

typedef struct {
    u16 state;
    u16 result;     /* 0x02: 1 = a new setting was accepted, 2 = reset by button combination */
    u32 place;
    s32 depth;      /* 0x08: the setting, in units of 100/4096 */
} Config;

typedef struct { u16 id, packed; void *dest; } FileLoad;

extern u16 g_frame_flag;
extern u16 g_next_program;
extern u8 g_draw_shown;
extern u16 g_scroll_743c;
extern s16 g_scroll_743a;

extern void frame_wait(void);
extern void files_load(FileLoad *list);
extern void sound_play(s32 id, s32 a1, s32 a2);
extern void sequences_follow(u16 region);
extern void text_init(void);
extern void text_clear(u16 x0, u16 y0, u16 x1, u16 y1);
extern void text_set_font(s32 font);
extern void text_flush(void);
extern u16 text_draw(u8 *text, s16 x, s16 y, s32 color, u16 flags);
extern s32 fixed_to_int(s32 value);
extern s32 pad_get(s32 port, s32 slot);
extern void pad_read(s32 kind, Pad *pad);
extern void frames_init(void);
extern void clut_load(s32 index, void *src, u16 count);
extern void image_load(u16 index, void *src, u16 depth, u16 w, u16 h);
extern void frame_swap(void);
extern void frame_draw(void);
extern void draw_set_corner(s32 depth, u16 x, u16 y);
extern void draw_set_clip(s32 depth, s32 x, s32 y, s32 right, u16 bottom);
extern void draw_set_offset(s32 depth, s16 x, s16 y);
extern void quad_draw(s32 depth, s32 a1, s32 mode, s32 clut, s32 image, Point *at, struct CVECTOR *colors);
extern void layers_init(void);
extern void layers_setup(u16 layers, void *setup);
extern void display_on(void);
extern void display_off(void);
extern void layers_set_position(u16 layers, s32 x, s32 y);
extern void colors_load(s32 a0, void *a1, s32 a2, s32 a3);
extern void layers_darken_off(u16 layers);
extern void layers_set_priority(u16 layers, s16 priority);
extern void fade_set_layers(u16 layers, s32 color);
extern void fade_set_color(s16 r, s16 g, s16 b);
extern void sound_start(s32 a0);

/* the 3D library (src/game/scene.c) */
struct DrawJob;
struct TexturedModel;
extern void scene_init(void);
extern void scene_set_center(s16 x, s16 y);
extern void scene_set_width(s16 left, s16 right);
extern void scene_set_height(s16 top, s16 bottom);
extern void scene_set_plane_width(s32 left, s32 right);
extern void scene_set_plane_height(s32 top, s32 bottom);
extern void camera_look_at(s32 x, s32 y, s32 z);
extern void camera_turn(s32 x, s32 y, s32 z);
extern void camera_set_back(s32 distance);
extern void camera_set_eye(s32 x, s32 y, s32 z);
extern void scene_set_depth(s32 from, s32 to);
extern void scene_set_fog(s32 distance, s32 parts);
extern void scene_set_light(s32 r, s32 g, s32 b, s32 near_light, s32 middle, s32 far_light, s32 width);
extern void scene_set_ambient(s32 light);
extern void view_move(struct DrawJob *view, SVec3 *turn, Vec3 *pos);
extern void scene_set_floor(s32 y);
extern void scene_nothing(s32 a0);
extern void scene_begin(void);
extern void scene_end(void);
#ifndef SCENE_MODELS            /* there it is with its real types */
extern s32 model_draw(s32 view, void *model, void *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode);
#endif

#endif
