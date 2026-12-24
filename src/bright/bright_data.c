#include "bright.h"

/* All of the overlay's data, in the order it has on the disc. */

/* ---- on-screen gauge ---- */

Point g_quad_left[4] = {{84, 176}, {91, 176}, {91, 191}, {84, 191}};
Point g_quad_bar[4] = {{92, 176}, {92, 176}, {92, 191}, {92, 191}};
Point g_quad_right[4] = {{92, 176}, {99, 176}, {99, 191}, {92, 191}};
Point g_quad_track[4] = {{189, 190}, {196, 190}, {196, 197}, {189, 197}};
Point g_quad_sign[4] = {{168, 200}, {175, 200}, {175, 207}, {168, 207}};
Point g_quad_hundreds[4] = {{176, 200}, {183, 200}, {183, 207}, {176, 207}};
Point g_quad_unit[4] = {{184, 200}, {191, 200}, {191, 207}, {184, 207}};
Point g_quad_tens[4] = {{192, 200}, {199, 200}, {199, 207}, {192, 207}};
Point g_quad_ones[4] = {{200, 200}, {207, 200}, {207, 207}, {200, 207}};

/* ---- camera and test mark ---- */

SVec3 g_camera_rot = {0, 0, 0, 0};
Vec3 g_camera_pos = {0, 0x33000, 0};
Vec3 g_mark_pos = {0, -0x40000, 0x26c000};
Vec3 g_mark_scale = {0x1000, 0x1000, 0x1000};

Func g_script_ops[5] = {op_call, op_jump, op_jump_table, op_call_wait, op_end};

/* File numbers and where they are loaded. */
FileLoad g_files[6] = {
    {0x2e, 1, (void *)0x80141800},
    {0x2f, 0, (void *)0x80145ae0},
    {0x38, 0, (void *)0x801ad400},
    {0x33, 0, (void *)0x801c6800},
    {0x40, 0, (void *)0x801e4800},
    {0xffff, 0, (void *)0x0},
};

/* ---- 3D models ---- */

/* Corner colors, one set per face shade. */
static u32 s_shade_00[4] = {0xc0c0c0, 0xc0c0c0, 0xc0c0c0, 0xc0c0c0};
static u32 s_shade_01[4] = {0x707880, 0x708090, 0x505860, 0x505860};
static u32 s_shade_02[4] = {0x708090, 0x707880, 0x505860, 0x505860};
static u32 s_shade_03[4] = {0x607080, 0x90a0b0, 0x303840, 0x303840};
static u32 s_shade_04[4] = {0x90a0b0, 0x607080, 0x303840, 0x303840};
static u32 s_shade_05[4] = {0x304050, 0x304050, 0x304050, 0x304050};
static u32 s_shade_06[4] = {0x586878, 0x586878, 0x304050, 0x304050};
static u32 s_shade_07[4] = {0x001020, 0x586878, 0x586878, 0x001020};
static u32 s_shade_08[4] = {0x586878, 0x001020, 0x001020, 0x586878};
static u32 s_shade_09[4] = {0x586878, 0x586878, 0x001020, 0x001020};
static u32 s_shade_10[4] = {0x808080, 0x808080, 0x101010, 0x101010};
static u32 s_shade_11[4] = {0x808080, 0x808080, 0x808080, 0x808080};
static u32 s_shade_12[4] = {0x000820, 0x000820, 0x202830, 0x202830};
static u32 s_shade_13[4] = {0x202830, 0x202830, 0x101820, 0x304050};
static u32 s_shade_14[4] = {0x202830, 0x202830, 0x304050, 0x101820};

static Vertex s_mark_right_verts[4] = {
    {4096, -4096, 0},
    {-4096, -4096, 0},
    {-4096, 4096, 0},
    {4096, 4096, 0},
};
static Vertex s_mark_left_verts[4] = {
    {4096, -4096, 0},
    {-4096, -4096, 0},
    {-4096, 4096, 0},
    {4096, 4096, 0},
};
static Face s_mark_faces[1] = {
    {{0, 0, -4096}, 0, {1, 0, 3, 2}},
};
static Material s_mark_materials[1] = {
    {0x1100, 0x048c, 0, 0, 0, 0},
};
Model g_mark_model[2] = {
    {0, s_mark_right_verts, 4, s_mark_faces, 1, s_mark_materials, g_shade_list},
    {0, s_mark_left_verts, 4, s_mark_faces, 1, s_mark_materials, g_shade_list},
};

extern ModelPart s_wall_parts[5];

TextureSet g_wall_textures = {0x1a108, 25, g_wall_images, 25};
SceneInfo g_wall_scene = {0, &g_wall_model};
ModelGroup g_wall_model = {s_wall_parts, 5};
ImageEntry g_wall_images[25] = {
    {0x00000, 128, 128, 0},
    {0x02000, 128, 128, 0},
    {0x04000, 128, 128, 0},
    {0x06000,  64,  64, 0},
    {0x06800, 128, 128, 0},
    {0x08800,  48,  48, 0},
    {0x08c80, 128,  64, 0},
    {0x09c80, 128,  64, 0},
    {0x0ac80,  64,  32, 0},
    {0x0b080,   8,   1, 0},
    {0x0b084,   8,   1, 0},
    {0x0b088, 128,  66, 0},
    {0x0c108, 128,  64, 0},
    {0x0d108,  64,  32, 0},
    {0x00000,   0,   0, 0},
    {0x0d508, 128,  72, 0},
    {0x0e708, 128, 128, 0},
    {0x10708, 128, 128, 0},
    {0x12708, 128,  80, 0},
    {0x13b08, 128,  32, 0},
    {0x14308, 128,  80, 0},
    {0x00000,   0,   0, 0},
    {0x15708, 128, 128, 0},
    {0x17708,  40, 128, 0},
    {0x18108, 128, 128, 0},
};

static Vertex s_floor_verts[15] = {
    {3072, 0, -4096},
    {3072, 0, 0},
    {4096, 0, 0},
    {4096, 0, -4096},
    {3072, 0, 4096},
    {4096, 0, 4096},
    {-3072, 0, 4096},
    {-3072, 0, 0},
    {-4096, 0, 0},
    {-4096, 0, 4096},
    {-3072, 0, -4096},
    {-4096, 0, -4096},
    {0, 0, 4096},
    {0, 0, 0},
    {0, 0, -4096},
};
static Vertex s_frame_verts[24] = {
    {320, 0, 960},
    {320, 0, -960},
    {960, 0, -640},
    {960, 0, 640},
    {-320, 0, 960},
    {-320, 0, -960},
    {-960, 0, 640},
    {-960, 0, -640},
    {320, 0, -4096},
    {-320, 0, -4096},
    {320, 0, 4096},
    {-320, 0, 4096},
    {960, 0, 4096},
    {960, 0, -4096},
    {-4096, 0, -640},
    {-4096, 0, 640},
    {-960, 0, 4096},
    {4096, 0, 640},
    {4096, 0, -640},
    {-960, 0, -4096},
    {4096, 0, 4096},
    {4096, 0, -4096},
    {-4096, 0, -4096},
    {-4096, 0, 4096},
};
static Vertex s_sill_verts[8] = {
    {-640, -128, 640},
    {640, -128, 640},
    {640, -128, 3200},
    {-640, -128, 3200},
    {-640, -128, -640},
    {640, -128, -640},
    {-640, -128, -3200},
    {640, -128, -3200},
};
static Vertex s_end_verts[9] = {
    {4096, -4096, 0},
    {0, -4096, 0},
    {0, -8192, 0},
    {4096, -8192, 0},
    {-4096, -4096, 0},
    {-4096, -8192, 0},
    {0, 0, 0},
    {4096, 0, 0},
    {-4096, 0, 0},
};
static u32 *s_floor_shades[8] = {s_shade_01, s_shade_02, s_shade_01, s_shade_02, s_shade_03, s_shade_04, s_shade_04, s_shade_03};
static u32 *s_frame_shades[15] = {s_shade_05, s_shade_05, s_shade_05, s_shade_05, s_shade_05, s_shade_06, s_shade_06, s_shade_07, s_shade_06, s_shade_08, s_shade_06, s_shade_09, s_shade_09, s_shade_09, s_shade_09};
static u32 *s_sill_shades[3] = {s_shade_10, s_shade_11, s_shade_10};
static u32 *s_end_shades[4] = {s_shade_12, s_shade_12, s_shade_13, s_shade_14};
static Material s_end_materials[4] = {
    {0x0520, 0x048c, 0, 0, 0, 0},
    {0x0520, 0x048c, 0, 0, 0, 0},
    {0x0500, 0x048c, 0, 0, 0, 0},
    {0x0500, 0x048c, 0, 0, 0, 0},
};
static Face s_floor_faces[8] = {
    {{0, -4096, 0}, 0, {0, 1, 2, 3}},
    {{0, -4096, 0}, 0, {1, 4, 5, 2}},
    {{0, -4096, 0}, 0, {6, 7, 8, 9}},
    {{0, -4096, 0}, 0, {7, 10, 11, 8}},
    {{0, -4096, 0}, 0, {12, 13, 7, 6}},
    {{0, -4096, 0}, 0, {13, 14, 10, 7}},
    {{0, -4096, 0}, 0, {13, 12, 4, 1}},
    {{0, -4096, 0}, 0, {14, 13, 1, 0}},
};
static Material s_floor_materials[8] = {
    {0x0500, 0x048c, 12, 12, 0, 0},
    {0x0500, 0x048c, 12, 12, 0, 0},
    {0x0500, 0x048c, 12, 12, 0, 0},
    {0x0500, 0x048c, 12, 12, 0, 0},
    {0x0500, 0x048c, 6, 6, 0, 0},
    {0x0500, 0x048c, 6, 6, 0, 0},
    {0x0500, 0x048c, 6, 6, 0, 0},
    {0x0500, 0x048c, 6, 6, 0, 0},
};
static Face s_frame_faces[15] = {
    {{0, 4096, 0}, 0, {2, 3, 0, 1}},
    {{0, 4096, 0}, 0, {1, 0, 4, 5}},
    {{0, 4096, 0}, 0, {5, 4, 6, 7}},
    {{0, 4096, 0}, 0, {8, 1, 5, 9}},
    {{0, 4096, 0}, 0, {0, 10, 11, 4}},
    {{0, 4096, 0}, 0, {10, 0, 3, 12}},
    {{0, 4096, 0}, 0, {1, 8, 13, 2}},
    {{0, 4096, 0}, 0, {14, 7, 6, 15}},
    {{0, 4096, 0}, 0, {4, 11, 16, 6}},
    {{0, 4096, 0}, 0, {2, 18, 17, 3}},
    {{0, 4096, 0}, 0, {9, 5, 7, 19}},
    {{0, 4096, 0}, 0, {12, 3, 17, 20}},
    {{0, 4096, 0}, 0, {2, 13, 21, 18}},
    {{0, 4096, 0}, 0, {19, 7, 14, 22}},
    {{0, 4096, 0}, 0, {6, 16, 23, 15}},
};
static Material s_frame_materials[15] = {
    {0x0300, 0x048c, 11, 11, 0, 0},
    {0x0300, 0x048c, 11, 11, 0, 0},
    {0x0300, 0x048c, 11, 11, 0, 0},
    {0x0300, 0x048c, 11, 11, 0, 0},
    {0x0300, 0x048c, 11, 11, 0, 0},
    {0x0300, 0x048c, 6, 6, 0, 0},
    {0x0300, 0x048c, 6, 6, 0, 0},
    {0x0300, 0x048c, 6, 6, 0, 0},
    {0x0300, 0x048c, 6, 6, 0, 0},
    {0x0300, 0x048c, 6, 6, 0, 0},
    {0x0300, 0x048c, 6, 6, 0, 0},
    {0x0300, 0x048c, 2, 2, 0, 0},
    {0x0300, 0x048c, 2, 2, 0, 0},
    {0x0300, 0x048c, 2, 2, 0, 0},
    {0x0300, 0x048c, 2, 2, 0, 0},
};
static Face s_sill_faces[3] = {
    {{0, 4096, 0}, 0, {0, 1, 2, 3}},
    {{0, 4096, 0}, 0, {4, 5, 1, 0}},
    {{0, 4096, 0}, 0, {5, 4, 6, 7}},
};
static Material s_sill_materials[3] = {
    {0x0500, 0x048c, 5, 5, 0, 0},
    {0x0500, 0x048c, 5, 5, 0, 0},
    {0x0500, 0x048c, 5, 5, 0, 0},
};
static Face s_end_faces[4] = {
    {{0, 0, -4096}, 0, {2, 3, 0, 1}},
    {{0, 0, -4096}, 0, {5, 2, 1, 4}},
    {{0, 0, -4096}, 0, {1, 0, 7, 6}},
    {{0, 0, -4096}, 0, {4, 1, 6, 8}},
};
static ShadedModel s_floor_model = {0x5a827, s_floor_verts, 15, s_floor_faces, 8, s_floor_materials, s_floor_shades, 0, 0};
static ShadedModel s_frame_model = {0x5a827, s_frame_verts, 24, s_frame_faces, 15, s_frame_materials, s_frame_shades, 0, 0};
static ShadedModel s_sill_model = {0x33078, s_sill_verts, 8, s_sill_faces, 3, s_sill_materials, s_sill_shades, 0, 0};
static ShadedModel s_end_model = {0x8f1bc, s_end_verts, 9, s_end_faces, 4, s_end_materials, s_end_shades, 0, 0};
ModelPart s_wall_parts[5] = {
    {&s_end_model, {0x40, 0, 0x400}},
    {&s_frame_model, {-0x800000, 0, 0}},
    {&s_floor_model, {0, 0, 0}},
    {&s_sill_model, {-0x800000, 0, 0}},
    {&s_end_model, {0xffc0, 0, 0xfc00}},
};

/* ---- what the screen does, as scripts ---- */

extern Cmd s_quit_script[];
extern Cmd s_adjust_script[];
extern Cmd s_test_script[];
extern Cmd s_test_round_script[];
extern Cmd s_menu_choice_script[];
extern Cmd s_restart_script[];
extern Cmd s_cancel_script[];
extern Cmd s_accept_script[];

Cmd g_main_script[] = {
    {OP_CALL, menu_draw},
    {OP_CALL_WAIT, fade_in_start},
    {OP_CALL_WAIT, menu_input_start},
    {OP_CALL_WAIT, fade_out_start},
    {OP_CALL, tasks_clear},
    {OP_JUMP_TABLE, &g_menu_cursor},
    {OP_ENTRY, s_test_script},
    {OP_ENTRY, s_adjust_script},
    {OP_ENTRY, s_quit_script},
};
Cmd s_quit_script[] = {
    {OP_END, 0},
};
Cmd s_adjust_script[] = {
    {OP_CALL, adjust_screen_draw},
    {OP_CALL, wall_draw_start},
    {OP_CALL, gauge_draw_start},
    {OP_CALL, value_draw_start},
    {OP_CALL, depth_apply},
    {OP_CALL_WAIT, fade_in_start},
    {OP_CALL_WAIT, adjust_input_start},
    {OP_JUMP_TABLE, &g_confirm_cursor},
    {OP_ENTRY, s_accept_script},
    {OP_ENTRY, s_cancel_script},
};
Cmd s_test_script[] = {
    {OP_CALL, test_reset},
    {OP_CALL, depth_apply},
    {OP_CALL, test_intro_draw},
    {OP_JUMP, s_test_round_script},
};
Cmd s_test_round_script[] = {
    {OP_CALL, test_mark_start},
    {OP_CALL_WAIT, fade_in_start},
    {OP_CALL_WAIT, test_input_start},
    {OP_CALL_WAIT, fade_out_start},
    {OP_CALL, tasks_clear},
    {OP_CALL, depth_apply},
    {OP_JUMP_TABLE, &g_confirm_cursor},
    {OP_ENTRY, s_menu_choice_script},
    {OP_ENTRY, s_test_round_script},
    {OP_ENTRY, g_main_script},
};
Cmd s_menu_choice_script[] = {
    {OP_CALL, confirm_draw},
    {OP_CALL, wall_draw_start},
    {OP_CALL_WAIT, fade_in_start},
    {OP_CALL_WAIT, confirm_input_start},
    {OP_CALL_WAIT, fade_out_start},
    {OP_CALL, tasks_clear},
    {OP_JUMP_TABLE, &g_confirm_cursor},
    {OP_ENTRY, g_main_script},
    {OP_ENTRY, s_restart_script},
};
Cmd s_restart_script[] = {
    {OP_JUMP_TABLE, &g_menu_cursor},
    {OP_ENTRY, s_test_script},
    {OP_ENTRY, s_adjust_script},
    {OP_ENTRY, s_quit_script},
};
Cmd s_cancel_script[] = {
    {OP_CALL_WAIT, fade_out_start},
    {OP_CALL, tasks_clear},
    {OP_JUMP, g_main_script},
};
Cmd s_accept_script[] = {
    {OP_CALL, tasks_clear},
    {OP_CALL, confirm_draw},
    {OP_CALL, wall_draw_start},
    {OP_CALL_WAIT, confirm_input_start},
    {OP_CALL_WAIT, fade_out_start},
    {OP_CALL, tasks_clear},
    {OP_JUMP_TABLE, &g_confirm_cursor},
    {OP_ENTRY, g_main_script},
    {OP_ENTRY, s_restart_script},
};

Pad g_pad = {0};
Task g_tasks[TASK_COUNT] = {0};
