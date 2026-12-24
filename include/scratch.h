#ifndef SCRATCH_H
#define SCRATCH_H

#include "types.h"
#include "sdk/psx.h"

/* The fast memory in the processor (0x1f800000), as the 3D library uses it while it works on one model. */

typedef struct {
    POLY_GT4 *primitive;              /* bit 0 = its mode is to be set before it */
    s16 depth;                  /* 0x04: negative = the farthest first */
    s16 sort;                   /* 0x06 */
    s16 nearest;                /* 0x08 */
    u16 unused_0a;
} FaceEntry;

typedef union { u32 all; struct { u8 r, g, b, code; }; } Color;
typedef struct { s16 x, y, z, pad; Color color; } FaceVert;
#define GREY 0x808080

extern __declspec(data) s32 g_work_light_x;    /* where the light is, as the model sees it */
extern __declspec(data) s32 g_work_light_y;
extern __declspec(data) s32 g_work_light_z;
extern __declspec(data) u16 g_work_count;      /* faces so far */
extern __declspec(data) FaceEntry *g_work_next;
extern __declspec(data) s32 g_work_flags;      /* 0x1000 = half transparent */
extern __declspec(data) u16 g_work_sort;       /* goes by 0 = the nearest corner, 0x400 = the farthest, 0x600 = the face before, else = the middle */

#endif
