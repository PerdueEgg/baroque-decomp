#include "creature.h"
#include "palette.h"

/* Only in BF21: how the floor begins (two ways), and the Archangel's speeches, one for each try. */

extern __declspec(data) u8 bf21_things_1[];
extern __declspec(data) u8 bf21_colors_to_1[];
extern __declspec(data) u8 bf21_things_2[];
extern __declspec(data) u8 bf21_colors_to_2[];
extern s16 g_archangel_1_way_out;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_archangel_talks;
extern __declspec(data) u16 g_archangel_speech;
extern __declspec(data) u16 g_archangel_speech_try;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf21_start_a(void);
void bf21_archangel_next(void);
void bf21_archangel_last(void);
void bf21_way_out_open(void);
void bf21_start_b(void);

void bf21_start_a(void) {
    ClutFade fade;
    room_take(7, 1);
    room_take(0, 0);
    room_take(1, 0);
    room_take(2, 0);
    room_take(3, 0);
    room_take(4, 0);
    room_take(5, 0);
    room_take(6, 1);
    rooms_add_things(bf21_things_1, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(bf21_colors_to_1);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

void bf21_archangel_next(void) {
    u32 speech;
    speech = g_archangel_speech;
    speech += 1;
    g_archangel_speech = speech;
    if ((u32)(speech & 0xffff) >= 9) {
        g_archangel_speech = 8;
    }
    g_archangel_talks++;
    g_archangel_speech_try = g_tries;
    g_archangel_1_way_out = 1;
}

void bf21_archangel_last(void) {
    u32 speech;
    speech = g_archangel_speech;
    speech += 1;
    g_archangel_speech = speech;
    if ((u32)(speech & 0xffff) >= 9) {
        g_archangel_speech = 8;
    }
    g_archangel_talks = 0xff;
    g_archangel_speech_try = g_tries;
    g_archangel_1_way_out = 1;
}

void bf21_way_out_open(void) {
    g_archangel_1_way_out = 1;
}

void bf21_start_b(void) {
    ClutFade fade;
    room_take(0, 0);
    room_take(1, 0);
    room_take(2, 0);
    room_take(3, 0);
    room_take(4, 0);
    room_take(5, 0);
    room_take(6, 1);
    room_take(7, 1);
    rooms_add_things(bf21_things_2, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(bf21_colors_to_2);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

