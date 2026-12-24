#include "globals.h"
#include "file.h"
#include "main_tables.h"

/* The memory card and message screens. They are run by a list of steps (g_screen_script): each step's function runs every
 * frame until it sets g_script_next; it can also leave functions behind that draw or load in the meantime. */


#define HIGHLIGHT 0x1000

extern ScriptStep *g_screen_script;            /* 0x80068f08 */
extern u16 g_screen_script_wait;               /* 0x80068f10: 0 = go on to the next step; name not certain */
extern u16 g_script_stop;
extern s16 g_screen_over;
extern u16 g_script_answer;             /* 0x80068f00 */
extern u16 g_status_small, g_common_pictures_ready, g_script_timer;
extern FileLoad *g_screen_load_list;                /* 0x80068f1c: 0xffff ends it */
extern FileLoad *g_load_list_next;           /* 0x80068f38 */
extern void (*g_load_task)(void);       /* 0x80068f34 */
extern void (*g_draw_task)(void);       /* 0x80068f30 */
extern s16 g_fade;                      /* 0x80068f14: -0x100 = black, 0 = normal */
extern __declspec(data) FileLoad g_files_menu_first[], g_files_menu[];
extern __declspec(data) u8 g_text_loading[];
extern __declspec(data) Pad g_pad;
extern __declspec(data) u16 g_region;
extern void display_on_soon(void);
extern void sound_change_region(u16 region);
extern void images_load_common(void);
extern s32 g_card;                      /* 0x80068f18: bit 0 = which slot; name not certain */
extern void *volatile g_loaded_to;               /* 0x80068f20 */
extern __declspec(data) void (*g_script_operations[])(void);   /* 0x80065108 */
extern __declspec(data) u16 g_digits_large[], g_digits_middle[], g_digits_small[];
extern void number_to_digits(u32 number, u8 *digits, s32 count);   /* 0x80023a6c */
extern void floor_prepare(void);
extern u16 g_card_step;                  /* the step of the memory card menu */
extern s16 g_card_busy, g_card_leave_wait;
extern u16 g_card_made;                  /* which file the menu has just made: 1 or 2, 0 = none */
extern s32 card_files(s32 slot);
extern s32 card_is_done(s32 mode, s32 *result, s32 a2);
extern s32 card_make_game(void);
extern s32 card_make_go_on(void);
extern s32 card_write_game(void *from);
extern s32 card_write_go_on(void *from);
extern s32 card_write_done(s32 slot);
extern s32 card_format(s32 slot);
extern void scores_file_close(void);
extern s32 card_write_scores(void *to);
extern s32 card_make_scores(void);
extern s32 card_delete_game(void);
extern s32 card_delete_go_on(void);
void load_step(void);

void load_task_last(void);
void load_task_first(void);

void script_start_step(void) {
    g_screen_script_wait = 1;
    g_script_stop = 1;
    g_screen_over = 1;
}

void script_set_draw_task(void) {
    g_draw_task = (void (*)(void))g_screen_script->arg;
    g_screen_script++;
    g_screen_script_wait = 1;
    g_script_stop = 1;
}

/* Skips as many steps as the number of the answer. */
void script_branch(void) {
    g_screen_script += g_script_answer + 1;
}

void script_jump(void) {
    g_screen_script = (ScriptStep *)g_screen_script->arg;
}

void load_list_next(void) {
    g_screen_load_list = g_load_list_next;
    g_load_task = load_task_last;
}

void load_list_end(void) {
    u8 mode[4];
    if (g_screen_load_list->id == 0xffff) {
        sound_change_region(g_region);
        mode[0] = 0x48;
        CdControlF(CdlSetmode, mode);
        g_screen_script_wait = 0;
    }
}

void load_list_title_last(void) {
    g_screen_load_list = g_files_menu;
    g_load_task = load_task_last;
}

void script_fade_in(void) {
    if (g_fade == -0x100) {
        display_on_soon();
    }
    if (g_fade < 0) {
        g_fade += 0x10;
        if (g_fade > 0) {
            g_fade = 0;
        }
        fade_set_color(g_fade, g_fade, g_fade);
    } else {
        g_screen_script_wait = 0;
    }
}

void screen_wait_show(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw(g_text_loading, 29, 16, 0, 0);
    text_flush();
}

void load_list_other(void) {
    g_screen_load_list = g_files_menu_first;
    g_load_task = load_task_last;
}

void load_list_title(void) {
    g_screen_load_list = g_files_menu;
    g_load_task = load_task_first;
}

void script_wait_for_load(void) {
    if (g_load_task == 0 || g_load_task == load_task_last) {
        g_screen_script_wait = 0;
    }
}

void screen_nothing_a(void) {
}

void screen_nothing_b(void) {
}

void script_wait_for_timer(void) {
    if (g_script_timer != 0) {
        g_script_timer--;
    } else {
        g_screen_script_wait = 0;
    }
}

void screen_nothing_c(void) {
}

void script_fade_out(void) {
    if (g_fade > -0x100) {
        g_fade -= 0x10;
        if (g_fade < -0x100) {
            g_fade = -0x100;
        }
        fade_set_color(g_fade, g_fade, g_fade);
    } else {
        g_screen_script_wait = 0;
    }
}

void screen_nothing_d(void) {
}

/* With any other type of controller nothing as pressed. */
void screen_read_pad(void) {
    pad_read(pad_get(0, 0), &g_pad);
    if (g_pad.type != 2 && g_pad.type != 0x16) {
        g_pad.repeated = 0;
        g_pad.pressed = 0;
        g_pad.held = 0;
        g_pad.stick_repeated = 0;
        g_pad.stick_pressed = 0;
        g_pad.stick_held = 0;
    }
}

void screen_run_load_task(void) {
    if (g_load_task) {
        g_load_task();
    }
}

void screen_run_draw_task(void) {
    if (g_draw_task) {
        g_draw_task();
    }
}

void screen_text_c9c(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0c9c, 21, 10, 0, 0);
    text_flush();
}

void screen_text_cd0(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0cd0, 21, 10, 0, 0);
    text_flush();
}

void screen_text_cc2(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0cc2, 21, 12, 0, 0);
    text_flush();
}

void screen_text_b68(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0b68, 21, 10, 0, 0);
    text_flush();
}

void screen_text_b78(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0b78, 21, 10, 0, 0);
    text_flush();
}

void screen_text_bae(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0bae, 21, 10, 0, 0);
    text_flush();
}

void screen_text_c3e(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0c3e, 21, 10, 0, 0);
    text_flush();
}

void screen_text_894(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0894, 21, 10, 0, 0);
    text_flush();
}

void screen_text_a2e(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0a2e, 21, 10, 0, 0);
    text_flush();
}

void screen_card_text(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    if (g_status_small != 0) {
        text_draw((u8 *)0x801c0af6, 21, 10, 0, 0);
    } else {
        text_draw((u8 *)0x801c0b1c, 21, 10, 0, 0);
    }
    text_flush();
}

void screen_text_b42(void) {
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    text_draw((u8 *)0x801c0b42, 21, 10, 0, 0);
    text_flush();
}

void load_task_last(void) {
    load_step();
    if (g_screen_load_list->id == 0xffff) {
        g_load_task = 0;
    }
}

void load_task_first(void) {
    load_step();
    if (g_screen_load_list->id == 0xffff) {
        if (g_common_pictures_ready == 0) {
            images_load_common();
            g_common_pictures_ready = 1;
        }
        g_screen_load_list = g_load_list_next;
        g_load_task = load_task_last;
    }
}

/* Questions: two answers, the chosen one highlighted. */

void screen_ask_864(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw((u8 *)0x801c0864, 25, 10, 0, 0);
    text_draw((u8 *)0x801c088c, 26, 19, c0, 0);
    text_draw((u8 *)0x801c0890, 34, 19, c1, 0);
    text_flush();
}

void screen_ask_d16(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw((u8 *)0x801c0d16, 21, 10, 0, 0);
    text_draw((u8 *)0x801c088c, 26, 19, c0, 0);
    text_draw((u8 *)0x801c0890, 34, 19, c1, 0);
    text_flush();
}

void screen_ask_830(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw((u8 *)0x801c0830, 21, 10, 0, 0);
    text_draw((u8 *)0x801c0820, 24, 21, c0, 0);
    text_draw((u8 *)0x801c082a, 24, 23, c1, 0);
    text_flush();
}

void screen_ask_c70(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw((u8 *)0x801c0c70, 21, 10, 0, 0);
    text_draw((u8 *)0x801c0c88, 21, 17, c0, 0);
    text_draw((u8 *)0x801c0c92, 21, 19, c1, 0);
    text_flush();
}

void screen_ask_a40(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw((u8 *)0x801c0a40, 23, 10, 0, 0);
    text_draw((u8 *)0x801c088c, 26, 21, c0, 0);
    text_draw((u8 *)0x801c0890, 34, 21, c1, 0);
    text_flush();
}

void screen_ask_a54(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw((u8 *)0x801c0a54, 23, 10, 0, 0);
    text_draw((u8 *)0x801c088c, 26, 21, c0, 0);
    text_draw((u8 *)0x801c0890, 34, 21, c1, 0);
    text_flush();
}

void screen_ask_abc(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw((u8 *)0x801c0abc, 21, 10, 0, 0);
    text_draw((u8 *)0x801c088c, 26, 19, c0, 0);
    text_draw((u8 *)0x801c0890, 34, 19, c1, 0);
    text_flush();
}

void screen_ask_a88(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    text_draw((u8 *)0x801c0a88, 21, 10, 0, 0);
    text_draw((u8 *)0x801c088c, 26, 21, c0, 0);
    text_draw((u8 *)0x801c0890, 34, 21, c1, 0);
    text_flush();
}

void screen_ask_card_a(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    if (g_status_small != 0) {
        if (g_card & 1) {
            text_draw((u8 *)0x801c0936, 21, 10, 0, 0);
            text_draw((u8 *)0x801c088c, 26, 22, c0, 0);
            text_draw((u8 *)0x801c0890, 34, 22, c1, 0);
        } else {
            text_draw((u8 *)0x801c08d8, 21, 10, 0, 0);
            text_draw((u8 *)0x801c088c, 26, 22, c0, 0);
            text_draw((u8 *)0x801c0890, 34, 22, c1, 0);
        }
    } else {
        if (g_card & 1) {
            text_draw((u8 *)0x801c090e, 21, 10, 0, 0);
            text_draw((u8 *)0x801c088c, 26, 22, c0, 0);
            text_draw((u8 *)0x801c0890, 34, 22, c1, 0);
        } else {
            text_draw((u8 *)0x801c08a2, 21, 10, 0, 0);
            text_draw((u8 *)0x801c088c, 26, 22, c0, 0);
            text_draw((u8 *)0x801c0890, 34, 22, c1, 0);
        }
    }
    text_flush();
}

void screen_ask_card_b(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    }
    if (g_status_small != 0) {
        if (g_card & 1) {
            text_draw((u8 *)0x801c09c6, 21, 10, 0, 0);
            text_draw((u8 *)0x801c088c, 26, 21, c0, 0);
            text_draw((u8 *)0x801c0890, 34, 21, c1, 0);
        } else {
            text_draw((u8 *)0x801c09fc, 21, 10, 0, 0);
            text_draw((u8 *)0x801c088c, 26, 21, c0, 0);
            text_draw((u8 *)0x801c0890, 34, 21, c1, 0);
        }
    } else {
        if (g_card & 1) {
            text_draw((u8 *)0x801c095e, 21, 10, 0, 0);
            text_draw((u8 *)0x801c088c, 26, 21, c0, 0);
            text_draw((u8 *)0x801c0890, 34, 21, c1, 0);
        } else {
            text_draw((u8 *)0x801c0994, 21, 10, 0, 0);
            text_draw((u8 *)0x801c088c, 26, 21, c0, 0);
            text_draw((u8 *)0x801c0890, 34, 21, c1, 0);
        }
    }
    text_flush();
}

void screen_card_choices(void) {
    u16 c0, c1, c2;
    text_clear(21, 10, 46, 25);
    text_set_font(0);
    c0 = c1 = c2 = 0;
    switch (g_script_answer) {
    case 0:
        c0 = HIGHLIGHT;
        break;
    case 1:
        c1 = HIGHLIGHT;
        break;
    case 2:
        c2 = HIGHLIGHT;
        break;
    }
    if (g_status_small != 0) {
        text_draw((u8 *)0x801c0ce2, 21, 10, 0, 0);
        text_draw((u8 *)0x801c0cf6, 26, 15, c0, 0);
        text_draw((u8 *)0x801c0cfe, 26, 17, c1, 0);
    } else {
        text_draw((u8 *)0x801c0806, 21, 10, 0, 0);
        text_draw((u8 *)0x801c0812, 26, 13, c0, 0);
        text_draw((u8 *)0x801c0818, 26, 15, c1, 0);
        text_draw((u8 *)0x801c0820, 26, 17, c2, 0);
    }
    text_flush();
}

/* The memory card menu, one step for each frame. */

#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000
#define YES (g_state.buttons[1] | g_state.buttons[0] | 0x800)
#define NO g_state.buttons[2]

/* Moves the highlight between the answers 0 to "last"; "show" draws the question again. */
#define CHOOSE(back, forth, last, show)                                                                 \
    if (((g_pad.pressed & back) || (g_pad.stick_pressed & back)) && g_script_answer > 0) {             \
        g_script_answer--;                                                                              \
        show();                                                                                         \
        sound_play(0xaa09, 0, 0);                                                                       \
        break;                                                                                          \
    }                                                                                                   \
    if (((g_pad.pressed & forth) || (g_pad.stick_pressed & forth)) && g_script_answer < last) {        \
        g_script_answer++;                                                                              \
        show();                                                                                         \
        sound_play(0xaa09, 0, 0);                                                                       \
        break;                                                                                          \
    }

void card_menu_step(void) {
    s32 result;
    switch (g_card_step) {
    case 0:
        if (g_status_small) {
            CHOOSE(PAD_UP, PAD_DOWN, 1, screen_card_choices)
            if (g_pad.pressed & YES) {
                sound_play(0xaa05, 0, 0);
                switch (g_script_answer) {
                case 0:
                    g_script_answer = 0;
                    screen_text_894();
                    g_card_step = 3000;
                    break;
                case 1:
                    g_card_step = 4000;
                    break;
                }
            }
        } else {
            CHOOSE(PAD_UP, PAD_DOWN, 2, screen_card_choices)
            if (g_pad.pressed & YES) {
                sound_play(0xaa05, 0, 0);
                switch (g_script_answer) {
                case 0:
                    screen_wait_show();
                    g_screen_script_wait = 0;
                    break;
                case 1:
                    g_script_answer = 1;
                    screen_text_894();
                    g_card_step = 3000;
                    break;
                case 2:
                    g_script_answer = 1;
                    screen_ask_830();
                    g_card_step = 1000;
                    break;
                }
            }
        }
        break;
    case 10:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_864)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                screen_text_894();
                g_card_step = 3000;
            } else {
                sound_play(0xaa06, 0, 0);
                g_script_answer = 1;
                screen_card_choices();
                g_card_step = 0;
            }
        } else if (g_pad.pressed & NO) {
            sound_play(0xaa06, 0, 0);
            g_script_answer = 1;
            screen_card_choices();
            g_card_step = 0;
        }
        break;
    case 11: /* what is in the slot? */
        switch (g_card = card_files(0)) {
        case -1:
            screen_text_b68();
            g_card_step = 2000;
            break;
        case -3:
            g_script_answer = 1;
            screen_ask_c70();
            g_card_step = 30;
            break;
        case -2:
            screen_text_b78();
            g_card_step = 2000;
            break;
        default:
            g_card_made = 0;
            if (g_status_small) {
                if (g_card & 2) {
                    g_script_answer = 0;
                    screen_ask_card_a();
                    g_card_step++;
                } else {
                    screen_ask_card_b();
                    g_card_step = 15;
                }
            } else {
                if (g_card & 4) {
                    g_script_answer = 0;
                    screen_ask_card_a();
                    g_card_step++;
                } else {
                    screen_ask_card_b();
                    g_card_step = 15;
                }
            }
            break;
        }
        break;
    case 12:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_card_a)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                screen_card_text();
                g_card_step++;
            } else {
                sound_play(0xaa06, 0, 0);
                g_script_answer = 0;
                screen_card_choices();
                g_card_step = 0;
            }
        } else if (g_pad.pressed & NO) {
            sound_play(0xaa06, 0, 0);
            g_script_answer = 0;
            screen_card_choices();
            g_card_step = 0;
        }
        break;
    case 13:
        if (card_is_done(0, &result, 1)) {
            if (result == 3) {
                screen_text_a2e();
                g_card_step = 3000;
            } else {
                screen_card_text();
                g_card_step = 21;
            }
        }
        break;
    case 15:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_card_b)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                screen_card_text();
                g_card_step++;
            } else {
                sound_play(0xaa06, 0, 0);
                g_script_answer = 0;
                screen_card_choices();
                g_card_step = 0;
            }
        } else if (g_pad.pressed & NO) {
            sound_play(0xaa06, 0, 0);
            g_script_answer = 0;
            screen_card_choices();
            g_card_step = 0;
        }
        break;
    case 16:
        if (card_is_done(0, &result, 1)) {
            if (result == 3) {
                screen_text_a2e();
                g_card_step = 3000;
            } else {
                screen_card_text();
                g_card_step = 20;
            }
        }
        break;
    case 20: /* makes the file */
        g_card_busy = 1;
        if (g_status_small) {
            result = card_make_game();
        } else {
            result = card_make_go_on();
        }
        switch (result) {
        case 0:
            if (g_status_small) {
                g_card_made = 1;
            } else {
                g_card_made = 2;
            }
            g_card_step++;
            break;
        case 2:
            g_script_answer = 0;
            screen_ask_c70();
            g_card_step = 30;
            break;
        case 3:
            screen_text_a2e();
            g_card_step = 3000;
            break;
        case 1:
            screen_text_b68();
            g_card_step = 2000;
            break;
        case 4:
            if (g_card & 1) {
                screen_text_bae();
            } else {
                screen_text_c3e();
            }
            g_card_step = 2000;
            break;
        }
        break;
    case 21: /* writes it */
        g_card_busy = 1;
        if (g_status_small) {
            result = card_write_game((void *)0x8010c7d4);
        } else {
            result = card_write_go_on((void *)0x8010c7d4);
        }
        switch (result) {
        case 0:
            g_card_step++;
            break;
        case 1:
            switch (g_card = card_files(0)) {
            case -1:
                screen_text_b68();
                g_card_step = 2000;
                break;
            case -3:
                g_script_answer = 0;
                screen_ask_c70();
                g_card_step = 30;
                break;
            case -2:
                screen_text_b78();
                g_card_step = 2000;
                break;
            default:
                screen_text_cc2();
                g_card_step = 2000;
                break;
            }
        /* a slip: there is no break here, so none of these messages is ever seen */
        case 3:
            screen_text_a2e();
            g_card_step = 3000;
            break;
        }
        break;
    case 22: /* waits for it */
        g_card_busy = 1;
        switch (card_write_done(0)) {
        case 0:
            switch (g_card = card_files(0)) {
            case -3:
                screen_ask_c70();
                g_card_step = 30;
                break;
            case -2:
                screen_text_cc2();
                g_card_step = 2000;
                break;
            case -1:
                screen_text_b68();
                g_card_step = 2000;
                break;
            default:
                if (g_card & 1) {
                    screen_text_b42();
                    g_card_step = 51;
                } else {
                    g_script_answer = 0;
                    g_card_step = 80;
                }
                break;
            }
            break;
        case 1:
            screen_text_cc2();
            g_card_step = 2000;
            break;
        }
        break;
    case 30: /* the card has to be formatted */
    case 85:
        CHOOSE(PAD_UP, PAD_DOWN, 1, screen_ask_c70)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                screen_text_c9c();
                g_card_step++;
            } else {
                sound_play(0xaa06, 0, 0);
                if (g_status_small) {
                    g_script_answer = 0;
                } else {
                    g_script_answer = 1;
                }
                screen_card_choices();
                g_card_step = 0;
            }
        } else if (g_pad.pressed & NO) {
            sound_play(0xaa06, 0, 0);
            if (g_status_small) {
                g_script_answer = 0;
            } else {
                g_script_answer = 1;
            }
            screen_card_choices();
            g_card_step = 0;
        }
        break;
    case 31:
    case 86:
        if (card_is_done(0, &result, 1)) {
            if (result == 3) {
                screen_text_a2e();
                g_card_step = 3000;
            } else {
                g_card_step++;
            }
        }
        break;
    case 32:
    case 87:
        g_card_busy = 1;
        switch (card_format(0)) {
        case 0:
            g_card_step = 3000;
            break;
        case 1:
        case -1:
            screen_text_cd0();
            g_card_step = 2000;
            break;
        }
        break;
    case 50:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_a40)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                scores_file_close();
                screen_text_b42();
                g_card_step++;
            } else {
                sound_play(0xaa06, 0, 0);
                g_script_answer = 0;
                screen_ask_abc();
                g_card_step = 60;
            }
        }
        break;
    case 51:
        switch (card_write_scores((void *)0x8010b810)) {
        case 0:
            g_card_step++;
            break;
        case 1:
            screen_text_cc2();
            g_card_step = 2000;
            break;
        }
        break;
    case 52:
        switch (card_write_done(0)) {
        case 0:
            if (g_status_small) {
                g_status_small = 0;
                g_script_answer = 0;
                screen_card_choices();
                g_card_step = 0;
            } else {
                g_card_step = 5000;
            }
            break;
        case 1:
            screen_text_cc2();
            g_card_step = 2000;
            break;
        }
        break;
    case 60:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_abc)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                if (g_status_small) {
                    g_script_answer = 0;
                    screen_wait_show();
                    g_screen_script_wait = 0;
                } else {
                    g_card_step = 5000;
                }
            } else {
                sound_play(0xaa06, 0, 0);
                g_script_answer = 1;
                screen_ask_a40();
                g_card_step = 50;
            }
        }
        break;
    case 70:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_a54)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                scores_file_close();
                g_card_step = 80;
            } else {
                sound_play(0xaa06, 0, 0);
                g_script_answer = 0;
                screen_ask_a88();
                g_card_step++;
            }
        }
        break;
    case 71:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_a88)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                if (g_status_small) {
                    g_script_answer = 0;
                    g_status_small = 0;
                    screen_card_choices();
                    g_card_step = 0;
                } else {
                    g_card_step = 5000;
                }
            } else {
                sound_play(0xaa06, 0, 0);
                g_script_answer = 1;
                screen_ask_a54();
                g_card_step = 70;
            }
        }
        break;
    case 80:
        g_card_busy = 1;
        switch (card_make_scores()) {
        case 0:
            screen_text_b42();
            g_card_step = 51;
            break;
        case 2:
            g_script_answer = 0;
            screen_ask_c70();
            g_card_step = 85;
            break;
        case 3:
            screen_text_b42();
            g_card_step = 51;
            break;
        case 1:
            screen_text_b68();
            g_card_step = 2000;
            break;
        case 4:
            if (g_card_made == 1) {
                card_delete_game();
                screen_text_c3e();
            } else if (g_card_made == 2) {
                card_delete_go_on();
                screen_text_c3e();
            } else {
                screen_text_bae();
            }
            g_card_step = 2000;
            break;
        }
        break;
    case 100:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_d16)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                g_script_answer = 0;
                screen_card_choices();
                g_card_step = 0;
            } else {
                g_script_answer = 0;
                screen_wait_show();
                g_screen_script_wait = 0;
            }
        }
        break;
    case 110:
        CHOOSE(PAD_LEFT, PAD_RIGHT, 1, screen_ask_d16)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                g_card_step = 5000;
            } else {
                g_script_answer = 0;
                screen_wait_show();
                g_screen_script_wait = 0;
            }
        }
        break;
    case 1000:
        CHOOSE(PAD_UP, PAD_DOWN, 1, screen_ask_830)
        if (g_pad.pressed & YES) {
            sound_play(0xaa05, 0, 0);
            if (g_script_answer == 0) {
                g_card_step = 5000;
            } else {
                sound_play(0xaa06, 0, 0);
                if (g_status_small) {
                    g_script_answer = 0;
                } else {
                    g_script_answer = 2;
                }
                screen_card_choices();
                g_card_step = 0;
            }
        } else if (g_pad.pressed & NO) {
            sound_play(0xaa06, 0, 0);
            if (g_status_small) {
                g_script_answer = 0;
            } else {
                g_script_answer = 2;
            }
            screen_card_choices();
            g_card_step = 0;
        }
        break;
    case 2000: /* a message has been read */
        if (g_pad.pressed & YES) {
            g_card_busy = 0;
            sound_play(0xaa05, 0, 0);
            g_script_answer = 0;
            screen_card_choices();
            g_card_step = 0;
        }
        break;
    case 2200:
        if (g_pad.pressed & YES) {
            g_card_busy = 0;
            sound_play(0xaa05, 0, 0);
            g_script_answer = 1;
            screen_ask_a54();
            g_card_step = 70;
        }
        break;
    case 3000:
        g_card_step = 11;
        break;
    case 4000:
        g_status_small = 0;
        g_script_answer = 0;
        screen_card_choices();
        g_card_step = 0;
        break;
    case 5000: /* leaves after half a second */
        g_card_leave_wait = 30;
        g_card_step++;
        break;
    case 5001:
        g_card_leave_wait--;
        if (g_card_leave_wait <= 0) {
            g_card_step++;
        }
        break;
    case 5002:
        while (g_screen_load_list->id != 0xffff) {
            g_screen_load_list++;
        }
        g_script_answer = 1;
        g_load_task = 0;
        g_screen_over = 1;
        g_screen_script_wait = 0;
        break;
    }
}

void script_call(void) {
    void (*function)(void) = (void (*)(void))g_screen_script->arg;
    g_screen_script++;
    function();
}

/* Runs steps until one of them ends the turn. */
void screen_run_script(void) {
    if (g_screen_script_wait == 0) {
        while (g_script_stop == 0) {
            g_script_operations[g_screen_script->op]();
        }
        g_script_stop = 0;
    }
}

/* Puts a block of ready-made tiles on the map. */
void tiles_draw(u16 *tiles, u16 color, s32 w, u16 h, u16 x, u16 y) {
    u16 *map = (u16 *)TILE_MAP + (x + (y << 6));
    u16 n;
    while (h--) {
        for (n = w; n; n--) {
            *map++ = (*tiles | color) + 0x400;
            tiles++;
        }
        map += 0x40 - w;
    }
}

/* Numbers in large, medium and small figures; leading zeros stay out. */
void number_draw_large(u8 number, u16 x, u16 y) {
    u8 digits[4];
    s32 shown = 0;
    u16 n;
    number_to_digits(number, digits, 2);
    for (n = 0; n < 1; n++) {
        if (digits[n] || shown) {
            shown = 1;
            tiles_draw(&g_digits_large[digits[n] * 6], HIGHLIGHT, 2, 3, x, y);
            x += 2;
        }
    }
    tiles_draw(&g_digits_large[digits[1] * 6], HIGHLIGHT, 2, 3, x, y);
}

void number_draw_medium(u8 number, u16 x, u16 y) {
    u8 digits[4];
    s32 shown = 0;
    u16 n;
    number_to_digits(number, digits, 2);
    for (n = 0; n < 1; n++) {
        if (digits[n] || shown) {
            shown = 1;
            tiles_draw(&g_digits_middle[digits[n] * 4], HIGHLIGHT, 2, 2, x, y);
            x += 2;
        }
    }
    tiles_draw(&g_digits_middle[digits[1] * 4], HIGHLIGHT, 2, 2, x, y);
}

u16 number_draw_small(s32 number, u16 x, u16 y) {
    u8 digits[8];
    u16 shown = 0;
    u16 n;
    number_to_digits(number, digits, 8);
    for (n = 0; n < 7; n++) {
        if (digits[n] || shown) {
            shown = 1;
            tiles_draw(&g_digits_small[digits[n]], HIGHLIGHT, 1, 1, x, y);
            x++;
        }
    }
    tiles_draw(&g_digits_small[digits[7]], HIGHLIGHT, 1, 1, x, y);
    x++;
    return x;
}

/* Three figures that keep their places. */
void number_draw_aligned(u16 number, u16 x, u16 y) {
    u8 digits[4];
    u16 shown = 0;
    u16 n;
    number_to_digits(number, digits, 3);
    for (n = 0; n < 2; n++) {
        if (digits[n] || shown) {
            shown = 1;
            tiles_draw(&g_digits_small[digits[n]], HIGHLIGHT, 1, 1, x, y);
        }
        x++;
    }
    tiles_draw(&g_digits_small[digits[2]], HIGHLIGHT, 1, 1, x, y);
}

void load_step(void) {
    if (g_screen_load_list->dest == LOAD_BUFFER) {
        g_loaded_to = (void *)0x80181800;
        file_read(g_screen_load_list->id, (void *)0x80181800);
        floor_prepare();
    } else if (g_screen_load_list->packed != 1) {
        g_loaded_to = g_screen_load_list->dest;
        file_read(g_screen_load_list->id, g_loaded_to);
    } else {
        g_loaded_to = LOAD_BUFFER;
        file_read_packed(g_screen_load_list->id, (s32)LOAD_BUFFER, (s32)g_screen_load_list->dest);
    }
    g_screen_load_list++;
}
