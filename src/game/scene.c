#include "scene.h"
#include "frame.h"

/* The 3D library: where the camera stands, and which models are to be drawn this frame. */

extern s16 g_view_left, g_view_right, g_view_top, g_view_bottom;              /* the part of the screen that is drawn, from its center */
extern s16 g_center_x, g_center_y;
extern s16 g_screen_left, g_screen_right, g_screen_top, g_screen_bottom;              /* the same, from the corner of the screen */
extern s32 g_view_width, g_view_height;
extern s32 g_plane_left, g_plane_right, g_plane_width;                      /* the plane that the picture is thrown on, in the world's units */
extern s32 g_plane_top, g_plane_bottom, g_plane_height;
extern s32 g_eye_x, g_eye_y, g_eye_z, g_eye_back;              /* what the camera looks at, and how far it stands behind that */
extern s16 g_eye_turn_x, g_eye_turn_y, g_eye_turn_z;
extern s32 g_screen_x, g_screen_y, g_screen_z;                      /* where the eye is before the plane */
extern s32 g_center_z, g_width_scale, g_height_scale, g_size_scale, g_depth_range, g_fog_factor;
extern s32 g_depth_near, g_depth_far, g_near_64, g_far_64, g_far_from_screen, g_far_factor;
extern s16 g_far_parts;
extern s32 g_parts_far, g_fog_far, g_cut_once, g_cut_twice;
extern s32 g_light_r, g_light_g, g_light_b, g_light_middle;
extern s32 g_light_near, g_light_mid, g_light_far, g_light_width;
extern u16 g_job_count, g_scene_unused_d;
extern DrawJob *g_next_job, *g_first_job;
extern s32 g_order_index, g_sorted, g_scene_unused_c, g_scene_unused_b;
extern s16 g_scene_unused_a;
extern s32 g_scene_floor;
extern s32 g_camera_x, g_camera_y, g_camera_z;
extern u16 g_back_top, g_back_bottom, g_back_top_r, g_back_top_g, g_back_top_b, g_back_bottom_r, g_back_bottom_g, g_back_bottom_b;
extern s32 g_far, g_distance, g_size_scale;
extern s32 g_depth_job_count, g_depth_unk80;
extern DepthJob *g_depth_first, *g_depth_last;

extern __declspec(data) Matrix g_view_turn;             /* 0x80104d84: part of g_view */
extern __declspec(data) DrawJob g_view;                 /* 0x80104d6c */
extern __declspec(data) Matrix g_view_moved;            /* 0x80104dc8 */
extern __declspec(data) u32 *g_scene_orders[2];         /* 0x80104d64 */
extern __declspec(data) u32 g_scene_order_a[0x401], g_scene_order_b[0x401];
extern __declspec(data) DrawJob g_draw_jobs[];          /* 0x80105204 */
extern __declspec(data) s32 g_light_table[256];         /* 0x80104df4 */
extern __declspec(data) DepthJob g_depth_jobs[];        /* 0x800ff0e4 */
extern DepthNode *g_depth_node;
extern __declspec(data) DepthNode g_depth_nodes[];      /* 0x80100d8c */
extern __declspec(data) void *g_depth_order[0x401];     /* 0x80103d5c */
extern __declspec(data) s16 g_fade_colors[][3];
typedef struct { u8 next[3], len; u32 code; } FadeMode;
typedef struct { u8 next[3], len; u8 r, g, b, code; s16 x, y, w, h; } FadeTile;
extern __declspec(data) struct { FadeMode mode; FadeTile tile; } g_fade_over;       /* 0x801000d4 */

extern s32 int_to_fixed(s32 value);
extern void CompMatrixLV(Matrix *a, Matrix *b, Matrix *out);
extern void TransposeMatrix(Matrix *from, Matrix *to);
extern void ClearOTagR(u32 *order, s32 count);
extern void SetGeomScreen(s32 h);
extern void SetFarColor(s32 x, s32 y, s32 z);
extern POLY_GT4 *primitives_take(s32 count);
extern void depth_jobs_place(void);

extern __declspec(data) s32 g_scratch_0, g_scratch_1, g_scratch_2;     /* the fast memory in the processor */
void light_table_build(void);

#define DEPTH_COUNT 0x401

void depth_order_clear(void) {
    s32 n;
    for (n = 0; n < DEPTH_COUNT; n++) {
        g_depth_order[n] = 0;
    }
    g_depth_node = g_depth_nodes;
    g_depth_unk80 = 0;
    g_depth_first = 0;
    g_depth_job_count = 0;
}

/* Puts a primitive into the list that is sorted by depth, farthest first. */
void depth_job_add(s16 depth, void *primitive, s16 a2) {
    DepthJob **place;
    long own;
    DepthJob *job = &g_depth_jobs[g_depth_job_count];
    s32 other, from;
    DepthJob *next;
    g_depth_job_count++;
    job->depth = depth;
    job->unused_06 = a2;
    job->primitive = primitive;
    job->same = 0;
    place = &g_depth_first;
    from = job->depth;
    while (1) {
        own = from;
        if ((next = *place)) {
            other = next->depth;
        }
        while (1) {
            if (own < 0) {
                own = -from;
            }
            break;
        }
        if (other < 0) {
            other = -other;
        }
        if (next == 0 || own >= other) {
            job->next = next;
            *place = job;
            g_depth_last = job;
            break;
        }
        place = &next->next;
    }
}

/* One more primitive that belongs to the last one. */
void depth_job_append(s16 depth, void *primitive, s16 a2) {
    DepthJob *job = &g_depth_jobs[g_depth_job_count];
    g_depth_job_count++;
    job->depth = depth;
    job->unused_06 = a2;
    job->primitive = primitive;
    job->same = 0;
    g_depth_last->same = job;
    g_depth_last = job;
}

/* Everything to its first value. */
void scene_init(void) {
    matrix_scale(409, 512, 512, &g_view_turn);
    g_view.is_frame = 0;
    g_view.model = 0;
    scene_set_center(192, 120);
    scene_set_width(-192, 192);
    scene_set_height(-120, 120);
    scene_set_plane_width(-0xc0000, 0xbf000);
    scene_set_plane_height(-0x78000, 0x77000);
    camera_look_at(0, 0, 0);
    camera_turn(0, 0, 0);
    camera_set_back(0);
    camera_set_eye(0, 0, -0x11520c);
    scene_set_depth(0, 0x7fff000);
    scene_set_fog(0x7fff000, 0x7fff);
    scene_set_light(0x1000, 0x1000, 0x1000, 0x1000, 1, 0, 255);
    scene_set_ambient(0x1000);
    g_scroll_743a = 256;
    g_scroll_743c = 1;
    SetGeomScreen(384);
    SetFarColor(0, 0, 0);
    g_back_top = 160;
    g_back_bottom = 240;
    g_back_bottom_r = g_back_bottom_g = g_back_bottom_b = g_back_top_r = g_back_top_g = g_back_top_b = 0;
    g_scene_floor = 0xfffc0000;
    g_scene_unused_a = 0;
}

void scene_set_center(s16 x, s16 y) {
    g_center_x = x;
    g_screen_left = g_view_left + g_center_x;
    g_screen_right = g_view_right + g_center_x;
    g_center_y = y;
    g_screen_top = g_view_top + g_center_y;
    g_screen_bottom = g_view_bottom + g_center_y;
}

void scene_set_width(s16 left, s16 right) {
    if (left < right) {
        g_view_left = left;
        g_view_right = right;
        g_screen_left = g_center_x + left;
        g_screen_right = g_center_x + right;
        g_view_width = fixed_div(int_to_fixed(right - left + 1), 0x2000);
    }
}

void scene_set_height(s16 top, s16 bottom) {
    if (top < bottom) {
        g_view_top = top;
        g_view_bottom = bottom;
        g_screen_top = g_center_y + top;
        g_screen_bottom = g_center_y + bottom;
        g_view_height = fixed_div(int_to_fixed(bottom - top + 1), 0x2000);
    }
}

void scene_set_plane_width(s32 left, s32 right) {
    if (left < right) {
        g_plane_left = left;
        g_plane_right = right;
        g_plane_width = fixed_div(right - left, 0x2000);
    }
}

void scene_set_plane_height(s32 top, s32 bottom) {
    if (top < bottom) {
        g_plane_top = top;
        g_plane_bottom = bottom;
        g_plane_height = fixed_div(bottom - top, 0x2000);
    }
}

void camera_look_at(s32 x, s32 y, s32 z) {
    g_eye_x = x;
    g_eye_y = y;
    g_eye_z = z;
}

void camera_turn(s32 x, s32 y, s32 z) {
    g_eye_turn_x = x;
    g_eye_turn_y = y;
    g_eye_turn_z = z;
}

void camera_set_back(s32 distance) {
    g_eye_back = distance;
}

void camera_set_eye(s32 x, s32 y, s32 z) {
    g_screen_x = x;
    g_screen_y = y;
    g_screen_z = z;
    g_center_z = z << 6;
    g_width_scale = fixed_div(g_view_width, g_plane_width);
    g_height_scale = fixed_div(g_view_height, g_plane_height);
    g_size_scale = fixed_div(-z, g_plane_width);
    g_fog_factor = fixed_div(g_screen_z, g_depth_range);
}

void scene_set_depth(s32 from, s32 to) {
    g_depth_near = from;
    g_depth_far = to;
    g_depth_range = from - g_screen_z;
    g_far_from_screen = to - g_screen_z;
    g_far_factor = fixed_div(0x100000, to);
    g_fog_factor = fixed_div(g_screen_z, g_depth_range);
    g_near_64 = (g_depth_near - g_screen_z) >> 6;
    g_far_64 = (g_depth_far - g_screen_z) >> 6;
}

/* From this distance on models get simpler; parts = how many of their parts are left. */
void scene_set_fog(s32 distance, s32 parts) {
    g_far_parts = parts;
    g_fog_far = distance - g_screen_z;
    g_cut_twice = 0x80000;
    g_cut_once = 0x100000;
    g_parts_far = g_fog_far;
}

void scene_set_light(s32 r, s32 g, s32 b, s32 near_light, s32 middle, s32 far_light, s32 width) {
    g_scratch_0 = g_light_r = r;
    g_scratch_1 = g_light_g = g;
    g_light_near = 0x1000 - near_light;
    g_scratch_2 = g_light_b = b;
    g_light_mid = middle;
    g_light_far = 0x1000 - far_light;
    g_light_width = width;
    light_table_build();
}

void scene_set_ambient(s32 light) {
    g_light_middle = light;
}

/* A second view, moved and turned against the first one. */
void view_move(DrawJob *view, SVec3 *turn, Vec3 *pos) {
    Matrix m;
    if (view == 0) {
        view = &g_view;
    }
    matrix_rotation(turn->x, turn->y, turn->z, &m);
    m.t[0] = pos->x;
    m.t[1] = pos->y;
    m.t[2] = pos->z;
    CompMatrixLV(&view->m, &m, &g_view_moved);
    g_view_moved.t[0] >>= 6;
    g_view_moved.t[1] >>= 6;
    g_view_moved.t[2] >>= 6;
}

void scene_set_floor(s32 y) {
    g_scene_floor = y;
}

void scene_nothing(s32 a0) {
}

/* The sky behind everything: a band from one color to another. */
void scene_set_back(s32 top, s32 bottom, s32 r, s32 g, u16 b, u16 r2, u16 g2, u16 b2) {
    g_back_top = top;
    g_back_bottom = bottom;
    g_back_top_r = r;
    g_back_top_g = g;
    g_back_top_b = b;
    g_back_bottom_r = r2;
    g_back_bottom_g = g2;
    g_back_bottom_b = b2;
}

/* A new picture begins. */
void scene_begin(void) {
    VECTOR at;
    POLY_G4 *back;
    g_next_job = g_first_job = g_draw_jobs;
    g_scene_unused_d = g_job_count = 0;
    matrix_rotation(g_eye_turn_x, g_eye_turn_y, g_eye_turn_z, &g_view.m);
    at.vx = at.vy = 0;
    at.vz = -(g_eye_back + g_screen_z);
    vector_rotate(&at, &g_view.m, &at);
    g_camera_x = g_eye_x - at.vx;
    g_camera_y = g_eye_y - at.vy;
    g_camera_z = g_eye_z - at.vz;
    vector_normalize(&at, &g_camera_direction);
    TransposeMatrix(&g_view.m, &g_view.m);
    at.vx = -g_eye_x;
    at.vy = -g_eye_y;
    at.vz = -g_eye_z;
    vector_rotate(&at, &g_view.m, (VECTOR *)g_view.m.t);
    g_view.m.t[2] -= g_eye_back + g_screen_z;
    scene_order_next();
    if ((back = (POLY_G4 *)primitives_take(1)) != 0) {
        setlen(back, 8);
        back->code = 0x38;
        back->x0 = back->x2 = 0;
        back->x1 = back->x3 = 384;
        back->y0 = back->y1 = g_back_top;
        back->y2 = back->y3 = g_back_bottom;
        back->r1 = back->r0 = g_back_top_r;
        back->g1 = back->g0 = g_back_top_g;
        back->b1 = back->b0 = g_back_top_b;
        back->r3 = back->r2 = g_back_bottom_r;
        back->g3 = back->g2 = g_back_bottom_g;
        back->b3 = back->b2 = g_back_bottom_b;
        AddPrim(g_scene_orders[g_order_index] + 0x400, back);
    }
    g_scene_unused_b = g_scene_unused_c = g_sorted = 0;
    depth_order_clear();
}

void scene_order_next(void) {
    g_order_index++;
    g_order_index &= 1;
    g_scene_orders[0] = g_scene_order_a;
    g_scene_orders[1] = g_scene_order_b;
    ClearOTagR(g_scene_orders[g_order_index], DEPTH_COUNT);
}

/* The picture is finished: the fade over it, and into the frame's own list with it. */
void scene_end(void) {
    s32 which;
    if (*(s16 *)&g_scroll_743a < 256) {
        g_fade_over.tile.len = 3;
        g_fade_over.tile.code = 0x60;
        g_fade_over.tile.x = g_fade_over.tile.y = 0;
        g_fade_over.tile.w = 384;
        g_fade_over.tile.h = 240;
        g_fade_over.tile.code |= 2;
        if (g_scroll_743a & 0x10) {
            which = (u16)(g_scroll_743a ^ 0x10);
            g_fade_over.tile.r = 255 - g_fade_colors[which][0] * 2;
            g_fade_over.tile.g = 255 - g_fade_colors[which][1] * 2;
            g_fade_over.tile.b = 255 - g_fade_colors[which][2] * 2;
            g_fade_over.mode.len = 1;
            g_fade_over.mode.code = 0xe1000040;
        } else {
            g_fade_over.tile.r = g_fade_colors[g_scroll_743a][0] * 2 - 255;
            g_fade_over.tile.g = g_fade_colors[g_scroll_743a][1] * 2 - 255;
            g_fade_over.tile.b = g_fade_colors[g_scroll_743a][2] * 2 - 255;
            g_fade_over.mode.len = 1;
            g_fade_over.mode.code = 0xe1000020;
        }
        AddPrim(&g_frame->order[*(s16 *)&g_scroll_743c], &g_fade_over.tile);
        AddPrim(&g_frame->order[*(s16 *)&g_scroll_743c], &g_fade_over.mode);
    }
    if (g_sorted == 0) {
        depth_jobs_place();
        g_sorted = 1;
    }
    scene_order_link();
}

void scene_order_link(void) {
    g_scene_orders[0] = g_scene_order_a;
    g_scene_orders[1] = g_scene_order_b;
    setaddr(g_scene_orders[g_order_index], getaddr(&g_frame->order[1]));
    setaddr(&g_frame->order[1], g_scene_orders[g_order_index] + 0x400);
}

/* How much light is left at each distance: two parts of parabolas. */
void light_table_build(void) {
    u16 n;
    s32 first, second, light;
    g_light_far -= g_light_near;
    first = g_light_mid * g_light_mid >> 4;
    second = g_light_width * g_light_width >> 4;
    first = (g_light_near << 12) / first;
    second = (g_light_far << 12) / second;
    for (n = 0; n < 256; n++) {
        if (n <= g_light_mid) {
            light = first * (n * n >> 4) >> 12;
        } else {
            light = g_light_near + (second * (n * n >> 4) >> 12);
        }
        if (light > 0x1000) {
            light = 0x1000;
        }
        g_light_table[n] = light;
    }
}
