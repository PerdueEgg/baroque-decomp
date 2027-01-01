#include "globals.h"
#include "before.h"

/* The message window. */

extern u16 g_text_tile;             /* 0x80068de6 */
extern u8 *g_text;                  /* 0x80068de8: what is being written; 0 = nothing */
extern u16 g_text_wait, g_text_left_wait, g_text_speed;
extern u16 g_text_x, g_text_y, g_text_left;     /* 0x80068df8, f6, fa */
extern s32 g_text_number;
extern u16 g_text_color;
extern s32 g_glyph;                 /* 0x80068e08: where the next letter is drawn, */
extern u16 g_glyph_tile;            /* 0x80068e02: and the number of its tile */
extern __declspec(data) u16 g_message_fonts[];
extern u16 g_message_x;             /* 0x80068e0c .. e10; names not certain */
extern u16 g_message_y;
extern u16 g_message_wait;
extern void message_scroll(void);
extern void text_set_number(s32 number);

/* Shows a line in the message window. The text is a list of pieces: 1 = the name, 0 = the end. */
void message_show(void *text, s32 number, s32 name) {
    u8 *saved_text;
    s32 saved_dfc;
    u16 saved_glyph_tile;
    u16 saved_tile;
    u16 row;
    u16 saved_x;
    u16 saved_e00;
    u16 saved_df4;
    u16 saved_df2;
    u16 saved_y;
    u16 saved_left;
    u16 saved_df0;
    u8 **piece;
    u16 x;
    s32 saved_glyph;
    saved_text = g_text;
    saved_dfc = g_text_number;
    saved_glyph_tile = g_glyph_tile;
    saved_tile = g_text_tile;
    saved_e00 = g_text_color;
    saved_df4 = g_text_speed;
    saved_df2 = g_text_left_wait;
    saved_df0 = g_text_wait;
    saved_x = g_text_x;
    saved_y = g_text_y;
    saved_left = g_text_left;
    saved_glyph = g_glyph;
    piece = text;
    text_set_font(g_message_fonts[g_message_y]);
    if (g_message_x == 8) {
        message_scroll();
    }
    row = g_message_x;
    g_message_wait = 60;
    x = 3;
    text_set_number(number);
    while (1) {
        text = *piece++;
        if (text == 0) {
            break;
        }
        while (1) {                     /* once; it keeps the compiler from rearranging the outer loop */
            if (text == (void *)1) {
                if (name & 1) {
                    name &= ~1;
                    x = text_draw(((u8 **)name)[0], (s16)x, (s16)row, 0, 0x40);
                    x -= 2;
                    x = text_draw(((u8 **)name)[1], (s16)x, (s16)row, 0, 0x40);
                } else {
                    x = text_draw((u8 *)name, (s16)x, (s16)row, 0, 0x40);
                }
            } else {
                x = text_draw(text, (s16)x, (s16)row, 0, 0x40);
            }
            break;
        }
    }
    vram_copy(0x25e05400, (void *)0x801e0c00, 0x2c00);
    vram_copy(0x25e48400, MESSAGE_MAP, 0x400);
    g_message_y++;
    g_message_y &= 3;
    g_message_x += 2;
    if (g_message_x > 8) {
        g_message_x = 8;
    }
    g_text = saved_text;
    g_text_number = saved_dfc;
    g_glyph_tile = saved_glyph_tile;
    g_text_tile = saved_tile;
    g_text_x = saved_x;
    g_text_y = saved_y;
    g_text_left = saved_left;
    g_text_color = saved_e00;
    g_text_speed = saved_df4;
    g_text_left_wait = saved_df2;
    g_glyph = saved_glyph;
    g_text_wait = saved_df0;
}
