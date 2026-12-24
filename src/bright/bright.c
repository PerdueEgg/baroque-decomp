#include "bright.h"

/* The menu text, inside the loaded file 0x2f (address 0x80145ae0). */
#define TEXT(offset) ((u8 *)(0x80140000 + (offset)))

#define HIGHLIGHT 0x1000

#define DEPTH_MIN 0x17000
#define DEPTH_MAX 0xdf000
#define DEPTH_STEP 0x1000

enum { SE_OK = 0xaa05, SE_CANCEL = 0xaa06, SE_MOVE = 0xaa09 };

enum {
    PAD_CANCEL = 0x0040,
    PAD_OK = 0x08a0,        /* Circle, Square or Start */
    PAD_START = 0x0800,
    PAD_UP = 0x1000,
    PAD_RIGHT = 0x2000,
    PAD_DOWN = 0x4000,
    PAD_LEFT = 0x8000
};

/* ---- tasks ---- */

void tasks_run(void) {
    Task *task = g_tasks;
    u16 n;
    for (n = TASK_COUNT; n; n--) {
        if (task->func) {
            task->func(task);
        }
        task++;
    }
}

Task *task_add(void (*func)(Task *)) {
    Task *task = g_tasks;
    u16 n;
    for (n = TASK_COUNT; n; n--) {
        if (!task->func) {
            task->func = func;
            return task;
        }
        task++;
    }
    return 0;
}

void task_remove(Task *task) {
    task->func = 0;
}

/* ---- script commands ---- */

void op_end(void) {
    g_script_wait = 1;
    g_script_yield = 1;
    g_quit = 1;
}

/* Calls a function, then stops the script until a task clears g_script_wait. */
void op_call_wait(void) {
    Func func = (Func)g_script->arg;
    g_script++;
    func();
    g_script_wait = 1;
    g_script_yield = 1;
}

/* Jumps to the entry that a variable selects; the entries follow the command. */
void op_jump_table(void) {
    u16 *index = (u16 *)g_script->arg;
    g_script++;
    g_script += *index;
    g_script = (Cmd *)g_script->arg;
}

void op_jump(void) {
    g_script = (Cmd *)g_script->arg;
}

void op_call(void) {
    Func func = (Func)g_script->arg;
    g_script++;
    func();
}

void tasks_clear(void) {
    Task *task = g_tasks;
    u16 n;
    for (n = TASK_COUNT; n; n--) {
        task_remove(task);
        task++;
    }
}

/* ---- things the scripts call ---- */

void fade_out_start(void) {
    task_add(fade_out_task)->level = 0;
    fade_set_color(0, 0, 0);
    fade_set_layers(0x41, 0);
}

void menu_input_start(void) {
    task_add(menu_input_task);
}

void fade_in_start(void) {
    Task *task = task_add(fade_in_task);
    task->level = -0x100;
    fade_set_color(-0x100, -0x100, -0x100);
    fade_set_layers(0x41, 0);
}

void menu_draw(void) {
    u8 *help;
    u16 c0, c1, c2;
    text_clear(0, 0, 63, 63);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    help = TEXT(0x5ba2);
    switch (g_menu_cursor) {
    case 0:
        c0 = HIGHLIGHT;
        help = TEXT(0x5ba2);
        break;
    case 1:
        c1 = HIGHLIGHT;
        help = TEXT(0x5bd6);
        break;
    case 2:
        c2 = HIGHLIGHT;
        help = TEXT(0x5c0a);
        break;
    }
    text_draw(TEXT(0x5ae0), 14, 2, 0, 0);
    text_draw(TEXT(0x5af8), 17, 6, c0, 0);
    text_draw(TEXT(0x5aee), 17, 8, c1, 0);
    text_draw(TEXT(0x5b02), 17, 10, c2, 0);
    text_draw(help, 5, 14, 0, 0);
    text_flush();
    g_scroll_743c = 1;
    g_scroll_743a = 0x100;
}

void test_intro_draw(void) {
    text_clear(0, 0, 63, 63);
    text_set_font(0);
    text_draw(TEXT(0x5b06), 5, 2, 0, 0);
    text_draw(TEXT(0x5b20), 5, 4, 0, 0);
    text_draw(TEXT(0x5b3a), 5, 6, 0, 0);
    text_draw(TEXT(0x5b52), 9, 24, 0, 0);
    text_flush();
}

void depth_apply(void) {
    u32 v = g_depth / 100;
    scene_set_light(v, v, v, 0x999, 100, 0, 180);
    g_script_yield = 1;
}

void test_reset(void) {
    g_test_left = 8;
    g_depth = 0x7b000;
    g_depth_min = DEPTH_MIN;
    g_depth_max = DEPTH_MAX;
}

void test_input_start(void) {
    task_add(test_input_task);
}

void test_mark_start(void) {
    Task *task;
    g_test_side = (rand_next() >> 5) & 1;
    task = task_add(test_mark_task);
    if (g_test_side) {
        task->side = 1;
    } else {
        task->side = 0;
    }
}

void confirm_input_start(void) {
    g_confirm_cursor = 0;
    task_add(confirm_input_task);
}

void wall_draw_start(void) {
    task_add(wall_draw_task);
}

void confirm_draw(void) {
    u16 c0, c1;
    text_clear(0, 0, 63, 63);
    text_set_font(0);
    c0 = c1 = 0;
    switch (g_confirm_cursor) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw(TEXT(0x5b88), 9, 2, 0, 0);
    text_draw(TEXT(0x5b98), 18, 4, c0, 0);
    text_draw(TEXT(0x5b9c), 18, 6, c1, 0);
    text_flush();
}

void adjust_input_start(void) {
    task_add(adjust_input_task);
    g_repeat_timer = 15;
}

void value_draw_start(void) {
    task_add(value_draw_task);
}

void gauge_draw_start(void) {
    task_add(gauge_draw_task);
}

void adjust_screen_draw(void) {
    text_clear(0, 0, 63, 63);
    text_set_font(0);
    g_scroll_743c = 15;
    g_scroll_743a = 0;
    text_draw(TEXT(0x5b64), 7, 2, 0, 0);
    text_flush();
    fade_set_color(-0x100, -0x100, -0x100);
    fade_set_layers(0x41, 0);
    g_depth = g_depth_saved;
}

/* ---- the screen itself ---- */

typedef struct {
    u32 plane[4];           /* 0x00 */
    u8 unused_10[0x7c];
    u16 shown;
    u16 colors, unused_90;
    u16 big_tiles, one_word, long_numbers, pictures;
    u16 unused_9a, unused_9c, unused_9e;
    u16 columns, rows;
    u8 unused_a4[0x10];
} ScreenSetup;

void bright_main(void) {
    s32 i;
    ScreenSetup setup;

    g_config = (Config *)0x8010b800;
    frames_init();
    layers_init();
    scene_init();
    g_draw_shown = 1;
    files_load(g_files);
    image_load(0, TEXT(0x1800), 8, 0x80, 0x80);
    image_load(1, TEXT(0x3800), 8, 0x80, 0x80);
    clut_load(3, TEXT(0x5800), 1);
    image_load(2, TEXT(0x5820), 8, 8, 16);
    image_load(3, TEXT(0x5860), 8, 8, 16);
    image_load(4, TEXT(0x58a0), 8, 8, 16);
    image_load(5, TEXT(0x58e0), 8, 8, 8);
    clut_load(1, TEXT(0x5900), 1);
    image_load(10, TEXT(0x5920), 8, 8, 8);
    image_load(11, TEXT(0x5940), 8, 8, 8);
    image_load(12, TEXT(0x5960), 8, 8, 8);
    image_load(13, TEXT(0x5980), 8, 8, 8);
    image_load(14, TEXT(0x59a0), 8, 8, 8);
    image_load(15, TEXT(0x59c0), 8, 8, 8);
    image_load(16, TEXT(0x59e0), 8, 8, 8);
    image_load(17, TEXT(0x5a00), 8, 8, 8);
    image_load(18, TEXT(0x5a20), 8, 8, 8);
    image_load(19, TEXT(0x5a40), 8, 8, 8);
    image_load(20, TEXT(0x5a60), 8, 8, 8);
    image_load(21, TEXT(0x5a80), 8, 8, 8);
    image_load(22, TEXT(0x5aa0), 8, 8, 8);
    clut_load(2, TEXT(0x5ac0), 1);
    for (i = 0; i < g_wall_textures.image_count; i++) {
        image_load(i + 30, (u8 *)0x801e4800 + g_wall_images[i].offset, 8, g_wall_images[i].w, g_wall_images[i].h);
    }
    clut_load(30, (u8 *)0x801e4800 + g_wall_textures.clut_offset, g_wall_textures.clut_count);

    scene_set_center(192, 120);
    scene_set_width(-192, 191);
    scene_set_height(-120, 119);
    scene_set_plane_width(0xffff735d, 0x8ca3);
    scene_set_plane_height(-0x6000, 0x6000);
    camera_set_eye(0, 0, 0xfffecf29);
    camera_set_back(0);
    scene_set_depth(0, 0x280000);
    scene_set_fog(0x280000, 3);
    camera_look_at(0, 0xfffcd000, 0);
    camera_turn(0, 0, 0);
    view_move(0, &g_camera_rot, &g_camera_pos);

    colors_load(0, (void *)0x801ad400, 16, 1);
    layer_setup_clear(&setup);
    setup.shown = 1;
    setup.big_tiles = 0;
    setup.one_word = 1;
    setup.long_numbers = 1;
    setup.pictures = 0;
    setup.columns = 0x40;
    setup.rows = 0x20;
    for (i = 0; i < 4; i++) {
        setup.plane[i] = 0x25e40000;
    }
    layers_setup(1, &setup);
    layers_set_position(1, 0, 0);
    layers_set_priority(1, 7);
    layers_darken_off(7);
    fade_set_color(-0x100, -0x100, -0x100);
    fade_set_layers(0x41, 0);
    text_init();
    text_clear(0, 0, 63, 63);
    text_set_font(0);
    layers_set_position(1, 0, 0);
    display_on();
    rand_init();
    tasks_clear();
    script_init();
    g_menu_cursor = 0;
    g_confirm_cursor = 0;
    g_quit = 0;
    g_depth_saved = g_depth = (g_config->depth * 100 + 0x800) & ~0xfff;
    g_depth_min = DEPTH_MIN;
    g_depth_max = DEPTH_MAX;
    g_config->result = 4;
    g_frame_flag = 0;

    while (!g_quit) {
        sequences_follow(0xffff);
        pad_read(pad_get(0, 0), &g_pad);
        if (g_pad.type == 2 || g_pad.type == 0x16) {
            if (g_pad.type == 0x16) {
                g_pad.held |= (u16)(g_pad.stick_held & 0xf000);
                g_pad.pressed |= (u16)(g_pad.stick_pressed & 0xf000);
                g_pad.repeated |= (u16)(g_pad.stick_repeated & 0xf000);
            }
        } else {
            g_pad.held = g_pad.pressed = g_pad.repeated = 0;
        }
        frame_swap();
        scene_begin();
        script_run();
        tasks_run();
        scene_end();
        frame_wait();
        frame_draw();
        DrawSync(0);
        if ((g_pad.held & 0x100) && (g_pad.held & 4) && (g_pad.held & 8) && (g_pad.pressed & PAD_START)) {
            g_quit = 1;
            display_off();
            frame_wait();
            g_config->result = 2;
        }
    }
    g_frame_flag = 1;
    g_next_program = 2;
    g_config->depth = g_depth_saved / 100;
}

void rand_init(void) {
    srand(VSync(-1));
    g_rand_seed = rand();
}

void script_init(void) {
    g_script_wait = 0;
    g_script_yield = 0;
    g_script = g_main_script;
}

void script_run(void) {
    if (!g_script_wait) {
        while (!g_script_yield) {
            g_script_ops[g_script->op]();
        }
        g_script_yield = 0;
    }
}

/* ---- fading ---- */

void fade_in_task(Task *task) {
    task->level += 0x10;
    if (task->level & 0xff) {
        fade_set_color(task->level, task->level, task->level);
    } else {
        g_script_wait = 0;
        task_remove(task);
    }
}

void fade_out_task(Task *task) {
    task->level -= 0x10;
    if (task->level & 0xff) {
        fade_set_color(task->level, task->level, task->level);
    } else {
        g_script_wait = 0;
        task_remove(task);
    }
}

/* ---- input ---- */

void menu_input_task(Task *task) {
    if (g_pad.pressed & PAD_UP) {
        if (g_menu_cursor) {
            g_menu_cursor--;
        } else {
            g_menu_cursor = 2;
        }
        sound_play(SE_MOVE, 0, 0);
        menu_draw();
    } else if (g_pad.pressed & PAD_DOWN) {
        if (g_menu_cursor < 2) {
            g_menu_cursor++;
        } else {
            g_menu_cursor = 0;
        }
        sound_play(SE_MOVE, 0, 0);
        menu_draw();
    } else if (g_pad.pressed & PAD_OK) {
        task_remove(task);
        g_script_wait = 0;
        sound_play(SE_OK, 0, 0);
    } else if (g_pad.pressed & PAD_CANCEL) {
        g_menu_cursor = 2;
        task_remove(task);
        g_script_wait = 0;
        sound_play(SE_CANCEL, 0, 0);
    }
}

/* The test shows a mark at a depth and asks on which side it is; each answer halves the range. */
void test_input_task(Task *task) {
    if (g_pad.pressed & 0x20) {
        test_narrow(0);
        g_test_left--;
        if (g_test_left) {
            g_confirm_cursor = 1;
        } else {
            g_confirm_cursor = 0;
        }
        sound_play(SE_OK, 0, 0);
        task_remove(task);
        g_script_wait = 0;
    } else if (g_pad.pressed & 0x80) {
        test_narrow(1);
        g_test_left--;
        if (g_test_left) {
            g_confirm_cursor = 1;
        } else {
            g_confirm_cursor = 0;
        }
        sound_play(SE_OK, 0, 0);
        task_remove(task);
        g_script_wait = 0;
    } else if (g_pad.pressed & 0x40) {
        test_narrow(2);
        g_test_left--;
        if (g_test_left) {
            g_confirm_cursor = 1;
        } else {
            g_confirm_cursor = 0;
        }
        sound_play(SE_OK, 0, 0);
        task_remove(task);
        g_script_wait = 0;
    } else if (g_pad.pressed & PAD_START) {
        task_remove(task);
        sound_play(SE_CANCEL, 0, 0);
        g_script_wait = 0;
        g_confirm_cursor = 2;
    }
}

void test_narrow(u32 side) {
    if (g_test_side == side) {
        g_depth_max = g_depth;
    } else {
        g_depth_min = g_depth;
    }
    g_depth = g_depth_min + (g_depth_max - g_depth_min) / 2 + 20;
    g_depth &= ~0xfff;
    if (g_depth > DEPTH_MAX) {
        g_depth = DEPTH_MAX;
    }
    if (g_depth < DEPTH_MIN) {
        g_depth = DEPTH_MIN;
    }
}

void adjust_input_task(Task *task) {
    if ((g_pad.held & PAD_LEFT) && !(g_pad.held & PAD_RIGHT)) {
        if (g_repeat_timer) {
            g_repeat_timer--;
        }
    }
    if ((g_pad.repeated & PAD_LEFT) && !(g_pad.held & PAD_RIGHT)) {
        g_repeat_timer = 15;
    }
    if ((u8)!(g_pad.held & PAD_LEFT) && (g_pad.held & PAD_RIGHT)) {
        if (g_repeat_timer) {
            g_repeat_timer--;
        }
    }
    if ((g_pad.repeated & PAD_RIGHT) && !(g_pad.held & PAD_LEFT)) {
        g_repeat_timer = 15;
    }
    if ((g_pad.pressed & PAD_LEFT) || (!g_repeat_timer && (g_pad.held & PAD_LEFT))) {
        if (g_depth >= DEPTH_MIN + DEPTH_STEP) {
            g_depth -= DEPTH_STEP;
            if (g_pad.pressed & PAD_LEFT) {
                sound_play(SE_MOVE, 0, 0);
            }
        }
        if (g_depth < DEPTH_MIN) {
            g_depth = DEPTH_MIN;
        }
        depth_apply();
    }
    if ((g_pad.pressed & PAD_RIGHT) || (!g_repeat_timer && (g_pad.held & PAD_RIGHT))) {
        if (g_depth < DEPTH_MAX) {
            g_depth += DEPTH_STEP;
            if (g_pad.pressed & PAD_RIGHT) {
                sound_play(SE_MOVE, 0, 0);
            }
        }
        if (g_depth > DEPTH_MAX) {
            g_depth = DEPTH_MAX;
        }
        depth_apply();
    }
    if (g_pad.pressed & PAD_OK) {
        task_remove(task);
        sound_play(SE_OK, 0, 0);
        g_script_wait = 0;
        g_confirm_cursor = 0;
    } else if (g_pad.pressed & PAD_CANCEL) {
        task_remove(task);
        sound_play(SE_CANCEL, 0, 0);
        g_script_wait = 0;
        g_confirm_cursor = 1;
    }
}

void confirm_input_task(Task *task) {
    if (g_pad.pressed & PAD_UP) {
        if (g_confirm_cursor) {
            g_confirm_cursor--;
            sound_play(SE_MOVE, 0, 0);
        }
        confirm_draw();
    } else if (g_pad.pressed & PAD_DOWN) {
        if (g_confirm_cursor < 1) {
            g_confirm_cursor++;
            sound_play(SE_MOVE, 0, 0);
        }
        confirm_draw();
    } else if (g_pad.pressed & PAD_OK) {
        if (!g_confirm_cursor) {
            g_depth_saved = g_depth;
            g_config->result = 1;
        }
        task_remove(task);
        sound_play(SE_OK, 0, 0);
        g_script_wait = 0;
    } else if (g_pad.pressed & PAD_CANCEL) {
        g_confirm_cursor = 1;
        task_remove(task);
        sound_play(SE_CANCEL, 0, 0);
        g_script_wait = 0;
    }
}

/* ---- drawing ---- */

void test_mark_task(Task *task) {
    model_draw(0, g_mark_model, 0, &g_mark_pos, &g_mark_scale, (s16)task->side, 3, 0, 0);
}

u32 rand_next(void) {
    g_rand_seed = (u32)g_rand_seed * 0x19660d + 0x3c6ef35f;
    return g_rand_seed;
}

void gauge_draw_task(Task *task) {
    s16 x;
    draw_set_corner(0x7e, 351, 223);
    draw_set_clip(0x7e, 0, 0, 351, 223);
    draw_set_offset(0x7e, 0, 0);
    x = fixed_to_int(g_depth - 0x16000);
    g_quad_right[0].x = g_quad_left[0].x + x + 8;
    g_quad_right[1].x = g_quad_left[1].x + x + 8;
    g_quad_right[2].x = g_quad_left[2].x + x + 8;
    g_quad_right[3].x = g_quad_left[3].x + x + 8;
    g_quad_bar[1].x = g_quad_bar[0].x + x;
    g_quad_bar[2].x = g_quad_bar[3].x + x;
    quad_draw(0x7d, 0, 0x88, 1, 3, g_quad_bar, 0);
    quad_draw(0x7d, 0, 0x88, 1, 5, g_quad_track, 0);
}

void wall_draw_task(Task *task) {
    Vec3 pos;
    u16 i;
    pos.x = pos.y = pos.z = 0;
    for (i = 0; i < 6; i++) {
        model_draw_tiled(0, &g_wall_model, 0, &pos, 0, 30, 30, 0);
        pos.z += 0x80000;
    }
}

void value_draw_task(Task *task) {
    s16 n = fixed_to_int(g_depth - 0x7b000);
    if (n > 0) {
        quad_draw(0x7d, 0, 0x88, 2, 20, g_quad_sign, 0);
    } else if (n < 0) {
        quad_draw(0x7d, 0, 0x88, 2, 21, g_quad_sign, 0);
        n = -n;
    }
    quad_draw(0x7d, 0, 0x88, 2, 22, g_quad_unit, 0);
    quad_draw(0x7d, 0, 0x88, 2, (u16)(n % 10) + 10, g_quad_ones, 0);
    n /= 10;
    quad_draw(0x7d, 0, 0x88, 2, (u16)(n % 10) + 10, g_quad_tens, 0);
    n /= 10;
    quad_draw(0x7d, 0, 0x88, 2, (u16)(n % 10) + 10, g_quad_hundreds, 0);
}
