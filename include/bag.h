#ifndef BAG_H
#define BAG_H

#include "globals.h"
#include "item.h"

/* The screen with the player's belongings, and what can be done there. */

extern __declspec(data) s16 g_attack, g_hp, g_hp_max, g_vt, g_vt_max, g_player_attack, g_player_defence;
extern volatile __declspec(data) u16 g_level;
extern __declspec(data) u16 g_weapon, g_coat, g_wing, g_overcharged;
extern __declspec(data) u32 g_experience, g_next_level;
extern __declspec(data) u16 g_base_hp, g_attack_grown, g_defence_grown; /* health, attack and defence without what is worn */
extern __declspec(data) u8 g_brand;
extern __declspec(data) u16 g_chosen_id;                 /* the number of the item that is used */
extern __declspec(data) u16 g_list_place, g_chosen_other;
extern __declspec(data) u8 g_use_wait;                  /* the next step of the menu; 100 = a text is shown */
extern __declspec(data) u16 g_region;
extern u16 g_bag_place;
extern u8 g_use_step, g_use_choice, g_use_changed, g_effect_step;       /* 0x80069056 to 59 */
extern __declspec(data) u8 **g_item_menus[14];          /* 0x800f38cc */

/* the lists and values on the screen */
void bag_draw(u16 place, s32 how);
void status_draw(void);
void screen_clear(s32 x, s32 y, u16 x_end, u16 y_end);
u16 item_name_draw(Item *item, u16 x, u16 y, s32 look);
void item_message(u32 at);
void item_message_done(void);
void bag_item_remove(void);
void bag_item_show(Item *item);
void bag_item_gone(void);

extern void item_make(void *item, u16 id);              /* 0x800e69f0 */
extern void player_values_update(void);                        /* 0x800e5b0c */
extern void sound_play(s32 id, s32 a1, s32 a2);
extern void vt_change(s16 amount);
extern u16 item_pick(void);
extern s32 item_pick_kind(u16 kind);                    /* 0x800e7fac */
extern void text_set_font(s32 font);
extern void text_set_number(s32 number);
extern void text_flush(void);
extern u16 text_draw(u8 *text, s16 x, s16 y, s32 color, u16 flags);

/* The menu is a script like those of the screen that adjusts the depth. */
typedef struct { u32 op; void *arg; } Cmd;
extern Cmd *g_script;                                   /* 0x8006904c */
extern u8 g_script_wait, g_script_yield;                /* 0x8006874e, 0x80069050 */
extern __declspec(data) void (*g_task)(void);           /* 0x800c6aac: what runs in every frame while the script waits */
extern __declspec(data) u16 g_button_bag, g_button_cancel, g_button_sort; /* the buttons: 0x800bf688 and 8a = use, 8c = back, 90 = sort */

/* The chest that is open. */
#define CHEST ((Item *)0x8010bf10)
#define g_chest_size (*(u16 *)0x8010bf0c)              /* how many of its places can be used; a fixed place that all programs share */

#include "bag_item.h"

#endif
