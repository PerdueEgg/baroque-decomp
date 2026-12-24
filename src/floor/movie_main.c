#include "creature.h"

/* Where MOVIE starts for the save screen. A file of its own: a call to title_tasks_clear from here is
   compiled as one to a function from elsewhere, unlike those in movie.c. */

typedef struct Task { void (*run)(struct Task *self); s32 words[23]; } Task;
extern __declspec(data) Task title_tasks[];
extern __declspec(data) u16 title_save_menu_step;
extern __declspec(data) u16 g_shared_mode;
extern __declspec(data) u8 title_colors[];
extern s32 g_title_page;
extern u16 g_film_over;
extern s32 title_frame(void);
extern void title_tasks_clear(), title_tasks_run(), title_screen_setup(), title_fade(), colors_store(), title_area_clear(), save_menu_run();
extern void card_start(), card_stop();
extern void SetDispMask(s32 on);
u16 film_program_setup(void);

u16 film_program_setup(void) {
    g_title_page = 0;
    title_screen_setup(1);
    title_area_clear(0, 0, 400, 512, 0);
    images_forget(0x300);
    file_read(51, (void *)0x801c6800);
    file_read(208, (void *)0x801b6800);
    g_shared_mode = 0;
    title_tasks_clear();
    colors_store(title_colors, 0, 3);
    title_tasks[0].run = save_menu_run;
    title_save_menu_step = 0;
    title_tasks_run();
    SetDispMask(1);
    title_fade(0, 0x41, 0x20);
    card_start();
    while (1) {
        title_tasks_run();
        if (title_frame() == 0) {
            if (g_film_over) {
                break;
            }
        } else {
            g_film_over = 0;
            break;
        }
    }
    card_stop();
    return g_film_over;
}
