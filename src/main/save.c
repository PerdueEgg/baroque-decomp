#include "saves.h"

/* Saved games and the list of best scores, as they lie in memory. The memory card itself is elsewhere. */

#define TIME_MAX 21599999                       /* 99:59:59 and a bit, in 1/60 s */

extern volatile s32 g_play_time, g_play_time_start;
extern volatile u32 g_session_time;
extern u16 g_score_place;
extern u8 g_mono, g_effects_setting, g_music_setting;
extern s32 g_motor_off;
extern s32 VSync(s32 mode);
extern void sound_apply_mono(void);
extern void sound_settings_apply(s32 quiet);
extern void *memcpy(void *to, void *from, s32 size);
extern __declspec(data) u8 g_save_title_game[], g_save_title_go_on[];
s32 checksum(u8 *data, u32 size);
u16 score_place(GameState *game);
void score_insert(u16 place, GameState *game);

/* Starts from the saved game. Returns how the game goes on. */
s32 save_load(GameState *game) {
    ScoreFile *scores = SHARED;
    scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
    g_play_time_start = VSync(-1);
    g_play_time = 0;
    g_mono = scores->mono;
    g_effects_setting = scores->effects_volume;
    g_music_setting = scores->music_volume;
    g_motor_off = scores->motor_off;
    sound_apply_mono();
    sound_settings_apply(0);
    if (g_flags_c7d0 & 0xff00) {
        game->buttons[0] = scores->buttons[0];
        game->buttons[1] = scores->buttons[1];
        game->buttons[2] = scores->buttons[2];
        game->buttons[3] = scores->buttons[3];
        game->buttons[4] = scores->buttons[4];
        if (scores->remember_place) {
            game->flags = 0;
        } else {
            game->flags = 0x200000;
        }
        if (g_flags_c7d0 & 0x100) {
            g_flags_c7d0 &= ~0x100;
            return 0x100;
        }
    }
    memcpy(game, &SAVE->state, sizeof(GameState));
    game->buttons[0] = scores->buttons[0];
    game->buttons[1] = scores->buttons[1];
    game->buttons[2] = scores->buttons[2];
    game->buttons[3] = scores->buttons[3];
    game->buttons[4] = scores->buttons[4];
    if (scores->remember_place) {
        game->flags &= ~0x200000;
    } else {
        game->flags |= 0x200000;
    }
    g_play_time_start = VSync(-1);
    g_play_time = 0;
    if (g_after_ending) {
        g_after_ending = 0;
        game->result.hp = 0;
        return 0x40;
    }
    if (g_mode == 0x40) {
        g_after_ending = 0;
        game->result.hp = 0;
        return 0x40;
    }
    if (g_save_outcome == 0x800) {
        g_save_outcome = 0;
        return 0x800;
    }
    return 0;
}

/* Puts the game into the save file. Two headings: one for a finished game (a1), one for one that goes on. */
s32 save_store(GameState *game, s32 a1) {
    SaveFile *save;
    g_session_time = g_play_time;
    game->time = game->time + g_session_time;
    if (game->time > TIME_MAX) {
        game->time = TIME_MAX;
    }
    memcpy(&SAVE->state, game, sizeof(GameState));
    save = SHARED;
    save = (SaveFile *)((u8 *)save + SAVE_AT);
    save->time = save->time + g_session_time;
    if (save->time > TIME_MAX) {
        save->time = TIME_MAX;
    }
    g_play_time_start = VSync(-1);
    g_play_time = 0;
    save->checksum = checksum((u8 *)&save->checksum, 0x1318);
    if (a1) {
        memcpy(save, g_save_title_game, 0x200);
    } else {
        memcpy(save, g_save_title_go_on, 0x200);
    }
    return 0;
}

/* Adds up the bytes after the checksum itself. */
s32 checksum(u8 *data, u32 size) {
    u32 sum;
    data += 4;
    size -= 4;
    sum = 0;
    while (size) {
        sum += *data++;
        size--;
    }
    return sum;
}

/* A game is over: puts it into the list of scores. */
s32 scores_update(GameState *game) {
    ScoreFile *scores;
    SaveFile *save;
    if (g_mode & 0x20) {
        g_after_ending = 1;
    }
    memcpy(&SAVE->state, game, sizeof(GameState));
    scores = SHARED;
    scores = (ScoreFile *)((u8 *)scores + SCORES_AT);
    g_session_time = g_play_time;
    if (!(g_flags_c7d0 & 0x200)) {
        g_score_place = score_place(game);
        if (g_score_place) {
            score_insert(g_score_place - 1, game);
            scores->last_place = g_score_place;
            save = SHARED;
            save = (SaveFile *)((u8 *)save + SAVE_AT);
            if (game->result.hp) {
                if (g_mode & 0x20) {
                    save->place = 0;
                } else {
                    save->place = g_score_place;
                }
            } else {
                save->place = 0;
            }
        } else {
            scores->last_place = 0;
        }
    }
    switch (g_place) {
    case 4:
    case 8:
        scores->last_ending = 1;
        break;
    case 0x10:
    case 0x20:
        scores->last_ending = 2;
        break;
    case 0x40:
    case 0x80:
        scores->last_ending = 3;
        break;
    }
    scores->checksum = checksum((u8 *)&scores->checksum, 0xdc0);
    return 0;
}

/* Where the game belongs in the list of scores: 1 = first, 0 = nowhere. */
u16 score_place(GameState *game) {
    u32 points = game->result.experience;
    Score *score = SCORES->scores;
    u16 i;
    u32 time;
    u16 kind;
    for (i = 0; i < 50; i++) {
        if (score->experience < points) {
            return i + 1;
        }
        if (points == score->experience) {
            time = game->time + g_session_time;
            if (time < score->time) {
                return i + 1;
            }
            if (time == score->time) {
                if (game->tries < score->tries) {
                    return i + 1;
                }
                if (game->tries == score->tries) {
                    /* a slip in the original: it compares the number with itself */
                    kind = game->region & 0xff;
                    if (game->region & 0x100) {
                        if ((game->region & 0xff) < kind) {
                            return i + 1;
                        }
                    } else if (game->region & 0x200) {
                        if ((game->region & 0xff) < kind) {
                            return i + 1;
                        }
                    }
                }
            }
        }
        score++;
    }
    return 0;
}

void score_insert(u16 place, GameState *game) {
    Score *to = SCORES->scores;
    Score *first = to;
    Score *from = to;
    SaveFile *save = SHARED;
    PlayerValues *result;
    u16 i, n;
    u8 *x, *y;
    save = (SaveFile *)((u8 *)save + SAVE_AT);
    from = (Score *)((s32)from + 0x480);
    to = (Score *)((s32)to + 0x498);
    for (i = 49 - place; i; i--) {
        x = (u8 *)from;
        y = (u8 *)to;
        for (n = sizeof(Score); n; n--) {
            *y++ = *x++;
        }
        from--;
        to--;
    }
    from = first + place;
    result = &game->result;
    for (i = 0; i < 6; i++) {
        from->name[i] = save->name[i];
    }
    from->level = result->level;
    from->experience = result->experience;
    from->region = game->region;
    from->time = game->time + g_session_time;
    if (from->time > TIME_MAX) {
        from->time = TIME_MAX;
    }
    from->tries = game->tries;
    if (result->hp) {
        if (g_mode & 0x20) {
            from->fate = 0;
        } else {
            from->fate = 2;
        }
    } else {
        from->fate = 1;
    }
}
