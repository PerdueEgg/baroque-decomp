#include "rooms.h"
#include "bag.h"
#include "tables.h"

/* What the dungeon and the menus are made of: numbers, the script of the menus, and everything that is said. In the order it
 * has on the disc. */

/* What a line of the script does: CALL a function, JUMP to other lines, CHOOSE one of the TO lines that follow by a number
 * (CHOOSE_CALL: do what that line says and go on after the list), WAIT while a function runs once a frame, END. */
enum { CALL, JUMP, CHOOSE, WAIT, END, CHOOSE_CALL, TO, NEXT };

/* A piece of text that is put in: usually the name of an item. */
#define THE_NAME ((u8 *)1)

extern void bag_choose(), bag_choose_start(), bag_identify(), bag_screen_close(), bag_screen_hide();
extern void bag_screen_open(), bone_arrow(), bone_blasting_hit(), bone_body_fluid(), bone_confusion(), bone_count_down();
extern void bone_darkness(), bone_dead_use(), bone_ears(), bone_effect(), bone_exhaustion(), bone_experience();
extern void bone_golden(), bone_homing(), bone_identify(), bone_invincible(), bone_lust(), bone_paralysis();
extern void bone_poison(), bone_protecting(), bone_rotten_flesh(), bone_same_floor_hit(), bone_silver();
extern void bone_stomach_ache(), bone_stone(), bone_use(), box_defenceless(), box_double_edged(), box_effect();
extern void box_laughing(), box_music(), box_open(), box_open_grown(), box_open_kept(), box_open_many();
extern void box_open_new(), box_open_other(), box_open_traps(), box_open_twin(), box_parasitic(), box_recovery();
extern void box_stomach_ache(), box_use(), brand_burn(), brand_choose(), chest_choose(), chest_take();
extern void crystal_give(), flesh_eat(), fluid_antidote(), fluid_armour(), fluid_attack(), fluid_both();
extern void fluid_calming(), fluid_culture(), fluid_degeneration(), fluid_effect(), fluid_evolve(), fluid_eyeball();
extern void fluid_hope(), fluid_identify(), fluid_insect(), fluid_iron_bones(), fluid_liveliness();
extern void fluid_nourishing(), fluid_preserving(), fluid_recovery_a(), fluid_recovery_ad(), fluid_recovery_d();
extern void fluid_recovery_dx(), fluid_revolution(), fluid_special(), fluid_use(), fluid_waste(), eat_say_bad();
extern void eat_stomach_ache(), fluid_iron_bones_step(), fluid_mend_weapon(), fluid_mend_coat(), antidote_step(), fluid_identify_step();
extern void fluid_preserve_step(), bag_say_used_up(), bag_show_name(), wear_take_all_off(), parasite_take_health(), parasite_stomach_ache();
extern void bag_identify_chosen(), wear_done(), wear_say_cannot_a(), wear_say_cannot_b(), wear_say_cannot_c(), wear_say_nothing();
extern void sword_growth_reset(), coat_growth_reset(), sword_glass_break(), coat_glass_break(), wing_glass_break(), wear_say_full();
extern void box_burst_add(), states_change_first(), larva_break(), bag_box_open(), effect_nothing(), states_end_step();
extern void parasite_say_name(), bag_remove_and_next(), bag_next(), bag_remove_a(), bag_remove_b(), heart_eat();
extern void item_drop(), item_eat(), item_kind_step(), item_let_go(), item_menu_choose(), item_put_on();
extern void item_throw(), bone_faster_steps_hit(), item_wear(), op_call(), op_call_table(), op_end(), op_jump(), op_jump_table();
extern void op_wait_task(), parasite_add(), parasite_choose(), parasite_collect(), parasite_collect_into();
extern void parasite_exchange(), parasite_identify(), parasite_identify_itself(), parasite_keep_old();
extern void parasite_look_into(), parasite_make_safe(), parasite_reveal(), parasite_step(), parasite_try();
extern void parasite_use_item(), parasite_use_player(), parasite_used_up(), text_wait();
extern u8 g_choice;                                   /* what has been chosen in an item's menu */

extern Cmd s_bag_choose_start_step[6];
extern Cmd s_bag_screen_close_step[3];
extern Cmd s_item_menu_choose_step[6];
extern Cmd s_item_let_go_step[6];
extern Cmd s_item_kind_step[12];
extern Cmd s_crystal_give_step[4];
extern Cmd s_parasite_choose_step[5];
extern Cmd s_bone_use_step[4];
extern Cmd s_item_throw_step[4];
extern Cmd s_item_drop_step[5];
extern Cmd s_brand_choose_step[5];
extern Cmd s_fluid_use_step[4];
extern Cmd s_box_use_step[5];
extern Cmd s_item_eat_step[4];
extern Cmd s_item_wear_step[5];
extern Cmd s_script_3d08[3];
extern Cmd s_script_3d20[3];
extern Cmd s_script_3d38[10];
extern Cmd s_script_3d88[4];
extern Cmd s_script_3da8[4];
extern Cmd s_script_3dc8[3];
extern Cmd s_script_3de0[10];
extern Cmd s_script_3e30[3];
extern Cmd s_item_put_on_step[13];
extern Cmd s_script_3eb0[3];
extern Cmd s_script_3ec8[3];
extern Cmd s_script_3ee0[7];
extern Cmd s_script_3f18[3];
extern Cmd s_script_3f30[5];
extern Cmd s_script_3f58[3];
extern Cmd s_box_parasitic_step[3];
extern Cmd s_script_3f88[3];
extern Cmd s_script_3fa0[3];
extern Cmd s_script_3fb8[3];
extern Cmd s_script_3fd0[2];
extern Cmd s_box_effect_step[10];
extern Cmd s_script_4030[3];
extern Cmd s_script_4048[11];
extern Cmd s_fluid_effect_step[12];
extern Cmd s_script_4100[3];
extern Cmd s_script_4118[5];
extern Cmd s_script_4140[3];
extern Cmd s_script_4158[5];
extern Cmd s_script_4180[5];
extern Cmd s_script_41a8[5];
extern Cmd s_script_41d0[5];
extern Cmd s_bag_item_remove_step[6];
extern Cmd s_parasite_try_step[6];
extern Cmd s_brand_burn_step[4];
extern Cmd s_script_4278[2];
extern Cmd s_script_4288[3];
extern Cmd s_script_42a0[4];
extern Cmd s_script_42c0[3];
extern Cmd s_script_42d8[2];
extern Cmd s_script_42e8[5];
extern Cmd s_script_4310[2];
extern Cmd s_script_4320[2];
extern Cmd s_script_4330[2];
extern Cmd s_script_4340[3];
extern Cmd s_script_4358[2];
extern Cmd s_script_4368[3];
extern Cmd s_script_4380[3];
extern Cmd s_script_4398[2];
extern Cmd s_script_43a8[2];
extern Cmd s_script_43b8[3];
extern Cmd s_script_43d0[4];
extern Cmd s_script_43f0[3];
extern Cmd s_bone_count_down_step[2];
extern Cmd s_bone_effect_step[6];
extern Cmd s_script_4448[4];
extern Cmd s_bag_identify_step[5];
extern Cmd s_script_4490[2];
extern Cmd s_bone_count_down_step_44a0[2];
extern Cmd s_script_44b0[3];
extern Cmd s_script_44c8[2];
extern Cmd s_script_44d8[5];
extern Cmd s_script_4500[3];
extern Cmd s_parasite_identify_step[3];
extern Cmd s_parasite_collect_step[3];
extern Cmd s_parasite_step[11];
extern Cmd s_script_45a0[3];
extern Cmd s_parasite_used_up_step[2];
extern Cmd s_parasite_use_item_step[4];
extern Cmd s_parasite_make_safe_step[3];
extern Cmd s_parasite_look_into_step[3];
extern Cmd s_parasite_add_step[2];
extern Cmd s_parasite_identify_itself_step[3];
extern Cmd s_parasite_exchange_step[3];
extern Cmd s_parasite_reveal_step[3];
extern Cmd s_parasite_collect_into_step[3];
extern Cmd s_parasite_use_player_step[4];
extern Cmd s_parasite_keep_old_step[3];
extern Cmd s_script_46c0[2];
extern Cmd s_bag_choose_start_step_46e8[6];
extern Cmd s_chest_take_step[3];
SideStep g_side_steps[4] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

/* Where a corridor looks for a door that is near. */
NearPlace g_near_places[12] = {
    {0, -1, 0x1200}, {-1, -1, 0x100}, {1, -1, 0x300}, {0, -2, 0x1200},
    {-1, -2, 0x100}, {1, -2, 0x300}, {0, 1, 0x1000}, {-1, 1, 0x100},
    {1, 1, 0x300}, {0, 2, 0x1000}, {-1, 2, 0x100}, {1, 2, 0x300},
};
SVec3 g_square_angle = {0, 0, 0, 0};

/* The parts of the screen that never change: small pictures by number. */
u16 g_label_floor[16] = {38, 39, 40, 40, 41, 0, 42, 43, 54, 55, 56, 56, 57, 0, 58, 59};

/* Digits: one wide and two high, two by two, and small. */
u16 g_digits_tall[10][2] = {
    {128, 144}, {129, 145}, {130, 146}, {131, 147}, {132, 148}, {133, 149}, {134, 150}, {135, 151}, {136, 152}, {137, 153},
};

u16 g_label_level[20] = {
    32, 33, 34, 35, 36, 37, 34, 35, 32, 33, 48, 49, 50, 51, 52, 53,
    50, 51, 48, 49,
};
u16 g_label_bag[16] = {2, 3, 4, 5, 6, 7, 8, 9, 18, 19, 20, 21, 22, 23, 24, 25};
u16 g_label_experience[4] = {168, 169, 170, 0};
u16 g_label_attack[4] = {96, 115, 106, 0};
u16 g_label_defence[4] = {99, 100, 101, 0};
u16 g_label_slashes[4] = {122, 122, 122, 122};
u16 g_digits_big[10][4] = {
    {64, 65, 80, 81}, {66, 67, 82, 83}, {68, 69, 84, 85}, {70, 71, 86, 87}, {72, 73, 88, 89},
    {74, 75, 90, 91}, {76, 77, 92, 93}, {78, 79, 94, 95}, {44, 45, 60, 61}, {46, 47, 62, 63},
};

u16 g_digits[20] = {
    138, 139, 140, 141, 142, 143, 154, 155, 156, 157,
    0, 0, 123, 124, 125, 126, 127, 158, 159, 122,
};
u16 g_arrow_up[4] = {10, 11, 26, 27};
u16 g_arrow_down[4] = {12, 13, 28, 29};
u16 g_mark_worn[4] = {14, 15, 30, 31};
u16 g_mark_worn_cursed[4] = {160, 161, 176, 177};
u16 g_mark_cursed[4] = {162, 163, 178, 179};
u16 g_arrow_left[4] = {164, 165, 180, 181};
u16 g_arrow_right[4] = {166, 167, 182, 183};
u16 g_no_mark[4] = {0, 0, 0, 0};

/* What can be done with an item: put on, eat, open, inject, burn in, punish, lay down, gnaw at, put on a host, hand over;
 * then throw and drop. The last one of a weapon is to take it off, and a pattern can be laid face down. */
static u8 *s_menu_weapon[4] = {TEXT(0x568), TEXT(0x59c), TEXT(0x5a2), TEXT(0x56e)};
static u8 *s_menu_food[3] = {TEXT(0x572), TEXT(0x59c), TEXT(0x5a2)};
static u8 *s_menu_box[3] = {TEXT(0x578), TEXT(0x59c), TEXT(0x5a2)};
static u8 *s_menu_fluid[3] = {TEXT(0x57c), TEXT(0x59c), TEXT(0x5a2)};
static u8 *s_menu_brand[3] = {TEXT(0x582), TEXT(0x59c), TEXT(0x5a2)};
static u8 *s_menu_torturer[3] = {TEXT(0x586), TEXT(0x59c), TEXT(0x5a2)};
static u8 *s_menu_trap[3] = {TEXT(0x58a), TEXT(0x59c), TEXT(0x5b0)};
static u8 *s_menu_bone[3] = {TEXT(0x590), TEXT(0x59c), TEXT(0x5a2)};
static u8 *s_menu_parasite[3] = {TEXT(0x594), TEXT(0x59c), TEXT(0x5a2)};
static u8 *s_menu_crystal[3] = {TEXT(0x5ac), TEXT(0x59c), TEXT(0x5a2)};
u8 **g_item_menus[14] = {
    s_menu_weapon, s_menu_weapon, s_menu_weapon, s_menu_weapon, s_menu_food, s_menu_food, s_menu_box,
    s_menu_fluid, s_menu_brand, s_menu_torturer, s_menu_trap, s_menu_bone, s_menu_parasite, s_menu_crystal,
};

/* What is in the 27 boxes, */
void (*g_box_effects[27])(Item *item) = {
    (void *)bag_item_gone, box_recovery, box_open, box_open_twin, box_open,
    box_open_other, box_open_new, box_open, box_open, box_open,
    box_open, box_open, box_open, box_open, box_open,
    box_music, box_defenceless, box_open_traps, box_double_edged, box_stomach_ache,
    box_open_kept, box_laughing, (void *)box_parasitic, box_open, box_open_grown,
    box_open_many, box_open,
};

/* ... what the 25 fluids do, */
void (*g_fluid_effects[25])(Item *item) = {
    fluid_nourishing, fluid_attack, fluid_armour, fluid_both, fluid_attack,
    fluid_armour, fluid_evolve, fluid_degeneration, fluid_recovery_a, fluid_recovery_d,
    fluid_recovery_ad, fluid_recovery_dx, fluid_calming, fluid_antidote, fluid_eyeball,
    fluid_liveliness, fluid_special, fluid_hope, fluid_identify, fluid_preserving,
    fluid_iron_bones, fluid_revolution, fluid_culture, fluid_waste, fluid_insect,
};

/* ... and the 23 bones. */
void (*g_bone_effects[23])(Item *item) = {
    bone_stone, bone_arrow, bone_homing, bone_blasting_hit, bone_protecting,
    bone_experience, bone_paralysis, bone_confusion, bone_poison, bone_darkness,
    bone_stomach_ache, bone_lust, bone_exhaustion, bone_rotten_flesh, bone_faster_steps_hit,
    bone_invincible, bone_ears, bone_dead_use, bone_body_fluid, bone_silver,
    bone_golden, bone_same_floor_hit, bone_identify,
};

/* What items of each kind are called before they are known. */
u8 *g_unknown_names[13] = {
    TEXT(0x5b6), 0, TEXT(0x9c2), TEXT(0xc96), TEXT(0xedc), TEXT(0xf62), TEXT(0x1018),
    TEXT(0x15de), TEXT(0x19fc), TEXT(0x1dc6), TEXT(0x221e), TEXT(0x266e), TEXT(0x2a60),
};

/* ---- the script of the menus ---- */

void (*g_script_ops[7])(void) = {op_call, op_jump, op_jump_table, op_wait_task, op_end, op_call_table, op_jump};
Cmd g_bag_script[3] = {{CALL, bag_screen_hide}, {CALL, bag_screen_open}, {JUMP, s_bag_choose_start_step}};
Cmd s_bag_choose_start_step[6] = {
    {CALL, bag_choose_start},
    {WAIT, bag_choose},
    {CHOOSE, &g_use_step}, {TO, s_bag_screen_close_step}, {TO, s_item_menu_choose_step},
    {TO, s_bag_choose_start_step},
};
Cmd s_bag_screen_close_step[3] = {{CALL, bag_screen_hide}, {CALL, bag_screen_close}, {END, 0}};
Cmd s_item_menu_choose_step[6] = {
    {WAIT, item_menu_choose},
    {CHOOSE, &g_choice}, {TO, s_item_kind_step}, {TO, s_item_let_go_step}, {TO, s_item_let_go_step},
    {TO, s_bag_choose_start_step},
};

Cmd s_item_let_go_step[6] = {
    {CALL, item_let_go},
    {CHOOSE, &g_use_step}, {TO, s_script_3d38}, {TO, s_script_3d20}, {TO, s_script_3d08},
    {TO, s_bag_choose_start_step},
};

Cmd s_item_kind_step[12] = {
    {CALL, item_kind_step},
    {CHOOSE, &g_use_step}, {TO, s_item_wear_step}, {TO, s_item_eat_step}, {TO, s_box_use_step},
    {TO, s_fluid_use_step}, {TO, s_brand_choose_step}, {TO, s_item_drop_step}, {TO, s_item_throw_step},
    {TO, s_bone_use_step}, {TO, s_parasite_choose_step}, {TO, s_crystal_give_step},
};

Cmd s_crystal_give_step[4] = {
    {CALL, crystal_give},
    {CHOOSE, &g_use_step}, {TO, s_script_46c0}, {TO, s_bag_screen_close_step},
};

Cmd s_parasite_choose_step[5] = {
    {WAIT, parasite_choose},
    {CHOOSE, &g_use_step}, {TO, s_item_menu_choose_step}, {TO, s_parasite_try_step},
    {TO, s_parasite_choose_step},
};

Cmd s_bone_use_step[4] = {
    {CALL, bone_use},
    {CHOOSE, &g_use_changed}, {TO, s_script_43f0}, {TO, s_script_43d0},
};

Cmd s_item_throw_step[4] = {
    {CALL, item_throw},
    {CHOOSE, &g_use_step}, {TO, s_script_4398}, {TO, s_script_4380},
};

Cmd s_item_drop_step[5] = {
    {CALL, item_drop},
    {CHOOSE, &g_use_step}, {TO, s_bag_choose_start_step}, {TO, s_script_4340}, {TO, s_script_4330},
};

Cmd s_brand_choose_step[5] = {
    {WAIT, brand_choose},
    {CHOOSE, &g_use_step}, {TO, s_item_menu_choose_step}, {TO, s_brand_burn_step}, {TO, s_brand_choose_step},
};

Cmd s_fluid_use_step[4] = {
    {CALL, fluid_use},
    {CHOOSE, &g_use_changed}, {TO, s_script_4100}, {TO, s_fluid_effect_step},
};

Cmd s_box_use_step[5] = {
    {CALL, box_use},
    {CHOOSE, &g_use_step}, {TO, s_script_3f88}, {TO, s_script_3f88}, {TO, s_box_parasitic_step},
};

Cmd s_item_eat_step[4] = {
    {CALL, item_eat},
    {CHOOSE, &g_use_changed}, {TO, s_script_3f18}, {TO, s_script_3ee0},
};

Cmd s_item_wear_step[5] = {
    {CALL, item_wear},
    {CHOOSE, &g_use_step}, {TO, s_script_3dc8}, {TO, s_script_3da8}, {TO, s_script_3d88},
};
Cmd s_script_3d08[3] = {{CALL, wear_say_cannot_b}, {WAIT, text_wait}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_3d20[3] = {{CALL, wear_say_cannot_a}, {WAIT, text_wait}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_3d38[10] = {
    {CHOOSE_CALL, &g_use_choice}, {TO, 0}, {TO, wear_say_nothing}, {TO, sword_growth_reset}, {TO, sword_glass_break},
    {TO, coat_growth_reset}, {TO, coat_glass_break}, {TO, wing_glass_break},
    {WAIT, text_wait},
    {JUMP, s_bag_screen_close_step},
};

Cmd s_script_3d88[4] = {
    {CHOOSE, &g_use_choice}, {TO, s_script_3e30}, {TO, s_script_3d20}, {TO, s_script_3d08},
};

Cmd s_script_3da8[4] = {
    {CHOOSE, &g_use_choice}, {TO, s_script_3de0}, {TO, s_script_3d20}, {TO, s_script_3d08},
};
Cmd s_script_3dc8[3] = {{CALL, wear_say_cannot_c}, {WAIT, text_wait}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_3de0[10] = {
    {CHOOSE_CALL, &g_effect_step}, {TO, 0}, {TO, wear_done}, {TO, sword_growth_reset}, {TO, sword_glass_break},
    {TO, coat_growth_reset}, {TO, coat_glass_break}, {TO, wing_glass_break},
    {WAIT, text_wait},
    {JUMP, s_bag_choose_start_step},
};
Cmd s_script_3e30[3] = {{CHOOSE, &g_use_changed}, {TO, s_script_3eb0}, {TO, s_item_put_on_step}};
Cmd s_item_put_on_step[13] = {
    {CHOOSE_CALL, &g_effect_step}, {TO, 0}, {TO, wear_say_nothing}, {TO, sword_growth_reset}, {TO, sword_glass_break},
    {TO, coat_growth_reset}, {TO, coat_glass_break}, {TO, wing_glass_break},
    {WAIT, text_wait},
    {CALL, item_put_on},
    {CHOOSE, &g_use_choice}, {TO, s_bag_choose_start_step}, {TO, s_script_3ec8},
};
Cmd s_script_3eb0[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_item_put_on_step}};
Cmd s_script_3ec8[3] = {{CALL, wear_say_full}, {WAIT, text_wait}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_3ee0[7] = {
    {CHOOSE_CALL, &g_use_step},
    {CHOOSE, 0}, {TO, heart_eat}, {TO, flesh_eat},
    {CHOOSE, &g_use_choice}, {TO, s_script_3f58}, {TO, s_script_3f30},
};
Cmd s_script_3f18[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_script_3ee0}};
Cmd s_script_3f30[5] = {
    {WAIT, text_wait},
    {CALL, eat_say_bad},
    {WAIT, text_wait},
    {CALL, eat_stomach_ache},
    {JUMP, s_script_3f58},
};
Cmd s_script_3f58[3] = {{CALL, status_draw}, {WAIT, text_wait}, {JUMP, s_bag_choose_start_step}};
Cmd s_box_parasitic_step[3] = {
    {CALL, box_parasitic},
    {WAIT, text_wait},
    {JUMP, s_bag_choose_start_step},
};
Cmd s_script_3f88[3] = {{CHOOSE, &g_use_changed}, {TO, s_script_3fb8}, {TO, s_script_3fa0}};
Cmd s_script_3fa0[3] = {{CHOOSE, &g_use_step}, {TO, s_box_effect_step}, {TO, s_script_3fd0}};
Cmd s_script_3fb8[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_script_3fa0}};
Cmd s_script_3fd0[2] = {{CALL, box_burst_add}, {JUMP, s_bag_screen_close_step}};
Cmd s_box_effect_step[10] = {
    {CALL, box_effect},
    {WAIT, text_wait},
    {CHOOSE, &g_effect_step}, {TO, s_script_4048}, {TO, s_script_4048}, {TO, s_script_4048},
    {TO, s_script_4048}, {TO, s_script_4048}, {TO, s_script_4048}, {TO, s_script_4030},
};
Cmd s_script_4030[3] = {{CALL, wear_take_all_off}, {WAIT, text_wait}, {JUMP, s_script_4048}};
Cmd s_script_4048[11] = {
    {CHOOSE_CALL, &g_effect_step}, {NEXT, 0}, {TO, effect_nothing}, {TO, larva_break}, {TO, states_change_first},
    {TO, parasite_take_health}, {TO, parasite_stomach_ache}, {TO, bag_box_open}, {TO, states_change_first},
    {WAIT, text_wait},
    {JUMP, s_bag_choose_start_step},
};

Cmd s_fluid_effect_step[12] = {
    {CALL, fluid_effect},
    {WAIT, text_wait},
    {CHOOSE, &g_use_step}, {TO, s_bag_choose_start_step}, {TO, s_bag_item_remove_step}, {TO, s_script_41d0},
    {TO, s_script_41a8}, {TO, s_script_4180}, {TO, s_script_4158}, {TO, s_script_4140}, {TO, s_script_4118},
    {TO, s_bag_screen_close_step},
};
Cmd s_script_4100[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_fluid_effect_step}};
Cmd s_script_4118[5] = {
    {CALL, states_end_step},
    {WAIT, text_wait},
    {CHOOSE, &g_use_choice}, {TO, s_script_4118}, {TO, s_bag_choose_start_step},
};
Cmd s_script_4140[3] = {{CALL, parasite_say_name}, {WAIT, text_wait}, {JUMP, s_parasite_try_step}};
Cmd s_script_4158[5] = {
    {CALL, fluid_iron_bones_step},
    {WAIT, text_wait},
    {CHOOSE, &g_use_choice}, {TO, s_bag_choose_start_step}, {TO, s_script_4158},
};

Cmd s_script_4180[5] = {
    {CALL, fluid_preserve_step},
    {WAIT, text_wait},
    {CHOOSE, &g_use_choice}, {TO, s_bag_choose_start_step}, {TO, s_script_4180},
};

Cmd s_script_41a8[5] = {
    {CALL, fluid_identify_step},
    {WAIT, text_wait},
    {CHOOSE, &g_use_choice}, {TO, s_bag_choose_start_step}, {TO, s_script_41a8},
};

Cmd s_script_41d0[5] = {
    {CALL, antidote_step},
    {WAIT, text_wait},
    {CHOOSE, &g_use_choice}, {TO, s_bag_choose_start_step}, {TO, s_script_41d0},
};

Cmd s_bag_item_remove_step[6] = {
    {CALL, fluid_mend_weapon},
    {WAIT, text_wait},
    {CALL, fluid_mend_coat},
    {WAIT, text_wait},
    {CALL, bag_item_remove},
    {JUMP, s_bag_choose_start_step},
};

Cmd s_parasite_try_step[6] = {
    {CALL, parasite_try},
    {CHOOSE, &g_use_choice}, {TO, s_script_44c8}, {TO, s_script_44b0}, {TO, s_script_44b0},
    {TO, s_script_44b0},
};

Cmd s_brand_burn_step[4] = {
    {CALL, brand_burn},
    {CHOOSE, &g_use_choice}, {TO, s_script_4288}, {TO, s_script_4278},
};
Cmd s_script_4278[2] = {{WAIT, text_wait}, {JUMP, s_brand_choose_step}};
Cmd s_script_4288[3] = {{CHOOSE, &g_use_changed}, {TO, s_script_42c0}, {TO, s_script_42a0}};
Cmd s_script_42a0[4] = {
    {CHOOSE, &g_effect_step}, {TO, s_script_4310}, {TO, s_script_42e8}, {TO, s_script_42d8},
};
Cmd s_script_42c0[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_script_42a0}};
Cmd s_script_42d8[2] = {{WAIT, text_wait}, {JUMP, s_script_4310}};
Cmd s_script_42e8[5] = {
    {CALL, fluid_identify_step},
    {WAIT, text_wait},
    {CHOOSE, &g_use_choice}, {TO, s_script_4320}, {TO, s_script_42e8},
};
Cmd s_script_4310[2] = {{CALL, bag_remove_and_next}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_4320[2] = {{CALL, bag_next}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_4330[2] = {{WAIT, text_wait}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_4340[3] = {{CHOOSE, &g_use_changed}, {TO, s_script_4368}, {TO, s_script_4358}};
Cmd s_script_4358[2] = {{CALL, bag_remove_a}, {JUMP, s_bag_screen_close_step}};
Cmd s_script_4368[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_script_4358}};
Cmd s_script_4380[3] = {{CHOOSE, &g_use_changed}, {TO, s_script_43b8}, {TO, s_script_43a8}};
Cmd s_script_4398[2] = {{WAIT, text_wait}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_43a8[2] = {{CALL, bag_remove_b}, {JUMP, s_bag_screen_close_step}};
Cmd s_script_43b8[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_script_43a8}};
Cmd s_script_43d0[4] = {
    {CHOOSE, &g_use_step}, {TO, s_bone_effect_step}, {TO, s_bone_count_down_step},
    {TO, s_bag_choose_start_step},
};
Cmd s_script_43f0[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_script_43d0}};
Cmd s_bone_count_down_step[2] = {{CALL, bone_count_down}, {JUMP, s_bag_screen_close_step}};
Cmd s_bone_effect_step[6] = {
    {CALL, bone_effect},
    {CHOOSE, &g_use_choice}, {TO, s_script_4490}, {TO, s_bag_identify_step}, {TO, s_bone_count_down_step},
    {TO, s_script_4448},
};

Cmd s_script_4448[4] = {
    {WAIT, text_wait},
    {CALL, bag_say_used_up},
    {WAIT, text_wait},
    {JUMP, s_bone_count_down_step_44a0},
};

Cmd s_bag_identify_step[5] = {
    {WAIT, text_wait},
    {CALL, bag_identify},
    {CHOOSE, &g_effect_step}, {TO, s_bone_count_down_step_44a0}, {TO, s_bag_identify_step},
};
Cmd s_script_4490[2] = {{WAIT, text_wait}, {JUMP, s_bone_count_down_step_44a0}};
Cmd s_bone_count_down_step_44a0[2] = {{CALL, bone_count_down}, {JUMP, s_bag_choose_start_step}};
Cmd s_script_44b0[3] = {{CHOOSE, &g_use_changed}, {TO, s_script_4500}, {TO, s_script_44d8}};
Cmd s_script_44c8[2] = {{WAIT, text_wait}, {JUMP, s_parasite_choose_step}};
Cmd s_script_44d8[5] = {
    {CHOOSE, &g_use_choice}, {TO, s_bag_choose_start_step}, {TO, s_parasite_step},
    {TO, s_parasite_collect_step}, {TO, s_parasite_identify_step},
};
Cmd s_script_4500[3] = {{CALL, bag_identify_chosen}, {WAIT, text_wait}, {JUMP, s_script_44d8}};
Cmd s_parasite_identify_step[3] = {
    {CALL, parasite_identify},
    {WAIT, text_wait},
    {JUMP, s_script_45a0},
};

Cmd s_parasite_collect_step[3] = {
    {CALL, parasite_collect},
    {WAIT, text_wait},
    {JUMP, s_parasite_used_up_step},
};

Cmd s_parasite_step[11] = {
    {CALL, parasite_step},
    {CHOOSE, &g_effect_step}, {TO, s_parasite_use_player_step}, {TO, s_parasite_collect_into_step},
    {TO, s_parasite_reveal_step}, {TO, s_parasite_exchange_step}, {TO, s_parasite_identify_itself_step},
    {TO, s_parasite_add_step}, {TO, s_parasite_look_into_step}, {TO, s_parasite_make_safe_step},
    {TO, s_parasite_use_item_step},
};
Cmd s_script_45a0[3] = {{CALL, bag_show_name}, {WAIT, text_wait}, {JUMP, s_parasite_used_up_step}};
Cmd s_parasite_used_up_step[2] = {{CALL, parasite_used_up}, {JUMP, s_bag_choose_start_step}};
Cmd s_parasite_use_item_step[4] = {
    {CALL, parasite_use_item},
    {CHOOSE, &g_use_choice}, {TO, s_parasite_keep_old_step}, {TO, s_parasite_used_up_step},
};

Cmd s_parasite_make_safe_step[3] = {
    {CALL, parasite_make_safe},
    {WAIT, text_wait},
    {JUMP, s_script_45a0},
};

Cmd s_parasite_look_into_step[3] = {
    {CALL, parasite_look_into},
    {WAIT, text_wait},
    {JUMP, s_script_45a0},
};
Cmd s_parasite_add_step[2] = {{CALL, parasite_add}, {JUMP, s_parasite_used_up_step}};
Cmd s_parasite_identify_itself_step[3] = {
    {CALL, parasite_identify_itself},
    {WAIT, text_wait},
    {JUMP, s_script_45a0},
};

Cmd s_parasite_exchange_step[3] = {
    {CALL, parasite_exchange},
    {WAIT, text_wait},
    {JUMP, s_script_45a0},
};
Cmd s_parasite_reveal_step[3] = {{CALL, parasite_reveal}, {WAIT, text_wait}, {JUMP, s_script_45a0}};
Cmd s_parasite_collect_into_step[3] = {
    {CALL, parasite_collect_into},
    {WAIT, text_wait},
    {JUMP, s_parasite_used_up_step},
};

Cmd s_parasite_use_player_step[4] = {
    {CALL, parasite_use_player},
    {CHOOSE, &g_use_choice}, {TO, s_parasite_keep_old_step}, {TO, s_parasite_used_up_step},
};

Cmd s_parasite_keep_old_step[3] = {
    {CALL, parasite_keep_old},
    {WAIT, text_wait},
    {JUMP, s_bag_choose_start_step},
};
Cmd s_script_46c0[2] = {{WAIT, text_wait}, {JUMP, s_bag_choose_start_step}};
Cmd g_chest_script[3] = {
    {CALL, bag_screen_hide},
    {CALL, bag_screen_open},
    {JUMP, s_bag_choose_start_step_46e8},
};

Cmd s_bag_choose_start_step_46e8[6] = {
    {CALL, bag_choose_start},
    {WAIT, chest_choose},
    {CHOOSE, &g_use_step}, {TO, s_bag_screen_close_step}, {TO, s_chest_take_step},
    {TO, s_bag_choose_start_step_46e8},
};

Cmd s_chest_take_step[3] = {
    {CALL, chest_take},
    {WAIT, text_wait},
    {JUMP, s_bag_choose_start_step_46e8},
};

/* ％、入手: got % */
u8 *g_say_picked_up[3] = {THE_NAME, TEXT(0xac), 0};

/* 所持量限界。％入手できず: cannot carry more; % was not taken */
u8 *g_say_cannot_carry[4] = {TEXT(0xb2), THE_NAME, TEXT(0xbe), 0};

/* 足がしびれた: the legs have gone numb */
u8 *g_say_legs_numb[2] = {TEXT(0x54), 0};

/* ％が腐った: % has rotted */
u8 *g_say_rots[3] = {THE_NAME, TEXT(0x258), 0};

/* ％が劣化: % has got worse */
u8 *g_say_gets_worse[3] = {THE_NAME, TEXT(0x264), 0};

/* ％砕けた: % broke to pieces */
u8 *g_say_breaks[3] = {THE_NAME, TEXT(0x28e), 0};

/* ％の効果、終了: the effect of % is over */
u8 *g_say_effect_over[3] = {THE_NAME, TEXT(0x232), 0};

/* ％が進化: % has evolved */
u8 *g_say_evolves[3] = {THE_NAME, TEXT(0x23e), 0};

/* ％が消えた: % has vanished */
u8 *g_say_vanishes[3] = {THE_NAME, TEXT(0x244), 0};

/* ％が現れた: % has appeared */
u8 *g_say_appears[3] = {THE_NAME, TEXT(0x24a), 0};

/* ％、壊れた: % is broken */
u8 *g_say_is_broken[3] = {THE_NAME, TEXT(0x164), 0};

/* ％が分裂: % has split */
u8 *g_say_splits[3] = {THE_NAME, TEXT(0x26a), 0};

/* ％が: % ... */
u8 *g_say_changes[3] = {THE_NAME, TEXT(0x286), 0};

/* ％に変化: ... changed into % */
u8 *g_say_changes_into[3] = {THE_NAME, TEXT(0x288), 0};

/* ％が解消: % has ended */
u8 *g_say_state_ends[3] = {THE_NAME, TEXT(0x270), 0};

/* ％が回復: % has recovered */
u8 *g_say_recovers[3] = {THE_NAME, TEXT(0x25e), 0};

/* ％が##回復: % has recovered by ## */
u8 *g_say_recovers_by[5] = {THE_NAME, TEXT(0x286), TEXT(0x52), TEXT(0x26), 0};

/* ％をふんだ: trod on % */
u8 *g_say_trodden_on[3] = {THE_NAME, TEXT(0x158), 0};

/* ％をふまれた: somebody trod on % */
u8 *g_say_trodden_on_by_other[3] = {THE_NAME, TEXT(0x15e), 0};

/* 異形が％: the grotesque: % */
u8 *g_say_grotesque_has[3] = {TEXT(0x312), THE_NAME, 0};

/* わくわくしている: is excited */
u8 *g_say_excited[2] = {TEXT(0x142), 0};

/* 効果なし: no effect */
u8 *g_say_no_effect[2] = {TEXT(0x2bc), 0};

/* ％回避: % avoided */
u8 *g_say_state_avoided[3] = {THE_NAME, TEXT(0x322), 0};

/* 復活: revived */
u8 *g_say_revived[2] = {TEXT(0x328), 0};

/* ＶＴ残り少ない: little VT left */
u8 *g_say_vt_low[2] = {TEXT(0xc6), 0};

/* ＶＴがなくなった: no VT left */
u8 *g_say_vt_gone[2] = {TEXT(0xd0), 0};

/* ＨＰ全回復: HP fully recovered */
u8 *g_say_hp_all[3] = {TEXT(0x4), TEXT(0x2c), 0};

/* ＨＰ##回復: HP recovered by ## */
u8 *g_say_hp_recovers[4] = {TEXT(0x4), TEXT(0x52), TEXT(0x26), 0};

/* ＨＰ##アップ: HP up by ## */
u8 *g_say_hp_up[4] = {TEXT(0x4), TEXT(0x52), TEXT(0x3e), 0};

/* ＨＰ##ダウン: HP down by ## */
u8 *g_say_hp_down[4] = {TEXT(0x4), TEXT(0x52), TEXT(0x42), 0};

/* ＶＴ##アップ: VT up by ## */
u8 *g_say_vt_up[4] = {TEXT(0x8), TEXT(0x52), TEXT(0x3e), 0};

/* ＶＴ##ダウン: VT down by ## */
u8 *g_say_vt_down[4] = {TEXT(0x8), TEXT(0x52), TEXT(0x42), 0};

/* ＨＰＭＡＸ##アップ: the most HP up by ## */
u8 *g_say_hp_max_up[5] = {TEXT(0x4), TEXT(0x22), TEXT(0x52), TEXT(0x3e), 0};

/* ＶＴＭＡＸ##アップ: the most VT up by ## */
u8 *g_say_vt_max_up[5] = {TEXT(0x8), TEXT(0x22), TEXT(0x52), TEXT(0x3e), 0};

/* ＡＴＫ##アップ: ATK up by ## */
u8 *g_say_attack_up[4] = {TEXT(0x12), TEXT(0x52), TEXT(0x3e), 0};

/* ＤＥＦ##アップ: DEF up by ## */
u8 *g_say_defence_up[4] = {TEXT(0x16), TEXT(0x52), TEXT(0x3e), 0};

/* ＡＴＫ##ダウン: ATK down by ## */
u8 *g_say_attack_down[4] = {TEXT(0x12), TEXT(0x52), TEXT(0x42), 0};

/* ＤＥＦ##ダウン: DEF down by ## */
u8 *g_say_defence_down[4] = {TEXT(0x16), TEXT(0x52), TEXT(0x42), 0};

/* ##ダメージ: ## damage */
u8 *g_say_damage[3] = {TEXT(0x52), TEXT(0x46), 0};

/* 残ＨＰ##: HP left: ## */
u8 *g_say_hp_left[4] = {TEXT(0x3a), TEXT(0x4), TEXT(0x52), 0};

/* ダメージ与えず: did no damage */
u8 *g_say_no_damage[3] = {TEXT(0x46), TEXT(0xda), 0};

/* 古い剣の威力がなくなった: the old sword has lost its power */
u8 *g_say_old_sword_spent[3] = {TEXT(0x620), TEXT(0x294), 0};

/* 異形からＨＰ##吸収: took ## HP from the grotesque */
u8 *g_say_hp_absorbed[5] = {TEXT(0xe0), TEXT(0x4), TEXT(0x52), TEXT(0x4c), 0};

/* 大威力: great power */
u8 *g_say_great_power[2] = {TEXT(0xf0), 0};

/* 露出のコートを脱いだ: took off the coat of exposure */
u8 *g_say_coat_off[3] = {TEXT(0xb50), TEXT(0xf8), 0};

/* 古いコートの威力がなくなった: the old coat has lost its power */
u8 *g_say_old_coat_spent[3] = {TEXT(0xb2c), TEXT(0x294), 0};

/* 残ＨＰを半分にした: halved the HP that was left */
u8 *g_say_hp_halved[4] = {TEXT(0x3a), TEXT(0x4), TEXT(0x276), 0};

/* 空腹の箱が％を食べた: the hungry box ate % */
u8 *g_say_box_eats[5] = {TEXT(0x1432), TEXT(0x286), THE_NAME, TEXT(0x280), 0};

/* ％が寄生の箱と化した: % has become a parasitic box */
u8 *g_say_box_spreads[5] = {THE_NAME, TEXT(0x286), TEXT(0x14b4), TEXT(0x2a0), 0};

/* 転移: moved to another place */
u8 *g_say_moved[2] = {TEXT(0x130), 0};

/* が、腐るものなし: ... but there is nothing to rot */
u8 *g_say_nothing_rots[2] = {TEXT(0x188), 0};

/* が、回復するものなし: ... but there is nothing to recover */
u8 *g_say_nothing_recovers[2] = {TEXT(0x192), 0};

/* が、劣化するものなし: ... but there is nothing to get worse */
u8 *g_say_nothing_gets_worse[2] = {TEXT(0x1a0), 0};

/* が、回復するものなし: ... but there is nothing to recover */
u8 *g_say_nothing_recovers_too[2] = {TEXT(0x1ae), 0};

/* が、散らばるものなし: ... but there is nothing to scatter */
u8 *g_say_nothing_scatters[2] = {TEXT(0x17c), 0};

/* が、現れるものなし: ... but there is nothing to appear */
u8 *g_say_nothing_appears[2] = {TEXT(0x1e4), 0};

/* が、消える焼印なし: ... but there is no brand to vanish */
u8 *g_say_no_brand_vanishes[2] = {TEXT(0x1f0), 0};

/* フロアの文様がすべて反転: all patterns of the floor turned over */
u8 *g_say_patterns_turn[2] = {TEXT(0x16a), 0};

/* 耳栓骨がはずれた: the bone in the ears has come off */
u8 *g_say_ears_free[2] = {TEXT(0x206), 0};

/* 現在の最下層##階と判明: the lowest floor at present is ## */
u8 *g_say_lowest_floor[5] = {TEXT(0x212), TEXT(0x52), TEXT(0x21e), TEXT(0x2b6), 0};

/* 地上にいることが判明: this is the surface */
u8 *g_say_on_the_surface[2] = {TEXT(0x222), 0};

/* 羽つき％が飛び去った: % has grown wings and flown away */
u8 *g_say_flies_away[4] = {TEXT(0x10a), THE_NAME, TEXT(0x110), 0};

/* 幼虫が％になった: the larva has become % */
u8 *g_say_larva_becomes[5] = {TEXT(0x2a80), TEXT(0x286), THE_NAME, TEXT(0x2a6), 0};

/* The questions whether to leave a floor. */
u8 *g_leave_lines[12] = {
    TEXT(0x2ede), TEXT(0x2f26), TEXT(0x2f22), TEXT(0x2eec), TEXT(0x2f26), TEXT(0x2f22),
    TEXT(0x2efc), TEXT(0x2f30), TEXT(0x2f2c), TEXT(0x2f0e), TEXT(0x2f30), TEXT(0x2f2c),
};

/* イライザ: Eliza */
u8 *g_name_eliza[2] = {TEXT(0x394), 0};

/* アリス: Alice */
u8 *g_name_alice[2] = {TEXT(0x39a), 0};

/* 上級天使: the Archangel */
u8 *g_name_archangel[2] = {TEXT(0x352), 0};

/* コリエル: a Koriel */
u8 *g_name_koriel[2] = {TEXT(0x37a), 0};

/* 天導天使: the guiding angel */
u8 *g_name_doctor_angelicus[2] = {TEXT(0x366), 0};

/* 作業天使: a working angel */
u8 *g_name_worker_angel[2] = {TEXT(0x380), 0};

/* 心読みの者: the one who reads minds */
u8 *g_name_mind_reader[2] = {TEXT(0x370), 0};

/* 警備天使: a Sentry Angel */
u8 *g_name_sentry_angel[2] = {TEXT(0x32e), 0};

/* カンオケ男: the Coffin Man */
u8 *g_name_coffin_man[2] = {TEXT(0x338), 0};

/* 箱の者: the Boxbearer */
u8 *g_name_boxbearer[2] = {TEXT(0x39e), 0};

/* 首の者: the Longneck */
u8 *g_name_longneck[2] = {TEXT(0x34c), 0};

/* 角女: the Horned Girl */
u8 *g_name_horned_girl[2] = {TEXT(0x340), 0};

/* 袋の者: the Bagged One */
u8 *g_name_bagged_one[2] = {TEXT(0x346), 0};

/* 研究天使: a research angel */
u8 *g_name_research_angel[2] = {TEXT(0x38a), 0};

/* 呪葬天使: a Cursebringer */
u8 *g_name_cursebringer[2] = {TEXT(0x35c), 0};

/* 物の者: the one of things */
u8 *g_name_collector[2] = {TEXT(0x3a4), 0};

/* ％: % */
u8 *g_say_name_only[2] = {THE_NAME, 0};

/* 天使虫の力で撃てない: the angel insect does not let you shoot */
u8 *g_say_cannot_shoot[2] = {TEXT(0x2f48), 0};

/* 浄化後は撃てない: cannot shoot after the purification */
u8 *g_say_shot_after[2] = {TEXT(0x2f58), 0};
Matrix g_light_colors = {0};
