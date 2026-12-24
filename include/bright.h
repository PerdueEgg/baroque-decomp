#ifndef BRIGHT_H
#define BRIGHT_H

/* BRIGHT.BIN: the screen that adjusts the 3D depth to the player's TV. */

#include "main.h"

/* Eight bytes or less would go to the main program's small-data area; this keeps it in the overlay. */
#define DATA __declspec(data)

typedef void (*Func)(void);

/* ---- script machine ---- */

enum {
    OP_CALL,
    OP_JUMP,
    OP_JUMP_TABLE,
    OP_CALL_WAIT,
    OP_END,
    OP_ENTRY = 6    /* one destination after OP_JUMP_TABLE; never executed itself */
};

typedef struct { u32 op; void *arg; } Cmd;

/* ---- tasks: up to eight functions that run every frame ---- */

#define TASK_COUNT 8

typedef struct Task {
    void (*func)(struct Task *task);
    u16 side;       /* 0x04 */
    s16 level;      /* 0x06: brightness while fading, -256 (black) to 0 */
    u8 unused_08[0x10];
} Task;

typedef struct { u32 offset; u8 w, h; u16 pad; } ImageEntry;
typedef struct {
    u32 clut_offset;
    u16 clut_count;
    ImageEntry *images;
    u16 image_count;
} TextureSet;

/* ---- 3D models (the layout of Sega's Saturn library, kept in the PlayStation version) ---- */

typedef struct { s16 x, y, z; } Vertex;
typedef struct { s16 normal[3]; u16 pad; u8 vert[4]; } Face;
typedef struct { u16 image, unused_02; s32 unused_04, unused_08, unused_0c, unused_10; } Material;

typedef struct {
    s32 radius;
    Vertex *verts;
    s32 vert_count;
    Face *faces;
    s32 face_count;
    Material *materials;
    void *shades;
} Model;

typedef struct {
    s32 radius;
    Vertex *verts;
    s32 vert_count;
    Face *faces;
    s32 face_count;
    Material *materials;
    u32 **shades;       /* one set of corner colors per face */
    s32 unused_1c, unused_20;
} ShadedModel;

typedef struct { ShadedModel *model; Vec3 pos; } ModelPart;
typedef struct { ModelPart *parts; s32 part_count; } ModelGroup;
typedef struct { s32 unused_00; ModelGroup *group; s32 unused_08[12]; } SceneInfo;

extern u8 g_shade_list[];
extern u16 g_menu_cursor;
extern u16 g_confirm_cursor;
extern Config *g_config;
extern u32 g_depth_saved;
extern u16 g_quit;
extern u32 g_depth_max;
extern u32 g_depth_min;
extern u32 g_depth;
extern Cmd *g_script;
extern u16 g_script_yield;
extern u16 g_script_wait;
extern u16 g_test_left;
extern u16 g_test_side;
extern u16 g_repeat_timer;
extern s32 g_rand_seed;

extern Point g_quad_left[4], g_quad_bar[4], g_quad_right[4], g_quad_track[4];
extern Point g_quad_sign[4], g_quad_hundreds[4], g_quad_unit[4], g_quad_tens[4], g_quad_ones[4];
extern DATA SVec3 g_camera_rot;
extern Vec3 g_camera_pos, g_mark_pos, g_mark_scale;
extern Func g_script_ops[5];
extern FileLoad g_files[6];
extern Model g_mark_model[2];
extern TextureSet g_wall_textures;
extern SceneInfo g_wall_scene;
extern DATA ModelGroup g_wall_model;
extern ImageEntry g_wall_images[25];
extern Cmd g_main_script[];
extern Pad g_pad;
extern Task g_tasks[TASK_COUNT];

void op_end(void);
void op_call_wait(void);
void op_jump_table(void);
void op_jump(void);
void op_call(void);
void tasks_clear(void);
void fade_out_start(void);
void menu_input_start(void);
void fade_in_start(void);
void menu_draw(void);
void test_intro_draw(void);
void depth_apply(void);
void test_reset(void);
void test_input_start(void);
void test_mark_start(void);
void confirm_input_start(void);
void wall_draw_start(void);
void confirm_draw(void);
void adjust_input_start(void);
void value_draw_start(void);
void gauge_draw_start(void);
void adjust_screen_draw(void);
void bright_main(void);
void rand_init(void);
void script_init(void);
void script_run(void);
void tasks_run(void);
Task *task_add(void (*func)(Task *));
void task_remove(Task *task);
void fade_in_task(Task *task);
void fade_out_task(Task *task);
void menu_input_task(Task *task);
void test_input_task(Task *task);
void test_narrow(u32 side);
void adjust_input_task(Task *task);
void confirm_input_task(Task *task);
void test_mark_task(Task *task);
u32 rand_next(void);
void gauge_draw_task(Task *task);
void wall_draw_task(Task *task);
void value_draw_task(Task *task);

#endif
