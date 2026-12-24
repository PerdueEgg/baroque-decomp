#include "creature.h"

/* Number 70, in the laboratory (LAB): the first of the copies of the player. They speak of him as "I / you" and ask to be cleansed. */

CREATURE(Character70, s32 pad58[2]; s32 crystal; u16 crystal_serial;)
#define my ((Character70 *)self)

extern void scene_setup(void);
extern void floor_draw_with_text(void);
extern __declspec(data) u8 clone_3_2_anim_3[];
extern __declspec(data) u8 g_clone_1_told_04;
extern __declspec(data) s16 g_chosen_id;
extern __declspec(data) struct { s16 fade; s16 change; u8 times; u8 pad[7]; } g_work;
extern __declspec(data) u8 g_list_place;
extern __declspec(data) s32 g_work_actor;
extern s32 actor_animate(Actor *actor, s32 list);
extern __declspec(data) u8 g_scene_fade;
extern __declspec(data) s16 g_shake_x;
extern __declspec(data) void (*g_task)(void);
extern u16 text_get_tile(void);
extern void world_update(void);
extern __declspec(data) Model clone_1_body;
typedef struct Page { u16 text, x, y, mode, speed, clear_x, clear_y, clear_w, clear_h; } Page;
extern Page clone_1_pages[];
extern __declspec(data) s32 *clone_1_c_scripts[];
extern __declspec(data) s32 D32_800c6ab0;
extern __declspec(data) u8 D8_800c6ab0;
extern __declspec(data) u16 g_clone_1_talks_missed;
extern __declspec(data) u8 g_researcher_state;
extern __declspec(data) u8 g_clone_1_laboratory_found;
extern __declspec(data) u8 g_clone_1_crystal;
extern __declspec(data) u8 g_work_pause;
extern __declspec(data) u8 g_use_wait;
extern u16 text_waiting(void);
extern void clone_1_scene(void);
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show(Actor *actor);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
extern void text_update(void);
Actor *clone_1_make(void);
void clone_1_crystal_watch(Actor *self);
void clone_1_crystal_float(Actor *self);
void clone_1_stand(Actor *self);
void clone_1_scene_end(void);
void clone_1_scene_flash(void);
void clone_1_scene_pages(void);

Actor *clone_1_make(void) {
    Actor *self;
    Actor *crystal;
    Actor *watch;
    g_clone_1_laboratory_found |= 1;
    if (g_clone_1_crystal == 0) {
        self = actor_add(clone_1_stand, 1, 0);
        if (self == 0) {
            return 0;
        }
        actor_find_files(self, 0x46);
        actor_reset_info(self);
        g_clone_1_talks_missed = 0;
        self->done[0] = 1;
        self->done[1] = 2;
        self->model = &clone_1_body;
        return self;
    }
    crystal = actor_add(clone_1_crystal_float, 0xf, 0);
    if (crystal) {
        item_make(crystal, 3586);
        crystal->x = -0xdc0000;
        crystal->y = -0x28000;
        crystal->z = 0xe40000;
        item_lie(crystal);
        crystal->update = (void *)clone_1_crystal_float;
        crystal->dy = 0xccc;
        watch = actor_add(clone_1_crystal_watch, 1, 0);
        if (watch) {
            watch->update = (void *)clone_1_crystal_watch;
            watch->own60 = (s32)crystal;
            (*(u16 *)((u8 *)watch + 0x64)) = (u16)crystal->serial;
        }
    }
    return 0;
}

void clone_1_crystal_watch(Actor *self) {
    if ((((Actor *)my->crystal)->serial != my->crystal_serial) && (g_task == 0)) {
        g_task = clone_1_scene;
        D32_800c6ab0 = 0;
        g_work_actor = 0;
        g_clone_1_crystal |= 2;
        actor_remove(self);
    }
}

void clone_1_crystal_float(Actor *self) {

    if (self->y >= -0x27fff) {
        self->dy -= 0x199;
    } else {
        self->dy += 0x199;
    }
    self->y += self->dy;
    item_show(self);
}

void clone_1_stand(Actor *self) {
    actor_run_script(self, clone_1_c_scripts);
}

void clone_1_scene_end(void) {
    if (g_use_wait) {
        g_use_wait--;
        return;
    }
    g_game_flags |= 0x4000;
    g_researcher_state |= 0x80;
    g_task = 0;
}

/* Light and dark in turns; then the pages, or the end. */
void clone_1_scene_flash(void) {
    g_work.fade += g_work.change;
    if (g_work.change > 0) {
        if (g_work.fade > 0x80) {
            g_work.change = -0x2f;
            g_work.times--;
            sound_play(0xaab4, 0x100, 0);
            sound_play(0xaa10, 0, 0);
        }
    } else if (g_work.fade < -0xe0) {
        g_work.change = 0x2f;
        g_work.times--;
        if (g_work.times == 0) {
            fade_set_color(-0xff, -0xff, -0xff);
            *(s32 *)&g_work = 0;
            *(u8 *)&g_work.change = 0x28;
            ((u8 *)&g_work)[3] = 0x14;
            g_task = clone_1_scene_pages;
            if (g_clone_1_crystal & 2) {
                ((u8 *)&g_work)[8] = 0x18;
                g_task = clone_1_scene_end;
            }
            return;
        }
    }
    fade_set_color((s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade);
}

/* Taken: the player looks up and is lifted out of the room. */
void clone_1_scene(void) {
    Actor *player;
    text_update();
    if (g_player.flags & 0x1000) {
        g_task = 0;
    }
    if (text_get_tile()) {
        scene_setup();
        (*(void (**)())g_work_actor)(g_work_actor);
        floor_draw_with_text();
        return;
    }
    if (g_scene_fade == 0) {
        scene_setup();
        world_update();
        if (g_work_actor) {
            actor_animate((Actor *)g_work_actor, (s32)clone_3_2_anim_3);
        }
        floor_draw_with_text();
    }
    if ((u8)g_scene_fade < 10) {
        g_scene_fade++;
        return;
    }
    scene_setup();
    player = g_actors;
    if (g_shake_x < 0x380) {
        player->turn.x += 0x40;
    } else {
        player->y -= 0x2000;
        if (player->y < -0x50000) {
            fade_set_color(0, 0, 0);
            fade_set_layers(0x8046, 0);
            *(u16 *)&g_scene_fade = 0;
            g_chosen_id = 0x2f;
            g_list_place = 2;
            g_task = clone_1_scene_flash;
            g_clone_1_told_04 |= 1;
        }
    }
    if (g_work_actor) {
        actor_animate((Actor *)g_work_actor, (s32)clone_3_2_anim_3);
    }
    floor_draw_with_text();
}

/* One page of text after the other. */
void clone_1_scene_pages(void) {
    u8 step;
    if (*(u8 *)&g_chosen_id) {
        (*(u8 *)&g_chosen_id)--;
        return;
    }
    step = D8_800c6ab0;
    text_update();
    if ((text_waiting() == 0) || (step == 0)) {
        if (step == 9) {
            if (g_work_pause-- == 0) {
                g_game_flags |= 0x4000;
                g_researcher_state |= 0x80;
                g_task = 0;
            }
        } else {
            if (clone_1_pages[step].clear_x != 0xffff) {
                text_clear(clone_1_pages[step].clear_x, clone_1_pages[step].clear_y, clone_1_pages[step].clear_w, clone_1_pages[step].clear_h);
            }
            text_start((u8 *)0x801b6800 + clone_1_pages[step].text, clone_1_pages[step].x, clone_1_pages[step].y, clone_1_pages[step].mode, 0, 0, clone_1_pages[step].speed);
            D8_800c6ab0++;
        }
    }
}

