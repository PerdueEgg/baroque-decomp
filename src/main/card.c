#include "globals.h"
#include "story.h"
#include "file.h"
#include "main_tables.h"

/* The screen between two floors: the player's values, saving, and loading the next floor meanwhile. The steps that it
 * goes through are in screen.c. */


extern ScriptStep *g_screen_script;             /* 0x80068f08 */
extern u16 g_screen_over;                       /* 0x80068f02 */
extern s16 g_card_busy;
extern u16 g_script_answer, g_status_small, g_screen_unused, g_common_pictures_ready, g_card_step, g_screen_script_wait;
extern s16 g_fade;
extern FileLoad *g_load_list_next;
extern void (*g_load_task)(void);
extern void (*g_draw_task)(void);
extern u16 g_card_after_game, g_card_from_menu;
extern u16 g_card_state;
extern __declspec(data) ScriptStep g_script_card_menu[], g_script_card_after[], g_script_card_title[];
extern __declspec(data) s32 g_have_spoken;         /* the characters that have spoken when the player came near */
extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) Pad g_pad;
extern __declspec(data) void *g_task;
extern __declspec(data) u16 g_level;
extern __declspec(data) s32 g_experience, g_next_level;
extern __declspec(data) s16 g_hp, g_hp_max, g_vt, g_vt_max, g_player_attack, g_player_defence;
extern __declspec(data) u16 g_base_attack, g_base_defence;
extern __declspec(data) s16 g_attack_more, g_defence_more;
extern void *g_character_greetings[];           /* 0x80064688 */
extern u16 g_card_label_floor[], g_card_label_first[], g_card_label_300[], g_card_label_town[], g_card_label_change[];
extern u16 g_tile_plus[1], g_tile_minus[1], g_tile_slash[1];
extern s32 vram_copy_part(s32 to, void *from, s32 a2, s32 a3, s32 a4);
extern void layers_setup_s32(s32 layers, LayerSetup *setup);
extern void layers_nothing_b(s32 a0, s32 a1);
extern void layers_set_position_s32(s32 a0, s32 a1, s32 a2);
extern void layers_reset(void);
extern void layers_hide(u16 layers);
extern void fade_clear_layers(u16 layers);
extern void text_init(void);
extern u16 player_values_update(void);
extern void tiles_draw(u16 *tiles, u16 color, s32 width, u16 height, u16 x, u16 y);
extern void number_draw_large(s32 number, u16 x, u16 y);
extern void number_draw_medium(s32 number, u16 x, u16 y);
extern u16 number_draw_small(s32 number, u16 x, u16 y);
extern void number_draw_aligned(s32 number, u16 x, u16 y);
extern void sound_leave_region(void);
extern void cd_music_stop(void);
extern void play_time_update(void);
extern s32 checksum(u8 *data, u32 size);
extern s32 save_store(GameState *game, s32 a1);
extern void screen_nothing_d(void);
extern void card_start(void);
extern void card_stop(void);
extern void pad_update(void);
extern void frame_swap(void);
extern void frame_draw(void);
extern void samples_update(void);
extern void sequences_update(void);
extern void screen_read_pad(void);
extern void screen_run_script(void);
extern void screen_run_load_task(void);
extern void screen_run_draw_task(void);
extern void display_off(void);
void card_status_draw(void);

/* What some characters say when the player sees them for the first time. */
void character_greet(Actor *actor) {
    s32 bit;
    u32 flags;
    u16 n;
    n = actor_kind(actor) - 50;
    if (g_character_greetings[n]) {
        bit = 1 << n;
        if (!(g_have_spoken & bit)) {
            flags = actor->flags;
            actor->flags &= ~0x1000;
            if (actor_sees_near(g_actors, actor, 0xc0000, 0x1000)) {
                g_have_spoken |= bit;
                message_show(g_character_greetings[n], 0, 0);
            }
            actor->flags = flags;
        }
    }
}

/* Shows a picture on the third layer. at and size: x or width in the upper half, y or height in the lower. */
void picture_show(void *picture, u32 at, u32 size) {
    vram_copy_part(0x25e60000, 0, 0x40, 0x40, 0);
    vram_copy_part(((u16)(at & 0xffff) << 7) + (u16)(at >> 16 & 0xffff) + 0x25e60000, picture, (u16)(size >> 16 & 0xffff), (u16)(size & 0xffff), 0x8000);
}

void picture_layer_start(POLY_FT4 *quads) {
    LayerSetup setup;
    u16 n;
    layer_setup_clear(&setup);
    setup.shown = 0;
    setup.one_word = 1;
    setup.long_numbers = 1;
    setup.pictures = 4;
    setup.unused_9a = 3;
    setup.columns = 0x20;
    setup.rows = 0x20;
    setup.quads = quads;
    setup.blend = 1;
    for (n = 0; n < 4; n++) {
        setup.maps_at[n] = 0x25e60000;
    }
    layers_setup_s32(4, &setup);
    layers_nothing_b(4, 1);
    layers_set_position_s32(4, 0, 0);
    layers_set_priority(4, 5);
}

s32 actor_is_off_map(Actor *actor) {
    if (actor->x < (s32)0xff040000) {
        return 1;
    }
    if (actor->x > 0xfbf000) {
        return 1;
    }
    if (actor->y < (s32)0xff040000) {
        return 1;
    }
    if (actor->y > 0xfbf000) {
        return 1;
    }
    return 0;
}

/* The step that puts up the screen. */
void status_start(void) {
    LayerSetup setup;
    u16 n;
    layers_hide(0xf);
    layers_reset();
    colors_load(0x10, (void *)0x801b47a0, 0x10, 1);
    layer_setup_clear(&setup);
    setup.shown = 1;
    setup.big_tiles = 0;
    setup.one_word = 1;
    setup.long_numbers = 1;
    setup.pictures = 0;
    setup.tile_count = 0x800;
    for (n = 0; n < 4; n++) {
        setup.maps_at[n] = 0x25e40000;
    }
    setup.columns = 0x30;
    setup.rows = 0x1e;
    layers_setup_s32(1, &setup);
    layers_set_position_s32(1, 0, 0);
    layers_set_priority(1, 7);
    layers_darken_off(0xf);
    fade_clear_layers(0xf);
    text_init();
    fade_set_color(-0x100, -0x100, -0x100);
    fade_set_layers(1, 0);
    player_values_update();
    card_status_draw();
    g_fade = -0x100;
}

/* Returns something else than 0 if the player wants to stop. */
u16 status_screen(void) {
    sound_leave_region();
    cd_music_stop();
    VSync(3);
    file_seek_fast(g_load_list_next->id, 0);
    g_screen_over = 0;
    g_script_answer = 0;
    g_card_step = 0;
    g_status_small = 0;
    g_screen_script_wait = 0;
    g_common_pictures_ready = 0;
    g_screen_unused = 0;
    g_load_task = 0;
    g_draw_task = 0;
    g_card_busy = 0;
    if (g_card_after_game) {
        if (g_card_state == 0x40 && g_card_from_menu == 0) {
            g_status_small = 1;
            if (g_card_from_menu) {
                g_screen_script = g_script_card_menu;
            } else {
                g_screen_script = g_script_card_title;
            }
        } else {
            g_screen_script = g_script_card_menu;
        }
    } else {
        g_screen_script = g_script_card_after;
        if (g_region == 0) {
            g_status_small = 1;
        }
    }
    g_card_from_menu = 0;
    play_time_update();
    *(s32 *)0x8010ba10 = checksum((void *)0x8010ba10, 0xdc0);
    save_store(&g_state, g_status_small);
    g_task = screen_nothing_d;
    card_start();
    while (g_screen_over == 0) {
        pad_update();
        frame_swap();
        samples_update();
        sequences_follow(0xffff);
        sequences_update();
        screen_read_pad();
        screen_run_script();
        screen_run_load_task();
        screen_run_draw_task();
        DrawSync(0);
        VSync(0);
        frame_draw();
        if ((g_pad.held & 0x100) && (g_pad.held & 4) && (g_pad.held & 8) && (g_pad.pressed & 0x800) && g_card_busy == 0) {
            g_screen_over = 1;
            g_script_answer = 1;
            g_game_flags |= 0x8000;
            display_off();
            frame_wait();
        }
    }
    card_stop();
    g_card_after_game = 0;
    g_task = 0;
    return g_script_answer;
}

#define BLANK (*(u16 *)0x801b3e00)

/* The player's values. */
void card_status_draw(void) {
    u16 at, floor;
    u16 *map, *to, *from;
    u16 tile;
    /* moves three tiles of the picture to the left */
    from = (u16 *)0x801b41d4;
    if (*from != BLANK) {
        to = (u16 *)0x801b41ce;
        *to++ = *from;
        *from++ = BLANK;
        *to++ = *from;
        *from++ = BLANK;
        *to = *from;
        *from = BLANK;
    }
    colors_load(0x10, (void *)0x801b47a0, 0x10, 1);
    vram_copy(0x25e08000, (void *)0x801b1800, 0x2600);
    if (g_status_small) {
        tiles_draw((u16 *)0x801b3e00, 0x1000, 0x2c, 8, 0, 0);
    } else {
        tiles_draw((u16 *)0x801b3e00, 0x1000, 0x2c, 0x1c, 0, 0);
    }
    floor = g_region & 0xff00;
    if (floor == 0) {
        tiles_draw(g_card_label_town, 0x1000, 7, 4, 0x1c, 1);
    } else if (floor == 0x300) {
        tiles_draw(g_card_label_300, 0x1000, 10, 5, 0x1a, 1);
    } else if (g_progress.flags & (STORY_FLOOR_BOTTOM | STORY_FLOOR_GOAL)) {
        tiles_draw(g_card_label_change, 0x1000, 10, 4, 0x1a, 2);
    } else if (g_region & 0xff) {
        tiles_draw(g_card_label_floor, 0x1000, 4, 3, 0x1a, 2);
        number_draw_large(g_region & 0xff, 0x1f, 2);
    } else {
        number_draw_large(1, 0x1c, 2);
        tiles_draw(g_card_label_first, 0x1000, 2, 3, 0x1f, 2);
    }
    if (g_status_small == 0) {
        number_draw_medium(g_level, 14, 8);
        at = number_draw_small(g_experience, 7, 11);
        tiles_draw(g_tile_slash, 0x1000, 1, 1, at, 11);
        if (g_level == 99) {
            map = (u16 *)0x801d9d84 + at;
            tile = (*(u16 *)0x801b41d0 | 0x1000) + 0x400;
            *map++ = tile;
            *map++ = tile;
            *map = tile;
        } else {
            number_draw_small(g_next_level, at + 1, 11);
        }
        number_draw_aligned(g_hp, 10, 14);
        number_draw_aligned(g_hp_max, 14, 14);
        number_draw_aligned(g_vt, 10, 16);
        number_draw_aligned(g_vt_max, 14, 16);
        number_draw_aligned(g_player_attack, 10, 18);
        number_draw_aligned(g_base_attack, 14, 18);
        if (g_attack_more > 0) {
            tiles_draw(g_tile_plus, 0x1000, 1, 1, 17, 18);
            number_draw_small(g_attack_more, 18, 18);
        } else if (g_attack_more < 0) {
            tiles_draw(g_tile_minus, 0x1000, 1, 1, 17, 18);
            number_draw_small(-g_attack_more, 18, 18);
        }
        number_draw_aligned(g_player_defence, 10, 20);
        number_draw_aligned(g_base_defence, 14, 20);
        if (g_defence_more > 0) {
            tiles_draw(g_tile_plus, 0x1000, 1, 1, 17, 20);
            number_draw_small(g_defence_more, 18, 20);
        } else if (g_defence_more < 0) {
            tiles_draw(g_tile_minus, 0x1000, 1, 1, 17, 20);
            number_draw_small(-g_defence_more, 18, 20);
        }
    }
}
