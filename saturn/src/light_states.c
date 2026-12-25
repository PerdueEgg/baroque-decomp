#include "saturn.h"
/* How the player's state changes the light: greener when poisoned, and a short view in the dark. */

typedef struct {
    u8 unused_0000[0x10e0];
    u16 poisoned, in_darkness;  /* 0x10e0: for how long still */
} State;
typedef struct { u8 unused_000[0x548]; s32 light; } Shared;
#define SHARED ((Shared *)0x06001000)           /* what all programs of the game use together */

extern State g_state;
extern s32 fixed_mul(s32 a, s32 b);
extern void scene_set_depth(s32 near, s32 far);
extern void scene_set_light(s32 red, s32 green, s32 blue, s32 base, s32 line, s32 square, s32 start);

void status_change_light(void) {
    Shared *shared = SHARED;
    s32 red, green, blue, square, start;
    if (g_state.poisoned) {
        green = shared->light;
        red = blue = fixed_mul(green, 0xe666);
    } else {
        red = green = blue = shared->light;
    }
    if (g_state.in_darkness) {
        square = 0xe6;
        start = 0x400000;
    } else {
        square = 0x4c;
        start = 0x800000;
    }
    scene_set_depth(0, 0x2800000);
    scene_set_light(red, green, blue, 0x12666, 0, square, start);
    if (g_state.in_darkness) {
        scene_set_depth(0, 0x1800000);
    }
}
