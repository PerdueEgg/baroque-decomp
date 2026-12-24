#include "globals.h"
#include "file.h"
#include "before.h"

/* The program's outermost loop: runs the logos, the title screen or the game, whichever comes next. */

enum { NEXT_GAME = 0, NEXT_TITLE = 1 };         /* others: the logos and films */

extern u16 g_next_program;
extern u16 g_frame_time;                /* 0x80068d92: what VSync gets every frame */
extern s16 g_motor_time;                /* 0x80068e1c: frames until the motors stop */
extern s32 g_saved_stack;
extern __declspec(data) RECT g_clear_area;
extern __declspec(data) void *g_program_places[68];      /* where GAME.BIN and MOVIE.BIN, then BRIGHT.BIN and the like go */
extern void SpuInit(void);
extern void ResetCallback(void);
extern void MemCardInit(s32 a0);
extern void MemCardStart(void);
extern void MemCardStop(void);
extern s32 pad_start(void);
extern void cd_start(void);
extern void effects_clear(void);
extern void bzero(void *to, s32 size);
extern void pad_words_clear(void);
extern void sound_nothing(void);
extern void game_program(void);
extern void bright_program(void);
extern void movie_program(void);

extern void sequences_update(void);
extern void pad_update(void);
extern void motor_stop(void);
extern void motor_quiet(void);
void game_main(void);

void program_start(void) {
    game_main();
}

asm void stack_switch(u32 top) {
    sw sp, g_saved_stack
    jr ra
    addi sp, a0, 0
}

asm void stack_restore(void) {
    jr ra
    lw sp, g_saved_stack
}

void game_main(void) {
    SpuInit();
    g_next_program = 2;
    ResetCallback();
    SetDispMask(0);
    ResetGraph(0);
    MemCardInit(1);
    MemCardStart();
    pad_start();
    cd_start();
    MemCardStop();
    effects_clear();
    bzero((void *)0x8010b000, 0xf5000);
    pad_words_clear();
    g_frame_time = 0;
    while (1) {
        ResetGraph(1);
        g_clear_area.x = 0;
        g_clear_area.y = 0;
        g_clear_area.w = 0x400;
        g_clear_area.h = 0x200;
        ClearImage(&g_clear_area, 0, 0, 0);
        switch (g_next_program) {
        case 0:
            file_read(0xd1, g_program_places[0]);
            sound_nothing();
            g_frame_time = 3;
            game_program();
            g_frame_time = (u16)0;
            break;
        case 1:
            file_read(0xd1, g_program_places[0]);
            file_read(0xce, g_program_places[2]);
            sound_nothing();
            bright_program();
            break;
        default:
            file_read(0xcd, g_program_places[0]);
            sound_nothing();
            movie_program();
            break;
        }
    }
}

/* Waits for the next frame; stops the motors when their time is up. */
void frame_wait(void) {
    g_motor_time--;
    if (g_motor_time == 0) {
        motor_stop();
        motor_quiet();
        g_motor_time = -1;
    } else if (g_motor_time < -4) {
        g_motor_time = -5;
    }
    if (g_next_program == 0) {
        DrawSync(0);
        VSync(g_frame_time);
    } else {
        VSync(g_frame_time);
    }
    sequences_update();
    pad_update();
}
