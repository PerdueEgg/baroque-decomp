#include "saves.h"

/* The files on the memory card. This part of the game's own code lies behind Sony's library. There are three files:
 * the scores with the settings and what has been seen ("SYS"), the saved game ("SAVE"), and the one for going on ("CONT"). */

typedef struct { char name[20]; s32 attr, size; void *next; s32 head; char system[4]; } DIRENTRY;

extern s32 MemCardStart(void), MemCardStop(void);
extern s32 MemCardSync(s32 mode, s32 *command, s32 *result);
extern s32 MemCardExist(s32 slot), MemCardAccept(s32 slot), MemCardFormat(s32 slot);
extern s32 MemCardReadFile(s32 slot, char *name, void *to, s32 from, s32 size);
extern s32 MemCardWriteFile(s32 slot, char *name, void *from, s32 to, s32 size);
extern s32 MemCardGetDirentry(s32 slot, char *name, DIRENTRY *to, s32 *count, s32 from, s32 most);
extern s32 MemCardCreateFile(s32 slot, char *name, s32 blocks);
extern s32 MemCardDeleteFile(s32 slot, char *name);
extern s32 VSync(s32 mode);
extern s32 strcmp(char *a, char *b);
extern void *memcpy(void *to, void *from, s32 size);
extern s32 checksum(u8 *data, u32 size);

extern __declspec(data) char g_card_names_all[], g_card_name_scores[], g_card_name_game[], g_card_name_go_on[];
extern __declspec(data) u8 g_save_title_scores[], g_save_title_game[], g_save_title_go_on[];
extern __declspec(data) u16 g_buttons_first[5];
extern u16 g_card_unused;
extern s32 g_card_file_count;
extern u8 g_mono;

void card_start(void) {
    MemCardStart();
}

void card_stop(void) {
    MemCardStop();
}

/* Has the card finished what it was doing? 0 = not yet; result as Sony's library gives it. When nothing was going on it begins to
 * look whether there is a card. new_card: a card that has just been put in (3) counts as finished. */
s32 card_is_done(s32 slot, s32 *result, s32 new_card) {
    s32 command;
    s32 state = MemCardSync(1, &command, result);
    if (state == -1) {
        if (MemCardExist(slot)) {
            return 0;
        }
        return -1;
    }
    if (state == 1) {
        switch (command) {
        case 1:
            if (*result == 0 || *result == 3) {
                if (new_card && *result == 3) {
                    return 1;
                }
                if (MemCardAccept(slot)) {
                    return 0;
                }
                return -1;
            }
            return 1;
        case 2:
            return 1;
        default:
            return 1;
        }
    }
    return 0;
}

/* Waits until it is known what is in the slot: 0 = a card, -1 = none, -2 = it does not answer, -3 = it is not formatted. */
s32 card_wait(s32 slot) {
    s32 command, result;
    s32 left;
    MemCardSync(0, &command, &result);
    left = 10;
    for (;;) {
        MemCardExist(slot);
        MemCardSync(0, &command, &result);
        switch (result) {
        case 0:
            MemCardAccept(slot);
            MemCardSync(0, &command, &result);
            switch (result) {
            case 0:
                g_card_unused = 0;
                return 0;
            case 1:
                g_card_unused = 0;
                return -1;
            case 2:
                g_card_unused = 0;
                return -2;
            case 3:
                continue;
            case 4:
                g_card_unused = 0;
                return -3;
            }
            break;
        case 1:
            left--;
            if (left < 0) {
                g_card_unused = 0;
                return -1;
            }
            break;
        case 2:
            left--;
            if (left < 0) {
                g_card_unused = 0;
                return -2;
            }
            break;
        case 3:
            MemCardAccept(slot);
            MemCardSync(0, &command, &result);
            switch (result) {
            case 0:
                g_card_unused = 0;
                return 0;
            case 1:
                g_card_unused = 0;
                return -1;
            case 2:
                g_card_unused = 0;
                return -2;
            case 3:
                continue;
            case 4:
                g_card_unused = 0;
                return -3;
            }
            break;
        }
        VSync(0);
    }
}

/* 0 = it is formatted now, 1 and -1 = it did not work, 2 = the card is still busy. */
s32 card_format(s32 slot) {
    s32 result = 2;
    if (card_is_done(slot, &result, 1)) {
        switch (result) {
        case 3:
            result = 1;
            break;
        case 4:
            result = MemCardFormat(slot);
            switch (result) {
            case 0:
                result = 0;
                break;
            case 1:
                result = -1;
                break;
            case 2:
            case -1:
                result = 1;
                break;
            }
            break;
        case 1:
        case 2:
            result = 1;
            break;
        default:
            result = 0;
            break;
        }
    } else {
        result = 2;
    }
    return result;
}

/* Begins to read: 0 = begun, 1 = it did not work, 2 = the card is still busy. */
s32 card_read(s32 slot, void *to, char *name, s32 blocks) {
    s32 result;
    if (card_is_done(slot, &result, 1)) {
        switch (result) {
        case 3:
            return 1;
        case 0:
            if (MemCardReadFile(slot, name, to, 0, blocks << 13)) {
                return 0;
            }
            return 1;
        default:
            return 1;
        }
    }
    return 2;
}

/* 0 = everything is read, 1 = it did not work, 2 = not yet. */
s32 card_read_done(s32 slot) {
    s32 command, result;
    s32 state = MemCardSync(1, &command, &result);
    if (state == 0) {
        return 2;
    }
    if (state == 1) {
        if (command == 3) {
            if (result == 0) {
                return 0;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}

/* Begins to write, like card_read; 3 = another card has been put in. */
s32 card_write(s32 slot, void *from, char *name, s32 blocks) {
    s32 result;
    if (card_is_done(slot, &result, 1)) {
        switch (result) {
        case 3:
            return 3;
        case 0:
            if (MemCardWriteFile(slot, name, from, 0, blocks << 13)) {
                return 0;
            }
            return 1;
        default:
            return 1;
        }
    }
    return 2;
}

s32 card_write_done(s32 slot) {
    s32 command, result;
    s32 state = MemCardSync(1, &command, &result);
    if (state == 0) {
        return 2;
    }
    if (state == 1) {
        if (command == 4) {
            if (result == 0) {
                return 0;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}

/* Which of the game's files are on the card: 1 = scores, 2 = saved game, 4 = the one for going on; or -1 to -4, see card_wait. */
s32 card_files(s32 slot) {
    DIRENTRY files[3];
    s32 found, n;
    if ((found = card_wait(slot)) == 0) {
        switch (MemCardGetDirentry(slot, g_card_names_all, files, &g_card_file_count, 0, 3)) {
        case 0:
            found = 0;
            for (n = 0; n < g_card_file_count; n++) {
                if (strcmp(g_card_name_scores, files[n].name) == 0) {
                    found |= 1;
                } else if (strcmp(g_card_name_game, files[n].name) == 0) {
                    found |= 2;
                } else if (strcmp(g_card_name_go_on, files[n].name) == 0) {
                    found |= 4;
                }
            }
            return found;
        case 1:
            found = -1;
            break;
        case 2:
            found = -2;
            break;
        case 4:
            found = -3;
            break;
        default:
            found = -4;
            break;
        }
    }
    return found;
}

/* Makes a file: 0 = done, 1 = no card, 2 = not formatted, 3 = it is there already, 4 = no room. */
s32 card_make_scores(void) {
    switch (MemCardCreateFile(0, g_card_name_scores, 1)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 4:
        return 2;
    case 6:
        return 3;
    case 7:
        return 4;
    }
    return -1;
}

s32 card_write_scores(void *from) {
    memcpy(from, g_save_title_scores, 0x200);
    return card_write(0, from, g_card_name_scores, 1);
}

s32 card_read_scores(void *to) {
    return card_read(0, to, g_card_name_scores, 1);
}

/* 0 = the checksum is right. */
s32 card_check_scores(ScoreFile *file) {
    s32 sum = checksum((u8 *)&file->checksum, 0xdc0);
    if (file->checksum == sum) {
        return 0;
    }
    return 1;
}

/* Fifty empty places. */
void scores_clear(void) {
    Score *score = SCORES->scores;
    u32 left;
    u16 n;
    u8 *name;
    for (left = 50, n = 0; n < 50; left--, n++) {
        name = score->name;
        *name++ = 0;
        *name++ = 0;
        *name++ = 0;
        *name++ = 0;
        *name++ = 0;
        *name = 0xff;
        score->level = 1;
        score->experience = 0;
        score->tries = 0;
        score->region = 0;
        score->fate = 0xff;
        score->time = 0x14996ff;
        score++;
    }
}

/* Everything as on the first day: scores, settings, what has been seen, and the chest. */
void scores_file_new(void) {
    ScoreFile *file;
    u16 n;
    scores_clear();
    file = SHARED;
    file = (ScoreFile *)((u8 *)file + SCORES_AT);
    file->version = 803;
    file->remember_place = 0;
    file->mono = g_mono;
    file->music_volume = 6;
    file->effects_volume = 6;
    file->unused_20e = 0;
    file->last_ending = 0;
    file->motor_off = 0;
    file->marks[0] = 7;
    file->buttons[0] = g_buttons_first[0];
    file->buttons[1] = g_buttons_first[1];
    file->buttons[2] = g_buttons_first[2];
    file->buttons[3] = g_buttons_first[3];
    file->buttons[4] = g_buttons_first[4];
    *(s32 *)0x8010b808 = 5038;
    for (n = 0; n < 2200; n++) {
        ((u8 *)0x8010bf10)[n] = 0;
    }
    for (n = 0; n < 40; n++) {
        ((u8 *)0x8010c7a8)[n] = 0;
    }
    *(u16 *)0x8010bf0c = 5;
    file->checksum = checksum((u8 *)&file->checksum, 0xdc0);
    memcpy(file, g_save_title_scores, 0x200);
}

void scores_file_close(void) {
    SCORES->checksum = checksum((u8 *)&SCORES->checksum, 0xdc0);
    memcpy(SCORES, g_save_title_scores, 0x200);
}

s32 card_make_go_on(void) {
    switch (MemCardCreateFile(0, g_card_name_go_on, 1)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 4:
        return 2;
    case 6:
        return 3;
    case 7:
        return 4;
    }
    return -1;
}

s32 card_write_go_on(void *from) {
    memcpy(from, g_save_title_go_on, 0x200);
    return card_write(0, from, g_card_name_go_on, 1);
}

s32 card_read_go_on(void *to) {
    return card_read(0, to, g_card_name_go_on, 1);
}

s32 card_check_game(SaveFile *file) {
    s32 sum = checksum((u8 *)&file->checksum, 0x1318);
    if (file->checksum == sum) {
        return 0;
    }
    return 1;
}

s32 card_delete_go_on(void) {
    if (MemCardDeleteFile(0, g_card_name_go_on) == 0) {
        return 0;
    }
    return 1;
}

s32 card_delete_game(void) {
    if (MemCardDeleteFile(0, g_card_name_game) == 0) {
        return 0;
    }
    return 1;
}

s32 card_make_game(void) {
    switch (MemCardCreateFile(0, g_card_name_game, 1)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 4:
        return 2;
    case 6:
        return 3;
    case 7:
        return 4;
    }
    return -1;
}

s32 card_write_game(void *from) {
    memcpy(from, g_save_title_game, 0x200);
    return card_write(0, from, g_card_name_game, 1);
}

s32 card_read_game(void *to) {
    return card_read(0, to, g_card_name_game, 1);
}

/* The player has heard a text that counts for the list of texts in the title program. */
s32 text_mark_heard(u32 number) {
    u8 place = 7 - (number & 7);
    u8 bit = 1;
    bit <<= place;
    SCORES->cards_seen[(u8)(number >> 3)] |= bit;
}
