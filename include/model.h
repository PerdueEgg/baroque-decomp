#ifndef MODEL_H
#define MODEL_H

#include "types.h"
#include "actor.h"

/* The 3D models: the layout of Sega's Saturn library, kept in the PlayStation version. */

/* One face of a model. When it comes from the disc, cluts and page are only numbers. */
typedef struct {
    u16 flags;                  /* 0x00: 0x10 = mirrored, 0x20 = upside down, 0x2000 = its picture has been found */
    u16 mode;                   /* 0x02: bits 0-2 = how it is laid over what is behind */
    s32 clut;                   /* 0x04: bit 31 = half transparent */
    u16 page;                   /* 0x08 */
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
    u16 unused_12;
} TexturedFace;                 /* 0x14 bytes */
typedef struct { s16 normal[3]; u16 pad; u8 vert[4]; } FaceShape;
typedef struct { s16 x, y, z; } Vertex;
typedef struct TexturedModel {
    s32 radius;
    Vertex *verts;
    s32 vert_count;
    FaceShape *shapes;
    u16 face_count;             /* 0x10 */
    u16 unused_12;
    TexturedFace *faces;
    u32 **shades;               /* 0x18: four corner colors for each face */
} TexturedModel;
typedef struct {
    TexturedModel *model;
    s16 x, y, z;
    s16 turn_x, turn_y, turn_z;
} ModelPart;
typedef struct FloorModels { ModelPart *parts; u8 count; } FloorModels;

#endif
