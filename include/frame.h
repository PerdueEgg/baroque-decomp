#ifndef FRAME_H
#define FRAME_H

#define ORDER_COUNT 17
typedef struct {
    DRAWENV draw;
    DISPENV display;            /* 0x5c */
    RECT area;                  /* 0x70 */
    u32 order[ORDER_COUNT];     /* 0x78: the ordering table */
    u32 used;                   /* 0xbc: primitives used, up to 1020 */
    POLY_GT4 primitives[1020];  /* 0xc0: room for the biggest kind each time */
} Frame;                        /* 0xcff0 bytes */

extern u16 g_frame_index;       /* 0x80068e3e */
extern Frame *g_frame;          /* 0x80068e40 */

#endif
