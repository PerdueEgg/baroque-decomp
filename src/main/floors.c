#include "globals.h"
#include "story.h"
#include "file.h"

/* Which floor comes next, and which files it needs; and the question whether to leave a floor. */

extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) Pad g_pad;
extern __declspec(data) void (*g_task)(void);
extern __declspec(data) u8 g_scene_fade;               /* here: which answer is chosen */
extern __declspec(data) u16 g_chosen_id;                 /* the question: 3, 6, 9 = the first of its three lines */
extern FileLoad *g_floor_files[];                       /* 0x800627f4 */
extern FloorData *g_tower_floors[];                     /* 0x80063888 */
/* the overlays bring their floors along */
extern FloorData g_town_first, g_town_1, g_town_3, g_town_5, g_town_7, g_town_4, g_town_2, g_town_6, g_town_0;
extern FloorData g_tower_3b, g_tower_4b, g_tower_13b, g_tower_14b, g_tower_15b, g_tower_16b, g_floor_pushed_first, g_floor_pushed, g_floor_fallen;
extern FloorData g_below_0[], g_below_10[], g_below_20[], g_below_30[], g_below_40[], g_below_50[], g_below_60[], g_below_70[],
    g_below_80[], g_below_90[];
extern FloorData g_below_first[], g_below_second[], g_below_third[];
extern __declspec(data) u8 g_eliza_told_04, g_longneck_fluid_shown_before, g_longneck_buried, g_longneck_buried_before, g_sentry_crystal_shown, g_bagged_one_crystal_shown, g_horned_girl_crystal_shown;
extern __declspec(data) u8 g_worker_told_04, g_clone_1_crystal;
extern __declspec(data) u16 g_weapon, g_coat, g_wing;
extern __declspec(data) u8 g_brand;
extern u8 *g_leave_lines[];                             /* 0x800f4a50 */
extern Item *bag_find(u16 id, s32 a1);
extern u16 bag_count(void);
extern void text_window_close(void);
extern void fade_out_begin(void);

/* Region 0: goes by whom the player has talked to. */
FileLoad *floor_choose_town(void) {
    u16 met = 0;
    s32 files;
    if ((g_eliza_told_04 & 1) && ((g_progress.flags & STORY_END_2) || (g_longneck_fluid_shown_before & 0x40))) {
        g_longneck_buried |= 1;
        g_longneck_buried_before |= 1;
    }
    if (g_longneck_buried) {
        if (g_sentry_crystal_shown) {
            met |= 1;
        }
        if (g_bagged_one_crystal_shown) {
            met |= 2;
        }
        if (g_horned_girl_crystal_shown) {
            met |= 4;
        }
        switch (met) {
        case 1: files = 35; g_floor = &g_town_1; break;
        case 3: files = 36; g_floor = &g_town_3; break;
        case 5: files = 37; g_floor = &g_town_5; break;
        case 7: files = 38; g_floor = &g_town_7; break;
        case 4: files = 39; g_floor = &g_town_4; break;
        case 2: files = 40; g_floor = &g_town_2; break;
        case 6: files = 41; g_floor = &g_town_6; break;
        default: files = 34; g_floor = &g_town_0; break;
        }
    } else {
        files = 0;
        g_floor = &g_town_first;
    }
    return g_floor_files[files];
}

/* Region 0x100, the tower. */
FileLoad *floor_choose_tower(void) {
    u16 floor = g_region & 0xff;
    u16 files = floor + 1;
    g_floor = g_tower_floors[floor];
    switch (floor) {
    case 3:
        if ((g_worker_told_04 & 1) && ((g_worker_told_04 & 2) || (g_clone_1_crystal & 1))) {
            files = 42;
            g_floor = &g_tower_3b;
        }
        break;
    case 4:
        if (g_progress.tries == 0) {
            files = 50;
            g_floor = &g_tower_4b;
        }
        break;
    case 13:
        if (!(g_game_flags & 0x400000)) {
            files = 43;
            g_floor = &g_tower_13b;
        }
        break;
    case 14:
        if (!(g_game_flags & 0x400000)) {
            files = 44;
            g_floor = &g_tower_14b;
        }
        break;
    case 15:
        if (!(g_game_flags & 0x400000)) {
            files = 45;
            g_floor = &g_tower_15b;
        }
        break;
    case 16:
        if (!(g_game_flags & 0x400000)) {
            files = 46;
            g_floor = &g_tower_16b;
        }
        break;
    }
    if (g_progress.flags & STORY_FLOOR_BOTTOM) {
        if (g_progress.tries == 0) {
            files = 49;
            g_floor = &g_floor_pushed_first;
        } else {
            files = 33;
            g_floor = &g_floor_pushed;
        }
    } else if (g_progress.flags & STORY_FLOOR_FALLEN) {
        if (g_region == 0x110) {
            files = 47;
            g_floor = &g_floor_fallen;
        } else if (g_region == 0x11f) {
            files = 32;
            g_floor = &g_floor_fallen;
        } else {
            files = 48;
            g_floor = &g_floor_fallen;
        }
    }
    return g_floor_files[files];
}

/* Region 0x200, below it: a hundred floors in ten kinds, or one of three sets of seven. */
FileLoad *floor_choose_below(void) {
    u16 floor = g_region & 0xff;
    s32 files;
    if (g_progress.flags & STORY_END_4) {
        if (floor < 10) {
            g_floor = g_below_0;
            files = 54;
        } else if (floor < 20) {
            g_floor = g_below_10;
            files = 55;
        } else if (floor < 30) {
            g_floor = g_below_20;
            files = 56;
        } else if (floor < 40) {
            g_floor = g_below_30;
            files = 57;
        } else if (floor < 50) {
            g_floor = g_below_40;
            files = 58;
        } else if (floor < 60) {
            g_floor = g_below_50;
            files = 59;
        } else if (floor < 70) {
            g_floor = g_below_60;
            files = 60;
        } else if (floor < 80) {
            g_floor = g_below_70;
            files = 61;
        } else if (floor < 90) {
            g_floor = g_below_80;
            files = 62;
        } else {
            g_floor = g_below_90;
            files = 63;
        }
        if (floor == 100) {
            g_progress.flags |= STORY_FLOOR_GOAL;
            g_floor += 10;
        } else if (floor < 10) {
            g_floor += floor - 1;
        } else {
            g_floor += (u16)(floor % 10u);
        }
        return g_floor_files[files];
    }
    switch (g_progress.visit) {
    case 0:
        g_floor = &g_below_first[floor - 1];
        files = 51;
        if (floor == 7) {
            g_progress.flags |= STORY_FLOOR_GOAL;
        }
        break;
    case 1:
        g_floor = &g_below_second[floor - 1];
        files = 52;
        if (floor == 7) {
            g_progress.flags |= STORY_FLOOR_GOAL;
        }
        break;
    case 2:
        g_floor = &g_below_third[floor - 1];
        files = 53;
        if (floor == 7) {
            g_progress.flags |= STORY_FLOOR_GOAL;
        }
        break;
    }
    if (floor == 1) {
        return g_floor_files[files];
    }
    return 0;
}

/* "Go on?" Some of the things that the player wears break on the way, others change. */
void leave_ask(void) {
    Item *thing;
    u16 n, k;
    if ((g_pad.pressed & 0x1000) || (g_pad.stick_pressed & 0x1000)) {
        if (g_scene_fade) {
            sound_play(0xaa09, 0, 0);
            g_scene_fade--;
        }
    } else if ((g_pad.pressed & 0x4000) || (g_pad.stick_pressed & 0x4000)) {
        if (g_scene_fade == 0) {
            sound_play(0xaa09, 0, 0);
            g_scene_fade++;
        }
    }
    if (g_pad.pressed & g_state.buttons[2]) {
        sound_play(0xaa06, 0, 0);
        g_task = text_window_close;
        return;
    }
    n = (g_pad.held & 0xf000) | (g_pad.stick_held & 0xf000);
    if (n == 0 && (g_pad.pressed & (g_state.buttons[1] | g_state.buttons[0]))) {
        if (g_scene_fade == 0) {
            sound_play(0xaa06, 0, 0);
            g_task = text_window_close;
            return;
        }
        sound_play(0xaa05, 0, 0);
        if (g_weapon == 0x1a) {
            thing = bag_find(0x11a, 1);
            thing->flags &= ~1;
            thing->flags |= 2;
            g_weapon = 0;
        } else if (g_weapon == 0x19 && (g_region & 0xf00) == 0x100) {
            bag_find(0x119, 1)->flags |= 8;
        }
        if (g_coat == 0x12) {
            thing = bag_find(0x312, 1);
            thing->flags &= ~1;
            thing->flags |= 2;
            g_coat = 0;
        } else if (g_coat == 0xf && (g_region & 0xf00) == 0x100) {
            bag_find(0x30f, 1)->flags |= 8;
        }
        if (g_wing == 0xd) {
            thing = bag_find(0x40d, 1);
            thing->flags &= ~1;
            thing->flags |= 2;
            g_wing = 0;
        }
        if (g_brand == 9 && (g_region & 0xf00) == 0x100) {
            n = bag_count();
            if (n) {
                n = random_range(0, n - 1);
                for (k = 0; k < 20; k++) {
                    thing = &g_state.bag[n];
                    if (thing->id) {
                        thing->flags |= 4;
                        break;
                    }
                    n++;
                    if (n >= 20) {
                        n = 0;
                    }
                }
            }
        }
        if (random_range(0, 255) < 85) {
            n = bag_count();
            if (n) {
                n = random_range(0, n - 1);
                for (k = 0; k < 20; k++) {
                    thing = &g_state.bag[n];
                    if (thing->id && thing->id == 0xd01 && !(thing->flags & 4)) {
                        thing->flags |= 8;
                        break;
                    }
                    n++;
                    if (n >= 20) {
                        n = 0;
                    }
                }
            }
        }
        switch (g_chosen_id) {
        case 3: g_game_flags |= 0x100; break;
        case 6: g_game_flags |= 0x200; break;
        case 9: g_game_flags |= 0x400; break;
        }
        fade_out_begin();
        return;
    }
    text_set_font(0);
    switch (g_chosen_id) {
    case 3: n = 12; break;
    case 6: n = 7; break;
    case 9: n = 10; break;
    default: n = 13; break;
    }
    text_draw(g_leave_lines[g_chosen_id], (s16)n, 11, 0, 0);
    for (n = 0; n < 2; n++) {
        text_draw(g_leave_lines[n + g_chosen_id + 1], 18, (s16)(n * 2 + 14), g_scene_fade == n ? 0x1000 : 0, 0);
    }
    text_flush();
}
