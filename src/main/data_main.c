#include "main.h"
#include "globals.h"
#include "model.h"
#include "tables.h"
#include "main_tables.h"

/* The numbers of the main program, in the order they have on the disc. */

extern void bone_arrow_hit(), bone_blasting_hit(), bone_body_fluid_hit(), bone_confusion_hit();
extern void bone_darkness_hit(), bone_dead_hit(), bone_exhaustion_hit(), bone_faster_steps_hit();
extern void bone_identifying_hit(), bone_invincibility_hit(), bone_lust_hit(), bone_paralysis_hit();
extern void bone_poison_hit(), bone_rotten_flesh_hit(), bone_same_floor_hit(), bone_stomach_ache_hit();
extern void box_blasting_hit(), box_boxes_hit(), box_defencelessness_hit(), box_double_edged_hit();
extern void box_flesh_hit(), box_glass_a_hit(), box_glass_b_hit(), box_glass_c_hit(), box_hungry_hit();
extern void box_revolution_hit(), box_stomach_ache_hit(), box_uncertainty_hit(), box_wonderful_hit();
extern void fluid_antidote_hit(), fluid_armour_hit(), fluid_attack_and_defence_hit(), fluid_attack_hit();
extern void fluid_calming_hit(), fluid_culture_hit(), fluid_degeneration_hit(), fluid_evolution_hit();
extern void fluid_eyeball_hit(), fluid_hope_hit(), fluid_identifying_hit(), fluid_insect_hit();
extern void fluid_liveliness_hit(), fluid_nourishing_hit(), fluid_recovery_a_hit(), fluid_recovery_ad_hit();
extern void fluid_recovery_d_hit(), fluid_recovery_dx_hit(), fluid_revolution_hit(), fluid_special_hit();
extern void fluid_waste_hit(), item_hit(), parasite_identifying_hit(), sword_explosions_hit();
extern void sword_heaven_earth_hit(), sword_repeated_hit(), sword_storms_hit(), sword_three_points_hit();
extern void sword_waves_hit(), torturer_absorption(), torturer_bent_back(), torturer_big_blasts();
extern void torturer_blasts(), torturer_confusion(), torturer_darkness(), torturer_decay(), torturer_exhaustion();
extern void torturer_flames(), torturer_flight(), torturer_freezing(), torturer_gathering(), torturer_halving();
extern void torturer_hearts(), torturer_lightning(), torturer_lust(), torturer_nameless(), torturer_paralysis();
extern void torturer_poison(), torturer_recovery(), torturer_revolution(), torturer_rotten_flesh();
extern void torturer_stomach_ache(), torturer_storms(), trap_ageing(), trap_any_status(), trap_big_blasts();
extern void trap_blasts(), trap_confusion(), trap_corrosion(), trap_darkness(), trap_flames(), trap_flight();
extern void trap_food(), trap_freezing(), trap_health_and_vitality(), trap_lightning(), trap_lost_brands();
extern void trap_lust(), trap_recovery(), trap_scattering(), trap_self_destruction(), trap_stomach_ache();
extern void trap_storms(), trap_turning_over(), trap_vanishing();
extern u8 *g_name_eliza[];
extern u8 *g_name_alice[];
extern u8 *g_name_archangel[];
extern u8 *g_name_koriel[];
extern u8 *g_name_doctor_angelicus[];
extern u8 *g_name_worker_angel[];
extern u8 *g_name_mind_reader[];
extern u8 *g_name_sentry_angel[];
extern u8 *g_name_coffin_man[];
extern u8 *g_name_boxbearer[];
extern u8 *g_name_longneck[];
extern u8 *g_name_horned_girl[];
extern u8 *g_name_bagged_one[];
extern u8 *g_name_research_angel[];
extern u8 *g_name_cursebringer[];
extern u8 *g_name_collector[];

/* Where the programs go: GAME.BIN and MOVIE.BIN, then all the others. */
void *g_program_places[68] = {
    (void *)0x800cc200, (void *)0x800cc200, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000, (void *)0x8010e000,
    (void *)0x8010e000, (void *)0x8010e000,
};

/* A whole turn in 256 steps; 4096 = 1. */
s16 g_sines[256] = {
    0, 100, 200, 301, 401, 501, 601, 700, 799, 897, 995, 1092, 1189, 1284, 1379, 1474,
    1567, 1659, 1751, 1841, 1930, 2018, 2105, 2191, 2275, 2358, 2439, 2519, 2598, 2675, 2750, 2824,
    2896, 2966, 3034, 3101, 3166, 3229, 3289, 3348, 3405, 3460, 3513, 3563, 3612, 3658, 3702, 3744,
    3784, 3821, 3856, 3889, 3919, 3947, 3973, 3996, 4017, 4035, 4051, 4065, 4076, 4084, 4091, 4094,
    4096, 4094, 4091, 4084, 4076, 4065, 4051, 4035, 4017, 3996, 3973, 3947, 3919, 3889, 3856, 3821,
    3784, 3744, 3702, 3658, 3612, 3563, 3513, 3460, 3405, 3348, 3289, 3229, 3166, 3101, 3034, 2966,
    2896, 2824, 2750, 2675, 2598, 2519, 2439, 2358, 2275, 2191, 2105, 2018, 1930, 1841, 1751, 1659,
    1567, 1474, 1379, 1284, 1189, 1092, 995, 897, 799, 700, 601, 501, 401, 301, 200, 100,
    0, -100, -200, -301, -401, -501, -601, -700, -799, -897, -995, -1092, -1189, -1284, -1379, -1474,
    -1567, -1659, -1751, -1841, -1930, -2018, -2105, -2191, -2275, -2358, -2439, -2519, -2598, -2675, -2750, -2824,
    -2896, -2966, -3034, -3101, -3166, -3229, -3289, -3348, -3405, -3460, -3513, -3563, -3612, -3658, -3702, -3744,
    -3784, -3821, -3856, -3889, -3919, -3947, -3973, -3996, -4017, -4035, -4051, -4065, -4076, -4084, -4091, -4094,
    -4096, -4094, -4091, -4084, -4076, -4065, -4051, -4035, -4017, -3996, -3973, -3947, -3919, -3889, -3856, -3821,
    -3784, -3744, -3702, -3658, -3612, -3563, -3513, -3460, -3405, -3348, -3289, -3229, -3166, -3101, -3034, -2966,
    -2896, -2824, -2750, -2675, -2598, -2519, -2439, -2358, -2275, -2191, -2105, -2018, -1930, -1841, -1751, -1659,
    -1567, -1474, -1379, -1284, -1189, -1092, -995, -897, -799, -700, -601, -501, -401, -301, -200, -100,
};

s16 g_angle_steps_too[32] = {
    3, 9, 15, 22, 28, 34, 41, 47, 54, 60, 67, 74, 81, 88, 95, 102,
    109, 117, 124, 132, 140, 149, 157, 166, 175, 185, 194, 204, 215, 226, 237, 249,
};

/* Which ways to try, one after another. */
u16 g_turns_straight[4] = {0, 0x40, 0xc0, 0x80};

u16 g_turns_corner[4] = {0, 0xc0, 0x40, 0x80};

/* What is forgotten when a new game begins: byte n in the record of a character (docs/characters.md). */
#define OF(who, n) ((u8 *)0x800bf6c0 + ((who) - 50) * 0x44 + (n))
u8 *g_bytes_to_clear[48] = {
    OF(77, 0x6), OF(77, 0x7), OF(59, 0x7), OF(59, 0xa), OF(59, 0xb), OF(60, 0x8), OF(60, 0x9), OF(60, 0xa),
    OF(62, 0x9), OF(62, 0x10), OF(62, 0x11), OF(62, 0x12), OF(62, 0x13), OF(63, 0x8), OF(63, 0xa), OF(64, 0xa),
    OF(52, 0xe), OF(52, 0xf), OF(52, 0x11), OF(52, 0x13), OF(58, 0xa), OF(58, 0xb), OF(58, 0xe), OF(56, 0x8),
    OF(56, 0xb), OF(56, 0xc), OF(54, 0x6), OF(65, 0x4), OF(65, 0x6), OF(70, 0x5), OF(70, 0x6), OF(70, 0xa),
    OF(76, 0x7), OF(76, 0xc), OF(66, 0x8), OF(66, 0xc), OF(50, 0x8), OF(50, 0xa), OF(53, 0x6), OF(53, 0x7),
    OF(51, 0x7), OF(69, 0x5), OF(69, 0xa), OF(69, 0xd), OF(69, 0xe), OF(67, 0x4), OF(67, 0x5), OF(78, 0x8),
};

u16 g_message_fonts[4] = {168, 190, 212, 234};
s32 g_shakes[6][2] = {{0x20, 0}, {0, 0x20}, {0xfe0, 0}, {0, 0xfe0}, {0, 0}, {-1, -1}};

/* What is heard when an enemy dies, for each kind. */
s32 g_death_sounds[49] = {
    0x1001, 0x1102, 0x1201, 0x1302, 0x1400, 0x1500, 0x1602, 0x1701, 0x1801, 0x1903, 0x1a03, 0x1b00,
    0x1c02, 0x1d00, 0x1e00, 0x1f01, 0x2000, 0x2100, 0x2202, 0x2300, 0x2401, 0xf03, 0xaaa4, 0x1201,
    0x1801, 0x2100, 0x1001, 0x1102, 0x1201, 0x1302, 0x1400, 0x1500, 0x1602, 0x1701, 0x1801, 0x1903,
    0x1a03, 0x1b00, 0x1c02, 0x1d00, 0x1e00, 0x1f01, 0x2000, 0x2100, 0x2202, 0x2300, 0x2401, 0xf03,
    0xaaa4,
};

/* How something that dies changes: width, height, how far it rises; 0, 0 = the end. */
s32 g_death_shapes[39] = {
    0x1199, 0xe66, 0, 0x14cc, 0xb33, 0,
    0x1333, 0xccc, 0, 0x1000, 0x1000, 0,
    0xb33, 0x1333, 0, 0x666, 0x1666, 0,
    0, 0x1999, 0, 0, 0x1666, 0xa000,
    0, 0x1333, 0xa000, 0, 0x1000, 0xb000,
    0, 0xb33, 0xb000, 0, 0x666, 0xd000,
    0, 0, 0xd000,
};

s32 g_vanish_shapes[138] = {
    0xe66, 0x1199, 0, 0xccc, 0x1333, 0, 0xe66, 0x1199, 0, 0x1000, 0x1000, 0,
    0x1199, 0xe66, 0, 0x1333, 0xccc, 0, 0x1199, 0xe66, 0, 0x1000, 0x1000, 0,
    0xe66, 0x1199, 0, 0xccc, 0x1333, 0, 0xb33, 0x14cc, 0, 0xccc, 0x1333, 0,
    0xe66, 0x1199, 0, 0x1000, 0x1000, 0, 0x1199, 0xe66, 0, 0x1333, 0xccc, 0,
    0x14cc, 0xb33, 0, 0x1333, 0xccc, 0, 0x1199, 0xe66, 0, 0x1000, 0x1000, 0,
    0xe66, 0x1199, 0, 0xccc, 0x1333, 0, 0xb33, 0x14cc, 0, 0x999, 0x1800, 0,
    0xb33, 0x14cc, 0, 0xccc, 0x1333, 0, 0xe66, 0x1199, 0, 0x1000, 0x1000, 0,
    0x1199, 0xe66, 0, 0x1333, 0xccc, 0, 0x14cc, 0xb33, 0, 0x1800, 0x999, 0,
    0x14cc, 0xb33, 0, 0x1333, 0xccc, 0, 0x1199, 0xe66, 0, 0x1000, 0x1000, 0,
    0, 0, 0, 0xb33, 0x1333, 0, 0x666, 0x1666, 0, 0, 0x1999, 0,
    0, 0x1666, 0xa000, 0, 0x1333, 0xa000, 0, 0x1000, 0xa000, 0, 0xb33, 0xa000,
    0, 0x666, 0xa000, 0, 0, 0xa000,
};

/* How much room the pictures of each enemy need. */
u32 g_enemy_picture_sizes[56] = {
    0, 0x20000, 0x18000, 0x1c000, 0x18000, 0x1e000, 0x1e000, 0x1e000,
    0x18000, 0x20000, 0x1e000, 0x20000, 0x1c000, 0x1e000, 0x1c000, 0x20000,
    0xc000, 0x20000, 0x20000, 0x1a000, 0x1e000, 0x1c000, 0x1a000, 0x2000,
    0, 0, 0, 0xc000, 0xc000, 0xc000, 0x4000, 0xc000,
    0, 0x4000, 0x4000, 0x6000, 0x6000, 0x4000, 0x6000, 0x4000,
    0x4000, 0x2000, 0x2000, 0xa000, 0x6000, 0x2000, 0x2000, 0x6000,
    0x6000, 0x6000, 0x6000, 0x6000, 0x4000, 0x2000, 0x2000, 0x4000,
};

/* Pictures that are always there: where in the file, width, height. */
static FloorImage s_common_images[15] = {
    {0x0, 120, 40}, {0x960, 96, 33}, {0xf90, 80, 40}, {0x15d0, 80, 37}, {0x1b98, 40, 29}, {0x1ddc, 48, 29},
    {0x2094, 40, 39}, {0x23a0, 40, 31}, {0x260c, 32, 21}, {0x275c, 96, 35}, {0x2dec, 64, 29}, {0x318c, 32, 33},
    {0x339c, 80, 45}, {0x3aa4, 24, 24}, {0x3bc4, 64, 30},
};

PictureSet g_pictures_common = {0x3f84, 4, s_common_images, 15};

static FloorImage s_common_images_b[73] = {
    {0x180, 16, 16}, {0x100, 16, 16}, {0x80, 16, 16}, {0x0, 16, 16}, {0x380, 16, 16}, {0x300, 16, 16},
    {0x280, 16, 16}, {0x200, 16, 16}, {0x580, 16, 16}, {0x500, 16, 16}, {0x480, 16, 16}, {0x400, 16, 16},
    {0x780, 16, 16}, {0x700, 16, 16}, {0x680, 16, 16}, {0x600, 16, 16}, {0x800, 32, 80}, {0xd00, 32, 80},
    {0x1200, 32, 80}, {0x1700, 48, 48}, {0x1b80, 48, 48}, {0x2000, 48, 48}, {0x2480, 48, 48}, {0x2900, 24, 32},
    {0x2a80, 24, 32}, {0x2c00, 24, 32}, {0x2d80, 24, 32}, {0x2f00, 24, 32}, {0x3080, 24, 32}, {0x3200, 24, 32},
    {0x3380, 24, 32}, {0x3500, 24, 32}, {0x3680, 16, 16}, {0x3700, 56, 40}, {0x3b60, 56, 40}, {0x3fc0, 56, 40},
    {0x4420, 56, 40}, {0x4880, 56, 40}, {0x4ce0, 16, 16}, {0x4d60, 16, 16}, {0x4de0, 40, 40}, {0x5100, 16, 32},
    {0x5200, 16, 32}, {0x5300, 16, 32}, {0x5400, 16, 32}, {0x5500, 24, 24}, {0x5620, 64, 24}, {0x5920, 24, 24},
    {0x5a40, 16, 8}, {0x5a80, 24, 24}, {0x5ba0, 24, 24}, {0x5cc0, 24, 24}, {0x5de0, 24, 24}, {0x5f00, 24, 24},
    {0x6020, 24, 24}, {0x6140, 24, 24}, {0x6260, 24, 24}, {0x6380, 24, 24}, {0x64a0, 24, 24}, {0x65c0, 24, 24},
    {0x66e0, 24, 24}, {0x6800, 24, 24}, {0x6920, 24, 24}, {0x6a40, 32, 64}, {0x6e40, 32, 64}, {0x7240, 32, 64},
    {0x7640, 32, 64}, {0x7a40, 16, 16}, {0x7a40, 16, 16}, {0x7b40, 32, 32}, {0x7d40, 24, 48}, {0x7f80, 24, 48},
    {0x81c0, 24, 48},
};

PictureSet g_pictures_common_b = {0x8400, 5, s_common_images_b, 73};

#define SAY(at) ((u8 *)((at) + 0x801b6800))            /* a place in ETC/ALLMSG.MSB */
/* What is said about the belt. */
u8 *g_say_belt_takes[3] = {(u8 *)1, SAY(0x97d4), 0};

u8 *g_say_belt_no[2] = {SAY(0x97c8), 0};
u8 *g_say_belt_refuses[2] = {SAY(0xfb8a), 0};

/* The music of each floor. */
u16 g_floor_music[34] = {
    0x2ecd, 0x2bcd, 0x2bcd, 0x2acd, 0x2acd, 0x2bcd, 0x2bcd, 0x2acd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd,
    0x2bcd, 0x2bcd, 0x2bcd, 0x2ccd, 0x2acd, 0x2bcd, 0x2acd, 0x2bcd, 0x2dcd, 0x2bcd, 0x30cd, 0x2bcd,
    0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2fcd, 0x0,
};

/* How big the player is: radius, bottom, top. */
static s16 s_player_box[3] = {35, -9, 51};

ItemShape g_player_model = {0x22147, s_player_box};

/* The sounds of steps, one for each foot, for every kind of ground. */
u16 g_step_sounds[66] = {
    0x2700, 0x2701, 0x200, 0x201, 0x300, 0x301, 0x300, 0x301,
    0x500, 0x501, 0x500, 0x501, 0x200, 0x201, 0x400, 0x401,
    0x500, 0x501, 0x500, 0x501, 0x600, 0x601, 0x600, 0x601,
    0x500, 0x501, 0x700, 0x701, 0x700, 0x701, 0x900, 0x901,
    0x900, 0x901, 0x500, 0x501, 0xa00, 0xa01, 0x500, 0x501,
    0xb00, 0xb01, 0x500, 0x501, 0xc00, 0xc01, 0x500, 0x501,
    0xa00, 0xa01, 0x500, 0x501, 0xb00, 0xb01, 0x500, 0x501,
    0xc00, 0xc01, 0xd00, 0xd01, 0x500, 0x501, 0xd00, 0xd01,
    0xe00, 0xe01,
};

u16 g_step_sounds_region[66] = {
    0x2702, 0x2703, 0x202, 0x203, 0x302, 0x303, 0x302, 0x303,
    0x502, 0x503, 0x502, 0x503, 0x202, 0x203, 0x402, 0x403,
    0x502, 0x503, 0x502, 0x503, 0x602, 0x603, 0x602, 0x603,
    0x502, 0x503, 0x702, 0x703, 0x702, 0x703, 0x902, 0x903,
    0x902, 0x903, 0x502, 0x503, 0xa02, 0xa03, 0x502, 0x503,
    0xb02, 0xb03, 0x502, 0x503, 0xc02, 0xc03, 0x502, 0x503,
    0xa02, 0xa03, 0x502, 0x503, 0xb02, 0xb03, 0x502, 0x503,
    0xc02, 0xc03, 0xd02, 0xd03, 0x502, 0x503, 0xd02, 0xd03,
    0xe02, 0xe03,
};

u16 g_step_sounds_tower[8] = {0x704, 0x705, 0x704, 0x705, 0x904, 0x905, 0x904, 0x905};

Matrix g_quarter_turns[4] = {
    {{{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}}, 0, {0, 0, 0}},
    {{{0, 0, -4096}, {0, 4096, 0}, {4096, 0, 0}}, 0, {0, 0, 0}},
    {{{-4096, 0, 0}, {0, 4096, 0}, {0, 0, -4096}}, 0, {0, 0, 0}},
    {{{0, 0, 4096}, {0, 4096, 0}, {-4096, 0, 0}}, 0, {0, 0, 0}},
};

/* What an item does to whoever it hits, for every item of each kind. item_hit: nothing special. */
ItemAction g_sword_actions[29] = {
    item_hit, item_hit, item_hit, item_hit, item_hit,
    item_hit, item_hit, item_hit, item_hit, item_hit,
    item_hit, item_hit, sword_storms_hit, item_hit, sword_repeated_hit,
    sword_waves_hit, sword_three_points_hit, item_hit, item_hit, item_hit,
    sword_explosions_hit, sword_heaven_earth_hit, item_hit, item_hit, item_hit,
    item_hit, item_hit, item_hit, item_hit,
};

ItemAction g_bone_actions[23] = {
    item_hit, bone_arrow_hit, bone_blasting_hit, bone_blasting_hit, item_hit,
    item_hit, bone_paralysis_hit, bone_confusion_hit, bone_poison_hit, bone_darkness_hit,
    bone_stomach_ache_hit, bone_lust_hit, bone_exhaustion_hit, bone_rotten_flesh_hit, bone_faster_steps_hit,
    bone_invincibility_hit, item_hit, bone_dead_hit, bone_body_fluid_hit, item_hit,
    item_hit, bone_same_floor_hit, bone_identifying_hit,
};

ItemAction g_fluid_actions[25] = {
    fluid_nourishing_hit, fluid_attack_hit, fluid_armour_hit, fluid_attack_and_defence_hit, fluid_attack_hit,
    fluid_armour_hit, fluid_evolution_hit, fluid_degeneration_hit, fluid_recovery_a_hit, fluid_recovery_d_hit,
    fluid_recovery_ad_hit, fluid_recovery_dx_hit, fluid_calming_hit, fluid_antidote_hit, fluid_eyeball_hit,
    fluid_liveliness_hit, fluid_special_hit, fluid_hope_hit, fluid_identifying_hit, item_hit,
    item_hit, fluid_revolution_hit, fluid_culture_hit, fluid_waste_hit, fluid_insect_hit,
};

/* Where the copies of an item appear: the eight squares around, then the sixteen around those. */
s32 g_copy_places[24][2] = {
    {0, -0x80000}, {0x80000, -0x80000}, {0x80000, 0}, {0x80000, 0x80000}, {0, 0x80000}, {-0x80000, 0x80000},
    {-0x80000, 0}, {-0x80000, -0x80000}, {0, -0x100000}, {0x80000, -0x100000}, {0x100000, -0x100000}, {0x100000, -0x80000},
    {0x100000, 0}, {0x100000, 0x80000}, {0x100000, 0x100000}, {0x80000, 0x100000}, {0, 0x100000}, {-0x80000, 0x100000},
    {-0x100000, 0x100000}, {-0x100000, 0x80000}, {-0x100000, 0}, {-0x100000, -0x80000}, {-0x100000, -0x100000}, {-0x80000, -0x100000},
};

ItemAction g_torturer_actions[24] = {
    torturer_blasts, torturer_big_blasts, torturer_flames, torturer_freezing, torturer_lightning,
    torturer_paralysis, torturer_confusion, torturer_poison, torturer_darkness, torturer_stomach_ache,
    torturer_lust, torturer_exhaustion, torturer_gathering, torturer_storms, torturer_flight,
    torturer_hearts, torturer_rotten_flesh, torturer_decay, torturer_absorption, torturer_halving,
    torturer_recovery, torturer_revolution, torturer_bent_back, torturer_nameless,
};

u8 g_torturer_choices[8] = {1, 14, 21, 22, 19, 18, 15, 2};

/* How strong the powers are that traps, bones, fluids and torturers share. */
s16 g_power_blasts = 70;

s16 g_power_big_blasts = 80;
s16 g_power_flames = 89;
s16 g_power_freezing = 89;
s16 g_power_lightning = 89;
s16 g_power_drain = 29;
s16 g_power_healing = 59;
s16 g_power_decay = 180;

ItemAction g_trap_actions[22] = {
    trap_recovery, trap_self_destruction, trap_blasts, trap_big_blasts, trap_flames,
    trap_freezing, trap_lightning, trap_confusion, trap_darkness, trap_stomach_ache,
    trap_any_status, trap_corrosion, trap_storms, trap_flight, trap_ageing,
    trap_food, trap_scattering, trap_vanishing, trap_lost_brands, trap_turning_over,
    trap_health_and_vitality, trap_lust,
};

u16 g_trap_forces[8] = {0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x100};
s32 g_eighth_turns[8] = {0, 0x800, 0x200, 0xa00, 0xc00, 0x600, 0xe00, 0x400};
u16 g_trap_ways[22] = {0, 0, 1, 2, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0};

ItemAction g_parasite_actions[23] = {
    item_hit, item_hit, item_hit, item_hit, item_hit,
    item_hit, item_hit, item_hit, item_hit, item_hit,
    item_hit, item_hit, item_hit, item_hit, item_hit,
    item_hit, item_hit, parasite_identifying_hit, item_hit, item_hit,
    item_hit, item_hit, item_hit,
};

ItemAction g_box_actions[27] = {
    item_hit, item_hit, item_hit, item_hit, item_hit,
    item_hit, item_hit, box_uncertainty_hit, box_flesh_hit, box_boxes_hit,
    box_blasting_hit, box_revolution_hit, box_glass_a_hit, box_glass_b_hit, box_glass_c_hit,
    item_hit, box_defencelessness_hit, item_hit, box_double_edged_hit, box_stomach_ache_hit,
    box_hungry_hit, item_hit, item_hit, box_wonderful_hit, item_hit,
    item_hit, item_hit,
};

/* The gauges at the edge of the screen: small pictures by number. */
u16 g_level_frame_tiles[36] = {
    2, 3, 4, 5, 6, 7, 18, 19, 20, 21, 22, 23,
    8, 0, 0, 0, 0, 9, 24, 0, 0, 0, 0, 25,
    10, 11, 12, 13, 14, 15, 26, 27, 28, 29, 30, 31,
};

u16 g_big_letters[36] = {
    34, 35, 36, 37, 38, 39, 50, 51, 52, 53, 54, 55,
    40, 0, 0, 0, 0, 41, 56, 0, 0, 0, 0, 57,
    42, 43, 44, 45, 46, 47, 58, 59, 60, 61, 62, 63,
};

static u16 s_level_tiles_1[8] = {256, 257, 258, 259, 272, 273, 274, 275};
static u16 s_level_tiles_2[8] = {260, 261, 262, 263, 276, 277, 278, 279};
static u16 s_level_tiles_3[8] = {264, 265, 266, 267, 280, 281, 282, 283};
static u16 s_level_tiles_4[8] = {268, 269, 270, 271, 284, 285, 286, 287};
static u16 s_level_tiles_5[8] = {288, 289, 290, 291, 304, 305, 306, 307};
static u16 s_level_tiles_6[8] = {292, 293, 294, 295, 308, 309, 310, 311};
static u16 s_level_tiles_7[8] = {296, 297, 298, 299, 312, 313, 314, 315};
static u16 s_level_tiles_8[8] = {300, 301, 302, 303, 316, 317, 318, 319};
static u16 s_level_tiles_9[8] = {320, 321, 322, 323, 336, 337, 338, 339};
static u16 s_level_digit_10[4] = {324, 325, 340, 341};
static u16 s_level_digit_11[4] = {326, 327, 342, 343};
static u16 s_level_digit_12[4] = {328, 329, 344, 345};
static u16 s_level_digit_13[4] = {330, 331, 346, 347};
static u16 s_level_digit_14[4] = {332, 333, 348, 349};
static u16 s_level_digit_15[4] = {334, 335, 350, 351};
static u16 s_level_digit_16[4] = {352, 353, 368, 369};
static u16 s_level_digit_17[4] = {354, 355, 370, 371};
static u16 s_level_digit_18[4] = {356, 357, 372, 373};
static u16 s_level_digit_0[4] = {358, 359, 374, 375};
static u16 s_level_digit_1[4] = {360, 361, 376, 377};
static u16 s_level_digit_2[4] = {362, 363, 378, 379};
static u16 s_level_digit_3[4] = {364, 365, 380, 381};
static u16 s_level_digit_4[4] = {366, 367, 382, 383};
static u16 s_level_digit_5[4] = {384, 385, 400, 401};
static u16 s_level_digit_6[4] = {386, 387, 402, 403};
static u16 s_level_digit_7[4] = {388, 389, 404, 405};
static u16 s_level_digit_8[4] = {390, 391, 406, 407};
static u16 s_level_digit_9[4] = {392, 393, 408, 409};

u16 *g_level_tiles[9] = {
    s_level_tiles_1, s_level_tiles_2, s_level_tiles_3, s_level_tiles_4, s_level_tiles_5,
    s_level_tiles_6, s_level_tiles_7, s_level_tiles_8, s_level_tiles_9,
};

u16 *g_level_digit_tiles[19] = {
    s_level_digit_0, s_level_digit_1, s_level_digit_2, s_level_digit_3, s_level_digit_4,
    s_level_digit_5, s_level_digit_6, s_level_digit_7, s_level_digit_8, s_level_digit_9,
    s_level_digit_10, s_level_digit_11, s_level_digit_12, s_level_digit_13, s_level_digit_14,
    s_level_digit_15, s_level_digit_16, s_level_digit_17, s_level_digit_18,
};

u16 g_gauge_digit_tiles[16] = {80, 81, 96, 97, 112, 113, 128, 129, 144, 145, 160, 161, 176, 177, 192, 193};

/* The gauge as it turns over between experience and floor: the pictures in between. */
static u16 s_flip_to_level_0[6][6] = {
    {0, 66, 67, 68, 69, 0}, {0, 82, 83, 84, 85, 0}, {0, 98, 99, 100, 101, 0}, {0, 114, 115, 116, 117, 0}, {0, 130, 131, 132, 133, 0}, {0, 146, 147, 148, 149, 0},
};

static u16 s_flip_to_level_1[6][6] = {
    {0, 0, 70, 71, 0, 0}, {0, 0, 86, 87, 0, 0}, {0, 0, 102, 103, 0, 0}, {0, 0, 118, 119, 0, 0}, {0, 0, 134, 135, 0, 0}, {0, 0, 150, 151, 0, 0},
};

static u16 s_flip_to_level_2[6][6] = {
    {0, 0, 72, 73, 0, 0}, {0, 0, 88, 89, 0, 0}, {0, 0, 104, 105, 0, 0}, {0, 0, 120, 121, 0, 0}, {0, 0, 136, 137, 0, 0}, {0, 0, 152, 153, 0, 0},
};

static u16 s_flip_to_level_3[6][6] = {
    {0, 0, 74, 75, 0, 0}, {0, 0, 90, 91, 0, 0}, {0, 0, 106, 107, 0, 0}, {0, 0, 122, 123, 0, 0}, {0, 0, 138, 139, 0, 0}, {0, 0, 154, 155, 0, 0},
};

static u16 s_flip_to_level_4[6][6] = {
    {0, 76, 77, 78, 79, 0}, {0, 92, 93, 94, 95, 0}, {0, 108, 109, 110, 111, 0}, {0, 124, 125, 126, 127, 0}, {0, 140, 141, 142, 143, 0}, {0, 156, 157, 158, 159, 0},
};

static u16 s_flip_to_floor_0[6][6] = {
    {0, 162, 163, 164, 165, 0}, {0, 178, 179, 180, 181, 0}, {0, 194, 195, 196, 197, 0}, {0, 210, 211, 212, 213, 0}, {0, 226, 227, 228, 229, 0}, {0, 242, 243, 244, 245, 0},
};

static u16 s_flip_to_floor_1[6][6] = {
    {0, 0, 166, 167, 0, 0}, {0, 0, 182, 183, 0, 0}, {0, 0, 198, 199, 0, 0}, {0, 0, 214, 215, 0, 0}, {0, 0, 230, 231, 0, 0}, {0, 0, 246, 247, 0, 0},
};

static u16 s_flip_to_floor_2[6][6] = {
    {0, 0, 168, 169, 0, 0}, {0, 0, 184, 185, 0, 0}, {0, 0, 200, 201, 0, 0}, {0, 0, 216, 217, 0, 0}, {0, 0, 232, 233, 0, 0}, {0, 0, 248, 249, 0, 0},
};

static u16 s_flip_to_floor_3[6][6] = {
    {0, 0, 170, 171, 0, 0}, {0, 0, 186, 187, 0, 0}, {0, 0, 202, 203, 0, 0}, {0, 0, 218, 219, 0, 0}, {0, 0, 234, 235, 0, 0}, {0, 0, 250, 251, 0, 0},
};

static u16 s_flip_to_floor_4[6][6] = {
    {0, 172, 173, 174, 175, 0}, {0, 188, 189, 190, 191, 0}, {0, 204, 205, 206, 207, 0}, {0, 220, 221, 222, 223, 0}, {0, 236, 237, 238, 239, 0}, {0, 252, 253, 254, 255, 0},
};

u16 *g_flip_to_level[5] = {
    s_flip_to_level_0[0], s_flip_to_level_1[0], s_flip_to_level_2[0], s_flip_to_level_3[0], s_flip_to_level_4[0],
};

u16 *g_flip_to_floor[5] = {
    s_flip_to_floor_0[0], s_flip_to_floor_1[0], s_flip_to_floor_2[0], s_flip_to_floor_3[0], s_flip_to_floor_4[0],
};

/* How a shadow lies. */
s16 g_shadow_turn[4] = {0xc00, 0, 0, 0};

s32 g_picture_cluts[2] = {0x1bc0, 3};

/* What is shown while the right pictures are not there. */
PicturePart g_picture_missing[7] = {
    {0x0, 64, 88, 0x80}, {0x58000b00, 40, 40, 0x81}, {0x60500e20, 16, 32, 0x81}, {0x60800f20, 24, 32, 0x81},
    {0x60b010a0, 24, 32, 0x81}, {0x801220, 56, 88, 0x82}, {0x0, 0, 0, 0x0},
};

/* The arrow over an enemy that the player knows about. */
static Vertex s_marker_verts[20] = {
    {1024, -2816, 0}, {-1024, -2816, 0}, {-1024, 0, 0}, {1024, 0, 0}, {736, -3584, 0}, {-544, -3584, 0}, {-544, -2304, 0},
    {736, -2304, 0}, {-544, -2816, 0}, {-1056, -2816, 0}, {-1056, -1792, 0}, {-544, -1792, 0}, {512, -2048, 0}, {-256, -2048, 0},
    {-256, 0, 0}, {512, 0, 0}, {-768, -2816, 0}, {-768, 0, 0}, {512, -1024, 0}, {-256, -1024, 0},
};

static u32 s_marker_shades_1[4] = {0x484848, 0x404040, 0x484848, 0x505050};
static u32 s_marker_shades_2[4] = {0x484848, 0x404040, 0x444444, 0x4c4c4c};
static u32 s_marker_shades_3[4] = {0x4c4c4c, 0x444444, 0x484848, 0x505050};

static FaceShape s_marker_shapes[6] = {
    {{0, 0, -4096}, 0, {1, 0, 3, 2}}, {{0, 0, -4096}, 0, {5, 4, 7, 6}}, {{0, 0, -4096}, 0, {9, 8, 11, 10}},
    {{0, 0, -4096}, 0, {13, 12, 18, 19}}, {{0, 0, -4096}, 0, {19, 18, 15, 14}}, {{0, 0, -4096}, 0, {16, 0, 3, 17}},
};

static TexturedFace s_marker_faces[6] = {
    {0x1080, 0x48c, 0x0}, {0x1680, 0x48c, 0x1, 1}, {0x1680, 0x48c, 0x2, 2}, {0x1680, 0x48c, 0x3, 3},
    {0x1680, 0x48c, 0x4, 4}, {0x1680, 0x48c, 0x5, 5},
};

static u32 *s_marker_colors[6] = {
    s_marker_shades_1, s_marker_shades_1, s_marker_shades_1, s_marker_shades_2, s_marker_shades_1, s_marker_shades_3,
};

/* How large that is for each kind of enemy. */
s32 g_marker_sizes[49][2] = {
    {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1800, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000},
    {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000},
    {0x1000, 0x1000}, {0x2000, 0x2000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000},
    {0x1000, 0x1000}, {0x4cc, 0x4cc}, {0x1000, 0xb33}, {0xb33, 0xb33}, {0x800, 0x800}, {0x1000, 0x1000}, {0x1000, 0x1000},
    {0x1800, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000},
    {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x2000, 0x2000},
    {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x1000, 0x1000}, {0x4cc, 0x4cc},
};

s32 g_around[8][2] = {
    {0, 0x80000}, {0x80000, 0}, {0, -0x80000}, {-0x80000, 0}, {0x80000, 0x80000}, {0x80000, -0x80000}, {-0x80000, -0x80000}, {-0x80000, 0x80000},
};

/* How somebody breathes: how many steps, then how long and how high for each. */
s32 g_breathing[17] = {8, 0xa, 0x1000, 3, 0xfd7, 3, 0xfae, 3, 0xf85, 0xa, 0xf5c, 3, 0xf85, 3, 0xfae, 3, 0xfd7};

/* What the characters say when a game goes on (50 to 78). */
u8 **g_character_greetings[29] = {
    g_name_eliza, g_name_alice, g_name_archangel, g_name_koriel, g_name_doctor_angelicus, 0,
    g_name_worker_angel, g_name_worker_angel, g_name_mind_reader, g_name_sentry_angel, g_name_coffin_man, g_name_boxbearer,
    g_name_longneck, g_name_horned_girl, g_name_bagged_one, g_name_research_angel, g_name_cursebringer, 0,
    g_name_worker_angel, g_name_worker_angel, 0, 0, 0, 0,
    0, g_name_worker_angel, 0, 0, g_name_collector,
};

/* The values the player starts with. */
u16 g_first_values[24] = {
    1, 0, 0, 0, 0xc, 0, 0x63, 0x63, 0x63, 0x63, 0x10, 0x10,
    0x1a, 0xc, 0xc, 0xe, 0x20, 0xe, 0x403, 5, 0, 0, 0, 0,
};

/* The values of the enemies (the order: include/actor.h). */
EnemyStats g_enemy_stats[49] = {
    {211, 30, 5, 20, 444, {0xb06, 0xb02, 0xe00}, {0, 0, 0}, {26, 26, 204, 4098}, {3, 7, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 1 Magician */
    {417, 16, 6, 20, 445, {0xc11, 0xc08, 0xe00}, {0, 0, 0}, {28, 28, 200, 4099}, {6, 4, 5}, {0, 0, 0, 0, 0, 0, 0}},  /* 2 High Priestess */
    {53, 43, 5, 15, 66, {0x80f, 0x602, 0xe00}, {0, 0, 0}, {30, 25, 201, 4102}, {3, 2, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 3 Empress */
    {298, 28, 5, 10, 328, {0x80f, 0xc0e, 0xe00}, {0, 0, 0}, {30, 28, 198, 4101}, {3, 4, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 4 Emperor */
    {311, 19, 3, 10, 555, {0xa04, 0xc0f, 0xe00}, {0, 0, 0}, {31, 25, 200, 4101}, {7, 7, 2}, {0, 0, 0, 0, 0, 0, 0}},  /* 5 Hierophant */
    {256, 33, 8, 5, 288, {0xa18, 0xa15, 0xe00}, {0, 0, 0}, {29, 27, 200, 4103}, {3, 4, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 6 Lovers */
    {501, 4, 3, 10, 888, {0xa03, 0xb05, 0xe00}, {0, 0, 0}, {36, 30, 190, 4104}, {7, 3, 0}, {0, 0, 0, 0, 0, 0, 0}},  /* 7 Chariot */
    {159, 30, 5, 15, 115, {0x90c, 0xd04, 0xe00}, {0, 0, 0}, {33, 23, 200, 3}, {2, 4, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 8 Strength */
    {57, 55, 2, 1, 202, {0xb03, 0xc04, 0xe00}, {0, 0, 0}, {30, 28, 198, 4102}, {4, 7, 1}, {0, 0, 0, 0, 0, 0, 0}},  /* 9 Hermit */
    {30, 45, 7, 1, 32, {0x80e, 0x708, 0xe00}, {0, 0, 0}, {28, 33, 195, 4102}, {3, 4, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 10 Wheel */
    {95, 39, 10, 15, 99, {0xb10, 0x713, 0xe00}, {0, 0, 0}, {33, 38, 185, 4100}, {3, 6, 4}, {0, 0, 0, 0, 0, 0, 0}},  /* 11 Justice */
    {252, 37, 8, 2, 169, {0xc10, 0xd12, 0xe00}, {0, 0, 0}, {18, 40, 198, 4099}, {3, 6, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 12 Hanged Man */
    {202, 18, 5, 10, 144, {0xc13, 0xb0d, 0xe00}, {0, 0, 0}, {30, 26, 200, 4100}, {7, 6, 2}, {0, 0, 0, 0, 0, 0, 0}},  /* 13 Death */
    {402, 23, 8, 5, 1666, {0x815, 0xc03, 0xe00}, {0, 0, 0}, {26, 30, 200, 4102}, {5, 4, 2}, {0, 0, 0, 0, 0, 0, 0}},  /* 14 Temperance */
    {89, 40, 3, 10, 99, {0x501, 0xe00, 0}, {0, 0, 0}, {186, 70, 0, 4102}, {1, 7, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 15 Devil */
    {366, 6, 8, 15, 212, {0xd16, 0xa05, 0xe00}, {0, 0, 0}, {24, 32, 200, 4099}, {5, 3, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 16 Tower */
    {66, 37, 7, 20, 82, {0xc0d, 0xa0d, 0xe00}, {0, 0, 0}, {26, 28, 202, 4098}, {5, 6, 1}, {0, 0, 0, 0, 0, 0, 0}},  /* 17 Star */
    {15, 41, 5, 10, 9, {0xc16, 0xc06, 0xe00}, {0, 0, 0}, {26, 26, 204, 4097}, {1, 6, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 18 Moon */
    {489, 16, 10, 5, 256, {0xc16, 0xa16, 0xe00}, {0, 0, 0}, {36, 30, 190, 4102}, {5, 3, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 19 Sun */
    {280, 16, 12, 3, 147, {0xc13, 0x704, 0xe00}, {0, 0, 0}, {36, 20, 200, 4104}, {0, 7, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 20 Judgement */
    {123, 52, 10, 15, 183, {0x811, 0x702, 0xe00}, {0, 0, 0}, {20, 20, 216, 4099}, {7, 6, 3}, {0, 0, 0, 0, 0, 0, 0}},  /* 21 World */
    {228, 2, 10, 2, 398, {0xa08, 0x907, 0xe00}, {0, 0, 0}, {36, 20, 200, 4098}, {7, 6, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 22 Fool */
    {7, 42, 3, 20, 4, {0x601, 0x80e, 0xe00}, {0, 0, 0}, {16, 17, 223, 4097}, {0, 5, 5}, {0, 0, 0, 0, 0, 0, 0}},  /* 23  */
    {16, 47, 5, 5, 30, {0xb03, 0xd12, 0xe00}, {0, 0, 0}, {16, 30, 210, 4102}, {0, 7, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 24 Empress */
    {28, 50, 2, 1, 79, {0x501, 0xa18, 0xe00}, {0, 0, 0}, {16, 20, 220, 4102}, {2, 7, 2}, {0, 0, 0, 0, 0, 0, 0}},  /* 25 Hermit */
    {10, 40, 5, 8, 2, {0xc16, 0x601, 0xe00}, {0, 0, 0}, {15, 15, 226, 4099}, {1, 7, 3}, {0, 0, 0, 0, 0, 0, 0}},  /* 26 Moon */
    {666, 55, 5, 20, 498, {0xc0f, 0xc15, 0xe00}, {0, 0, 0}, {150, 36, 70, 4098}, {3, 7, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 27  */
    {834, 50, 6, 20, 499, {0xc12, 0xc02, 0xe00}, {0, 0, 0}, {38, 48, 170, 4099}, {6, 4, 5}, {0, 0, 0, 0, 0, 0, 0}},  /* 28  */
    {160, 43, 5, 15, 146, {0x602, 0x804, 0xe00}, {0, 0, 0}, {30, 6, 220, 4102}, {3, 2, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 29  */
    {596, 40, 5, 10, 328, {0x818, 0x815, 0xe00}, {0, 0, 0}, {30, 48, 178, 4101}, {3, 4, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 30  */
    {882, 66, 3, 10, 999, {0xb12, 0xb10, 0xe00}, {0, 0, 0}, {100, 100, 56, 4101}, {7, 7, 2}, {0, 0, 0, 0, 0, 0, 0}},  /* 31  */
    {512, 34, 8, 5, 788, {0xa18, 0xa15, 0xe00}, {0, 0, 0}, {39, 80, 137, 4103}, {3, 4, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 32  */
    {1060, 77, 3, 10, 666, {0xa03, 0xb05, 0xe00}, {0, 0, 0}, {56, 50, 150, 4104}, {7, 3, 0}, {0, 0, 0, 0, 0, 0, 0}},  /* 33  */
    {358, 37, 5, 15, 95, {0xb0d, 0xb02, 0xe00}, {0, 0, 0}, {43, 53, 160, 3}, {2, 4, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 34  */
    {318, 39, 2, 1, 79, {0xb03, 0xb12, 0xe00}, {0, 0, 0}, {40, 38, 178, 4102}, {4, 7, 1}, {0, 0, 0, 0, 0, 0, 0}},  /* 35  */
    {200, 41, 7, 1, 96, {0x715, 0x71a, 0xe00}, {0, 0, 0}, {48, 40, 168, 4099}, {3, 4, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 36  */
    {280, 39, 10, 15, 96, {0x707, 0x717, 0xe00}, {0, 0, 0}, {100, 36, 120, 4100}, {3, 6, 4}, {0, 0, 0, 0, 0, 0, 0}},  /* 37  */
    {492, 40, 8, 2, 125, {0xc10, 0xa13, 0xe00}, {0, 0, 0}, {18, 40, 198, 4099}, {3, 6, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 38  */
    {480, 18, 5, 10, 105, {0x816, 0x808, 0xe00}, {0, 0, 0}, {40, 36, 180, 4100}, {7, 6, 2}, {0, 0, 0, 0, 0, 0, 0}},  /* 39  */
    {878, 23, 8, 5, 558, {0x815, 0xc03, 0xe00}, {0, 0, 0}, {26, 30, 200, 4102}, {5, 4, 2}, {0, 0, 0, 0, 0, 0, 0}},  /* 40  */
    {383, 55, 3, 10, 777, {0x804, 0xe00, 0}, {0, 0, 0}, {200, 56, 0, 4102}, {1, 7, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 41  */
    {904, 6, 8, 15, 199, {0x70a, 0xa05, 0xe00}, {0, 0, 0}, {50, 56, 150, 4099}, {5, 3, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 42  */
    {126, 40, 7, 20, 66, {0xb02, 0x804, 0xe00}, {0, 0, 0}, {30, 66, 160, 4098}, {5, 6, 1}, {0, 0, 0, 0, 0, 0, 0}},  /* 43  */
    {42, 55, 5, 10, 222, {0xc16, 0xc06, 0xe00}, {0, 0, 0}, {56, 76, 124, 4097}, {1, 6, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 44  */
    {978, 16, 10, 5, 230, {0xc16, 0xa16, 0xe00}, {0, 0, 0}, {36, 20, 200, 4102}, {5, 3, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 45  */
    {560, 16, 12, 3, 147, {0xc10, 0xc0e, 0xe00}, {0, 0, 0}, {36, 20, 200, 4104}, {0, 7, 7}, {0, 0, 0, 0, 0, 0, 0}},  /* 46  */
    {644, 22, 10, 15, 183, {0xb11, 0x816, 0xe00}, {0, 0, 0}, {30, 30, 196, 4099}, {7, 6, 2}, {0, 0, 0, 0, 0, 0, 0}},  /* 47  */
    {740, 44, 12, 2, 363, {0xa17, 0x912, 0xe00}, {0, 0, 0}, {36, 30, 190, 4098}, {7, 6, 6}, {0, 0, 0, 0, 0, 0, 0}},  /* 48  */
    {49, 42, 3, 20, 10, {0xc14, 0xc04, 0xe00}, {0, 0, 0}, {56, 70, 130, 4097}, {0, 5, 5}, {0, 0, 0, 0, 0, 0, 0}},  /* 49  */
};

TexturedModel g_marker_model = {0, s_marker_verts, 20, s_marker_shapes, 6, 0, s_marker_faces, s_marker_colors};
s32 g_breathing_coarse[9] = {4, 0x14, 0x1000, 0xa, 0xfd7, 0x14, 0xfae, 0xa, 0xfd7};
u8 g_text_loading[8] = {0x7b, 0xac, 0x8d, 0xf8, 0x4e, 0xff, 0, 0};
u16 g_digits_small[10] = {96, 97, 98, 99, 100, 101, 102, 103, 104, 105};

u16 g_digits_middle[10][4] = {
    {106, 107, 108, 109}, {110, 111, 112, 113}, {114, 115, 116, 117}, {118, 119, 120, 121}, {122, 123, 124, 125},
    {126, 127, 128, 129}, {130, 131, 132, 133}, {134, 135, 136, 137}, {138, 139, 140, 141}, {142, 143, 144, 145},
};

u16 g_digits_large[10][6] = {
    {146, 147, 148, 149, 150, 151}, {152, 153, 154, 155, 156, 157}, {158, 159, 160, 161, 162, 163}, {164, 165, 166, 167, 168, 169}, {170, 171, 172, 173, 174, 175},
    {176, 177, 178, 179, 180, 181}, {182, 183, 184, 185, 186, 187}, {188, 189, 190, 191, 192, 193}, {194, 195, 196, 197, 198, 199}, {200, 201, 202, 203, 204, 205},
};
