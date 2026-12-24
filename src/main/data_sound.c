#include "sound_tables.h"

/* The sounds: banks of samples, sequences, what is heard where. (voice.c) */

extern Sample g_bank_10_samples[];
extern Sample g_bank_14_samples[];
extern Sample g_bank_17_samples[];
extern Sample g_bank_1d_samples[];
extern Sample g_bank_20_samples[];
extern Sample g_bank_21_samples[];
extern Sample g_bank_23_samples[];
extern Sample g_bank_25_samples[];
extern u16 g_sample_sizes_16[];
extern u16 g_sample_sizes_20[];
extern u16 g_sample_sizes_23[];
extern u16 g_sample_sizes_29[];
extern u16 g_sample_sizes_31[];
extern u16 g_sample_sizes_32[];
extern u16 g_sample_sizes_33[];
extern u16 g_sample_sizes_35[];
extern u16 g_sample_sizes_37[];

/* The samples of each bank: how important, and how many voices. */
static Sample s_bank_01_samples[51] = {
    {2, 0}, {2, 0}, {2, 0}, {2, 0}, {1, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 0},
    {2, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 1}, {3, 0}, {1, 0}, {1, 0}, {1, 3}, {1, 0}, {1, 1}, {1, 0},
    {2, 3}, {2, 1}, {2, 0}, {1, 0}, {1, 0}, {1, 0}, {2, 0}, {2, 0}, {3, 1}, {2, 0}, {2, 0}, {2, 0},
    {2, 0}, {2, 0}, {1, 0}, {1, 0}, {5, 0}, {0, 0}, {0, 0}, {0, 1}, {5, 1}, {3, 1}, {3, 1}, {3, 1},
    {5, 1}, {2, 1}, {1, 0},
};

static Sample s_bank_26_samples[4] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}};
static Sample s_bank_27_samples[4] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}};
static Sample s_bank_02_samples[4] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}};
static Sample s_bank_03_samples[7] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {1, 1}, {2, 1}, {2, 1}};
static Sample s_bank_04_samples[4] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}};
static Sample s_bank_05_samples[4] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}};
static Sample s_bank_06_samples[5] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {1, 1}};
static Sample s_bank_07_samples[8] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {7, 1}, {7, 1}, {1, 1}, {4, 1}};
static Sample s_bank_08_samples[7] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {7, 1}, {7, 1}, {4, 1}};
static Sample s_bank_09_samples[7] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {7, 1}, {7, 1}, {4, 1}};
static Sample s_bank_0a_samples[5] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {4, 1}};
static Sample s_bank_0b_samples[5] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {1, 1}};
static Sample s_bank_0c_samples[7] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {7, 1}, {7, 1}, {1, 1}};
static Sample s_bank_0d_samples[5] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}, {1, 1}};
static Sample s_bank_0e_samples[4] = {{7, 1}, {7, 1}, {7, 1}, {7, 1}};
static Sample s_bank_0f_samples[4] = {{0, 2}, {0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_11_samples[3] = {{0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_12_samples[4] = {{0, 2}, {0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_13_samples[3] = {{0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_15_samples[3] = {{0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_16_samples[3] = {{0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_18_samples[4] = {{0, 2}, {0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_19_samples[5] = {{0, 2}, {0, 2}, {0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_1a_samples[4] = {{0, 2}, {0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_1b_samples[4] = {{0, 2}, {0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_1c_samples[3] = {{0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_1e_samples[3] = {{0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_1f_samples[3] = {{0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_22_samples[3] = {{0, 2}, {0, 2}, {0, 2}};
static Sample s_bank_24_samples[3] = {{0, 2}, {0, 2}, {0, 2}};

/* The sound banks: the file, and its samples. */
BankFile g_bank_files[50] = {
    {0x0, 0},  /* 00 */
    {0x79, s_bank_01_samples},  /* 01: SEC/SEA00.VB */
    {0x7c, s_bank_02_samples},  /* 02: SEC/SEC01.VB */
    {0x7d, s_bank_03_samples},  /* 03: SEC/SEC02.VB */
    {0x7e, s_bank_04_samples},  /* 04: SEC/SEC03.VB */
    {0x7f, s_bank_05_samples},  /* 05: SEC/SEC04.VB */
    {0x80, s_bank_06_samples},  /* 06: SEC/SEC05.VB */
    {0x81, s_bank_07_samples},  /* 07: SEC/SEC06.VB */
    {0x82, s_bank_08_samples},  /* 08: SEC/SEC07.VB */
    {0x83, s_bank_09_samples},  /* 09: SEC/SEC08.VB */
    {0x84, s_bank_0a_samples},  /* 0a: SEC/SEC09.VB */
    {0x85, s_bank_0b_samples},  /* 0b: SEC/SEC10.VB */
    {0x86, s_bank_0c_samples},  /* 0c: SEC/SEC11.VB */
    {0x87, s_bank_0d_samples},  /* 0d: SEC/SEC12.VB */
    {0x88, s_bank_0e_samples},  /* 0e: SEC/SEC13.VB */
    {0x8b, s_bank_0f_samples},  /* 0f: SEE/SEE00.VB */
    {0x8c, g_bank_10_samples},  /* 10: SEE/SEE01.VB */
    {0x8d, s_bank_11_samples},  /* 11: SEE/SEE02.VB */
    {0x8e, s_bank_12_samples},  /* 12: SEE/SEE03.VB */
    {0x8f, s_bank_13_samples},  /* 13: SEE/SEE04.VB */
    {0x90, g_bank_14_samples},  /* 14: SEE/SEE05.VB */
    {0x91, s_bank_15_samples},  /* 15: SEE/SEE06.VB */
    {0x92, s_bank_16_samples},  /* 16: SEE/SEE07.VB */
    {0x93, g_bank_17_samples},  /* 17: SEE/SEE08.VB */
    {0x94, s_bank_18_samples},  /* 18: SEE/SEE09.VB */
    {0x95, s_bank_19_samples},  /* 19: SEE/SEE10.VB */
    {0x96, s_bank_1a_samples},  /* 1a: SEE/SEE11.VB */
    {0x97, s_bank_1b_samples},  /* 1b: SEE/SEE12.VB */
    {0x98, s_bank_1c_samples},  /* 1c: SEE/SEE13.VB */
    {0x99, g_bank_1d_samples},  /* 1d: SEE/SEE14.VB */
    {0x9a, s_bank_1e_samples},  /* 1e: SEE/SEE15.VB */
    {0x9b, s_bank_1f_samples},  /* 1f: SEE/SEE16.VB */
    {0x9c, g_bank_20_samples},  /* 20: SEE/SEE17.VB */
    {0x9d, g_bank_21_samples},  /* 21: SEE/SEE18.VB */
    {0x9e, s_bank_22_samples},  /* 22: SEE/SEE19.VB */
    {0x9f, g_bank_23_samples},  /* 23: SEE/SEE20.VB */
    {0xa0, s_bank_24_samples},  /* 24: SEE/SEE21.VB */
    {0x8a, g_bank_25_samples},  /* 25: SEC/SEESP.VB */
    {0x89, s_bank_26_samples},  /* 26: SEC/SECFF.VB */
    {0x7b, s_bank_27_samples},  /* 27: SEC/SEC00.VB */
    {0xc, 0},  /* 28: BGM/XA01.XA */
    {0x0, 0},  /* 29 */
    {0x2, 0},  /* 2a: BGM/XA03.XA */
    {0x4, 0},  /* 2b: BGM/XA02.XA */
    {0x10, 0},  /* 2c: BGM/XA03.XA */
    {0x12, 0},  /* 2d: BGM/XA03.XA */
    {0x8, 0},  /* 2e: BGM/XA03.XA */
    {0x6, 0},  /* 2f: BGM/XA01.XA */
    {0xe, 0},  /* 30: BGM/XA03.XA */
    {0x14, 0},  /* 31: BGM/XA03.XA */
};

/* Sounds that play a sequence. */
Effect g_effects[189] = {
    {0, 13, 0, 1}, {0, 13, 1, 1}, {0, 13, 2, 1}, {0, 13, 3, 1}, {1, 0, 0, 5}, {1, 0, 1, 3}, {2, 0, 2, 3}, {1, 0, 3, 1},
    {2, 0, 4, 3}, {2, 0, 5, 4}, {2, 0, 6, 3}, {2, 0, 7, 5}, {1, 0, 8, 5}, {2, 0, 9, 5}, {1, 0, 10, 3}, {2, 0, 11, 1},
    {1, 0, 12, 3}, {2, 0, 13, 1}, {1, 1, 0, 5}, {2, 1, 1, 5}, {1, 1, 2, 5}, {2, 1, 3, 5}, {1, 1, 4, 1}, {2, 1, 5, 5},
    {1, 1, 6, 1}, {2, 1, 7, 1}, {1, 1, 8, 1}, {2, 1, 9, 1}, {1, 1, 10, 1}, {2, 1, 11, 1}, {1, 1, 12, 3}, {2, 1, 13, 1},
    {1, 2, 0, 1}, {2, 2, 1, 1}, {1, 2, 2, 2}, {2, 2, 3, 5}, {2, 2, 4, 4}, {2, 2, 5, 1}, {2, 2, 6, 1}, {2, 2, 7, 2},
    {2, 2, 8, 1}, {2, 2, 9, 1}, {1, 2, 10, 1}, {2, 2, 11, 1}, {2, 2, 12, 1}, {2, 2, 13, 5}, {1, 3, 0, 5}, {2, 3, 1, 5},
    {3, 3, 2, 5}, {3, 3, 3, 5}, {1, 3, 4, 5}, {2, 3, 5, 5}, {1, 3, 6, 5}, {3, 3, 7, 5}, {4, 3, 8, 5}, {3, 3, 9, 5},
    {4, 3, 10, 5}, {2, 3, 11, 5}, {3, 3, 12, 5}, {4, 3, 13, 5}, {4, 4, 0, 5}, {2, 4, 1, 4}, {3, 4, 2, 5}, {3, 4, 3, 5},
    {4, 4, 4, 5}, {2, 4, 5, 5}, {1, 4, 6, 5}, {2, 4, 7, 2}, {1, 4, 8, 5}, {2, 4, 9, 5}, {3, 4, 10, 5}, {4, 4, 11, 5},
    {1, 4, 12, 5}, {2, 4, 13, 5}, {1, 5, 0, 5}, {2, 5, 1, 5}, {1, 5, 2, 5}, {2, 5, 3, 5}, {1, 5, 4, 5}, {2, 5, 5, 5},
    {1, 5, 6, 5}, {2, 5, 7, 1}, {1, 5, 8, 5}, {2, 5, 9, 5}, {1, 5, 10, 5}, {2, 5, 11, 5}, {1, 5, 12, 5}, {1, 5, 13, 5},
    {1, 6, 0, 5}, {2, 6, 1, 5}, {1, 6, 2, 5}, {2, 6, 3, 5}, {1, 6, 4, 5}, {2, 6, 5, 5}, {1, 6, 6, 5}, {2, 6, 7, 5},
    {1, 6, 8, 5}, {2, 6, 9, 5}, {2, 6, 10, 4}, {2, 6, 11, 5}, {1, 6, 12, 5}, {2, 6, 13, 5}, {2, 7, 0, 4}, {2, 7, 1, 5},
    {1, 7, 2, 5}, {2, 7, 3, 5}, {1, 7, 4, 5}, {2, 7, 5, 5}, {1, 7, 6, 5}, {2, 7, 7, 5}, {1, 7, 8, 5}, {2, 7, 9, 5},
    {1, 7, 10, 5}, {2, 7, 11, 3}, {1, 7, 12, 5}, {2, 7, 13, 5}, {1, 8, 0, 5}, {2, 8, 1, 5}, {1, 8, 2, 5}, {2, 8, 3, 5},
    {1, 8, 4, 5}, {2, 8, 5, 5}, {1, 8, 6, 5}, {2, 8, 7, 5}, {2, 8, 8, 6}, {2, 8, 9, 5}, {1, 8, 10, 5}, {2, 8, 11, 5},
    {1, 8, 12, 5}, {2, 8, 13, 5}, {1, 9, 0, 5}, {1, 9, 1, 5}, {2, 9, 2, 5}, {1, 9, 3, 5}, {2, 9, 4, 5}, {1, 9, 5, 5},
    {2, 9, 6, 5}, {1, 9, 7, 5}, {2, 9, 8, 5}, {1, 9, 9, 5}, {2, 9, 10, 5}, {1, 9, 11, 5}, {2, 9, 12, 5}, {1, 9, 13, 5},
    {2, 10, 0, 5}, {1, 10, 1, 5}, {2, 10, 2, 5}, {1, 10, 3, 5}, {1, 10, 4, 5}, {1, 10, 5, 5}, {2, 10, 6, 5}, {1, 10, 7, 5},
    {2, 10, 8, 5}, {1, 10, 9, 5}, {1, 10, 10, 5}, {1, 10, 11, 5}, {2, 10, 12, 5}, {1, 10, 13, 5}, {2, 11, 0, 5}, {1, 11, 1, 5},
    {2, 11, 2, 6}, {1, 11, 3, 6}, {2, 11, 4, 5}, {1, 11, 5, 5}, {2, 11, 6, 5}, {1, 11, 7, 5}, {2, 11, 8, 1}, {1, 11, 9, 5},
    {2, 11, 10, 5}, {1, 11, 11, 3}, {2, 11, 12, 5}, {1, 11, 13, 5}, {2, 12, 0, 1}, {2, 12, 1, 5}, {3, 12, 2, 5}, {4, 12, 3, 5},
    {3, 12, 4, 5}, {4, 12, 5, 5}, {3, 12, 6, 5}, {4, 12, 7, 5}, {3, 12, 8, 5}, {2, 12, 9, 3}, {4, 12, 10, 5}, {2, 12, 11, 1},
    {4, 12, 0, 5}, {4, 12, 1, 5}, {4, 12, 2, 5}, {4, 12, 3, 5}, {3, 12, 4, 5},
};

u8 g_effect_times[192] = {
    255, 255, 255, 255, 255, 8, 6, 19, 5, 2, 5, 16, 8, 27, 21, 13, 32, 14, 30, 16, 12, 20, 32, 8,
    22, 8, 24, 16, 14, 12, 16, 30, 40, 18, 6, 8, 8, 78, 12, 8, 16, 8, 22, 38, 10, 6, 6, 6,
    255, 255, 6, 6, 6, 255, 255, 255, 255, 32, 255, 255, 255, 121, 255, 255, 255, 5, 8, 8, 16, 10, 255, 255,
    255, 255, 38, 10, 10, 255, 10, 38, 170, 24, 255, 255, 12, 6, 24, 30, 255, 255, 16, 255, 29, 26, 42, 14,
    38, 40, 136, 20, 18, 255, 50, 20, 20, 16, 12, 10, 10, 30, 26, 40, 84, 255, 20, 12, 24, 24, 255, 26,
    255, 12, 18, 10, 32, 255, 255, 12, 255, 12, 16, 14, 14, 8, 8, 36, 14, 12, 10, 40, 58, 14, 14, 20,
    255, 10, 14, 8, 12, 12, 20, 20, 36, 18, 16, 255, 255, 255, 50, 34, 10, 34, 10, 10, 10, 20, 16, 6,
    8, 26, 12, 22, 22, 34, 255, 255, 255, 255, 255, 255, 255, 23, 255, 15, 255, 255, 255, 255, 255, 0, 0, 0,
};

/* Which sounds of the list below the rooms of a floor have, 16 for every floor. */
static u8 s_room_sounds_0[1][16] = {{5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

static u8 s_room_sounds_1[33][16] = {
    {28, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {23, 24, 0, 2, 0, 0, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0}, {23, 24, 0, 2, 0, 0, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {29, 0, 0, 0, 25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 6, 7, 26, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 6, 7, 26, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 8, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {10, 0, 0, 11, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0}, {27, 32, 33, 31, 0, 0, 14, 0, 0, 0, 15, 0, 0, 0, 0, 0},
    {27, 32, 33, 31, 0, 0, 14, 0, 0, 0, 15, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {16, 0, 0, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 19, 20, 21, 0, 22, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {16, 0, 0, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 19, 20, 21, 0, 22, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

static u8 s_room_sounds_2[1][16] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
static u8 s_room_sounds_3[1][16] = {{30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

/* ... for each part of the tower. */
u8 *g_region_room_sounds[4] = {s_room_sounds_0[0], s_room_sounds_1[0], s_room_sounds_2[0], s_room_sounds_3[0]};

/* The sounds that belong to rooms: from where to where, which, how fast it fades. */
RoomSound g_room_sound_list[52] = {
    {0x300, 0xfb80, 0x300, 0xfc80, 0xaa46, 0xc}, {0x180, 0xff80, 0x200, 0xff80, 0xaa47, 0xc}, {0x500, 0xfed7, 0x700, 0xfed7, 0xaa3f, 0x800a},
    {0x400, 0xfc49, 0x600, 0xfc49, 0xaa3f, 0x800a}, {0x3b0, 0xfa00, 0x3b0, 0xfc80, 0xaa40, 0x800a}, {0x143, 0xff4b, 0x2a5, 0xff4b, 0xaa3f, 0x800a},
    {0x143, 0xfcb7, 0x2a5, 0xfcb7, 0xaa40, 0x800a}, {0x12eb, 0xf43f, 0x12eb, 0xf8b9, 0xaab2, 0x1e}, {0x122, 0xfd43, 0x252, 0xfd43, 0xaaae, 0xd},
    {0x122, 0xff43, 0x252, 0xff43, 0xaaba, 0x14}, {0x11a, 0xfd43, 0x25e, 0xfd43, 0xaaae, 0x14}, {0x122, 0xff43, 0x26a, 0xff43, 0xaaba, 0xd},
    {0x685, 0xf918, 0x685, 0xfeba, 0xaa37, 0x800a}, {0x4fb, 0xf918, 0x4fb, 0xfec8, 0xaa3c, 0x800a}, {0x128, 0xfd05, 0x65c, 0xfd05, 0xaa37, 0x800a},
    {0x128, 0xfe7e, 0x65c, 0xfe7e, 0xaa3c, 0x800a}, {0x260, 0xfe3f, 0x5a0, 0xfe3f, 0xaab6, 0x8014}, {0x1d5, 0xfe3f, 0x53d, 0xfe3f, 0xaab6, 0x8014},
    {0x2df, 0xfd90, 0x2df, 0xfeac, 0xaabc, 0x800a}, {0xd7, 0xfd90, 0xd7, 0xfeac, 0xaab6, 0x800a}, {0x1ec, 0xff01, 0x6dc, 0xff01, 0xaa3a, 0x8014},
    {0x1d3, 0xfc79, 0x6dc, 0xfc79, 0xaa3b, 0x8014}, {0x125, 0xf905, 0x54b, 0xf905, 0xaa3a, 0x8014}, {0x280, 0xfb19, 0x280, 0xfdf1, 0xaa3c, 0x8014},
    {0x1bb, 0xfefb, 0x6fb, 0xfefb, 0xaa3a, 0x8014}, {0x1c5, 0xfc79, 0x6f1, 0xfc79, 0xaa3c, 0x8014}, {0xfd, 0xfe32, 0x255, 0xfe32, 0xaab3, 0x14},
    {0x246, 0xfd4e, 0x32a, 0xfd4e, 0xaab0, 0x14}, {0x2c2, 0xfccc, 0x2c2, 0xfdb6, 0xaabb, 0x14}, {0x25c, 0xfee4, 0x25c, 0xfd9f, 0xaabc, 0x14},
    {0x25c, 0xfa96, 0x25c, 0xfbd3, 0xaab6, 0x14}, {0x195, 0xfab8, 0x276, 0xfab8, 0xaa3b, 0x1e}, {0x270, 0xf59b, 0x270, 0xfe6b, 0xaa35, 0xa},
    {0x108, 0xf59b, 0x108, 0xfe6b, 0xaa36, 0xa}, {0x2fb, 0xfe43, 0x583, 0xfe43, 0xaa35, 0x1e}, {0x37a, 0xfaea, 0x506, 0xfaea, 0xaab6, 0x14},
    {0x595, 0xfece, 0x775, 0xfece, 0xaab6, 0x14}, {0x39f, 0xf92e, 0x3db, 0xf92e, 0xaab6, 0xa}, {0x39f, 0xf92e, 0x3db, 0xf92e, 0xaab6, 0xa},
    {0x379, 0xfd2d, 0x48d, 0xfd2d, 0xaab6, 0xa}, {0x618, 0xfce9, 0x65a, 0xfce9, 0xaa3e, 0x14}, {0x1ef, 0xf994, 0x1ef, 0xf9f4, 0xaa30, 0x801e},
    {0xa35, 0xfcf2, 0xa35, 0xfd88, 0xaab6, 0xa}, {0x845, 0xfd98, 0x845, 0xfde6, 0xaa3f, 0x14}, {0x125, 0xfd98, 0x125, 0xfde6, 0xaa40, 0x14},
    {0x240, 0xfebc, 0x44a, 0xfebc, 0xaab4, 0x1e}, {0x218, 0xfe10, 0x218, 0xfe70, 0xaa46, 0x800c}, {0x50d, 0xfd12, 0x573, 0xfd12, 0xaa47, 0x800c},
    {0x40e, 0xfc16, 0x40e, 0xfee6, 0xaa46, 0x800f}, {0xfc, 0xfc16, 0xfc, 0xfee6, 0xaa47, 0x800f}, {0x440, 0xfccc, 0x440, 0xfbbe, 0xaa46, 0x800f},
    {0x392, 0xfc3c, 0x4ee, 0xfc3c, 0xaa47, 0x800f},
};

/* The sound banks that each floor needs. */
static u16 s_region_banks_0[3][4] = {
    {0x2600, 0x2100, 0x2500, 0x0}, {0x2600, 0x2100, 0x2500, 0x2100}, {0x2600, 0x1000, 0x1400, 0x1800},
};

static u16 s_region_banks_1[39][4] = {
    {0x2700, 0x2100, 0x1800, 0x1900}, {0x200, 0x2100, 0x1900, 0x0}, {0x300, 0x2100, 0x1900, 0x0}, {0x300, 0x1e00, 0x1200, 0x1900}, {0x500, 0x2000, 0x1200, 0x1900}, {0x500, 0x1200, 0x1e00, 0x1900},
    {0x200, 0x2000, 0x1e00, 0x1200}, {0x400, 0x2000, 0x1200, 0x1800}, {0x500, 0x1e00, 0x2000, 0x1a00}, {0x500, 0x1800, 0x1e00, 0x1a00}, {0x600, 0x1e00, 0x1700, 0x1a00}, {0x600, 0x1c00, 0x1700, 0x1e00},
    {0x500, 0x1700, 0x1c00, 0x1a00}, {0x700, 0x1700, 0x1c00, 0x1f00}, {0x700, 0x1c00, 0x1b00, 0x1f00}, {0x900, 0x1b00, 0x2400, 0x1f00}, {0x900, 0x1b00, 0x2200, 0x2400}, {0x500, 0x2300, 0x2200, 0x2400},
    {0xa00, 0x1800, 0x2200, 0x1500}, {0x500, 0x1800, 0x2200, 0x1000}, {0xb00, 0x1800, 0x1500, 0x2200}, {0x500, 0x1800, 0x1300, 0x1000}, {0xc00, 0x1300, 0x2100, 0x1500}, {0x500, 0xf00, 0x1300, 0x1000},
    {0xa00, 0xf00, 0x1300, 0x1100}, {0x500, 0xf00, 0x1100, 0x2100}, {0xb00, 0xf00, 0x1100, 0x1d00}, {0x500, 0x1400, 0x1100, 0x1d00}, {0xc00, 0x1200, 0x1400, 0x1600}, {0xd00, 0x1200, 0x1d00, 0x1600},
    {0x500, 0x1400, 0x1d00, 0x1600}, {0xd00, 0x1100, 0x1d00, 0x1600}, {0xe00, 0x0, 0x0, 0x0}, {0xd00, 0x1000, 0x1e00, 0x2400}, {0xd00, 0x1300, 0xf00, 0x1600}, {0x700, 0x1700, 0x1c00, 0x1f00},
    {0x700, 0x1c00, 0x1b00, 0x1f00}, {0x900, 0x1b00, 0x2300, 0x1f00}, {0x900, 0x1b00, 0x2200, 0x2400},
};

static u16 s_region_banks_2[13][4] = {
    {0x2700, 0x2100, 0x0, 0x0}, {0x2700, 0x2100, 0x1200, 0x2000}, {0x2700, 0x2100, 0x1200, 0x1900}, {0x2700, 0x2100, 0x1900, 0x0}, {0x2700, 0x1200, 0x1e00, 0x1900}, {0x2700, 0x2000, 0x1e00, 0x1a00},
    {0x2700, 0x1e00, 0x1800, 0x1c00}, {0x2700, 0x1e00, 0x1800, 0x2400}, {0x2700, 0x2300, 0x2400, 0x1500}, {0x2700, 0x1e00, 0x1300, 0xf00}, {0x2700, 0x1300, 0xf00, 0x1000}, {0x2700, 0x1000, 0x1100, 0x1400},
    {0x2700, 0x1100, 0x1400, 0x1d00},
};

static u16 s_region_banks_3[1][4] = {{0x2700, 0x0, 0x0, 0x0}};
u16 *g_region_banks[4] = {s_region_banks_0[0], s_region_banks_1[0], s_region_banks_2[0], s_region_banks_3[0]};

/* How loud each step of the settings is. */
u8 g_effect_volumes[8] = {0, 18, 35, 50, 60, 70, 85, 100};

u8 g_sample_volumes[8] = {0, 18, 35, 50, 60, 70, 85, 100};
u8 g_cd_volumes[8] = {0, 18, 35, 50, 60, 70, 85, 100};

/* The file with the sequences: how many each piece has, and where it is. */
u8 g_piece_counts[16] = {14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 12, 4, 0, 0};

s32 g_piece_offsets[14] = {
    0, 0x1108, 0x282f, 0x3f12, 0x4ad7, 0x5413, 0x672c, 0x83f4, 0x9430, 0xa6ee, 0xafb1, 0xd07b, 0xe057, 0xf756,
};

/* How long the samples of each bank are. */
u16 g_sample_sizes_0[52] = {
    0, 0x5a0, 0x6a0, 0x2a0, 0x4a0, 0x3e0, 0x7f0, 0xbc0, 0x820, 0x800, 0x810, 0xae0, 0x8d0, 0x710, 0x660, 0x3a0,
    0x4d0, 0x1210, 0x820, 0x3c0, 0x850, 0x1b50, 0x19b0, 0x1c00, 0xb20, 0x19d0, 0x2440, 0x530, 0x1850, 0xee0, 0x11d0, 0x7c0,
    0x530, 0x1700, 0x940, 0x8d0, 0x560, 0x6f0, 0x470, 0x1b40, 0xf80, 0x1670, 0x23c0, 0x1a50, 0x1a20, 0x640, 0xc20, 0x730,
    0x320, 0x700, 0x1660, 0x1800,
};

static u16 s_sample_sizes_2[4] = {0x18c0, 0x18c0, 0x18e0, 0x18e0};
static u16 s_sample_sizes_3[7] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x3c0, 0x19f0, 0x1bb0};
static u16 s_sample_sizes_4[4] = {0x18c0, 0x18c0, 0x18e0, 0x18e0};
static u16 s_sample_sizes_5[4] = {0x18c0, 0x18c0, 0x18e0, 0x18e0};
static u16 s_sample_sizes_6[5] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x1f50};
static u16 s_sample_sizes_7[8] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x12e0, 0x12e0, 0x1f50, 0x3370};
static u16 s_sample_sizes_8[7] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x1490, 0x1490, 0x3370};
static u16 s_sample_sizes_9[7] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x12e0, 0x12e0, 0x3370};
static u16 s_sample_sizes_10[5] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x3370};
static u16 s_sample_sizes_11[5] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x8a0};
static u16 s_sample_sizes_12[5] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x8a0};
static u16 s_sample_sizes_13[5] = {0x18c0, 0x18c0, 0x18e0, 0x18e0, 0x8a0};
static u16 s_sample_sizes_14[4] = {0x18c0, 0x18c0, 0x18e0, 0x18e0};
static u16 s_sample_sizes_15[4] = {0x1670, 0x8a0, 0x1120, 0x2a20};
static u16 s_sample_sizes_17[3] = {0x6ea0, 0x8a0, 0x2fe0};
static u16 s_sample_sizes_18[3] = {0x7f0, 0x35d0, 0x8a0};
static u16 s_sample_sizes_19[3] = {0x1000, 0x3220, 0x2f80};
static u16 s_sample_sizes_21[3] = {0x2a60, 0x5af0, 0x1540};
static u16 s_sample_sizes_22[3] = {0x2f00, 0x1120, 0x2c60};
static u16 s_sample_sizes_24[4] = {0x4010, 0x1fd0, 0x8a0, 0xfd0};
static u16 s_sample_sizes_25[5] = {0xa50, 0x1000, 0x10e0, 0x2ef0, 0x8a0};
static u16 s_sample_sizes_26[4] = {0x7e0, 0xa50, 0x2b90, 0x1bd0};
static u16 s_sample_sizes_27[4] = {0x35f0, 0x1690, 0x8a0, 0x2410};
static u16 s_sample_sizes_28[3] = {0x2540, 0xd70, 0x2d20};
static u16 s_sample_sizes_30[3] = {0x3660, 0x8a0, 0x1330};
static u16 s_sample_sizes_34[3] = {0x3160, 0x1d70, 0x38f0};
static u16 s_sample_sizes_36[3] = {0x36b0, 0x2870, 0x1d70};
static u16 s_sample_sizes_38[4] = {0x18c0, 0x18c0, 0x18e0, 0x18e0};
static u16 s_sample_sizes_39[4] = {0x18c0, 0x18c0, 0x18e0, 0x18e0};

u16 *g_sample_sizes[39] = {
    g_sample_sizes_0, s_sample_sizes_2, s_sample_sizes_3, s_sample_sizes_4, s_sample_sizes_5, s_sample_sizes_6,
    s_sample_sizes_7, s_sample_sizes_8, s_sample_sizes_9, s_sample_sizes_10, s_sample_sizes_11, s_sample_sizes_12,
    s_sample_sizes_13, s_sample_sizes_14, s_sample_sizes_15, g_sample_sizes_16, s_sample_sizes_17, s_sample_sizes_18,
    s_sample_sizes_19, g_sample_sizes_20, s_sample_sizes_21, s_sample_sizes_22, g_sample_sizes_23, s_sample_sizes_24,
    s_sample_sizes_25, s_sample_sizes_26, s_sample_sizes_27, s_sample_sizes_28, g_sample_sizes_29, s_sample_sizes_30,
    g_sample_sizes_31, g_sample_sizes_32, g_sample_sizes_33, s_sample_sizes_34, g_sample_sizes_35, s_sample_sizes_36,
    g_sample_sizes_37, s_sample_sizes_38, s_sample_sizes_39,
};

/* Music from the CD: file and channel. */
CdTrack g_cd_tracks[10] = {{2, 1}, {1, 0}, {0, 2}, {0, 3}, {1, 1}, {1, 3}, {2, 0}, {1, 2}, {0, 1}, {0, 0}};

/* For the direction a sound comes from; g_angle_steps_too is the same again. */
s16 g_angle_steps[32] = {
    3, 9, 15, 22, 28, 34, 41, 47, 54, 60, 67, 74, 81, 88, 95, 102,
    109, 117, 124, 132, 140, 149, 157, 166, 175, 185, 194, 204, 215, 226, 237, 249,
};

u8 g_room_sound_pairs[34][2] = {
    {1, 2}, {3, 0}, {4, 5}, {6, 7}, {8, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 17}, {0, 18}, {0, 0}, {21, 22}, {0, 0}, {0, 0}, {0, 27}, {28, 0},
    {0, 31}, {0, 32}, {33, 34}, {0, 36}, {0, 37}, {0, 38}, {0, 39}, {0, 40}, {41, 0}, {0, 0}, {0, 43}, {44, 45}, {46, 0}, {47, 48}, {49, 50}, {51, 52}, {0, 0},
};
