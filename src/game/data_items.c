#include "globals.h"
#include "item.h"
#include "tables.h"

/* Everything about the items, in the order it has on the disc. The names in Japanese are the game's own; the English ones are
 * ours, and some are guesses.
 *
 * chances: how likely it is to be found in each of the four parts of the tower, then how likely it is to be known at once.
 * bonuses: how much better or worse than usual one can be, and how likely that is. values: depends on the kind. */

extern void bone_throw(), box_laugh(), box_spread(), box_swallow(), coat_slip_off(), coat_throw(), food_throw();
extern void torturer_strike(), box_strike(), item_heal(), item_hit(), sword_strike(), bone_strike();
extern void fluid_strike(), parasite_strike(), parasite_throw(), sword_curse(), sword_throw(), trap_throw();
extern void wing_throw();
extern u16 g_sword_1_text[], g_sword_2_text[], g_sword_3_text[], g_sword_4_text[], g_sword_5_text[];
extern u16 g_sword_6_text[], g_sword_7_text[], g_sword_8_text[], g_sword_9_text[], g_sword_10_text[];
extern u16 g_sword_11_text[], g_sword_12_text[], g_sword_13_text[], g_sword_14_text[], g_sword_15_text[];
extern u16 g_sword_16_text[], g_sword_17_text[], g_sword_18_text[], g_sword_19_text[], g_sword_20_text[];
extern u16 g_sword_21_text[], g_sword_22_text[], g_sword_23_text[], g_sword_24_text[], g_sword_25_text[];
extern u16 g_sword_26_text[], g_sword_27_text[], g_sword_28_text[], g_sword_29_text[], g_rifle_1_text[];
extern u16 g_coat_1_text[], g_coat_2_text[], g_coat_3_text[], g_coat_4_text[], g_coat_5_text[], g_coat_6_text[];
extern u16 g_coat_7_text[], g_coat_8_text[], g_coat_9_text[], g_coat_10_text[], g_coat_11_text[], g_coat_12_text[];
extern u16 g_coat_13_text[], g_coat_14_text[], g_coat_15_text[], g_coat_16_text[], g_coat_17_text[];
extern u16 g_coat_18_text[], g_coat_19_text[], g_wing_1_text[], g_wing_2_text[], g_wing_3_text[], g_wing_4_text[];
extern u16 g_wing_5_text[], g_wing_6_text[], g_wing_7_text[], g_wing_8_text[], g_wing_9_text[], g_wing_10_text[];
extern u16 g_wing_11_text[], g_wing_12_text[], g_wing_13_text[], g_heart_1_text[], g_heart_1_values[];
extern u16 g_heart_2_text[], g_heart_2_values[], g_heart_3_text[], g_heart_3_values[], g_flesh_1_text[];
extern u16 g_flesh_1_values[], g_flesh_2_text[], g_flesh_2_values[], g_flesh_3_text[], g_flesh_3_values[];
extern u16 g_flesh_4_text[], g_flesh_4_values[], g_box_1_text[], g_box_1_values[], g_box_2_text[], g_box_3_text[];
extern u16 g_box_3_values[], g_box_4_text[], g_box_5_text[], g_box_6_text[], g_box_7_text[], g_box_8_text[];
extern u16 g_box_8_values[], g_box_9_text[], g_box_9_values[], g_box_10_text[], g_box_10_values[], g_box_11_text[];
extern u16 g_box_11_values[], g_box_12_text[], g_box_12_values[], g_box_13_text[], g_box_13_values[];
extern u16 g_box_14_text[], g_box_14_values[], g_box_15_text[], g_box_15_values[], g_box_16_text[], g_box_17_text[];
extern u16 g_box_18_text[], g_box_19_text[], g_box_20_text[], g_box_21_text[], g_box_21_values[], g_box_22_text[];
extern u16 g_box_23_text[], g_box_24_text[], g_box_24_values[], g_box_25_text[], g_box_26_text[], g_box_27_text[];
extern u16 g_box_27_values[], g_fluid_1_text[], g_fluid_1_values[], g_fluid_2_text[], g_fluid_3_text[];
extern u16 g_fluid_4_text[], g_fluid_4_values[], g_fluid_5_text[], g_fluid_6_text[], g_fluid_7_text[];
extern u16 g_fluid_7_values[], g_fluid_8_text[], g_fluid_8_values[], g_fluid_9_text[], g_fluid_9_values[];
extern u16 g_fluid_10_text[], g_fluid_10_values[], g_fluid_11_text[], g_fluid_11_values[], g_fluid_12_text[];
extern u16 g_fluid_12_values[], g_fluid_13_text[], g_fluid_13_values[], g_fluid_14_text[], g_fluid_14_values[];
extern u16 g_fluid_15_text[], g_fluid_15_values[], g_fluid_16_text[], g_fluid_16_values[], g_fluid_17_text[];
extern u16 g_fluid_17_values[], g_fluid_18_text[], g_fluid_18_values[], g_fluid_19_text[], g_fluid_20_text[];
extern u16 g_fluid_21_text[], g_fluid_22_text[], g_fluid_23_text[], g_fluid_23_values[], g_fluid_24_text[];
extern u16 g_fluid_24_values[], g_fluid_25_text[], g_fluid_25_values[], g_brand_1_text[], g_brand_1_values[];
extern u16 g_brand_2_text[], g_brand_2_values[], g_brand_3_text[], g_brand_3_values[], g_brand_4_text[];
extern u16 g_brand_4_values[], g_brand_5_text[], g_brand_5_values[], g_brand_6_text[], g_brand_6_values[];
extern u16 g_brand_7_text[], g_brand_7_values[], g_brand_8_text[], g_brand_8_values[], g_brand_9_text[];
extern u16 g_brand_9_values[], g_brand_10_text[], g_brand_10_values[], g_brand_11_text[], g_brand_11_values[];
extern u16 g_brand_12_text[], g_brand_12_values[], g_brand_13_text[], g_brand_13_values[], g_brand_14_text[];
extern u16 g_brand_14_values[], g_brand_15_text[], g_brand_15_values[], g_brand_16_text[], g_brand_16_values[];
extern u16 g_brand_17_text[], g_brand_17_values[], g_brand_18_text[], g_brand_18_values[], g_brand_19_text[];
extern u16 g_brand_19_values[], g_brand_20_text[], g_brand_20_values[], g_brand_21_text[], g_brand_21_values[];
extern u16 g_brand_22_text[], g_brand_22_values[], g_torturer_1_text[], g_torturer_2_text[], g_torturer_3_text[];
extern u16 g_torturer_4_text[], g_torturer_5_text[], g_torturer_6_text[], g_torturer_7_text[], g_torturer_8_text[];
extern u16 g_torturer_9_text[], g_torturer_10_text[], g_torturer_11_text[], g_torturer_12_text[];
extern u16 g_torturer_13_text[], g_torturer_14_text[], g_torturer_15_text[], g_torturer_16_text[];
extern u16 g_torturer_17_text[], g_torturer_18_text[], g_torturer_19_text[], g_torturer_20_text[];
extern u16 g_torturer_21_text[], g_torturer_22_text[], g_torturer_23_text[], g_torturer_24_text[], g_trap_1_text[];
extern u16 g_trap_2_text[], g_trap_3_text[], g_trap_4_text[], g_trap_5_text[], g_trap_6_text[], g_trap_7_text[];
extern u16 g_trap_8_text[], g_trap_9_text[], g_trap_10_text[], g_trap_11_text[], g_trap_12_text[], g_trap_13_text[];
extern u16 g_trap_14_text[], g_trap_15_text[], g_trap_16_text[], g_trap_17_text[], g_trap_18_text[];
extern u16 g_trap_19_text[], g_trap_20_text[], g_trap_21_text[], g_trap_22_text[], g_bone_1_text[], g_bone_2_text[];
extern u16 g_bone_3_text[], g_bone_4_text[], g_bone_5_text[], g_bone_6_text[], g_bone_7_text[], g_bone_8_text[];
extern u16 g_bone_9_text[], g_bone_10_text[], g_bone_11_text[], g_bone_12_text[], g_bone_13_text[], g_bone_14_text[];
extern u16 g_bone_15_text[], g_bone_16_text[], g_bone_17_text[], g_bone_18_text[], g_bone_19_text[];
extern u16 g_bone_20_text[], g_bone_21_text[], g_bone_22_text[], g_bone_23_text[], g_parasite_1_text[];
extern u16 g_parasite_2_text[], g_parasite_3_text[], g_parasite_4_text[], g_parasite_5_text[], g_parasite_6_text[];
extern u16 g_parasite_7_text[], g_parasite_8_text[], g_parasite_9_text[], g_parasite_10_text[], g_parasite_11_text[];
extern u16 g_parasite_12_text[], g_parasite_13_text[], g_parasite_14_text[], g_parasite_15_text[];
extern u16 g_parasite_16_text[], g_parasite_17_text[], g_parasite_18_text[], g_parasite_19_text[];
extern u16 g_parasite_20_text[], g_parasite_21_text[], g_parasite_22_text[], g_parasite_23_text[];
extern u16 g_crystal_1_text[], g_crystal_2_text[], g_crystal_3_text[], g_crystal_4_text[], g_crystal_5_text[];
extern u16 g_crystal_6_text[], g_crystal_7_text[];
extern ItemBonus g_sword_29_bonuses[], g_rifle_1_bonuses[], g_coat_16_bonuses[], g_coat_17_bonuses[];
extern ItemBonus g_coat_18_bonuses[], g_coat_19_bonuses[], g_box_13_bonuses[], g_box_14_bonuses[];
extern ItemBonus g_box_15_bonuses[], g_fluid_2_bonuses[], g_fluid_3_bonuses[], g_fluid_4_bonuses[];
extern ItemBonus g_fluid_5_bonuses[], g_fluid_6_bonuses[], g_trap_11_bonuses[], g_trap_20_bonuses[];
extern ItemBonus g_bone_20_bonuses[], g_bone_21_bonuses[];

/* ---- swords ---- */
static u16 s_sword_1_chances[8] = {90, 6, 0, 2, 200, 180, 200, 150};
static ItemBonus s_sword_1_bonuses[3] = {{0, 8}, {-2, 4}, {-1, 4}};
static u16 s_sword_1_values[8] = {0, 0, 3, 15, 2, 0, 0, 0};
static u16 s_sword_2_chances[8] = {34, 28, 2, 2, 226, 206, 186, 156};
static ItemBonus s_sword_2_bonuses[3] = {{1, 3}, {0, 10}, {-1, 3}};
static u16 s_sword_2_values[8] = {0, 0, 4, 10, 2, 0, 0, 0};
static u16 s_sword_3_chances[8] = {10, 50, 28, 12, 224, 204, 204, 154};
static ItemBonus s_sword_3_bonuses[3] = {{1, 2}, {0, 11}, {-1, 3}};
static u16 s_sword_3_values[8] = {0, 0, 5, 15, 3, 0, 0, 0};
static u16 s_sword_4_chances[8] = {4, 16, 46, 42, 204, 204, 204, 154};
static ItemBonus s_sword_4_bonuses[4] = {{1, 2}, {0, 9}, {-1, 1}, {-2, 4}};
static u16 s_sword_4_values[8] = {0, 0, 6, 28, 3, 0, 0, 0};
static u16 s_sword_5_chances[8] = {12, 16, 10, 2, 224, 224, 204, 204};
static ItemBonus s_sword_5_bonuses[4] = {{1, 3}, {0, 11}, {-1, 1}, {-2, 1}};
static u16 s_sword_5_values[8] = {0, 1, 4, 12, 2, 0, 0, 0};
static u16 s_sword_6_chances[8] = {12, 16, 10, 2, 224, 224, 204, 204};
static ItemBonus s_sword_6_bonuses[4] = {{1, 3}, {0, 10}, {-1, 2}, {-2, 1}};
static u16 s_sword_6_values[8] = {0, 2, 4, 12, 2, 0, 0, 0};
static u16 s_sword_7_chances[8] = {12, 16, 10, 2, 224, 224, 224, 204};
static ItemBonus s_sword_7_bonuses[4] = {{1, 3}, {0, 10}, {-1, 2}, {-2, 1}};
static u16 s_sword_7_values[8] = {0, 4, 4, 12, 2, 0, 0, 0};
static u16 s_sword_8_chances[8] = {10, 12, 8, 8, 220, 220, 220, 220};
static ItemBonus s_sword_8_bonuses[3] = {{2, 1}, {1, 3}, {0, 12}};
static u16 s_sword_8_values[8] = {0, 0, 4, 12, 3, 20, 0, 0};
static u16 s_sword_9_chances[8] = {10, 12, 8, 8, 250, 250, 250, 250};
static ItemBonus s_sword_9_bonuses[3] = {{2, 1}, {1, 3}, {0, 12}};
static u16 s_sword_9_values[8] = {0, 0, 4, 12, 3, 20, 0, 0};
static u16 s_sword_10_chances[8] = {2, 12, 8, 8, 250, 250, 250, 250};
static ItemBonus s_sword_10_bonuses[2] = {{1, 3}, {0, 13}};
static u16 s_sword_10_values[8] = {0, 0, 4, 12, 2, 3, 0, 0};
static u16 s_sword_11_chances[8] = {10, 12, 8, 8, 250, 250, 250, 250};
static ItemBonus s_sword_11_bonuses[3] = {{2, 1}, {1, 2}, {0, 13}};
static u16 s_sword_11_values[8] = {0, 0, 3, 30, 4, 30, 0, 0};
static u16 s_sword_12_chances[8] = {0, 12, 8, 8, 240, 180, 130, 100};
static ItemBonus s_sword_12_bonuses[2] = {{0, 8}, {-1, 8}};
static u16 s_sword_12_values[8] = {0, 0, 2, 0, 5, 65496, 25, 0};
static u16 s_sword_13_chances[8] = {10, 8, 10, 8, 180, 180, 230, 230};
static ItemBonus s_sword_13_bonuses[3] = {{1, 2}, {0, 8}, {-1, 6}};
static u16 s_sword_13_values[8] = {0, 0, 1, 10, 5, 0, 0, 0};
static u16 s_sword_14_chances[8] = {5, 5, 10, 12, 180, 180, 250, 250};
static ItemBonus s_sword_14_bonuses[3] = {{1, 4}, {0, 8}, {-1, 4}};
static u16 s_sword_14_values[8] = {0, 0, 3, 0, 6, 0, 0, 0};
static u16 s_sword_15_chances[8] = {0, 5, 10, 12, 180, 180, 240, 220};
static ItemBonus s_sword_15_bonuses[3] = {{1, 5}, {0, 8}, {-1, 3}};
static u16 s_sword_15_values[8] = {0, 0, 4, 1, 3, 0, 0, 0};
static u16 s_sword_16_chances[8] = {0, 5, 10, 12, 180, 180, 240, 210};
static ItemBonus s_sword_16_bonuses[3] = {{1, 8}, {0, 6}, {-2, 2}};
static u16 s_sword_16_values[8] = {0, 0, 4, 0, 2, 0, 5, 0};
static u16 s_sword_17_chances[8] = {0, 5, 10, 12, 180, 180, 250, 220};
static ItemBonus s_sword_17_bonuses[2] = {{1, 3}, {0, 13}};
static u16 s_sword_17_values[8] = {0, 0, 1, 0, 5, 0, 5, 0};
static u16 s_sword_18_chances[8] = {0, 4, 12, 2, 180, 160, 170, 170};
static ItemBonus s_sword_18_bonuses[4] = {{7, 4}, {6, 7}, {5, 3}, {4, 2}};
static u16 s_sword_18_values[8] = {0, 0, 0, 2, 0, 0, 20, 0};
static u16 s_sword_19_chances[8] = {6, 4, 14, 2, 230, 230, 230, 230};
static ItemBonus s_sword_19_bonuses[2] = {{1, 8}, {0, 8}};
static u16 s_sword_19_values[8] = {0, 0, 1, 10, 1, 0, 0, 0};
static u16 s_sword_20_chances[8] = {6, 0, 6, 8, 180, 180, 220, 220};
static ItemBonus s_sword_20_bonuses[3] = {{1, 6}, {0, 7}, {-1, 3}};
static u16 s_sword_20_values[8] = {0, 0, 4, 18, 3, 0, 0, 0};
static u16 s_sword_21_chances[8] = {0, 0, 6, 20, 180, 180, 250, 220};
static ItemBonus s_sword_21_bonuses[3] = {{1, 6}, {0, 9}, {-6, 1}};
static u16 s_sword_21_values[8] = {0, 1, 9, 12, 0, 0, 5, 0};
static u16 s_sword_22_chances[8] = {0, 0, 0, 8, 180, 180, 230, 210};
static ItemBonus s_sword_22_bonuses[5] = {{3, 4}, {1, 4}, {0, 4}, {-2, 4}, {-8, 4}};
static u16 s_sword_22_values[8] = {0, 0, 15, 55, 3, 0, 22, 0};
static u16 s_sword_23_chances[8] = {0, 0, 0, 8, 256, 180, 230, 180};
static ItemBonus s_sword_23_bonuses[6] = {{3, 2}, {2, 2}, {1, 4}, {0, 5}, {-1, 2}, {-7, 1}};
static u16 s_sword_23_values[8] = {0, 0, 13, 13, 4, 0, 20, 0};
static u16 s_sword_24_chances[8] = {0, 0, 4, 2, 180, 180, 230, 210};
static ItemBonus s_sword_24_bonuses[3] = {{1, 3}, {0, 10}, {-1, 3}};
static u16 s_sword_24_values[8] = {0, 0, 2, 30, 3, 0, 30, 0};
static u16 s_sword_25_chances[8] = {0, 4, 0, 2, 150, 150, 230, 250};
static u16 s_sword_25_values[8] = {0, 0, 0, 1, 3, 0, 0, 0};
static u16 s_sword_26_chances[8] = {18, 4, 6, 8, 100, 100, 150, 150};
static ItemBonus s_sword_26_bonuses[9] = {
    {7, 2}, {6, 2}, {5, 2}, {4, 2}, {3, 2}, {2, 2}, {0, 2}, {-1, 1},
    {-4, 1},
};
static u16 s_sword_26_values[8] = {0, 0, 10, 99, 6, 0, 0, 0};
static u16 s_sword_27_chances[8] = {5, 0, 6, 20, 180, 180, 240, 220};
static ItemBonus s_sword_27_bonuses[5] = {{2, 2}, {1, 4}, {0, 7}, {-1, 2}, {-3, 1}};
static u16 s_sword_27_values[8] = {0, 256, 5, 22, 3, 0, 0, 0};
static u16 s_sword_28_chances[8] = {0, 0, 0, 8, 150, 150, 200, 200};
static ItemBonus s_sword_28_bonuses[3] = {{2, 6}, {1, 6}, {0, 4}};
static u16 s_sword_28_values[8] = {0, 0, 4, 25, 2, 0, 0, 0};
static u16 s_sword_29_chances[8] = {0, 4, 6, 8, 186, 186, 206, 206};
static u16 s_sword_29_values[8] = {0, 7, 5, 5, 2, 0, 0, 0};

/* ---- rifles ---- */
static u16 s_rifle_1_chances[8] = {256, 256, 256, 256, 256, 256, 256, 256};

/* ---- coats ---- */
static u16 s_coat_1_chances[8] = {101, 18, 0, 6, 180, 180, 240, 120};
static ItemBonus s_coat_1_bonuses[2] = {{1, 2}, {0, 14}};
static u16 s_coat_1_values[6] = {0, 0, 1, 0, 30, 0};
static u16 s_coat_2_chances[8] = {60, 56, 12, 6, 180, 180, 150, 150};
static ItemBonus s_coat_2_bonuses[3] = {{1, 1}, {0, 11}, {-1, 4}};
static u16 s_coat_2_values[6] = {0, 0, 2, 0, 20, 0};
static u16 s_coat_3_chances[8] = {16, 34, 32, 24, 180, 200, 200, 200};
static ItemBonus s_coat_3_bonuses[4] = {{1, 1}, {0, 11}, {-1, 2}, {-2, 2}};
static u16 s_coat_3_values[6] = {0, 0, 4, 0, 5, 0};
static u16 s_coat_4_chances[8] = {16, 16, 16, 10, 220, 220, 220, 220};
static ItemBonus s_coat_4_bonuses[3] = {{1, 2}, {0, 12}, {-1, 2}};
static u16 s_coat_4_values[6] = {0, 1, 2, 0, 5, 0};
static u16 s_coat_5_chances[8] = {16, 16, 16, 10, 230, 230, 230, 230};
static ItemBonus s_coat_5_bonuses[3] = {{1, 2}, {0, 12}, {-1, 2}};
static u16 s_coat_5_values[6] = {0, 2, 2, 0, 5, 0};
static u16 s_coat_6_chances[8] = {16, 16, 16, 10, 250, 250, 250, 250};
static ItemBonus s_coat_6_bonuses[3] = {{1, 2}, {0, 12}, {-1, 2}};
static u16 s_coat_6_values[6] = {0, 4, 2, 0, 5, 0};
static u16 s_coat_7_chances[8] = {8, 12, 16, 14, 250, 250, 250, 250};
static ItemBonus s_coat_7_bonuses[3] = {{2, 1}, {1, 2}, {0, 13}};
static u16 s_coat_7_values[6] = {0, 0, 2, 25, 10, 0};
static u16 s_coat_8_chances[8] = {8, 12, 16, 14, 250, 250, 240, 240};
static ItemBonus s_coat_8_bonuses[3] = {{2, 1}, {1, 2}, {0, 13}};
static u16 s_coat_8_values[6] = {0, 0, 2, 25, 10, 0};
static u16 s_coat_9_chances[8] = {1, 10, 16, 16, 210, 210, 250, 220};
static ItemBonus s_coat_9_bonuses[3] = {{2, 1}, {1, 2}, {0, 13}};
static u16 s_coat_9_values[6] = {0, 0, 2, 3, 5, 0};
static u16 s_coat_10_chances[8] = {6, 12, 16, 14, 250, 250, 250, 250};
static ItemBonus s_coat_10_bonuses[3] = {{2, 1}, {1, 2}, {0, 13}};
static u16 s_coat_10_values[6] = {0, 0, 2, 30, 5, 0};
static u16 s_coat_11_chances[8] = {6, 12, 16, 14, 200, 200, 140, 110};
static ItemBonus s_coat_11_bonuses[2] = {{1, 3}, {0, 13}};
static u16 s_coat_11_values[6] = {0, 0, 3, 65506, 30, 0};
static u16 s_coat_12_chances[8] = {0, 0, 8, 20, 200, 200, 240, 210};
static ItemBonus s_coat_12_bonuses[2] = {{1, 3}, {0, 13}};
static u16 s_coat_12_values[6] = {0, 0, 6, 0, 30, 0};
static u16 s_coat_13_chances[8] = {0, 6, 16, 20, 180, 180, 180, 210};
static ItemBonus s_coat_13_bonuses[4] = {{5, 8}, {4, 3}, {3, 3}, {2, 2}};
static u16 s_coat_13_values[6] = {0, 0, 0, 0, 5, 0};
static u16 s_coat_14_chances[8] = {0, 6, 12, 12, 150, 150, 180, 140};
static ItemBonus s_coat_14_bonuses[3] = {{1, 3}, {0, 10}, {-1, 3}};
static u16 s_coat_14_values[6] = {0, 0, 7, 0, 0, 0};
static u16 s_coat_15_chances[8] = {2, 8, 0, 6, 200, 200, 230, 210};
static u16 s_coat_15_values[6] = {0, 0, 0, 0, 0, 0};
static u16 s_coat_16_chances[8] = {0, 10, 12, 12, 154, 154, 154, 154};
static u16 s_coat_16_values[6] = {0, 0, 4, 0, 0, 0};
static u16 s_coat_17_chances[8] = {0, 0, 8, 10, 154, 154, 154, 154};
static u16 s_coat_17_values[6] = {0, 27904, 4, 0, 0, 0};
static u16 s_coat_18_chances[8] = {0, 6, 12, 20, 104, 104, 104, 104};
static u16 s_coat_18_values[6] = {0, 0, 9, 0, 0, 0};
static u16 s_coat_19_chances[8] = {0, 6, 16, 18, 224, 224, 224, 204};
static u16 s_coat_19_values[6] = {0, 7, 3, 0, 0, 0};

/* ---- wings ---- */
static u16 s_wing_1_chances[8] = {60, 30, 20, 18, 240, 240, 240, 240};
static u16 s_wing_1_values[4] = {0, 0, 5, 0};
static u16 s_wing_2_chances[8] = {16, 22, 30, 28, 250, 250, 250, 250};
static ItemBonus s_wing_2_bonuses[3] = {{4, 3}, {3, 6}, {2, 7}};
static u16 s_wing_2_values[4] = {0, 0, 5, 0};
static u16 s_wing_3_chances[8] = {16, 22, 30, 28, 240, 240, 240, 240};
static ItemBonus s_wing_3_bonuses[2] = {{4, 1}, {3, 15}};
static u16 s_wing_3_values[4] = {0, 0, 5, 0};
static u16 s_wing_4_chances[8] = {16, 22, 30, 28, 250, 250, 250, 240};
static ItemBonus s_wing_4_bonuses[2] = {{30, 8}, {25, 8}};
static u16 s_wing_4_values[4] = {0, 0, 5, 0};
static u16 s_wing_5_chances[8] = {0, 14, 18, 22, 200, 200, 190, 180};
static ItemBonus s_wing_5_bonuses[2] = {{2, 4}, {1, 12}};
static u16 s_wing_5_values[4] = {0, 0, 5, 0};
static u16 s_wing_6_chances[8] = {16, 22, 20, 22, 250, 250, 60, 70};
static u16 s_wing_6_values[4] = {0, 0, 30, 0};
static u16 s_wing_7_chances[8] = {0, 0, 0, 0, 256, 240, 240, 240};
static ItemBonus s_wing_7_bonuses[8] = {{18, 1}, {16, 2}, {14, 2}, {12, 3}, {10, 3}, {8, 2}, {5, 2}, {3, 1}};
static u16 s_wing_7_values[4] = {0, 256, 25, 0};
static u16 s_wing_8_chances[8] = {44, 32, 22, 18, 240, 240, 240, 240};
static ItemBonus s_wing_8_bonuses[8] = {{18, 1}, {16, 2}, {14, 2}, {12, 3}, {10, 3}, {8, 2}, {5, 2}, {3, 1}};
static u16 s_wing_8_values[4] = {0, 8704, 25, 0};
static u16 s_wing_9_chances[8] = {44, 32, 22, 18, 240, 240, 240, 240};
static ItemBonus s_wing_9_bonuses[8] = {{18, 1}, {16, 2}, {14, 2}, {12, 3}, {10, 3}, {8, 2}, {5, 2}, {3, 1}};
static u16 s_wing_9_values[4] = {0, 1280, 25, 0};
static u16 s_wing_10_chances[8] = {44, 32, 22, 18, 240, 240, 240, 240};
static ItemBonus s_wing_10_bonuses[8] = {{18, 1}, {16, 2}, {14, 2}, {12, 3}, {10, 3}, {8, 2}, {5, 2}, {3, 1}};
static u16 s_wing_10_values[4] = {0, 10240, 25, 0};
static u16 s_wing_11_chances[8] = {0, 0, 10, 12, 140, 140, 140, 140};
static ItemBonus s_wing_11_bonuses[8] = {{18, 1}, {16, 2}, {14, 2}, {12, 3}, {10, 3}, {8, 2}, {5, 2}, {3, 1}};
static u16 s_wing_11_values[4] = {0, 28416, 5, 0};
static u16 s_wing_12_chances[8] = {0, 14, 14, 22, 154, 154, 154, 154};
static u16 s_wing_12_values[4] = {0, 0, 10, 0};
static u16 s_wing_13_chances[8] = {0, 14, 18, 22, 254, 254, 254, 254};
static u16 s_wing_13_values[4] = {0, 0, 0, 0};

/* ---- hearts ---- */
static u16 s_heart_1_chances[8] = {210, 186, 156, 90, 210, 230, 230, 220};
static ItemBonus s_heart_1_bonuses[2] = {{0, 15}, {4096, 1}};
static u16 s_heart_2_chances[8] = {34, 50, 72, 128, 210, 240, 230, 210};
static ItemBonus s_heart_2_bonuses[2] = {{0, 14}, {4096, 2}};
static u16 s_heart_3_chances[8] = {12, 20, 28, 38, 210, 220, 200, 200};
static ItemBonus s_heart_3_bonuses[2] = {{0, 16}, {4096, 0}};

/* ---- flesh ---- */
static u16 s_flesh_1_chances[8] = {212, 128, 46, 20, 210, 210, 220, 230};
static ItemBonus s_flesh_1_bonuses[2] = {{0, 14}, {4096, 2}};
static u16 s_flesh_2_chances[8] = {24, 80, 112, 80, 210, 200, 220, 210};
static ItemBonus s_flesh_2_bonuses[2] = {{0, 15}, {4096, 1}};
static u16 s_flesh_3_chances[8] = {8, 32, 74, 128, 230, 210, 220, 180};
static ItemBonus s_flesh_3_bonuses[2] = {{0, 14}, {4096, 2}};
static u16 s_flesh_4_chances[8] = {12, 16, 24, 28, 220, 200, 200, 200};
static ItemBonus s_flesh_4_bonuses[2] = {{0, 16}, {4096, 0}};

/* ---- boxes ---- */
static u16 s_box_1_chances[8] = {6, 6, 6, 6, 100, 100, 38, 38};
static u16 s_box_2_chances[8] = {26, 16, 17, 32, 240, 240, 240, 240};
static ItemBonus s_box_2_bonuses[6] = {{10, 1}, {50, 3}, {70, 3}, {100, 3}, {200, 1}, {999, 5}};
static u16 s_box_3_chances[8] = {0, 21, 17, 0, 240, 240, 240, 240};
static ItemBonus s_box_3_bonuses[3] = {{2066, 10}, {1029, 5}, {1795, 1}};
static u16 s_box_4_chances[8] = {10, 12, 10, 0, 230, 230, 230, 230};
static ItemBonus s_box_4_bonuses[4] = {{2320, 4}, {3092, 4}, {3093, 4}, {275, 4}};
static u16 s_box_5_chances[8] = {10, 12, 10, 0, 240, 240, 240, 240};
static ItemBonus s_box_5_bonuses[6] = {{2834, 2}, {2835, 2}, {2584, 2}, {1809, 2}, {3088, 4}, {2325, 4}};
static u16 s_box_6_chances[8] = {0, 10, 10, 20, 220, 220, 220, 220};
static u16 s_box_7_chances[8] = {16, 21, 17, 32, 220, 220, 220, 220};
static u16 s_box_8_chances[8] = {36, 30, 22, 38, 240, 240, 240, 240};
static ItemBonus s_box_8_bonuses[8] = {
    {258, 6}, {770, 3}, {1281, 1}, {1537, 1}, {2050, 1}, {2311, 1}, {2827, 2}, {3349, 1},
};
static u16 s_box_9_chances[8] = {40, 21, 17, 0, 230, 230, 230, 230};
static ItemBonus s_box_9_bonuses[3] = {{1539, 4}, {1538, 10}, {1537, 2}};
static u16 s_box_10_chances[8] = {0, 21, 17, 0, 240, 240, 240, 240};
static ItemBonus s_box_10_bonuses[7] = {{1802, 1}, {1816, 3}, {1794, 2}, {1795, 2}, {1796, 3}, {1801, 2}, {1817, 3}};
static u16 s_box_11_chances[8] = {0, 0, 10, 20, 200, 200, 200, 200};
static ItemBonus s_box_11_bonuses[4] = {{261, 4}, {277, 4}, {772, 4}, {2821, 4}};
static u16 s_box_12_chances[8] = {0, 12, 10, 0, 240, 240, 240, 240};
static ItemBonus s_box_12_bonuses[2] = {{2582, 6}, {2070, 10}};
static u16 s_box_13_chances[8] = {10, 8, 8, 6, 236, 236, 236, 236};
static u16 s_box_14_chances[8] = {0, 8, 8, 6, 250, 250, 250, 250};
static u16 s_box_15_chances[8] = {0, 8, 8, 6, 250, 250, 250, 250};
static u16 s_box_16_chances[8] = {10, 4, 5, 8, 220, 220, 220, 220};
static u16 s_box_17_chances[8] = {0, 0, 5, 8, 240, 240, 240, 240};
static ItemBonus s_box_17_bonuses[8] = {
    {771, 2}, {772, 2}, {770, 2}, {273, 2}, {282, 2}, {276, 2}, {277, 2}, {1036, 2},
};
static u16 s_box_18_chances[8] = {30, 14, 10, 0, 240, 240, 240, 240};
static ItemBonus s_box_18_bonuses[10] = {
    {2817, 3}, {2821, 2}, {2822, 2}, {2829, 1}, {2828, 1}, {2831, 1}, {2832, 1}, {2834, 2},
    {2835, 1}, {2820, 2},
};
static u16 s_box_19_chances[8] = {20, 4, 5, 8, 240, 240, 240, 240};
static ItemBonus s_box_19_bonuses[4] = {{267, 4}, {271, 4}, {266, 4}, {260, 4}};
static u16 s_box_20_chances[8] = {0, 0, 5, 8, 240, 240, 240, 240};
static ItemBonus s_box_20_bonuses[4] = {{2057, 1}, {2058, 1}, {2059, 6}, {2060, 8}};
static u16 s_box_21_chances[8] = {0, 0, 10, 20, 50, 50, 50, 50};
static u16 s_box_22_chances[8] = {0, 0, 3, 6, 240, 240, 240, 240};
static u16 s_box_23_chances[8] = {0, 0, 3, 6, 240, 240, 240, 240};
static u16 s_box_24_chances[8] = {0, 0, 3, 6, 250, 250, 230, 220};
static ItemBonus s_box_24_bonuses[2] = {{284, 8}, {785, 8}};
static u16 s_box_25_chances[8] = {26, 14, 10, 20, 250, 250, 250, 250};
static u16 s_box_26_chances[8] = {0, 0, 0, 0, 50, 50, 50, 50};
static ItemBonus s_box_26_bonuses[3] = {{10, 6}, {11, 4}, {12, 6}};
static u16 s_box_27_chances[8] = {16, 14, 10, 0, 250, 250, 250, 250};
static ItemBonus s_box_27_bonuses[3] = {{2055, 10}, {2057, 4}, {2058, 2}};

/* ---- fluids ---- */
static u16 s_fluid_1_chances[8] = {36, 29, 21, 25, 220, 220, 220, 220};
static u16 s_fluid_2_chances[8] = {30, 14, 10, 13, 220, 220, 220, 220};
static u16 s_fluid_3_chances[8] = {30, 10, 8, 4, 220, 220, 220, 220};
static u16 s_fluid_4_chances[8] = {20, 3, 12, 6, 220, 220, 220, 220};
static u16 s_fluid_5_chances[8] = {5, 1, 6, 9, 108, 108, 108, 108};
static u16 s_fluid_6_chances[8] = {5, 1, 8, 11, 108, 108, 108, 108};
static u16 s_fluid_7_chances[8] = {10, 16, 20, 18, 220, 220, 220, 220};
static u16 s_fluid_8_chances[8] = {10, 2, 7, 7, 128, 128, 128, 128};
static u16 s_fluid_9_chances[8] = {10, 19, 20, 18, 200, 200, 200, 200};
static u16 s_fluid_10_chances[8] = {10, 7, 11, 7, 200, 200, 200, 200};
static u16 s_fluid_11_chances[8] = {5, 5, 14, 10, 200, 200, 200, 200};
static u16 s_fluid_12_chances[8] = {5, 3, 4, 5, 200, 200, 200, 200};
static u16 s_fluid_13_chances[8] = {0, 1, 6, 10, 240, 240, 240, 240};
static u16 s_fluid_14_chances[8] = {0, 17, 12, 10, 240, 240, 240, 240};
static u16 s_fluid_15_chances[8] = {0, 17, 15, 13, 240, 240, 240, 240};
static u16 s_fluid_16_chances[8] = {0, 1, 1, 3, 240, 240, 240, 240};
static u16 s_fluid_17_chances[8] = {40, 24, 20, 20, 240, 240, 240, 240};
static u16 s_fluid_18_chances[8] = {0, 10, 6, 13, 220, 220, 220, 220};
static u16 s_fluid_19_chances[8] = {0, 14, 4, 12, 203, 203, 200, 220};
static u16 s_fluid_20_chances[8] = {0, 10, 10, 3, 240, 240, 240, 240};
static u16 s_fluid_21_chances[8] = {30, 24, 3, 22, 240, 240, 240, 240};
static ItemBonus s_fluid_21_bonuses[2] = {{2, 6}, {1, 10}};
static u16 s_fluid_22_chances[8] = {0, 13, 16, 10, 200, 200, 200, 200};
static u16 s_fluid_23_chances[8] = {0, 2, 8, 3, 240, 240, 240, 240};
static u16 s_fluid_24_chances[8] = {0, 0, 4, 2, 50, 50, 50, 50};
static u16 s_fluid_25_chances[8] = {10, 13, 10, 2, 50, 50, 50, 50};
static ItemBonus s_fluid_25_bonuses[15] = {
    {3330, 1}, {3331, 1}, {3332, 1}, {3333, 2}, {3334, 1}, {3335, 1}, {3336, 1}, {3337, 1},
    {3338, 1}, {3339, 1}, {3340, 1}, {3341, 1}, {3342, 1}, {3343, 1}, {3344, 1},
};

/* ---- brands ---- */
static u16 s_brand_1_chances[8] = {26, 14, 10, 8, 190, 190, 220, 250};
static u16 s_brand_2_chances[8] = {20, 15, 10, 7, 180, 180, 200, 250};
static u16 s_brand_3_chances[8] = {0, 10, 10, 5, 180, 180, 220, 250};
static u16 s_brand_4_chances[8] = {10, 10, 10, 4, 180, 180, 200, 230};
static u16 s_brand_5_chances[8] = {10, 20, 15, 4, 200, 200, 220, 240};
static u16 s_brand_6_chances[8] = {10, 5, 10, 25, 20, 20, 120, 250};
static u16 s_brand_7_chances[8] = {0, 20, 17, 20, 222, 222, 222, 222};
static u16 s_brand_8_chances[8] = {40, 15, 10, 10, 200, 200, 220, 253};
static u16 s_brand_9_chances[8] = {0, 2, 8, 10, 100, 100, 180, 250};
static u16 s_brand_10_chances[8] = {10, 1, 2, 3, 110, 110, 110, 110};
static u16 s_brand_11_chances[8] = {0, 2, 4, 6, 10, 10, 10, 10};
static u16 s_brand_12_chances[8] = {10, 8, 18, 20, 240, 240, 250, 250};
static u16 s_brand_13_chances[8] = {10, 12, 11, 10, 180, 180, 240, 250};
static u16 s_brand_14_chances[8] = {10, 15, 11, 21, 170, 170, 240, 250};
static u16 s_brand_15_chances[8] = {10, 16, 19, 17, 180, 180, 240, 250};
static u16 s_brand_16_chances[8] = {10, 15, 13, 10, 180, 180, 240, 250};
static u16 s_brand_17_chances[8] = {0, 13, 10, 4, 240, 240, 240, 240};
static u16 s_brand_18_chances[8] = {10, 13, 15, 18, 100, 100, 200, 240};
static u16 s_brand_19_chances[8] = {10, 16, 16, 13, 100, 100, 200, 240};
static u16 s_brand_20_chances[8] = {10, 12, 20, 10, 100, 100, 180, 240};
static u16 s_brand_21_chances[8] = {40, 14, 8, 17, 100, 100, 200, 240};
static u16 s_brand_22_chances[8] = {10, 8, 9, 14, 80, 80, 180, 240};

/* ---- torturers ---- */
static u16 s_torturer_1_chances[8] = {20, 22, 14, 6, 240, 240, 240, 240};
static u16 s_torturer_2_chances[8] = {46, 22, 12, 10, 240, 240, 240, 240};
static u16 s_torturer_3_chances[8] = {20, 27, 12, 15, 240, 240, 240, 240};
static u16 s_torturer_4_chances[8] = {20, 20, 12, 17, 240, 240, 240, 240};
static u16 s_torturer_5_chances[8] = {20, 20, 12, 19, 240, 240, 240, 240};
static u16 s_torturer_6_chances[8] = {0, 6, 9, 2, 240, 240, 240, 240};
static u16 s_torturer_7_chances[8] = {0, 6, 9, 2, 240, 240, 240, 240};
static u16 s_torturer_8_chances[8] = {0, 6, 9, 2, 240, 240, 240, 240};
static u16 s_torturer_9_chances[8] = {0, 1, 2, 2, 240, 240, 240, 240};
static u16 s_torturer_10_chances[8] = {0, 6, 9, 2, 240, 240, 240, 240};
static u16 s_torturer_11_chances[8] = {0, 5, 9, 2, 250, 250, 250, 250};
static u16 s_torturer_12_chances[8] = {0, 8, 5, 7, 250, 250, 250, 250};
static u16 s_torturer_13_chances[8] = {20, 2, 10, 18, 240, 240, 240, 240};
static u16 s_torturer_14_chances[8] = {20, 3, 6, 5, 250, 250, 250, 250};
static u16 s_torturer_15_chances[8] = {10, 4, 12, 14, 250, 250, 250, 250};
static u16 s_torturer_16_chances[8] = {0, 15, 8, 7, 250, 250, 250, 250};
static u16 s_torturer_17_chances[8] = {20, 6, 6, 8, 250, 250, 250, 250};
static u16 s_torturer_18_chances[8] = {10, 3, 17, 23, 250, 250, 250, 250};
static u16 s_torturer_19_chances[8] = {10, 22, 28, 28, 250, 250, 250, 250};
static u16 s_torturer_20_chances[8] = {10, 17, 12, 14, 250, 250, 250, 250};
static u16 s_torturer_21_chances[8] = {20, 21, 20, 29, 250, 250, 250, 250};
static u16 s_torturer_22_chances[8] = {10, 8, 16, 15, 250, 250, 250, 250};
static u16 s_torturer_23_chances[8] = {0, 4, 5, 5, 30, 30, 30, 30};
static u16 s_torturer_24_chances[8] = {0, 2, 2, 4, 30, 30, 30, 30};

/* ---- patterns ---- */
static u16 s_trap_1_chances[8] = {0, 40, 26, 22, 256, 256, 256, 256};
static ItemBonus s_trap_1_bonuses[3] = {{1, 4}, {2, 8}, {3, 4}};
static u16 s_trap_2_chances[8] = {0, 15, 17, 20, 256, 256, 256, 256};
static ItemBonus s_trap_2_bonuses[3] = {{2, 7}, {3, 8}, {4, 1}};
static u16 s_trap_3_chances[8] = {0, 15, 17, 18, 256, 256, 256, 256};
static ItemBonus s_trap_3_bonuses[3] = {{2, 4}, {3, 8}, {4, 4}};
static u16 s_trap_4_chances[8] = {0, 20, 25, 25, 256, 256, 256, 256};
static ItemBonus s_trap_4_bonuses[3] = {{2, 6}, {3, 8}, {4, 2}};
static u16 s_trap_5_chances[8] = {0, 20, 20, 5, 256, 256, 256, 256};
static ItemBonus s_trap_5_bonuses[3] = {{3, 7}, {4, 8}, {5, 1}};
static u16 s_trap_6_chances[8] = {0, 10, 10, 5, 256, 256, 256, 256};
static ItemBonus s_trap_6_bonuses[3] = {{3, 7}, {4, 8}, {5, 1}};
static u16 s_trap_7_chances[8] = {0, 20, 20, 7, 256, 256, 256, 256};
static ItemBonus s_trap_7_bonuses[3] = {{3, 7}, {4, 8}, {5, 1}};
static u16 s_trap_8_chances[8] = {0, 10, 8, 14, 256, 256, 256, 256};
static ItemBonus s_trap_8_bonuses[3] = {{2, 7}, {3, 8}, {4, 1}};
static u16 s_trap_9_chances[8] = {0, 10, 6, 12, 256, 256, 256, 256};
static ItemBonus s_trap_9_bonuses[3] = {{2, 7}, {3, 8}, {4, 1}};
static u16 s_trap_10_chances[8] = {0, 10, 10, 16, 256, 256, 256, 256};
static ItemBonus s_trap_10_bonuses[3] = {{2, 7}, {3, 8}, {4, 1}};
static u16 s_trap_11_chances[8] = {0, 5, 10, 19, 256, 256, 256, 256};
static u16 s_trap_12_chances[8] = {0, 1, 2, 3, 256, 256, 256, 256};
static ItemBonus s_trap_12_bonuses[3] = {{2, 6}, {3, 8}, {4, 2}};
static u16 s_trap_13_chances[8] = {0, 20, 10, 8, 256, 256, 256, 256};
static ItemBonus s_trap_13_bonuses[3] = {{1, 10}, {2, 4}, {3, 2}};
static u16 s_trap_14_chances[8] = {0, 16, 14, 10, 256, 256, 256, 256};
static ItemBonus s_trap_14_bonuses[3] = {{1, 10}, {2, 5}, {3, 1}};
static u16 s_trap_15_chances[8] = {0, 2, 4, 6, 256, 256, 256, 256};
static ItemBonus s_trap_15_bonuses[3] = {{2, 2}, {3, 8}, {4, 6}};
static u16 s_trap_16_chances[8] = {0, 1, 2, 3, 256, 256, 256, 256};
static ItemBonus s_trap_16_bonuses[3] = {{2, 2}, {3, 8}, {4, 6}};
static u16 s_trap_17_chances[8] = {0, 1, 3, 10, 256, 256, 256, 256};
static ItemBonus s_trap_17_bonuses[3] = {{2, 6}, {3, 8}, {4, 2}};
static u16 s_trap_18_chances[8] = {0, 1, 2, 3, 256, 256, 256, 256};
static ItemBonus s_trap_18_bonuses[3] = {{2, 6}, {3, 8}, {4, 2}};
static u16 s_trap_19_chances[8] = {0, 6, 18, 26, 256, 256, 256, 256};
static ItemBonus s_trap_19_bonuses[3] = {{2, 6}, {3, 8}, {4, 2}};
static u16 s_trap_20_chances[8] = {0, 5, 10, 10, 256, 256, 256, 256};
static u16 s_trap_21_chances[8] = {0, 20, 18, 10, 256, 256, 256, 256};
static ItemBonus s_trap_21_bonuses[4] = {{1, 4}, {2, 9}, {3, 2}, {4, 1}};
static u16 s_trap_22_chances[8] = {0, 8, 4, 4, 256, 256, 256, 256};
static ItemBonus s_trap_22_bonuses[3] = {{2, 6}, {3, 8}, {4, 2}};

/* ---- bones ---- */
static u16 s_bone_1_chances[8] = {26, 10, 16, 2, 80, 80, 80, 80};
static ItemBonus s_bone_1_bonuses[3] = {{5, 2}, {4, 10}, {3, 4}};
static u16 s_bone_2_chances[8] = {30, 16, 25, 28, 80, 80, 60, 50};
static ItemBonus s_bone_2_bonuses[3] = {{5, 2}, {4, 10}, {3, 4}};
static u16 s_bone_3_chances[8] = {35, 20, 22, 19, 90, 90, 70, 50};
static ItemBonus s_bone_3_bonuses[3] = {{5, 2}, {4, 10}, {3, 4}};
static u16 s_bone_4_chances[8] = {35, 11, 20, 22, 200, 200, 100, 50};
static ItemBonus s_bone_4_bonuses[3] = {{5, 2}, {4, 10}, {3, 4}};
static u16 s_bone_5_chances[8] = {0, 7, 7, 9, 50, 50, 90, 50};
static ItemBonus s_bone_5_bonuses[3] = {{5, 2}, {4, 10}, {3, 4}};
static u16 s_bone_6_chances[8] = {20, 4, 15, 15, 50, 50, 250, 150};
static ItemBonus s_bone_6_bonuses[2] = {{3, 3}, {2, 13}};
static u16 s_bone_7_chances[8] = {0, 5, 2, 2, 50, 50, 50, 50};
static ItemBonus s_bone_7_bonuses[3] = {{4, 1}, {3, 5}, {2, 10}};
static u16 s_bone_8_chances[8] = {0, 5, 5, 5, 50, 50, 50, 50};
static ItemBonus s_bone_8_bonuses[3] = {{4, 1}, {3, 5}, {2, 10}};
static u16 s_bone_9_chances[8] = {0, 5, 8, 8, 50, 50, 50, 50};
static ItemBonus s_bone_9_bonuses[3] = {{4, 1}, {3, 5}, {2, 10}};
static u16 s_bone_10_chances[8] = {0, 5, 10, 12, 50, 50, 50, 50};
static ItemBonus s_bone_10_bonuses[3] = {{4, 1}, {3, 5}, {2, 10}};
static u16 s_bone_11_chances[8] = {0, 5, 10, 10, 50, 50, 50, 50};
static ItemBonus s_bone_11_bonuses[3] = {{4, 1}, {3, 5}, {2, 10}};
static u16 s_bone_12_chances[8] = {0, 5, 12, 6, 50, 50, 50, 50};
static ItemBonus s_bone_12_bonuses[3] = {{4, 1}, {3, 5}, {2, 10}};
static u16 s_bone_13_chances[8] = {0, 2, 6, 10, 50, 50, 50, 50};
static ItemBonus s_bone_13_bonuses[3] = {{4, 1}, {3, 5}, {2, 10}};
static u16 s_bone_14_chances[8] = {15, 5, 5, 6, 230, 230, 100, 50};
static ItemBonus s_bone_14_bonuses[3] = {{4, 4}, {3, 6}, {2, 6}};
static u16 s_bone_15_chances[8] = {25, 23, 21, 7, 150, 150, 50, 50};
static ItemBonus s_bone_15_bonuses[3] = {{4, 1}, {3, 3}, {2, 12}};
static u16 s_bone_16_chances[8] = {20, 25, 10, 10, 150, 150, 50, 50};
static ItemBonus s_bone_16_bonuses[3] = {{4, 2}, {3, 4}, {2, 10}};
static u16 s_bone_17_chances[8] = {0, 2, 3, 5, 250, 250, 250, 250};
static ItemBonus s_bone_17_bonuses[3] = {{4, 2}, {3, 4}, {2, 10}};
static u16 s_bone_18_chances[8] = {0, 2, 8, 14, 204, 224, 180, 150};
static ItemBonus s_bone_18_bonuses[3] = {{3, 4}, {2, 11}, {1, 1}};
static u16 s_bone_19_chances[8] = {20, 20, 20, 20, 200, 200, 190, 50};
static ItemBonus s_bone_19_bonuses[3] = {{7, 1}, {5, 5}, {4, 10}};
static u16 s_bone_20_chances[8] = {0, 10, 3, 8, 50, 50, 50, 50};
static u16 s_bone_21_chances[8] = {0, 5, 3, 2, 50, 50, 50, 50};
static u16 s_bone_22_chances[8] = {30, 32, 20, 7, 50, 50, 50, 50};
static ItemBonus s_bone_22_bonuses[3] = {{2, 2}, {3, 8}, {4, 6}};
static u16 s_bone_23_chances[8] = {0, 32, 5, 29, 250, 250, 230, 210};
static ItemBonus s_bone_23_bonuses[2] = {{2, 6}, {1, 10}};

/* ---- parasites ---- */
static u16 s_parasite_1_chances[8] = {0, 12, 1, 4, 208, 208, 228, 238};
static ItemBonus s_parasite_1_bonuses[6] = {{3333, 3}, {3334, 3}, {3335, 3}, {3336, 2}, {3345, 3}, {3330, 2}};
static u16 s_parasite_1_values[6] = {0, 0, 0, 0, 0, 0};
static u16 s_parasite_2_chances[8] = {0, 20, 21, 19, 230, 230, 240, 250};
static u16 s_parasite_2_values[6] = {12289, 0, 65534, 25, 0, 1};
static u16 s_parasite_3_chances[8] = {0, 20, 21, 9, 230, 230, 240, 250};
static u16 s_parasite_3_values[6] = {12289, 0, 65534, 25, 0, 2};
static u16 s_parasite_4_chances[8] = {0, 15, 22, 9, 220, 220, 230, 240};
static u16 s_parasite_4_values[6] = {12289, 0, 65534, 25, 0, 4};
static u16 s_parasite_5_chances[8] = {0, 25, 32, 32, 200, 200, 210, 220};
static ItemBonus s_parasite_5_bonuses[5] = {{10, 1}, {12, 2}, {15, 5}, {20, 4}, {25, 4}};
static u16 s_parasite_5_values[6] = {12288, 0, 65534, 25, 0, 0};
static u16 s_parasite_6_chances[8] = {0, 25, 30, 37, 210, 210, 220, 240};
static ItemBonus s_parasite_6_bonuses[5] = {{10, 4}, {12, 4}, {15, 4}, {20, 2}, {25, 2}};
static u16 s_parasite_6_values[6] = {12288, 0, 65534, 25, 0, 0};
static u16 s_parasite_7_chances[8] = {0, 7, 10, 6, 210, 210, 220, 240};
static ItemBonus s_parasite_7_bonuses[2] = {{2, 12}, {1, 4}};
static u16 s_parasite_7_values[6] = {12288, 0, 65534, 25, 0, 0};
static u16 s_parasite_8_chances[8] = {0, 5, 6, 12, 230, 230, 240, 250};
static ItemBonus s_parasite_8_bonuses[2] = {{2, 10}, {1, 6}};
static u16 s_parasite_8_values[6] = {12288, 0, 65534, 25, 0, 0};
static u16 s_parasite_9_chances[8] = {0, 18, 11, 10, 230, 230, 240, 250};
static ItemBonus s_parasite_9_bonuses[5] = {{30, 2}, {25, 2}, {20, 2}, {15, 4}, {10, 6}};
static u16 s_parasite_9_values[6] = {12288, 0, 65534, 25, 0, 0};
static u16 s_parasite_10_chances[8] = {0, 1, 10, 9, 220, 220, 230, 240};
static u16 s_parasite_10_values[6] = {12292, 0, 65534, 25, 0, 256};
static u16 s_parasite_11_chances[8] = {0, 2, 8, 15, 220, 220, 230, 240};
static u16 s_parasite_11_values[6] = {12292, 0, 65534, 25, 0, 512};
static u16 s_parasite_12_chances[8] = {0, 10, 4, 18, 220, 220, 230, 240};
static u16 s_parasite_12_values[6] = {12292, 0, 65534, 25, 0, 1024};
static u16 s_parasite_13_chances[8] = {0, 2, 13, 2, 220, 220, 230, 240};
static u16 s_parasite_13_values[6] = {12292, 0, 65534, 25, 0, 2048};
static u16 s_parasite_14_chances[8] = {0, 6, 10, 8, 200, 200, 200, 200};
static u16 s_parasite_14_values[6] = {12292, 0, 65534, 25, 0, 4096};
static u16 s_parasite_15_chances[8] = {0, 6, 10, 0, 200, 200, 200, 200};
static u16 s_parasite_15_values[6] = {12292, 0, 65534, 25, 0, 8192};
static u16 s_parasite_16_chances[8] = {0, 1, 10, 6, 200, 200, 200, 200};
static u16 s_parasite_16_values[6] = {12292, 0, 65534, 25, 0, 16384};
static u16 s_parasite_17_chances[8] = {0, 19, 20, 14, 200, 200, 200, 200};
static u16 s_parasite_17_values[6] = {12289, 0, 65534, 25, 0, 0};
static u16 s_parasite_18_chances[8] = {0, 30, 3, 20, 254, 254, 250, 250};
static u16 s_parasite_18_values[6] = {8191, 0, 65534, 125, 0, 0};
static u16 s_parasite_19_chances[8] = {0, 20, 2, 1, 200, 200, 200, 200};
static u16 s_parasite_19_values[6] = {4160, 0, 0, 24, 0, 0};
static u16 s_parasite_20_chances[8] = {0, 0, 0, 5, 20, 20, 20, 20};
static ItemBonus s_parasite_20_bonuses[3] = {{1, 10}, {2, 4}, {3, 2}};
static u16 s_parasite_20_values[6] = {4096, 0, 65534, 127, 0, 0};
static u16 s_parasite_21_chances[8] = {0, 10, 10, 5, 20, 20, 20, 20};
static u16 s_parasite_21_values[6] = {8191, 0, 65534, 63, 0, 0};
static u16 s_parasite_22_chances[8] = {0, 0, 0, 11, 200, 200, 200, 200};
static u16 s_parasite_22_values[6] = {4096, 0, 0, 88, 0, 0};
static u16 s_parasite_23_chances[8] = {0, 2, 2, 4, 200, 200, 200, 200};
static u16 s_parasite_23_values[6] = {4096, 0, 0, 40, 0, 0};
static u16 s_unused[8] = {22616, 88, 22616, 88, 22616, 88, 22616, 88};

/* ---- for all items of a kind ---- */

SVec3 g_item_no_turn = {0, 0, 0, 0};

static s16 s_item_boxes[14][3] = {
    {30, -16, 0}, {24, -16, 0}, {20, -16, 0}, {20, -16, 0}, {10, -16, 0},
    {12, -16, 0}, {10, -16, 0}, {10, -16, 0}, {8, -16, 0}, {24, -16, 0},
    {16, -16, 0}, {8, -16, 0}, {20, -16, 0}, {10, -16, 0},
};

/* How big they are, for hitting something. */
ItemShape g_item_shapes[14] = {
    {0x1e000, s_item_boxes[0]}, {0x18000, s_item_boxes[1]}, {0x14000, s_item_boxes[2]},
    {0x14000, s_item_boxes[3]}, {0xa000, s_item_boxes[4]}, {0xc000, s_item_boxes[5]},
    {0xa000, s_item_boxes[6]}, {0xa000, s_item_boxes[7]}, {0x8000, s_item_boxes[8]},
    {0x18000, s_item_boxes[9]}, {0x10000, s_item_boxes[10]}, {0x8000, s_item_boxes[11]},
    {0x14000, s_item_boxes[12]}, {0x14000, s_item_boxes[13]},
};

/* What happens when one is thrown */
void (*g_item_throws[14])(Actor *item) = {
    sword_throw, 0, coat_throw, wing_throw, food_throw, food_throw, 0,
    0, 0, 0, trap_throw, bone_throw, parasite_throw, 0,
};
u16 g_item_falls[14] = {320, 96, 320, 80, 112, 128, 160, 64, 48, 144, 192, 32, 69, 336};
u16 g_item_sounds[14] = {
    0x105, 0x106, 0x107, 0x107, 0x108, 0x108, 0x109, 0x10a, 0x109, 0x10b, 0x107, 0x10c, 0x10d, 0x105,
};

/* ... and when it hits somebody. */
void (*g_item_hits[14])(Actor *item, Actor *hit) = {
    sword_strike, item_hit, item_hit, item_hit, item_hit, item_heal, box_strike,
    fluid_strike, item_hit, torturer_strike, item_hit, bone_strike, parasite_strike, item_hit,
};
s32 g_item_pages[15] = {0, 0, 1, 0, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0};

/* How many different ones there are. */
u16 g_kind_counts[14] = {29, 1, 19, 13, 3, 4, 27, 25, 22, 24, 22, 23, 23, 7};

/* What items do by themselves in the bag. */
ItemHabit g_item_habits[6] = {
    {0x11b, sword_curse}, {0x30e, coat_slip_off}, {0x715, box_swallow},
    {0x716, box_laugh}, {0x717, box_spread}, {0, 0},
};

/* In the order that somebody tells of them. */
u16 g_kinds_to_tell[14] = {
    0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700, 0x800, 0x900, 0xa00, 0xb00, 0xc00, 0xd00, 0x0,
};

/* ---- everything about each item ---- */

static ItemInfo s_swords[29] = {
    /* 101 貧弱の剣: sword of weakness; remake: Junk Sword */
    {g_sword_1_text, s_sword_1_chances, 62, s_sword_1_bonuses, s_sword_1_values},
    /* 102 浄化の剣: sword of purification; remake: Atonement Sword */
    {g_sword_2_text, s_sword_2_chances, 68, s_sword_2_bonuses, s_sword_2_values},
    /* 103 浄撃の剣: sword of purifying strikes; remake: Cleansing Sword */
    {g_sword_3_text, s_sword_3_chances, 73, s_sword_3_bonuses, s_sword_3_values},
    /* 104 浄爆の剣: sword of purifying blasts; remake: Purification Sword */
    {g_sword_4_text, s_sword_4_chances, 79, s_sword_4_bonuses, s_sword_4_values},
    /* 105 炎浄の剣: sword of purifying flame; remake: Cremation Sword */
    {g_sword_5_text, s_sword_5_chances, 82, s_sword_5_bonuses, s_sword_5_values},
    /* 106 氷結の剣: sword of freezing; remake: Frost Sword */
    {g_sword_6_text, s_sword_6_chances, 82, s_sword_6_bonuses, s_sword_6_values},
    /* 107 雷鳴の剣: sword of thunder; remake: Thunder Sword */
    {g_sword_7_text, s_sword_7_chances, 82, s_sword_7_bonuses, s_sword_7_values},
    /* 108 体力の剣: sword of health; remake: Life Sword */
    {g_sword_8_text, s_sword_8_chances, 80, s_sword_8_bonuses, s_sword_8_values},
    /* 109 活力の剣: sword of vitality; remake: Vitality Sword */
    {g_sword_9_text, s_sword_9_chances, 80, s_sword_9_bonuses, s_sword_9_values},
    /* 10a 守護の剣: sword of protection; remake: Protector Sword */
    {g_sword_10_text, s_sword_10_chances, 80, s_sword_10_bonuses, s_sword_10_values},
    /* 10b 運気の剣: sword of luck; remake: Lucky Sword */
    {g_sword_11_text, s_sword_11_chances, 80, s_sword_11_bonuses, s_sword_11_values},
    /* 10c 落運の剣: sword of bad luck; remake: Unlucky Sword */
    {g_sword_12_text, s_sword_12_chances, 90, s_sword_12_bonuses, s_sword_12_values},
    /* 10d 嵐の剣: sword of storms; remake: Storm Sword */
    {g_sword_13_text, s_sword_13_chances, 90, s_sword_13_bonuses, s_sword_13_values},
    /* 10e 流星の剣: sword of meteors; remake: Comet Sword */
    {g_sword_14_text, s_sword_14_chances, 90, s_sword_14_bonuses, s_sword_14_values},
    /* 10f 連斬の剣: sword of repeated cuts; remake: Combo Sword */
    {g_sword_15_text, s_sword_15_chances, 90, s_sword_15_bonuses, s_sword_15_values},
    /* 110 波動の剣: sword of waves; remake: Shockwave Sword */
    {g_sword_16_text, s_sword_16_chances, 90, s_sword_16_bonuses, s_sword_16_values},
    /* 111 三又の剣: sword with three points; remake: Trident Sword */
    {g_sword_17_text, s_sword_17_chances, 90, s_sword_17_bonuses, s_sword_17_values},
    /* 112 古い剣: old sword; remake: Rusty Sword */
    {g_sword_18_text, s_sword_18_chances, 78, s_sword_18_bonuses, s_sword_18_values},
    /* 113 双子の剣: twin sword; remake: Twin Sword */
    {g_sword_19_text, s_sword_19_chances, 80, s_sword_19_bonuses, s_sword_19_values},
    /* 114 干渉の剣: sword of interference; remake: Desperation Sword */
    {g_sword_20_text, s_sword_20_chances, 70, s_sword_20_bonuses, s_sword_20_values},
    /* 115 爆裂の剣: sword of explosions; remake: Explosion Sword */
    {g_sword_21_text, s_sword_21_chances, 80, s_sword_21_bonuses, s_sword_21_values},
    /* 116 天地の剣: sword of heaven and earth; remake: Chance Sword */
    {g_sword_22_text, s_sword_22_chances, 80, s_sword_22_bonuses, s_sword_22_values},
    /* 117 堕天の剣: sword of the fallen angel; remake: Fallen Sword */
    {g_sword_23_text, s_sword_23_chances, 90, s_sword_23_bonuses, s_sword_23_values},
    /* 118 吸収の剣: sword of absorption; remake: Vampire Sword */
    {g_sword_24_text, s_sword_24_chances, 100, s_sword_24_bonuses, s_sword_24_values},
    /* 119 成長の剣: sword of growth; remake: Growth Sword */
    {g_sword_25_text, s_sword_25_chances, 100, 0, s_sword_25_values},
    /* 11a 硝子の剣: glass sword; remake: Glass Sword */
    {g_sword_26_text, s_sword_26_chances, 88, s_sword_26_bonuses, s_sword_26_values},
    /* 11b バラの剣: rose sword; remake: Rose Sword */
    {g_sword_27_text, s_sword_27_chances, 88, s_sword_27_bonuses, s_sword_27_values},
    /* 11c 歪んだ剣: distorted sword; remake: Twisted Sword */
    {g_sword_28_text, s_sword_28_chances, 88, s_sword_28_bonuses, s_sword_28_values},
    /* 11d 三属の剣: sword of three elements; remake: Triple E Sword */
    {g_sword_29_text, s_sword_29_chances, 129, g_sword_29_bonuses, s_sword_29_values},
};

static ItemInfo s_rifles[1] = {
    /* 201 天使銃: Angelic Rifle; remake: Angelic Rifle */
    {g_rifle_1_text, s_rifle_1_chances, 5, g_rifle_1_bonuses, 0},
};

static ItemInfo s_coats[19] = {
    /* 301 貧弱コート: coat of weakness; remake: Puny Coat */
    {g_coat_1_text, s_coat_1_chances, 35, s_coat_1_bonuses, s_coat_1_values},
    /* 302 皮のコート: leather coat; remake: Leather Coat */
    {g_coat_2_text, s_coat_2_chances, 40, s_coat_2_bonuses, s_coat_2_values},
    /* 303 野獣のコート: coat of beasts; remake: Beast Coat */
    {g_coat_3_text, s_coat_3_chances, 45, s_coat_3_bonuses, s_coat_3_values},
    /* 304 耐炎のコート: coat against fire; remake: Asbestos Coat */
    {g_coat_4_text, s_coat_4_chances, 50, s_coat_4_bonuses, s_coat_4_values},
    /* 305 耐氷のコート: coat against ice; remake: Fleece Coat */
    {g_coat_5_text, s_coat_5_chances, 50, s_coat_5_bonuses, s_coat_5_values},
    /* 306 耐雷のコート: coat against lightning; remake: Rubber Coat */
    {g_coat_6_text, s_coat_6_chances, 50, s_coat_6_bonuses, s_coat_6_values},
    /* 307 体力のコート: coat of health; remake: Life Coat */
    {g_coat_7_text, s_coat_7_chances, 63, s_coat_7_bonuses, s_coat_7_values},
    /* 308 活力のコート: coat of vitality; remake: Vitality Coat */
    {g_coat_8_text, s_coat_8_chances, 49, s_coat_8_bonuses, s_coat_8_values},
    /* 309 攻守のコート: coat of attack and defence; remake: AD Coat */
    {g_coat_9_text, s_coat_9_chances, 72, s_coat_9_bonuses, s_coat_9_values},
    /* 30a 運気のコート: coat of luck; remake: Lucky Coat */
    {g_coat_10_text, s_coat_10_chances, 66, s_coat_10_bonuses, s_coat_10_values},
    /* 30b 落運のコート: coat of bad luck; remake: Unlucky Coat */
    {g_coat_11_text, s_coat_11_chances, 55, s_coat_11_bonuses, s_coat_11_values},
    /* 30c 失楽のコート: coat of paradise lost; remake: Lost Coat */
    {g_coat_12_text, s_coat_12_chances, 55, s_coat_12_bonuses, s_coat_12_values},
    /* 30d 古いコート: old coat; remake: Old Coat */
    {g_coat_13_text, s_coat_13_chances, 55, s_coat_13_bonuses, s_coat_13_values},
    /* 30e 露出のコート: coat of exposure; remake: Exposure Coat */
    {g_coat_14_text, s_coat_14_chances, 85, s_coat_14_bonuses, s_coat_14_values},
    /* 30f 成長のコート: coat of growth; remake: Growth Coat */
    {g_coat_15_text, s_coat_15_chances, 75, 0, s_coat_15_values},
    /* 310 頑固のコート: stubborn coat; remake: Stubborn Coat */
    {g_coat_16_text, s_coat_16_chances, 155, g_coat_16_bonuses, s_coat_16_values},
    /* 311 歪んだコート: distorted coat; remake: Twisted Coat */
    {g_coat_17_text, s_coat_17_chances, 99, g_coat_17_bonuses, s_coat_17_values},
    /* 312 硝子のコート: glass coat; remake: Glass Coat */
    {g_coat_18_text, s_coat_18_chances, 99, g_coat_18_bonuses, s_coat_18_values},
    /* 313 三属のコート: coat of three elements; remake: Triple E Coat */
    {g_coat_19_text, s_coat_19_chances, 129, g_coat_19_bonuses, s_coat_19_values},
};

static ItemInfo s_wings[13] = {
    /* 401 持久偽翼: endurance wing; remake: Stamina Wings */
    {g_wing_1_text, s_wing_1_chances, 50, 0, s_wing_1_values},
    /* 402 攻撃偽翼: attack wing; remake: Attack Wings */
    {g_wing_2_text, s_wing_2_chances, 50, s_wing_2_bonuses, s_wing_2_values},
    /* 403 防御偽翼: defence wing; remake: Defense Wings */
    {g_wing_3_text, s_wing_3_chances, 50, s_wing_3_bonuses, s_wing_3_values},
    /* 404 幸運偽翼: luck wing; remake: Lucky Wings */
    {g_wing_4_text, s_wing_4_chances, 50, s_wing_4_bonuses, s_wing_4_values},
    /* 405 希望偽翼: hope wing; remake: Hope Wings */
    {g_wing_5_text, s_wing_5_chances, 50, s_wing_5_bonuses, s_wing_5_values},
    /* 406 経験偽翼: experience wing; remake: Experience Wings */
    {g_wing_6_text, s_wing_6_chances, 50, 0, s_wing_6_values},
    /* 407 まひ偽翼: paralysis wing; remake: Paralysis Wings */
    {g_wing_7_text, s_wing_7_chances, 50, s_wing_7_bonuses, s_wing_7_values},
    /* 408 冷静偽翼: calm wing; remake: Calm Wings */
    {g_wing_8_text, s_wing_8_chances, 50, s_wing_8_bonuses, s_wing_8_values},
    /* 409 耐毒偽翼: wing against poison; remake: Antidote Wings */
    {g_wing_9_text, s_wing_9_chances, 50, s_wing_9_bonuses, s_wing_9_values},
    /* 40a 眼球偽翼: eyeball wing; remake: Sight Wings */
    {g_wing_10_text, s_wing_10_chances, 50, s_wing_10_bonuses, s_wing_10_values},
    /* 40b 特殊偽翼: special wing; remake: Special Wings */
    {g_wing_11_text, s_wing_11_chances, 50, s_wing_11_bonuses, s_wing_11_values},
    /* 40c 頑固偽翼: stubborn wing; remake: Stubborn Wings */
    {g_wing_12_text, s_wing_12_chances, 156, 0, s_wing_12_values},
    /* 40d 硝子偽翼: glass wing; remake: Glass Wings */
    {g_wing_13_text, s_wing_13_chances, 58, 0, s_wing_13_values},
};

static ItemInfo s_hearts[3] = {
    /* 501 心臓の種: heart seed; remake: Heart Seed */
    {g_heart_1_text, s_heart_1_chances, 50, s_heart_1_bonuses, g_heart_1_values},
    /* 502 心臓の実: heart fruit; remake: Heart Fruit */
    {g_heart_2_text, s_heart_2_chances, 65, s_heart_2_bonuses, g_heart_2_values},
    /* 503 焼け心臓: roasted heart; remake: Burnt Heart */
    {g_heart_3_text, s_heart_3_chances, 80, s_heart_3_bonuses, g_heart_3_values},
};

static ItemInfo s_flesh[4] = {
    /* 601 愚流の肉: flesh of the foolish kind; remake: Guryu Flesh */
    {g_flesh_1_text, s_flesh_1_chances, 40, s_flesh_1_bonuses, g_flesh_1_values},
    /* 602 中流の肉: flesh of the middle kind; remake: Churyu Flesh */
    {g_flesh_2_text, s_flesh_2_chances, 60, s_flesh_2_bonuses, g_flesh_2_values},
    /* 603 賢流の肉: flesh of the wise kind; remake: Kenryu Flesh */
    {g_flesh_3_text, s_flesh_3_chances, 999, s_flesh_3_bonuses, g_flesh_3_values},
    /* 604 焼肉: roasted flesh; remake: Burnt Flesh */
    {g_flesh_4_text, s_flesh_4_chances, 999, s_flesh_4_bonuses, g_flesh_4_values},
};

static ItemInfo s_boxes[27] = {
    /* 701 からの箱: empty box; remake: Empty Box */
    {g_box_1_text, s_box_1_chances, 121, 0, g_box_1_values},
    /* 702 回復の箱: box of recovery; remake: Recovery Box */
    {g_box_2_text, s_box_2_chances, 99, s_box_2_bonuses, 0},
    /* 703 希望の箱: box of hope; remake: Hope Box */
    {g_box_3_text, s_box_3_chances, 75, s_box_3_bonuses, g_box_3_values},
    /* 704 双子の箱: twin box; remake: Twin Box */
    {g_box_4_text, s_box_4_chances, 75, s_box_4_bonuses, 0},
    /* 705 頑固の箱: stubborn box; remake: Stubborn Box */
    {g_box_5_text, s_box_5_chances, 75, s_box_5_bonuses, 0},
    /* 706 追加の箱: box of more; remake: Addition Box */
    {g_box_6_text, s_box_6_chances, 75, 0, 0},
    /* 707 持ってない箱: box of what you do not have; remake: Don't Have Box */
    {g_box_7_text, s_box_7_chances, 75, 0, 0},
    /* 708 不定の箱: box of uncertainty; remake: Indefinite Box */
    {g_box_8_text, s_box_8_chances, 75, s_box_8_bonuses, g_box_8_values},
    /* 709 肉の箱: box of flesh; remake: Flesh Box */
    {g_box_9_text, s_box_9_chances, 75, s_box_9_bonuses, g_box_9_values},
    /* 70a 箱の箱: box of boxes; remake: Box Box */
    {g_box_10_text, s_box_10_chances, 75, s_box_10_bonuses, g_box_10_values},
    /* 70b 爆破の箱: box of blasting; remake: Explosion Box */
    {g_box_11_text, s_box_11_chances, 75, s_box_11_bonuses, g_box_11_values},
    /* 70c 革命の箱: box of revolution; remake: Revolution Box */
    {g_box_12_text, s_box_12_chances, 75, s_box_12_bonuses, g_box_12_values},
    /* 70d 硝子の箱: glass box; remake: Glass S Box */
    {g_box_13_text, s_box_13_chances, 75, g_box_13_bonuses, g_box_13_values},
    /* 70e 硝子の箱: glass box; remake: Glass C Box */
    {g_box_14_text, s_box_14_chances, 75, g_box_14_bonuses, g_box_14_values},
    /* 70f 硝子の箱: glass box; remake: Glass W Box */
    {g_box_15_text, s_box_15_chances, 75, g_box_15_bonuses, g_box_15_values},
    /* 710 音楽の箱: music box; remake: Music Box */
    {g_box_16_text, s_box_16_chances, 75, 0, 0},
    /* 711 無防備の箱: box of defencelessness; remake: Naked Box */
    {g_box_17_text, s_box_17_chances, 75, s_box_17_bonuses, 0},
    /* 712 文様の箱: box of patterns; remake: Disk Box */
    {g_box_18_text, s_box_18_chances, 75, s_box_18_bonuses, 0},
    /* 713 両刃の箱: double-edged box; remake: Double Edge Box */
    {g_box_19_text, s_box_19_chances, 75, s_box_19_bonuses, 0},
    /* 714 腹痛の箱: box of stomach ache; remake: Stomachache Box */
    {g_box_20_text, s_box_20_chances, 75, s_box_20_bonuses, 0},
    /* 715 空腹の箱: hungry box; remake: Hungry Box */
    {g_box_21_text, s_box_21_chances, 128, 0, g_box_21_values},
    /* 716 笑う箱: laughing box; remake: Laughing Box */
    {g_box_22_text, s_box_22_chances, 119, 0, 0},
    /* 717 寄生の箱: parasitic box; remake: Parasite Box */
    {g_box_23_text, s_box_23_chances, 139, 0, 0},
    /* 718 素晴しき箱: wonderful box; remake: Wonderful Box */
    {g_box_24_text, s_box_24_chances, 115, s_box_24_bonuses, g_box_24_values},
    /* 719 試練の箱: box of trials; remake: Trials Box */
    {g_box_25_text, s_box_25_chances, 108, 0, 0},
    /* 71a 玩具の箱: toy box; remake: Toy Box */
    {g_box_26_text, s_box_26_chances, 155, s_box_26_bonuses, 0},
    /* 71b 進化の箱: box of evolution; remake: Evolve Box */
    {g_box_27_text, s_box_27_chances, 111, s_box_27_bonuses, g_box_27_values},
};

static ItemInfo s_fluids[25] = {
    /* 801 滋養の液: nourishing fluid; remake: Nutritive Fluid */
    {g_fluid_1_text, s_fluid_1_chances, 70, 0, g_fluid_1_values},
    /* 802 攻撃の液: fluid of attack; remake: Attack Fluid */
    {g_fluid_2_text, s_fluid_2_chances, 70, g_fluid_2_bonuses, 0},
    /* 803 防具の液: fluid for armour; remake: Defense Fluid */
    {g_fluid_3_text, s_fluid_3_chances, 70, g_fluid_3_bonuses, 0},
    /* 804 攻防の液: fluid of attack and defence; remake: AD Fluid */
    {g_fluid_4_text, s_fluid_4_chances, 70, g_fluid_4_bonuses, g_fluid_4_values},
    /* 805 弱力の液: fluid of weak strength; remake: Rust Fluid */
    {g_fluid_5_text, s_fluid_5_chances, 70, g_fluid_5_bonuses, 0},
    /* 806 弱化の液: weakening fluid; remake: Acid Fluid */
    {g_fluid_6_text, s_fluid_6_chances, 70, g_fluid_6_bonuses, 0},
    /* 807 進化の液: fluid of evolution; remake: Evolution Fluid */
    {g_fluid_7_text, s_fluid_7_chances, 70, 0, g_fluid_7_values},
    /* 808 退化の液: fluid of degeneration; remake: Devolution Fluid */
    {g_fluid_8_text, s_fluid_8_chances, 70, 0, g_fluid_8_values},
    /* 809 回復の液Ａ: recovery fluid A; remake: Recovery A Fluid */
    {g_fluid_9_text, s_fluid_9_chances, 70, 0, g_fluid_9_values},
    /* 80a 回復の液Ｄ: recovery fluid D; remake: Recovery D Fluid */
    {g_fluid_10_text, s_fluid_10_chances, 70, 0, g_fluid_10_values},
    /* 80b 回復の液ＡＤ: recovery fluid AD; remake: Recovery AD Fluid */
    {g_fluid_11_text, s_fluid_11_chances, 70, 0, g_fluid_11_values},
    /* 80c 回復の液ＤＸ: recovery fluid DX; remake: Recovery DX Fluid */
    {g_fluid_12_text, s_fluid_12_chances, 70, 0, g_fluid_12_values},
    /* 80d 冷静の液: calming fluid; remake: Calming Fluid */
    {g_fluid_13_text, s_fluid_13_chances, 70, 0, g_fluid_13_values},
    /* 80e 解毒の液: antidote; remake: Antidote Fluid */
    {g_fluid_14_text, s_fluid_14_chances, 70, 0, g_fluid_14_values},
    /* 80f 眼球の液: eyeball fluid; remake: Sight Fluid */
    {g_fluid_15_text, s_fluid_15_chances, 70, 0, g_fluid_15_values},
    /* 810 活気の液: fluid of liveliness; remake: Invigorating Fluid */
    {g_fluid_16_text, s_fluid_16_chances, 70, 0, g_fluid_16_values},
    /* 811 特効の液: fluid of special effect; remake: Special Fluid */
    {g_fluid_17_text, s_fluid_17_chances, 70, 0, g_fluid_17_values},
    /* 812 希望の液: fluid of hope; remake: Hope Fluid */
    {g_fluid_18_text, s_fluid_18_chances, 70, 0, g_fluid_18_values},
    /* 813 判明の液: identifying fluid; remake: Appraisal Fluid */
    {g_fluid_19_text, s_fluid_19_chances, 75, 0, 0},
    /* 814 防腐の液: preserving fluid; remake: Preservative Fluid */
    {g_fluid_20_text, s_fluid_20_chances, 75, 0, 0},
    /* 815 鉄骨の液: fluid for iron bones; remake: Marrow Fluid */
    {g_fluid_21_text, s_fluid_21_chances, 75, s_fluid_21_bonuses, 0},
    /* 816 革命の液: fluid of revolution; remake: Revolution Fluid */
    {g_fluid_22_text, s_fluid_22_chances, 70, 0, 0},
    /* 817 培養液: culture fluid; remake: Cultivating Fluid */
    {g_fluid_23_text, s_fluid_23_chances, 70, 0, g_fluid_23_values},
    /* 818 廃液: waste fluid; remake: Moldy Fluid */
    {g_fluid_24_text, s_fluid_24_chances, 70, 0, g_fluid_24_values},
    /* 819 虫液: insect fluid; remake: Parasite Fluid */
    {g_fluid_25_text, s_fluid_25_chances, 70, s_fluid_25_bonuses, g_fluid_25_values},
};

static ItemInfo s_brands[22] = {
    /* 901 治癒印: healing brand; remake: Healing Brand */
    {g_brand_1_text, s_brand_1_chances, 83, 0, g_brand_1_values},
    /* 902 持久印: endurance brand; remake: Stamina Brand */
    {g_brand_2_text, s_brand_2_chances, 83, 0, g_brand_2_values},
    /* 903 不動印: brand of standing fast; remake: Immobile Brand */
    {g_brand_3_text, s_brand_3_chances, 83, 0, g_brand_3_values},
    /* 904 開福印: fortune brand; remake: Disarm Brand */
    {g_brand_4_text, s_brand_4_chances, 83, 0, g_brand_4_values},
    /* 905 判明印: identifying brand; remake: Appraisal Brand */
    {g_brand_5_text, s_brand_5_chances, 83, 0, g_brand_5_values},
    /* 906 復活印: revival brand; remake: Resurrect Brand */
    {g_brand_6_text, s_brand_6_chances, 153, 0, g_brand_6_values},
    /* 907 俺印: "me" brand; remake: Me Brand */
    {g_brand_7_text, s_brand_7_chances, 133, 0, g_brand_7_values},
    /* 908 投印: throwing brand; remake: Throw Brand */
    {g_brand_8_text, s_brand_8_chances, 133, 0, g_brand_8_values},
    /* 909 分裂印: splitting brand; remake: Split Brand */
    {g_brand_9_text, s_brand_9_chances, 113, 0, g_brand_9_values},
    /* 90a 無印: no brand; remake: No Brand */
    {g_brand_10_text, s_brand_10_chances, 63, 0, g_brand_10_values},
    /* 90b 粘着印: sticking brand; remake: Glue Brand */
    {g_brand_11_text, s_brand_11_chances, 63, 0, g_brand_11_values},
    /* 90c 消却印: erasing brand; remake: Unbrand Brand */
    {g_brand_12_text, s_brand_12_chances, 63, 0, g_brand_12_values},
    /* 90d 嵐印: storm brand; remake: Storm Brand */
    {g_brand_13_text, s_brand_13_chances, 113, 0, g_brand_13_values},
    /* 90e 連斬印: repeated cuts brand; remake: Combo Brand */
    {g_brand_14_text, s_brand_14_chances, 113, 0, g_brand_14_values},
    /* 90f 波動印: wave brand; remake: Shockwave Brand */
    {g_brand_15_text, s_brand_15_chances, 113, 0, g_brand_15_values},
    /* 910 三又印: three points brand; remake: Trident Brand */
    {g_brand_16_text, s_brand_16_chances, 113, 0, g_brand_16_values},
    /* 911 文判印: pattern reading brand; remake: Disk Brand */
    {g_brand_17_text, s_brand_17_chances, 113, 0, g_brand_17_values},
    /* 912 爆人印: blasting man brand; remake: Exploding Brand */
    {g_brand_18_text, s_brand_18_chances, 133, 0, g_brand_18_values},
    /* 913 火吹き印: fire breathing brand; remake: Fire Breath Brand */
    {g_brand_19_text, s_brand_19_chances, 133, 0, g_brand_19_values},
    /* 914 エロ印: erotic brand; remake: Eros Brand */
    {g_brand_20_text, s_brand_20_chances, 133, 0, g_brand_20_values},
    /* 915 無敵印: invincible brand; remake: Invincible Brand */
    {g_brand_21_text, s_brand_21_chances, 133, 0, g_brand_21_values},
    /* 916 特半印: half special brand; remake: Halftime Brand */
    {g_brand_22_text, s_brand_22_chances, 153, 0, g_brand_22_values},
};

static ItemInfo s_torturers[24] = {
    /* a01 中爆刑具: torturer of blasts; remake: Flame Torturer */
    {g_torturer_1_text, s_torturer_1_chances, 40, 0, 0},
    /* a02 大爆刑具: torturer of big blasts; remake: Explosion Torturer */
    {g_torturer_2_text, s_torturer_2_chances, 40, 0, 0},
    /* a03 火炎刑具: torturer of flames; remake: Fire Torturer */
    {g_torturer_3_text, s_torturer_3_chances, 40, 0, 0},
    /* a04 氷結刑具: torturer of freezing; remake: Ice Torturer */
    {g_torturer_4_text, s_torturer_4_chances, 40, 0, 0},
    /* a05 雷電刑具: torturer of lightning; remake: Lightning Torturer */
    {g_torturer_5_text, s_torturer_5_chances, 40, 0, 0},
    /* a06 まひ刑具: torturer of paralysis; remake: Paralysis Torturer */
    {g_torturer_6_text, s_torturer_6_chances, 40, 0, 0},
    /* a07 錯乱刑具: torturer of confusion; remake: Confusion Torturer */
    {g_torturer_7_text, s_torturer_7_chances, 40, 0, 0},
    /* a08 毒毒刑具: torturer of poison; remake: Poison Torturer */
    {g_torturer_8_text, s_torturer_8_chances, 40, 0, 0},
    /* a09 暗黒刑具: torturer of darkness; remake: Blind Torturer */
    {g_torturer_9_text, s_torturer_9_chances, 40, 0, 0},
    /* a0a 腹痛刑具: torturer of stomach ache; remake: Stomachache Torturer */
    {g_torturer_10_text, s_torturer_10_chances, 40, 0, 0},
    /* a0b 欲情刑具: torturer of lust; remake: Lust Torturer */
    {g_torturer_11_text, s_torturer_11_chances, 40, 0, 0},
    /* a0c 脱力刑具: torturer of exhaustion; remake: Lethargy Torturer */
    {g_torturer_12_text, s_torturer_12_chances, 40, 0, 0},
    /* a0d 集束刑具: torturer of gathering; remake: Summon Torturer */
    {g_torturer_13_text, s_torturer_13_chances, 40, 0, 0},
    /* a0e 嵐の刑具: torturer of storms; remake: Storm Torturer */
    {g_torturer_14_text, s_torturer_14_chances, 40, 0, 0},
    /* a0f 飛翔刑具: torturer of flight; remake: Warp Torturer */
    {g_torturer_15_text, s_torturer_15_chances, 40, 0, 0},
    /* a10 心臓刑具: torturer of hearts; remake: Heart Torturer */
    {g_torturer_16_text, s_torturer_16_chances, 40, 0, 0},
    /* a11 腐肉刑具: torturer of rotten flesh; remake: Spoiled Torturer */
    {g_torturer_17_text, s_torturer_17_chances, 40, 0, 0},
    /* a12 腐敗刑具: torturer of decay; remake: Rotten Torturer */
    {g_torturer_18_text, s_torturer_18_chances, 40, 0, 0},
    /* a13 吸収刑具: torturer of absorption; remake: Vampire Torturer */
    {g_torturer_19_text, s_torturer_19_chances, 40, 0, 0},
    /* a14 半減刑具: torturer of halving; remake: Half Torturer */
    {g_torturer_20_text, s_torturer_20_chances, 40, 0, 0},
    /* a15 回復刑具: torturer of recovery; remake: Recovery Torturer */
    {g_torturer_21_text, s_torturer_21_chances, 40, 0, 0},
    /* a16 革命刑具: torturer of revolution; remake: Revolution Torturer */
    {g_torturer_22_text, s_torturer_22_chances, 40, 0, 0},
    /* a17 猫背刑具: torturer of the bent back; remake: Cat Torturer */
    {g_torturer_23_text, s_torturer_23_chances, 40, 0, 0},
    /* a18 無名刑具: nameless torturer; remake: No Name Torturer */
    {g_torturer_24_text, s_torturer_24_chances, 40, 0, 0},
};

static ItemInfo s_patterns[22] = {
    /* b01 回復文様: pattern of recovery; remake: Recovery Disk */
    {g_trap_1_text, s_trap_1_chances, 0, s_trap_1_bonuses, 0},
    /* b02 自爆文様: pattern of self-destruction; remake: Mine Disk */
    {g_trap_2_text, s_trap_2_chances, 0, s_trap_2_bonuses, 0},
    /* b03 中爆文様: pattern of blasts; remake: Flame Disk */
    {g_trap_3_text, s_trap_3_chances, 0, s_trap_3_bonuses, 0},
    /* b04 大爆文様: pattern of big blasts; remake: Explosion Disk */
    {g_trap_4_text, s_trap_4_chances, 0, s_trap_4_bonuses, 0},
    /* b05 火炎文様: pattern of flames; remake: Fire Disk */
    {g_trap_5_text, s_trap_5_chances, 0, s_trap_5_bonuses, 0},
    /* b06 氷結文様: pattern of freezing; remake: Ice Disk */
    {g_trap_6_text, s_trap_6_chances, 0, s_trap_6_bonuses, 0},
    /* b07 雷電文様: pattern of lightning; remake: Lightning Disk */
    {g_trap_7_text, s_trap_7_chances, 0, s_trap_7_bonuses, 0},
    /* b08 錯乱文様: pattern of confusion; remake: Confusion Disk */
    {g_trap_8_text, s_trap_8_chances, 0, s_trap_8_bonuses, 0},
    /* b09 暗黒文様: pattern of darkness; remake: Blind Disk */
    {g_trap_9_text, s_trap_9_chances, 0, s_trap_9_bonuses, 0},
    /* b0a 腹痛文様: pattern of stomach ache; remake: Stomachache Disk */
    {g_trap_10_text, s_trap_10_chances, 0, s_trap_10_bonuses, 0},
    /* b0b 特殊文様: special pattern; remake: Special Disk */
    {g_trap_11_text, s_trap_11_chances, 0, g_trap_11_bonuses, 0},
    /* b0c 腐食文様: pattern of corrosion; remake: Rot Disk */
    {g_trap_12_text, s_trap_12_chances, 0, s_trap_12_bonuses, 0},
    /* b0d 嵐の文様: pattern of storms; remake: Storm Disk */
    {g_trap_13_text, s_trap_13_chances, 0, s_trap_13_bonuses, 0},
    /* b0e 飛翔文様: pattern of flight; remake: Warp Disk */
    {g_trap_14_text, s_trap_14_chances, 0, s_trap_14_bonuses, 0},
    /* b0f 古化文様: pattern of ageing; remake: Rust Disk */
    {g_trap_15_text, s_trap_15_chances, 0, s_trap_15_bonuses, 0},
    /* b10 食料文様: pattern of food; remake: Food Disk */
    {g_trap_16_text, s_trap_16_chances, 0, s_trap_16_bonuses, 0},
    /* b11 散乱文様: pattern of scattering; remake: Drop Disk */
    {g_trap_17_text, s_trap_17_chances, 0, s_trap_17_bonuses, 0},
    /* b12 消失文様: pattern of vanishing; remake: Vaporize Disk */
    {g_trap_18_text, s_trap_18_chances, 0, s_trap_18_bonuses, 0},
    /* b13 消印文様: pattern of lost brands; remake: Unbrand Disk */
    {g_trap_19_text, s_trap_19_chances, 0, s_trap_19_bonuses, 0},
    /* b14 反転文様: pattern of turning over; remake: Flip Disk */
    {g_trap_20_text, s_trap_20_chances, 0, g_trap_20_bonuses, 0},
    /* b15 体活文様: pattern of health and vitality; remake: HPVT Disk */
    {g_trap_21_text, s_trap_21_chances, 0, s_trap_21_bonuses, 0},
    /* b16 欲情文様: pattern of lust; remake: Lust Disk */
    {g_trap_22_text, s_trap_22_chances, 0, s_trap_22_bonuses, 0},
};

static ItemInfo s_bones[23] = {
    /* c01 石骨: stone bone; remake: Rock Bone */
    {g_bone_1_text, s_bone_1_chances, 88, s_bone_1_bonuses, 0},
    /* c02 矢骨: arrow bone; remake: Arrow Bone */
    {g_bone_2_text, s_bone_2_chances, 85, s_bone_2_bonuses, 0},
    /* c03 追尾骨: homing bone; remake: Homing Bone */
    {g_bone_3_text, s_bone_3_chances, 82, s_bone_3_bonuses, 0},
    /* c04 爆骨: blasting bone; remake: Boom Bone */
    {g_bone_4_text, s_bone_4_chances, 82, s_bone_4_bonuses, 0},
    /* c05 守骨: protecting bone; remake: Protection Bone */
    {g_bone_5_text, s_bone_5_chances, 82, s_bone_5_bonuses, 0},
    /* c06 経験骨: bone of experience; remake: Experience Bone */
    {g_bone_6_text, s_bone_6_chances, 92, s_bone_6_bonuses, 0},
    /* c07 まひ骨: bone of paralysis; remake: Paralysis Bone */
    {g_bone_7_text, s_bone_7_chances, 0, s_bone_7_bonuses, 0},
    /* c08 乱骨: bone of confusion; remake: Confusion Bone */
    {g_bone_8_text, s_bone_8_chances, 0, s_bone_8_bonuses, 0},
    /* c09 毒骨: poison bone; remake: Toxic Bone */
    {g_bone_9_text, s_bone_9_chances, 0, s_bone_9_bonuses, 0},
    /* c0a 暗黒骨: bone of darkness; remake: Blind Bone */
    {g_bone_10_text, s_bone_10_chances, 0, s_bone_10_bonuses, 0},
    /* c0b 腹痛骨: bone of stomach ache; remake: Stomachache Bone */
    {g_bone_11_text, s_bone_11_chances, 0, s_bone_11_bonuses, 0},
    /* c0c 欲骨: bone of lust; remake: Lust Bone */
    {g_bone_12_text, s_bone_12_chances, 0, s_bone_12_bonuses, 0},
    /* c0d 脱骨: bone of exhaustion; remake: Lethargy Bone */
    {g_bone_13_text, s_bone_13_chances, 0, s_bone_13_bonuses, 0},
    /* c0e 腐肉骨: bone with rotten flesh; remake: Rotten Bone */
    {g_bone_14_text, s_bone_14_chances, 0, s_bone_14_bonuses, 0},
    /* c0f 歩加骨: bone of faster steps; remake: Warp Bone */
    {g_bone_15_text, s_bone_15_chances, 0, s_bone_15_bonuses, 0},
    /* c10 無敵骨: bone of invincibility; remake: Invincible Bone */
    {g_bone_16_text, s_bone_16_chances, 0, s_bone_16_bonuses, 0},
    /* c11 耳栓骨: bone for the ears; remake: Earplug Bone */
    {g_bone_17_text, s_bone_17_chances, 92, s_bone_17_bonuses, 0},
    /* c12 死骨: dead bone; remake: Death Bone */
    {g_bone_18_text, s_bone_18_chances, 0, s_bone_18_bonuses, 0},
    /* c13 体液骨: bone of body fluid; remake: Sweat Bone */
    {g_bone_19_text, s_bone_19_chances, 0, s_bone_19_bonuses, 0},
    /* c14 銀の骨: silver bone; remake: Silver Bone */
    {g_bone_20_text, s_bone_20_chances, 90, g_bone_20_bonuses, 0},
    /* c15 金の骨: golden bone; remake: Gold Bone */
    {g_bone_21_text, s_bone_21_chances, 90, g_bone_21_bonuses, 0},
    /* c16 再階骨: bone of the same floor again; remake: Port Bone */
    {g_bone_22_text, s_bone_22_chances, 0, s_bone_22_bonuses, 0},
    /* c17 判明骨: identifying bone; remake: Identifying Bone */
    {g_bone_23_text, s_bone_23_chances, 70, s_bone_23_bonuses, 0},
};

static ItemInfo s_parasites[23] = {
    /* d01 幼虫: larva; remake: Larva */
    {g_parasite_1_text, s_parasite_1_chances, 70, s_parasite_1_bonuses, s_parasite_1_values},
    /* d02 炎虫: fire insect; remake: Fire Parasite */
    {g_parasite_2_text, s_parasite_2_chances, 70, 0, s_parasite_2_values},
    /* d03 氷虫: ice insect; remake: Ice Parasite */
    {g_parasite_3_text, s_parasite_3_chances, 70, 0, s_parasite_3_values},
    /* d04 雷虫: lightning insect; remake: Elec Parasite */
    {g_parasite_4_text, s_parasite_4_chances, 70, 0, s_parasite_4_values},
    /* d05 体力虫: health insect; remake: Life Parasite */
    {g_parasite_5_text, s_parasite_5_chances, 90, s_parasite_5_bonuses, s_parasite_5_values},
    /* d06 活力虫: vitality insect; remake: Vital Parasite */
    {g_parasite_6_text, s_parasite_6_chances, 90, s_parasite_6_bonuses, s_parasite_6_values},
    /* d07 攻虫: attack insect; remake: ATK Parasite */
    {g_parasite_7_text, s_parasite_7_chances, 90, s_parasite_7_bonuses, s_parasite_7_values},
    /* d08 守虫: defence insect; remake: DEF Parasite */
    {g_parasite_8_text, s_parasite_8_chances, 90, s_parasite_8_bonuses, s_parasite_8_values},
    /* d09 運虫: luck insect; remake: Lucky Parasite */
    {g_parasite_9_text, s_parasite_9_chances, 90, s_parasite_9_bonuses, s_parasite_9_values},
    /* d0a まひ虫: paralysis insect; remake: Paral Parasite */
    {g_parasite_10_text, s_parasite_10_chances, 60, 0, s_parasite_10_values},
    /* d0b 乱虫: confusion insect; remake: Conf Parasite */
    {g_parasite_11_text, s_parasite_11_chances, 60, 0, s_parasite_11_values},
    /* d0c 毒虫: poison insect; remake: Poisn Parasite */
    {g_parasite_12_text, s_parasite_12_chances, 90, 0, s_parasite_12_values},
    /* d0d 暗黒虫: darkness insect; remake: Blind Parasite */
    {g_parasite_13_text, s_parasite_13_chances, 60, 0, s_parasite_13_values},
    /* d0e 腹痛虫: stomach ache insect; remake: Ache Parasite */
    {g_parasite_14_text, s_parasite_14_chances, 60, 0, s_parasite_14_values},
    /* d0f 欲虫: lust insect; remake: Lust Parasite */
    {g_parasite_15_text, s_parasite_15_chances, 60, 0, s_parasite_15_values},
    /* d10 脱力虫: exhaustion insect; remake: Leth Parasite */
    {g_parasite_16_text, s_parasite_16_chances, 60, 0, s_parasite_16_values},
    /* d11 流星虫: meteor insect; remake: Comet Parasite */
    {g_parasite_17_text, s_parasite_17_chances, 90, 0, s_parasite_17_values},
    /* d12 判明虫: identifying insect; remake: Aprsl Parasite */
    {g_parasite_18_text, s_parasite_18_chances, 90, 0, s_parasite_18_values},
    /* d13 除爆虫: insect against blasts; remake: Disrm Parasite */
    {g_parasite_19_text, s_parasite_19_chances, 81, 0, s_parasite_19_values},
    /* d14 蟲喰い虫: insect that eats insects; remake: Canbl Parasite */
    {g_parasite_20_text, s_parasite_20_chances, 81, s_parasite_20_bonuses, s_parasite_20_values},
    /* d15 羽根虫: winged insect; remake: Wing Parasite */
    {g_parasite_21_text, s_parasite_21_chances, 0, 0, s_parasite_21_values},
    /* d16 復活虫: revival insect; remake: Rez Parasite */
    {g_parasite_22_text, s_parasite_22_chances, 25, 0, s_parasite_22_values},
    /* d17 虫の死骸: dead insect; remake: Dead Parasite */
    {g_parasite_23_text, s_parasite_23_chances, 3, 0, s_parasite_23_values},
};

static ItemInfo s_crystals[7] = {
    /* e01 首の者の結晶: crystal of the Longneck; remake: Longneck's Crystal */
    {g_crystal_1_text, 0, 120, 0, 0},
    /* e02 自分の結晶: crystal of oneself; remake: Your Crystal */
    {g_crystal_2_text, 0, 120, 0, 0},
    /* e03 コリエル結晶: crystal of a Koriel; remake: Koriel's Crystal */
    {g_crystal_3_text, 0, 120, 0, 0},
    /* e04 袋の者の結晶: crystal of the Bagged One; remake: Bagged One's Crystal */
    {g_crystal_4_text, 0, 120, 0, 0},
    /* e05 リトルの結晶: crystal of the Little; remake: Littles' Crystal */
    {g_crystal_5_text, 0, 120, 0, 0},
    /* e06 角女の結晶: crystal of the Horned Girl; remake: Horned Girl's Crystal */
    {g_crystal_6_text, 0, 120, 0, 0},
    /* e07 箱の者の結晶: crystal of the Boxbearer; remake: Boxbearer's Crystal */
    {g_crystal_7_text, 0, 120, 0, 0},
};

ItemInfo *g_item_infos[14] = {
    s_swords, s_rifles, s_coats, s_wings, s_hearts, s_flesh, s_boxes,
    s_fluids, s_brands, s_torturers, s_patterns, s_bones, s_parasites, s_crystals,
};

/* How likely each kind is, for the four parts of the tower. */
static u16 s_kind_chances_1[14] = {40, 0, 33, 10, 22, 35, 26, 30, 10, 30, 0, 20, 0, 0};
static u16 s_kind_chances_2[14] = {25, 0, 18, 8, 16, 18, 10, 28, 28, 30, 25, 32, 18, 0};
static u16 s_kind_chances_3[14] = {13, 0, 11, 16, 20, 22, 25, 27, 10, 28, 25, 29, 30, 0};
static u16 s_kind_chances_4[14] = {14, 0, 6, 13, 10, 27, 30, 30, 10, 30, 30, 30, 26, 0};
u16 *g_kind_chances[4] = {s_kind_chances_1, s_kind_chances_2, s_kind_chances_3, s_kind_chances_4};
