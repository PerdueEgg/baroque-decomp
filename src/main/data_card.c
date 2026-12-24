#include "card_pictures.h"
#include "main_tables.h"

/* The scripts of the screens and the files on the memory card. (screen.c, card.c, card_file.c) */

extern void card_menu_step(), display_on(), images_load_common(), load_list_end(), load_list_next();
extern void load_list_other(), load_list_title(), load_list_title_last(), screen_card_choices();
extern void screen_nothing_a(), screen_nothing_b(), screen_nothing_c(), screen_wait_show(), script_branch();
extern void script_call(), script_fade_in(), script_fade_out(), script_jump(), script_set_draw_task();
extern void script_start_step(), script_wait_for_load(), script_wait_for_timer(), status_start();

/* What stands on the screen for loading and saving: small pictures by number. */
u16 g_card_label_floor[12] = {48, 49, 50, 51, 64, 65, 66, 67, 80, 81, 82, 83};

u16 g_card_label_first[6] = {50, 51, 66, 67, 82, 83};

u16 g_card_label_300[50] = {
    0, 0, 0, 0, 84, 0, 0, 0, 85, 86, 208, 209, 210, 211, 212, 213,
    214, 215, 216, 217, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 240, 241,
    242, 243, 244, 245, 246, 247, 248, 249, 0, 0, 88, 0, 0, 0, 0, 0,
    0, 0,
};

u16 g_card_label_town[28] = {
    0, 0, 87, 0, 0, 0, 0, 218, 219, 220, 221, 222, 223, 0, 234, 235,
    236, 237, 238, 239, 89, 250, 251, 252, 253, 254, 255, 90,
};

u16 g_card_label_change[40] = {
    256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 272, 273, 274, 275, 276, 277,
    278, 279, 280, 281, 288, 289, 290, 291, 292, 293, 294, 295, 296, 297, 0, 206,
    0, 0, 0, 0, 0, 0, 0, 0,
};

void *g_script_operations[5] = {script_call, script_jump, script_branch, script_set_draw_task, script_start_step};
static ScriptStep s_script_526c[2] = {{SCRIPT_SHOW, script_fade_out}, {SCRIPT_STOP, 0}};
static ScriptStep s_script_5174[2] = {{SCRIPT_SHOW, load_list_end}, {SCRIPT_JUMP, &s_script_526c}};

/* The scripts of the screens. */
ScriptStep g_script_card_menu[11] = {
    {SCRIPT_CALL, load_list_other}, {SCRIPT_SHOW, load_list_end}, {SCRIPT_CALL, status_start},
    {SCRIPT_CALL, screen_wait_show}, {SCRIPT_CALL, display_on}, {SCRIPT_SHOW, script_fade_in},
    {SCRIPT_CALL, load_list_title_last}, {SCRIPT_SHOW, load_list_end}, {SCRIPT_CALL, images_load_common},
    {SCRIPT_CALL, load_list_next}, {SCRIPT_JUMP, &s_script_5174},
};

static ScriptStep s_script_51cc[2] = {{SCRIPT_SHOW, script_wait_for_timer}, {SCRIPT_JUMP, &s_script_526c}};

static ScriptStep s_script_51dc[5] = {
    {SCRIPT_CALL, screen_nothing_c}, {SCRIPT_SHOW, script_wait_for_timer}, {SCRIPT_CALL, screen_nothing_b},
    {SCRIPT_SHOW, screen_nothing_a}, {SCRIPT_JUMP, &s_script_51cc},
};

ScriptStep g_script_card_after[9] = {
    {SCRIPT_CALL, status_start}, {SCRIPT_CALL, screen_card_choices}, {SCRIPT_SHOW, script_fade_in},
    {SCRIPT_SHOW, card_menu_step}, {SCRIPT_CALL, load_list_next}, {SCRIPT_BRANCH, 0},
    {SCRIPT_JUMP, &s_script_5174}, {SCRIPT_JUMP, &s_script_51dc}, {SCRIPT_JUMP, &s_script_51cc},
};

static ScriptStep s_script_525c[2] = {{SCRIPT_SHOW, script_wait_for_load}, {SCRIPT_JUMP, &s_script_5174}};

ScriptStep g_script_card_title[11] = {
    {SCRIPT_CALL, load_list_other}, {SCRIPT_SHOW, load_list_end}, {SCRIPT_CALL, status_start},
    {SCRIPT_CALL, screen_card_choices}, {SCRIPT_SHOW, script_fade_in}, {SCRIPT_SHOW, card_menu_step},
    {SCRIPT_CALL, load_list_title}, {SCRIPT_BRANCH, 0}, {SCRIPT_JUMP, &s_script_525c},
    {SCRIPT_JUMP, &s_script_51dc}, {SCRIPT_JUMP, &s_script_51cc},
};

/* The names of the files on the card; * = any. */
char g_card_names_all[20] = "BISLPM-86328BR-*";

char g_card_name_scores[20] = "BISLPM-86328BR-SYS";
char g_card_name_game[20] = "BISLPM-86328BR-SAVE";
char g_card_name_go_on[20] = "BISLPM-86328BR-CONT";

/* Which button does what, before that is changed. */
u16 g_buttons_first[5] = {0x20, 0x10, 0x40, 0x40, 0x80};

/* The first block of each file on the card, as the console wants it: the title in Shift-JIS, and a small picture.
 * The pictures are not in the project: tools/extract.py writes them into include/card_pictures.h. */
SaveTitle g_save_title_scores = {
    {'S', 'C'}, 0x12, 1,
    {0x83, 0x6f, 0x83, 0x8d, 0x83, 0x62, 0x83, 0x4e, 0x81, 0x46, 0x83, 0x56, 0x83, 0x58, 0x83, 0x65,
     0x83, 0x80, 0x83, 0x66, 0x81, 0x5b, 0x83, 0x5e},   /* バロック：システムデータ */
    {0},
    CARD_PICTURE_SCORES
};

SaveTitle g_save_title_game = {
    {'S', 'C'}, 0x12, 1,
    {0x83, 0x6f, 0x83, 0x8d, 0x83, 0x62, 0x83, 0x4e, 0x81, 0x46, 0x8a, 0x6f, 0x90, 0xc1, 0x83, 0x66,
     0x81, 0x5b, 0x83, 0x5e},   /* バロック：覚醒データ */
    {0},
    CARD_PICTURE_GAME
};

SaveTitle g_save_title_go_on = {
    {'S', 'C'}, 0x12, 1,
    {0x83, 0x6f, 0x83, 0x8d, 0x83, 0x62, 0x83, 0x4e, 0x81, 0x46, 0x92, 0x86, 0x92, 0x66, 0x83, 0x66,
     0x81, 0x5b, 0x83, 0x5e},   /* バロック：中断データ */
    {0},
    CARD_PICTURE_GO_ON
};
