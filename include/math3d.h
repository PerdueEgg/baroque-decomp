#ifndef MATH3D_H
#define MATH3D_H

#include "main.h"

/* Numbers are 20.12 fixed point (4096 = 1.0) unless noted. */

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Matrix;

/* Sony's libgte */
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
extern VECTOR *ApplyMatrixLV(Matrix *m, VECTOR *in, VECTOR *out);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *out);
extern s32 catan(s32 value);

#ifndef MATRIX_SCALE_WORDS
extern void matrix_scale(s16 x, s16 y, s16 z, Matrix *m);
#else
extern void matrix_scale(s32 x, s32 y, s32 z, Matrix *m); /* the 3D library sees it this way */
#endif
extern void vector_rotate(VECTOR *in, Matrix *m, VECTOR *out);
extern s32 vector_dot(VECTOR *a, VECTOR *b);
extern s32 vertex_dot_vector(s16 *a, VECTOR *b);
extern s32 vertex_dot(s16 *a, s16 *b);
extern s32 vertex_dot_vec3(s16 *a, Vec3 *b);
extern void vertex_cross(s16 *a, VECTOR *b, VECTOR *out);
extern s32 vector_length(VECTOR *v);
extern s32 vector_distance(VECTOR *a, VECTOR *b);
extern s32 fixed_mul(s32 a, s32 b);
extern u32 fixed_div_unsigned(u32 a, u32 b);
extern s32 fixed_div(s32 a, s32 b);
extern s32 fixed_atan(s32 y, s32 x);
extern s32 int_to_fixed(s32 value);

#endif
