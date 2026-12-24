#include "globals.h"
#include "story.h"
#include "file.h"

/* The game itself: from floor to floor, until the player leaves or dies for good. */

typedef struct { s32 pictures, cluts; u16 kind; } EnemyFiles;           /* where the pictures of an enemy have been put */

/* what the programs leave for each other (see save.c) */
typedef struct { u16 state, mode; s32 place; u8 unused_08[0x11e0]; s32 light; } Shared;

extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) Pad g_pad;
extern __declspec(data) void *g_task;
extern __declspec(data) EnemyFiles g_enemy_files[8];
extern __declspec(data) u16 g_player_status_time[7];
extern __declspec(data) s16 g_player_attack, g_player_defence;
extern __declspec(data) s16 g_hp, g_vt;
extern __declspec(data) u16 g_base_hp, g_base_vt, g_base_attack, g_base_defence;
extern __declspec(data) u8 g_clone_1_laboratory_found, g_absolute_god_shot, g_eliza_state, g_little_crystal_taken, g_alice_state;
extern __declspec(data) u8 g_little_speech, g_collector_floor_100;
extern __declspec(data) s32 g_parasite_powers[8];
extern __declspec(data) u8 g_brand;
extern __declspec(data) u16 g_no_hunger, g_no_tiring, g_overcharged, g_ears_time;
extern __declspec(data) s32 g_have_spoken, g_talk_started;
extern __declspec(data) s16 g_shake_angle;
extern __declspec(data) u16 g_gauge_colors[5];
extern __declspec(data) u8 g_map_gauges[], g_map_text[], g_room_map[];
extern __declspec(data) RECT g_map_area;
extern __declspec(data) DR_MODE g_map_mode_first, g_map_mode_last, g_map_mode_before;
extern __declspec(data) Matrix g_view_turn;
extern __declspec(data) u16 g_first_values[24];             /* the values the player starts with */
extern u16 g_floor_music[];                                /* the music of each floor */
extern u32 g_enemy_picture_sizes[];
extern u8 column[];
extern Actor *g_shaker;
extern s16 g_frames_to_check;
extern Actor *g_way_out_light;
extern u16 g_shield_time;
extern s16 g_recovery_part, g_vt_part, g_hunger_part;
extern u16 g_quake_time;
extern s32 g_heard;
extern s16 g_card_after_game, g_chest_place, g_bag_place;
extern s32 g_script;
extern s8 g_script_wait;
extern u16 g_frame_count;
extern u16 g_map_kind;
extern s16 g_mark_z, g_mark_x;
extern u16 g_map_page_x, g_map_page_y, g_map_u, g_map_v, g_map_tile;
extern u8 *g_map_squares;
extern u16 *g_tiles;                                    /* 0x80068e64 */
extern Shared *g_shared;                                /* 0x80068e80 */
extern u16 g_music_how, g_music;                        /* 0x80068e84, 86 */
extern u16 g_outcome;                                   /* 0x80068e88: what stage_leave has said */
extern u16 g_card_state;                                /* 0x80068e90 */
extern FileLoad *g_load_list_next;
extern u16 g_sound_wanted;

extern void display_off(void);
extern void layers_hide(u16 layers);
extern void clut_fades_clear(void);
extern void clut_fades_update(void);
extern void carried_clear(void);
extern Camera *player_create(void);
extern void shake_update(Actor *self);
extern void fade_in_start(void);
extern void rooms_use(void *a0);
extern void sound_set_rooms(s32 *a0, s32 a1);
extern void scene_set_floor(s32 a0);
extern void scene_nothing(s32 a0);
extern void scene_set_back(s32 top, s32 bottom, s32 r, s32 g, u16 b, u16 r2, u16 g2, u16 b2);
extern void floor_make(u16 map);
extern void rooms_clear(void);
extern void room_place(Room *room, u16 x, u16 y);
extern void light_place(void);
extern void spawn_first(void);
extern void spawn_enemies(void);
extern void spawn_items(void);
extern void spawn_start(void);
extern void item_show(Actor *item);
extern void item_make(void *place, u16 id);
extern void item_lie(Actor *actor);
extern void shelf_lay_out(void);
extern s32 actor_send_to_room(Actor *actor, u16 room);
extern void training_1_place_things(void);
extern void training_2_place_things(void);
extern void training_3_place_things(void);
extern void status_change_light(void);
extern void shield_start(Actor *actor);
extern void layers_reset(void);
extern void copies_clear(void);
extern void layers_setup_s32(s32 layers, LayerSetup *setup);
extern void layers_nothing_b(s32 a0, s32 a1);
extern void layers_nothing_a(u16 layers, s32 a1, s32 a2);
extern void layers_set_position_s32(s32 a0, s32 a1, s32 a2);
extern void fade_clear_layers(u16 layers);
extern void gauge_draw_all(void);
extern u16 layer_find_tile(s32 layer, u32 tile, u16 *x, u16 *y, u16 *u, u16 *v);
extern void draw_nothing(s32 a0, s32 a1, s32 a2, s32 right, s32 bottom);
extern void pad_update_sticks(void);
extern void frame_swap(void);
extern void frame_draw(void);
extern void draw_set_corner_s32(s32 a0, s32 a1, s32 a2);
extern void draw_set_clip_s32(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void draw_set_offset_s32(s32 a0, s32 a1, s32 a2);
extern void world_update(void);
extern void text_update(void);
extern void text_init(void);
extern void floor_draw(Vec3 *pos, SVec3 *angle);
extern void scene_end(void);
extern void script_run(void);
extern void frame_end(void);
extern void frame_end_2(void);
extern void cd_volume_low(void);
extern void cd_volume_normal(void);
extern void cd_music_stop(void);
extern void bars_draw_picture(void);
extern void map_draw(void);
extern void motor_quiet(void);
extern void motor_stop(void);
extern void frames_init(void);
extern void layers_init(void);
extern void sound_set_stereo(void);
extern void random_start(void);
extern FileLoad *floor_choose(void);
extern u16 status_screen(void);
extern void interrupts_off(void);
extern void interrupts_on(void);
extern void stack_switch(u32 top);
extern void stack_restore(void);
extern void sound_end(void);
extern void play_time_update(void);
extern s32 scores_update(GameState *game);
extern void records_clear(GameState *game);
extern s32 save_store(GameState *game, s32 a1);
extern s32 save_load(GameState *game);
extern void bzero(void *at, s32 size);
extern void bag_clear(void);
extern u16 player_values_update(void);
void stage_layers(void);

/* Puts the player on a floor that has been loaded, and fills it. */
void stage_start(void) {
    void (*start)(void);
    u16 *plan;                  /* a map and its chance, in turns; the chances add up to 16 */
    u16 map;
    Actor *item;
    SmallEffect *effect;
    u16 n;
    display_off();
    layers_hide(0xf);
    clut_fades_clear();
    carried_clear();
    actors_clear();
    big_effects_clear();
    hit_effects_clear();
    small_effects_clear();
    g_camera = player_create();
    if (g_player_status_time[0]) {
        g_player.flags |= PARALYSED;
    }
    if (g_player_status_time[1]) {
        g_player.flags |= CONFUSED;
    }
    if (g_player_status_time[2]) {
        g_player.flags |= POISONED;
    }
    if (g_player_status_time[3]) {
        g_player.flags |= IN_DARKNESS;
    }
    if (g_player_status_time[4]) {
        g_player.flags |= IN_LUST;
    }
    if (g_player_status_time[5]) {
        g_player.flags |= EXHAUSTED;
    }
    if (g_player_attack < g_base_attack || g_player_defence < g_base_defence) {
        g_player.flags |= STOMACH_ACHE;
    }
    g_shaker = actor_add(shake_update, 0x41, 0);
    heal(g_actors, 0);
    stage_layers();
    g_task = (void *)fade_in_start;
    rooms_use((void *)g_floor->rooms);
    sound_set_rooms((void *)g_floor->rooms, (s32)g_room_map);
    start = g_floor->start;
    scene_set_floor(0xfffc0000);
    scene_nothing(0);
    scene_set_back(0xf1, 0xf2, 0, 0, 0, 0, 0, 0);
    if (start) {
        start();
    }
    g_way_out_light = 0;
    switch (g_region & 0xff00) {
    case 0x000:
        floor_make(1);
        if (g_game_flags & 0x40000000) {
            g_game_flags &= ~0x40000000;
            g_shake_angle = 0xc00;
            g_player.x = 0xffa00000;
            g_player.z = 0x840000;
        } else {
            g_shake_angle = 0;
            g_player.x = 0xff980000;
            g_player.z = 0x300000;
        }
        spawn_enemies();
        spawn_start();
        item = actor_add(item_show, 15, 0);
        if (item) {
            item_make(item, 0xb01);
            item_lie(item);
            item->own6c = 0;
            item->x = -0x768000;
            item->y = 0;
            item->z = 0xc00000;
        }
        shelf_lay_out();
        effect = small_effect_add(column);
        effect->x = -0x100000;
        effect->z = 0xcc0000;
        if (g_clone_1_laboratory_found == 0 && !(g_progress.flags & STORY_END_4)) {
            effect = small_effect_add(column);
            effect->x = -0x700000;
            effect->z = -0x40000;
        }
        break;
    case 0x100:
        if (g_progress.tries) {
            g_progress.flags |= STORY_CAME_AGAIN;
        }
        if (!(g_progress.region & 0xff)) {
            rooms_clear();
            room_place(room_get(0), 0, 0);
            g_shake_angle = 0xc00;
            g_player.x = 0xff9c0000;
            g_player.z = 0xd40000;
            light_place();
            spawn_enemies();
            shelf_lay_out();
            spawn_items();
            for (n = 0; n < sizeof(g_state.shelf); n++) {
                ((u8 *)g_state.shelf)[n] = 0;
            }
        } else if (g_progress.flags & STORY_FLOOR_BOTTOM) {
            rooms_clear();
            room_place(room_get(0), 0, 0);
            g_player.x = 0xff2c0000;
            g_player.z = 0x740000;
            g_shake_angle = 0;
            spawn_enemies();
            spawn_items();
        } else {
    case 0xf00:
            plan = g_floor->plans;
            n = random_range(0, 15);
            while (1) {
                map = *plan++;
                if (n < *plan) {
                    break;
                }
                n -= *plan;
                plan++;
            }
            floor_make(map);
            actor_send_to_room(g_actors, 0xff);
            if (!(g_progress.flags & STORY_FLOOR_FALLEN)) {
                light_place();
            }
            spawn_first();
            spawn_enemies();
            spawn_start();
            spawn_items();
        }
        break;
    case 0x200:
        g_state.story_flags |= STORY_BEEN_BELOW;
        if (g_state.story_flags & STORY_END_4) {
            n = g_progress.region & 0xff;
            g_state.last_region = n;
        }
        if (g_state.story_flags & STORY_FLOOR_GOAL) {
            rooms_clear();
            room_place(room_get(11), 0, 0);
        } else {
            plan = g_floor->plans;
            n = random_range(0, 15);
            while (1) {
                map = *plan++;
                if (n < *plan) {
                    break;
                }
                n -= *plan;
                plan++;
            }
            floor_make(map);
        }
        if (g_state.story_flags & STORY_END_4) {
            actor_send_to_room(g_actors, 0xff);
            if (!(g_state.story_flags & STORY_FLOOR_GOAL)) {
                light_place();
                spawn_enemies();
                spawn_start();
                spawn_items();
            }
        } else {
            switch (g_progress.visit) {
            case 0:
                training_1_place_things();
                break;
            case 1:
                training_2_place_things();
                break;
            case 2:
                training_3_place_things();
                n = g_region & 0xff;
                if (n > 1 && n < 5) {
                    light_place();
                    spawn_enemies();
                }
                break;
            }
        }
        break;
    case 0x300:
        g_progress.flags |= STORY_BEEN_TO_300;
        rooms_clear();
        room_place(room_get(0), 0, 0);
        g_shake_angle = 0x800;
        g_player.x = 0xff240000;
        g_player.z = 0xdc0000;
        break;
    }
    status_change_light();
    if (g_brand == 0x15) {
        g_shield_time = 300;
    } else {
        g_shield_time = 0;
    }
    if (g_overcharged || g_shield_time) {
        shield_start(g_actors);
    }
    g_frames_to_check = 20;
    g_recovery_part = g_vt_part = g_hunger_part = 0;
    g_quake_time = 0;
}

#define LAYERS_START()                          \
    layer_setup_clear(&setup);                  \
    setup.shown = 1;                            \
    setup.big_tiles = 0;                            \
    setup.one_word = 1;                            \
    setup.long_numbers = 1;                            \
    setup.pictures = 0;                            \
    setup.tile_count = 0x800;                        \
    setup.columns = 0x32;                         \
    setup.rows = 0x1e;                         \
    setup.map = (u16 *)g_map_gauges;              \
    for (n = 0; n < 4; n++) {                   \
        setup.maps_at[n] = 0x25e40000;        \
    }                                           \
    layers_setup_s32(1, &setup);                   \
    setup.shown = 1;                            \
    setup.map = (u16 *)g_map_text;              \
    for (n = 0; n < 4; n++) {                   \
        setup.maps_at[n] = 0x25e48000;        \
    }                                           \
    setup.tile_count = 0x800;                        \
    layers_setup_s32(2, &setup);                   \
    layers_nothing_b(3, 0);                        \
    layers_nothing_a(3, 0x1000, 0x1000);           \
    layers_set_position_s32(3, 0, 0);                     \
    layers_set_priority(1, 7);                  \
    layers_set_priority(2, 6);                  \
    layers_darken_off(0xf);                         \
    fade_clear_layers(0x4f);                    \
    text_init();                                \
    gauge_draw_all()

/* The two layers for text and gauges, and the picture of the map. */
void stage_layers(void) {
    LayerSetup setup;
    u16 n;
    layers_reset();
    LAYERS_START();
    g_gauge_colors[0] = 0;
    g_gauge_colors[1] = 0xffff;
    g_gauge_colors[2] = 0x8c1f;
    g_gauge_colors[3] = 0xfca5;
    g_gauge_colors[4] = 0x9718;
    colors_load(0x60, g_gauge_colors, 5, 2);
    g_map_tile = layer_find_tile(1, 0x600, &g_map_page_x, &g_map_page_y, &g_map_u, &g_map_v);
    g_map_area.x = g_map_page_x + g_map_u / 4;
    g_map_area.y = g_map_page_y + g_map_v;
    g_map_area.w = 0x40;
    g_map_area.h = 0x40;
    ClearImage(&g_map_area, 0, 0, 0);
    for (n = 0; n < 0x1000; n++) {
        g_map_squares[n] = 0;
    }
    SetDrawTPage(&g_map_mode_first, 0, 0, GetTPage(0, 2, 0, 0));
    SetDrawTPage(&g_map_mode_last, 0, 0, GetTPage(0, 0, 0, 0));
    SetDrawTPage(&g_map_mode_before, 0, 0, GetTPage(0, 0, 0, 0));
}

void stage_layers_only(void) {
    LayerSetup setup;
    u16 n;
    copies_clear();
    LAYERS_START();
}

/* Writes the word that stands on the screen during a pause, or takes it away. */
#define PAUSE_WORD(a, b, c, d, e)               \
    g_tiles = (u16 *)0x801d7800;                \
    g_tiles += 0x43;                            \
    *g_tiles++ = a;                             \
    *g_tiles++ = b;                             \
    *g_tiles++ = c;                             \
    *g_tiles++ = d;                             \
    *g_tiles++ = e;                             \
    bars_draw_picture()

/* The loop that runs while the player is on a floor. */
void stage_run(void) {
    g_map_kind = 0;
    if ((g_region & 0xff00) == 0) {
        draw_nothing(0, 0, 0, 0x15f, 0xdf);
    } else {
        draw_nothing(0x8000, 0, 0, 0x15f, 0xdf);
    }
    if ((g_region & 0xff00) == 0x100 && (g_progress.flags & STORY_FLOOR_BOTTOM)) {
        scene_set_fog(0x280000, 0x80);
    } else {
        scene_set_fog(0x240000, 3);
    }
    g_mark_x = g_mark_z = -1;
    do {
        pad_update_sticks();
        frame_swap();
        draw_set_corner_s32(0xff, 0x15f, 0xdf);
        draw_set_clip_s32(0xfe, 0, 0, 0x15f, 0xdf);
        draw_set_offset_s32(0xfd, 0xb0, 0x70);
        world_update();
        text_update();
        clut_fades_update();
        floor_draw(&g_camera->pos, &g_camera->angle);
        scene_end();
        frame_end();
        if ((g_pad.pressed & 0x800) && !(g_game_flags & 0xc000)) {
            cd_volume_low();
            sound_play(0xaa05, 0, 0);
            PAUSE_WORD(0x24d0, 0x24d1, 0x24e0, 0x24e1, 0x24f0);
            frame_draw();
            DrawSync(0);
            frame_swap();
            scene_end();
            frame_end_2();
            frame_draw();
            DrawSync(0);
            do {
                pad_update_sticks();
                frame_end();
            } while (!(g_pad.pressed & 0x800));
            cd_volume_normal();
            sound_play(0xaa05, 0, 0);
            PAUSE_WORD(0, 0, 0, 0, 0);
        } else {
            frame_draw();
        }
        if (g_player.flags & 0x1000) {
            g_script = 0;
            g_script_wait = 1;
        }
        if ((g_task || g_script) && !(g_game_flags & 0x8000)) {
            DrawSync(0);
        }
        while ((g_task || g_script) && !(g_game_flags & 0x8000)) {
            frame_swap();
            draw_set_corner_s32(0xff, 0x15f, 0xdf);
            draw_set_clip_s32(0xfe, 0, 0, 0x15f, 0xdf);
            draw_set_offset_s32(0xfd, 0xb0, 0x70);
            script_run();
            if (g_task) {
                ((void (*)(void))g_task)();
            }
            DrawSync(0);
            scene_end();
            if (g_map_kind) {
                map_draw();
            }
            frame_end();
            if ((!g_task && !g_script) || (g_game_flags & 0x8000)) {
                colors_load(0x60, g_gauge_colors, 5, 2);
                break;
            }
            frame_draw();
            pad_update_sticks();
        }
        g_frame_count++;
        if (g_quake_time) {
            g_quake_time--;
        }
    } while (!(g_game_flags & 0xc000));
    motor_quiet();
    motor_stop();
    g_task = 0;
    g_script = 0;
    frame_swap();
    frame_draw();
    frame_swap();
    frame_draw();
}

void game_load(void);
u16 stage_leave(void);

/* The program: loads floors and runs them until stage_leave says that it is over. */
void game_program(void) {
    frames_init();
    layers_init();
    scene_init();
    sound_set_stereo();
    g_draw_shown = 1;
    draw_nothing(0, 0, 0, 0x15f, 0xdf);
    random_start();
    game_load();
    scene_set_center(0xc0, 0x78);
    scene_set_width(-0xc0, 0xbf);
    scene_set_height(-0x78, 0x77);
    scene_set_plane_height(-0x6000, 0x6000);
    g_shared = (Shared *)0x8010b800;
    g_bag_place = g_chest_place = 0;
    if (*(u16 *)0x8010ba1e) {
        matrix_scale(0x333, 0x400, 0x400, &g_view_turn);
        scene_set_plane_width(-0xbb85, 0xbb85);
        camera_set_eye(0, 0, -0x130d7);
    } else {
        matrix_scale(0x400, 0x400, 0x400, &g_view_turn);
        scene_set_plane_width(-0x8ca3, 0x8ca3);
        camera_set_eye(0, 0, -0x130d7);
    }
    camera_set_back(0);
    scene_set_depth(0, 0x2d0000);
    scene_set_fog(0x280000, 3);
    scene_set_light(g_shared->light, g_shared->light, g_shared->light, 0x999, 0x64, 0, 0xb4);
    g_game_flags &= 0xfff00000;
    g_outcome = 0x400;
    g_heard = 0;
    g_card_after_game = 1;
    g_sound_wanted = 0;
    while (1) {
        if (g_outcome & 0x300) {
            break;
        }
        g_load_list_next = floor_choose();
        if ((g_region & 0xff00) == 0x200) {
            if (g_progress.flags & STORY_END_4) {
                g_music = 1;
            } else {
                g_music = g_region == 0x201 ? 1 : 0;
            }
            if (g_music) {
                if (status_screen()) {
                    break;
                }
                g_sound_wanted = 0;
                g_frame_flag = 1;
            } else {
                display_off();
                fade_set_color(-0x100, -0x100, -0x100);
                fade_set_layers(0x41, 0);
                text_init();
                frame_swap();
                VSync(0);
                frame_draw();
                DrawSync(0);
                frame_swap();
                VSync(0);
                frame_draw();
                DrawSync(0);
            }
            g_music = 0x31cd;
        } else {
            if (status_screen()) {
                break;
            }
            g_frame_flag = 1;
            g_music = 0;
            switch (g_region & 0xff00) {
            case 0x000:
                g_music = 0x28cd;
                break;
            case 0x100:
                if (g_progress.flags & STORY_FLOOR_BOTTOM) {
                    g_music = g_floor_music[32];
                } else if (g_progress.flags & STORY_FLOOR_FALLEN) {
                    g_music = g_floor_music[31];
                } else {
                    g_music = g_floor_music[g_region & 0xff];
                    g_sound_wanted = 0;
                    if (g_region == 0x102 && g_progress.tries) {
                        g_music = 0x2ccd;
                    }
                    if (g_region == 0x104 && g_progress.tries) {
                        g_music = 0x30cd;
                    }
                }
                break;
            case 0x300:
                g_music = 0;
                break;
            }
        }
        if (g_sound_wanted != g_music) {
            if (g_sound_wanted) {
                g_music_how = 4;
            } else {
                g_music_how = 0;
            }
            g_sound_wanted = g_music;
            sound_play(g_music, g_music_how, 0);
        }
        if (g_game_flags & 0x20000000) {
            g_game_flags &= ~0x20000000;
            random_seed(g_progress.seed);
        } else {
            g_progress.seed = random_get_seed();
        }
        stage_start();
        interrupts_off();
        stack_switch(0x1f8003fc);
        interrupts_on();
        stage_run();
        interrupts_off();
        stack_restore();
        interrupts_on();
        g_outcome = stage_leave();
        g_game_flags &= 0xffff0000;
    }
    sound_play(0, 0, 0);
    g_frame_flag = 0;
    cd_music_stop();
    sound_end();
    g_next_program = 2;
    if (g_outcome & 0x200) {
        g_shared = (Shared *)0x8010b800;
        g_shared->mode = 0x20;
        if ((g_outcome & 0xffff00ff) == 0xff) {
            g_shared->place = 0x200;
        } else {
            g_shared->place = g_outcome & 0xffff00ff;
            if (g_outcome & 4) {
                g_shared->place |= g_progress.flags & STORY_END_2_ODD;
            }
        }
        g_draw_shown = 0;
        play_time_update();
        scores_update(&g_state);
        records_clear(&g_state);
        save_store(&g_state, 1);
        g_draw_shown = 1;
    }
}

void player_reset(s32 how);
void talks_reset(void);

/* Goes on with what has been saved, or starts anew. */
void game_load(void) {
    bzero(&g_state, sizeof(g_state));
    g_card_state = save_load(&g_state);
    if (g_card_state == 0x800) {
        player_reset(0x800);
        records_clear(&g_state);
        talks_reset();
    } else if (g_card_state == 0x100 || g_card_state == 0x200) {
        player_reset(0x100);
        records_clear(&g_state);
    } else if (g_card_state == 0x40 || g_hp == 0) {
        player_reset(0);
        talks_reset();
    }
}

/* What comes after a floor. 0 = the next one, 0x400 = another region, 0x800 = back to the start after dying,
 * 0x100 = the program ends, 0x2nn = it ends with a film. */
u16 stage_leave(void) {
    if (g_game_flags & 0x8000) {
        return 0x100;
    }
    if (g_game_flags & 0x2000) {
        g_vt = g_base_vt = 0;
        g_hp = g_base_hp = 0;
        if (g_progress.tries || (g_progress.flags & STORY_END_1_DEATH)) {
            g_sound_wanted = 0;
            sound_play(0, 0, 0);
            g_heard &= ~3;
            g_frame_flag = 0;
            if (g_card_state != 0x200) {
                play_time_update();
                g_draw_shown = 0;
                scores_update(&g_state);
                records_clear(&g_state);
                save_store(&g_state, 1);
                g_draw_shown = 1;
            }
            player_reset(0);
            talks_reset();
            return 0x800;
        }
        g_progress.flags |= STORY_END_1_DEATH;
        return 0x202;
    }
    if (!(g_game_flags & 0x20000000)) {
        switch (g_region & 0xff00) {
        case 0x000:
            if (g_game_flags & 0x100) {
                g_region = 0x100;
            } else if (g_game_flags & 0x200) {
                g_region = 0x201;
            } else if (g_game_flags & 0x400) {
                g_region = 0x300;
            }
            break;
        case 0x100:
            g_region++;
            if (g_progress.flags & STORY_FLOOR_BOTTOM) {
                g_progress.flags &= ~STORY_FLOOR_BOTTOM;
                g_progress.flags &= ~STORY_DIED;
                g_progress.tries_then = g_progress.tries;
                g_region--;
                switch (g_region) {
                case 0x105:
                    g_progress.flags |= STORY_END_1;
                    return 0x201;
                case 0x111:
                    if (g_absolute_god_shot == 0) {
                        g_progress.flags ^= STORY_END_2_ODD;
                        g_progress.flags |= STORY_END_2;
                        return 0x204;
                    }
                    g_progress.flags |= STORY_END_2_SHOT;
                    return 0x208;
                case 0x116:
                case 0x118:
                    g_little_speech = 0;
                    if (g_absolute_god_shot == 0) {
                        g_progress.flags |= STORY_END_3;
                        return 0x210;
                    }
                    g_progress.flags |= STORY_END_3_SHOT;
                    return 0x220;
                case 0x120:
                    if (g_absolute_god_shot == 0) {
                        g_progress.flags |= STORY_END_4;
                        return 0x240;
                    }
                    g_progress.flags |= STORY_END_4_SHOT;
                    return 0x280;
                }
            } else if (g_progress.flags & STORY_FLOOR_FALLEN) {
                g_progress.flags &= ~STORY_FLOOR_FALLEN;
                if (g_progress.flags & (STORY_END_4 | STORY_END_4_SHOT)) {
                    g_progress.flags &= ~STORY_DIED;
                    g_progress.tries_then = g_progress.tries;
                    g_region--;
                    return 0x2ff;
                }
                g_progress.flags |= STORY_FLOOR_BOTTOM;
            } else if (g_progress.tries == 0) {
                if (g_region == 0x105) {
                    g_progress.flags |= STORY_FLOOR_BOTTOM;
                }
            } else {
                switch (g_region) {
                case 0x110:
                    if (!(g_eliza_state & 0x80)) {
                        g_progress.flags |= STORY_FLOOR_FALLEN;
                    }
                    break;
                case 0x115:
                    if (!(g_little_crystal_taken & 1)) {
                        g_progress.flags |= STORY_FLOOR_FALLEN;
                    }
                    break;
                case 0x117:
                    if (!(g_alice_state & 2)) {
                        g_progress.flags |= STORY_FLOOR_FALLEN;
                    }
                    break;
                case 0x11f:
                    g_progress.flags |= STORY_FLOOR_FALLEN;
                    break;
                }
            }
            break;
        case 0x200:
            if (g_progress.flags & STORY_FLOOR_GOAL) {
                if (g_region > 99) {
                    g_collector_floor_100 = 1;
                }
                g_progress.flags &= ~STORY_FLOOR_GOAL;
                g_game_flags |= 0x40000000;
                g_region = 0;
                g_progress.visit++;
            } else {
                g_region++;
                return 0;
            }
            break;
        case 0x300:
            g_game_flags |= 0x40000000;
            g_region = 0;
            break;
        }
    }
    return 0x400;
}

/* Copies the second half of what is remembered of each conversation from the first. */
void talks_reset(void) {
    u8 *at;
    u8 n, k;
    for (n = 0; n < 29; n++) {
        at = (u8 *)&g_state + 0x3c + n * 0x44;
        for (k = 0; k < 32; k++) {
            at[32] = at[0];
            at++;
        }
    }
}

/* Gives the player the values to start with. how: 0 = has died, 0x100 = the first time, 0x800 = ? */
void player_reset(s32 how) {
    u16 n;
    if (how == 0x800) {
        if (g_progress.tries == 0) {
            g_game_flags |= 0x400000;
        }
    } else if (how == 0x100) {
        g_progress.tries = 0;
        g_game_flags |= 0x400000;
    } else {
        g_progress.tries++;
        if (g_progress.tries > 999) {
            g_progress.tries = 999;
        }
    }
    g_progress.stick_rest = 0x20000;
    g_talk_started = 0;
    g_region = 0;
    for (n = 0; n < 48; n++) {
        ((u8 *)&g_state.result)[n] = ((u8 *)g_first_values)[n];
    }
    if (how == 0x800) {
        g_base_hp = *(s16 *)0x8010c9f4;
    } else {
        n = random_next() & 0xffff;
        n = ((n & 0x3000) >> 12) - ((n & 0x30) >> 4);
        g_base_hp += n;
    }
    g_hp = g_base_hp;
    g_have_spoken = 0;
    for (n = 0; n < 8; n++) {
        g_parasite_powers[n] = 0;
    }
    g_player_status_time[0] = 0;
    g_player_status_time[1] = 0;
    g_player_status_time[2] = 0;
    g_player_status_time[3] = 0;
    g_player_status_time[4] = 0;
    g_player_status_time[5] = 0;
    g_no_hunger = 0;
    g_no_tiring = 0;
    g_overcharged = 0;
    g_ears_time = 0;
    g_game_flags &= ~GUN_FIRED;
    g_progress.unused_3c = 0;
    g_progress.flags &= 0xfff17fff;
    bag_clear();
    player_values_update();
}

void enemy_files_add(u16 kind, s32 cluts);
void floor_images_load(FloorData *floor);

/* Finds a place for the pictures of everything that lives on the floor. */
void floor_prepare(void) {
    SpawnEntry *entry;
    u16 n, left;
    for (n = 0; n < 8; n++) {
        g_enemy_files[n].pictures = 0;
        g_enemy_files[n].cluts = 0;
        g_enemy_files[n].kind = 0;
    }
    if ((entry = g_floor->spawns) != 0) {
        left = g_floor->spawn_count;
        do {
            enemy_files_add(entry->kind, *entry->files);
            entry++;
        } while (--left);
    }
    floor_images_load(g_floor);
}

/* The files of the enemies lie behind each other in memory. */
void enemy_files_add(u16 kind, s32 cluts) {
    u16 n, before;
    s32 at;
    if (kind == 24) {
        kind = 3;
    } else if (kind == 25) {
        kind = 9;
    } else if (kind == 26) {
        kind = 18;
    } else if (kind > 26 && kind < 50) {
        kind = kind - 26;
    }
    for (n = 0; n < 8; n++) {
        if (g_enemy_files[(u32)n].pictures == 0) {
            if (n == 0) {
                if ((g_region & 0xff00) == 0x100 && ((g_region & 0xff) == 6 || (g_region & 0xff) == 7)) {
                    g_enemy_files[(u32)n].pictures = 0x8013f800;
                } else if ((g_region & 0xff00) == 0x100 && (g_region & 0xff) == 3) {
                    g_enemy_files[(u32)n].pictures = 0x80147800;
                } else {
                    g_enemy_files[(u32)n].pictures = 0x80141800;
                }
            } else {
                before = g_enemy_files[(u16)(n - 1)].kind;
                if (before == 24) {
                    before = 3;
                } else if (before == 25) {
                    before = 9;
                } else if (before == 26) {
                    before = 18;
                } else if (before > 26 && before < 50) {
                    before = before - 26;
                } else if (before > 49) {
                    before = before - 23;
                }
                g_enemy_files[(u32)n].pictures = g_enemy_files[(u16)(n - 1)].pictures + g_enemy_picture_sizes[before];
            }
            g_enemy_files[(u32)n].cluts = (u32)cluts + g_enemy_files[(u32)n].pictures;
            g_enemy_files[(u32)n].kind = kind;
            return;
        }
        if (kind == g_enemy_files[(u32)n].kind) {
            return;
        }
    }
}
