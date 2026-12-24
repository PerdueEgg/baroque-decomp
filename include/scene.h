#ifndef SCENE_H
#define SCENE_H

#include "globals.h"
#include "model.h"

/* One model that is to be drawn this frame, or a frame of reference for others. */
typedef struct DrawJob {
    u16 is_frame;               /* 0x00 */
    s16 picture;                /* 0x02 */
    u16 mode;                   /* 0x04 */
    s16 cut;                    /* 0x06: how far its faces are cut up: 0, 1, 2; -1 = is not known yet */
    s32 page;                   /* 0x08 */
    TexturedModel *model;       /* 0x0c */
    s32 colors;                 /* 0x10 */
    struct DrawJob *parent;     /* 0x14 */
    Matrix m;                   /* 0x18 */
    s32 size_x, size_y, size_z; /* 0x38 */
} DrawJob;                      /* 0x44 bytes, 192 of them */

typedef struct DepthJob {
    void *primitive;            /* 0x00 */
    s16 depth, unused_06;           /* 0x04 */
    struct DepthJob *next;      /* 0x08 */
    struct DepthJob *same;      /* 0x0c: others that belong to it */
} DepthJob;

/* The primitives of one depth. */
typedef struct DepthNode {
    void *primitive;
    struct DepthNode *next;
    s16 depth;
} DepthNode;

void scene_order_next(void);
void scene_order_link(void);
void light_table_build(void);
void depth_order_clear(void);

DrawJob *part_draw(DrawJob *view, TexturedModel *model, Matrix *m, Vec3 *scale, s16 picture, u32 page, s32 colors, u16 mode);
s32 model_show(DrawJob *view, TexturedModel *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode);

#endif
