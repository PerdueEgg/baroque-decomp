#include "creature.h"

/* Only in BF21_2: the Archangel's speeches (see bf21.c). */

extern s16 g_archangel_2_way_out;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_archangel_talks;
extern __declspec(data) u16 g_archangel_speech;
extern __declspec(data) u16 g_archangel_speech_try;
void bf21_2_archangel_next(void);
void bf21_2_archangel_last(void);
void bf21_2_way_out_open(void);

void bf21_2_archangel_next(void) {
    u32 speech;
    speech = g_archangel_speech;
    speech += 1;
    g_archangel_speech = speech;
    if ((speech & 0xffff) >= 9) {
        g_archangel_speech = 8;
    }
    g_archangel_talks++;
    g_archangel_speech_try = g_tries;
    g_archangel_2_way_out = (1);
}

void bf21_2_archangel_last(void) {
    u32 speech;
    speech = g_archangel_speech;
    speech += 1;
    g_archangel_speech = speech;
    if ((u32)(speech & 0xffff) >= 9) {
        g_archangel_speech = 8;
    }
    g_archangel_talks = 0xff;
    g_archangel_speech_try = g_tries;
    g_archangel_2_way_out = 1;
}

void bf21_2_way_out_open(void) {
    g_archangel_2_way_out = 1;
}

