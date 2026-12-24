#ifndef PALETTE_H
#define PALETTE_H

#include "types.h"

/* A fade: every "interval" frames, a number of tables move one step towards another color. 32 can run at once. */
typedef struct ClutFade {
    void (*update)(struct ClutFade *self);  /* 0 = the slot is free */
    union {
        s32 color;              /* 0xRRGGBB: towards one color */
        u16 *cluts;             /* above 0x01000000: towards these tables; bit 0 = the same one for all */
        u16 **list;             /* clut_fade_through: towards one table after another; 0 = the end */
    } to;
    u16 first;                  /* 0x08 */
    u16 count;                  /* 0x0a: clut_fade_through: how far in the list */
    u16 speed;                  /* 0x0c: high byte = size of a step, low byte = interval */
    u16 wait;                   /* 0x0e */
    s32 done;                   /* 0x10: bit 0 */
} ClutFade;

extern u16 clut_fade_start(ClutFade *what);          /* returns its number */
extern u16 clut_fade_start_list(ClutFade *what);

#endif
