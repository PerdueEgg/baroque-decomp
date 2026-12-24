#include "globals.h"
#include "frame.h"

/* The two frames being drawn in turns, the color tables that go with them, and what is copied to video memory. */

extern __declspec(data) Frame g_frames[2];
extern __declspec(data) u16 g_cluts[][16];
extern void ClearOTag(u32 *table, s32 count);
extern void copies_nothing(void);
extern void layers_and_copies(void);
extern void SetGeomOffset(s32 x, s32 y);
extern void images_forget(s16 first);

void draw_set_corner(s32 depth, u16 x, u16 y);
/* Two pictures of 384 x 240, side by side. */
void frames_init(void) {
    RECT all;
    ResetGraph(0);
    SetDefDrawEnv(&g_frames[0].draw, 0, 0, 0x180, 0xf0);
    SetDefDrawEnv(&g_frames[1].draw, 0x180, 0, 0x180, 0xf0);
    SetDefDispEnv(&g_frames[0].display, 0x180, 0, 0x180, 0xf0);
    SetDefDispEnv(&g_frames[1].display, 0, 0, 0x180, 0xf0);
    g_frames[0].area.x = 0;
    g_frames[0].area.y = 0;
    g_frames[0].area.w = 0x180;
    g_frames[0].area.h = 0xf0;
    g_frames[1].area.x = 0x180;
    g_frames[1].area.y = 0;
    g_frames[1].area.w = 0x180;
    g_frames[1].area.h = 0xf0;
    InitGeom();
    SetGeomOffset(0xc0, 0x78);
    all.x = 0;
    all.y = 0;
    all.w = 0x400;
    all.h = 0x200;
    ClearImage(&all, 0, 0, 0);
    g_frame_index = 0;
    images_forget(0);
}

void frame_swap(void) {
    g_frame_index ^= 1;
    ClearOTag(g_frames[g_frame_index].order, ORDER_COUNT);
    g_frames[g_frame_index].used = 0;
    g_frame = &g_frames[g_frame_index];
    copies_nothing();
}

/* Shows the last frame, and starts drawing the next. */
void frame_draw(void) {
    RECT area;
    DrawSync(0);
    ResetGraph(1);
    PutDispEnv(&g_frames[g_frame_index].display);
    PutDrawEnv(&g_frames[g_frame_index].draw);
    ClearImage(&g_frames[g_frame_index].area, 0, 0, 0);
    area.x = 0;
    area.y = 0xf0;
    area.w = 0x200;
    area.h = 16;
    LoadImage(&area, g_cluts);
    DrawSync(0);
    layers_and_copies();
    DrawSync(0);
    DrawOTag(g_frames[g_frame_index].order);
}

void draw_set_clip(s32 depth, s32 x, s32 y, s32 right, u16 bottom) {
    DRAWENV env;
    DR_ENV *primitive;
    if ((u32)depth >= 16) {
        depth = 15;
    }
    env = g_frame->draw;
    primitive = (DR_ENV *)&g_frame->primitives[g_frame->used];
    env.clip.x += (s16)x;
    env.clip.y += (s16)y;
    env.clip.w = right - x;
    env.clip.h = bottom - y;
    SetDrawEnv(primitive, &env);
    AddPrim(&g_frame->order[depth + 1], primitive);
    g_frame->used++;
}

/* Moves the corner from which everything after "depth" is drawn. */
void draw_set_corner(s32 depth, u16 x, u16 y) {
    DRAWENV env;
    DR_ENV *primitive;
    if ((u32)depth >= 16) {
        depth = 15;
    }
    env = g_frame->draw;
    primitive = (DR_ENV *)&g_frame->primitives[g_frame->used];
    env.clip.x += x;
    env.clip.y += y;
    SetDrawEnv(primitive, &env);
    AddPrim(&g_frame->order[depth + 1], primitive);
    g_frame->used++;
}

void draw_set_offset(s32 depth, s16 x, s16 y) {
    DRAWENV env;
    DR_ENV *primitive;
    if ((u32)depth >= 16) {
        depth = 15;
    }
    env = g_frame->draw;
    primitive = (DR_ENV *)&g_frame->primitives[g_frame->used];
    env.offset[0] += x;
    env.offset[1] += y;
    SetDrawEnv(primitive, &env);
    AddPrim(&g_frame->order[depth + 1], primitive);
    g_frame->used++;
}

void layer_set_window(s32 layer, s32 a1, s32 a2, s32 a3, s16 a4) {
    g_layers[layer].scale_x = a1;
    g_layers[layer].scale_y = a2;
    g_layers[layer].center_x = a3;
    g_layers[layer].center_y = a4;
}

void layers_set_window(u16 layers, s32 a1, s32 a2, s32 a3, s16 a4) {
    if (layers & 1) {
        layer_set_window(0, a1, a2, a3, a4);
    }
    if (layers & 2) {
        layer_set_window(1, a1, a2, a3, a4);
    }
    if (layers & 4) {
        layer_set_window(2, a1, a2, a3, a4);
    }
    if (layers & 8) {
        layer_set_window(3, a1, a2, a3, a4);
    }
}

/* Room for a number of primitives in this frame, or 0. */
POLY_GT4 *primitives_take(s32 count) {
    if (g_frame->used + count <= 1020) {
        g_frame->used += count;
        return &g_frame->primitives[g_frame->used - count];
    }
    return 0;
}

/* The arrow for somebody on the map, turned the way they look. */
void arrow_make(POLY_F4 *arrow, Actor *actor, s16 x, s16 y, s16 kind, s16 size) {
    s16 angle = actor->angle;
    s32 front_x, front_y, middle_x, middle_y, left_x, left_y, right_x, right_y;
    angle += 0xc00;
    front_x = size * rcos(angle) * 2;
    front_y = size * rsin(angle) * 2;
    middle_x = rcos(angle) * 0;
    middle_y = rsin(angle) * 0;
    angle += 0x600;
    left_x = size * rcos(angle);
    left_y = size * rsin(angle);
    angle += 0x400;
    right_x = size * rcos(angle);
    right_y = size * rsin(angle);
    SetPolyF4(arrow);
    if (kind == 0) {
        arrow->r0 = 0;
        arrow->g0 = 0xc0;
        arrow->b0 = 0xc0;
    } else {
        arrow->r0 = 0xc0;
        arrow->g0 = 0;
        arrow->b0 = 0xc0;
    }
    SetSemiTrans(arrow, 1);
    arrow->x0 = x + (right_x >> 12);
    arrow->y0 = y + (right_y >> 12);
    arrow->x1 = x + (front_x >> 12);
    arrow->y1 = y + (front_y >> 12);
    arrow->x2 = x + (middle_x >> 12);
    arrow->y2 = y + (middle_y >> 12);
    arrow->x3 = x + (left_x >> 12);
    arrow->y3 = y + (left_y >> 12);
}
