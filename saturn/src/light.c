#include "saturn.h"
/* The light of the Saturn version, which gives it the darker, stronger picture (../../docs/saturn.md, "The light"). Numbers have 16 binary places. */

extern s32 g_depth_from_view, g_depth_near, g_depth_far, g_depth_from, g_depth_to, g_depth_factor, g_depth_ratio;
extern s32 g_light_step, g_light_table[256], g_light_base, g_light_line, g_light_square, g_light_start;
extern s32 g_light_red, g_light_green, g_light_blue;
extern s32 fixed_mul(s32 a, s32 b), fixed_div(s32 a, s32 b);
extern void second_cpu_do(void *job, s32 a, s32 b);
extern void scene_calculate_depth(), light_table_job();

/* How far from the eye things are drawn. */
void scene_set_depth(s32 near, s32 far) {
    g_depth_near = near;
    g_depth_far = far;
    g_depth_from = near - g_depth_from_view;
    g_depth_to = far - g_depth_from_view;
    g_depth_factor = fixed_div(0x1000000, far);
    g_depth_ratio = fixed_div(g_depth_from_view, g_depth_from);
    second_cpu_do(scene_calculate_depth, 0, 2);
}

/* 256 steps from near to far: 1 / (base + line * t + square * t * |t|), at the most 512. */
void light_table_build(void) {
    s32 far, t, line, square, light, step;
    u16 n;
    step = fixed_div(g_depth_to - g_depth_from, 0x1000000);
    g_light_step = fixed_div(0x10000, step);
    far = 0;
    for (n = 0; n < 256; n++) {
        t = far - g_light_start;
        square = fixed_mul(g_light_square, t);
        line = fixed_mul(g_light_line, t);
        light = fixed_div(0x10000, g_light_base + line + fixed_mul(square, square < 0 ? -square : square));
        if (light <= 0 || light > 0x2000000) {
            light = 0x2000000;
        }
        g_light_table[n] = light;
        far += step;
    }
}

void scene_set_light(s32 red, s32 green, s32 blue, s32 base, s32 line, s32 square, s32 start) {
    g_light_red = red;
    g_light_green = green;
    g_light_blue = blue;
    g_light_base = base;
    g_light_line = line;
    g_light_square = square;
    g_light_start = start;
    light_table_build();
    second_cpu_do(light_table_job, 0, 2);
}
