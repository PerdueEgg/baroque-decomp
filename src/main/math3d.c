#include "math3d.h"
#include "sdk/gte.h"

/* Vectors, matrices and fixed-point numbers. */

void matrix_scale(s16 x, s16 y, s16 z, Matrix *m) {
    m->m[0][0] = x;
    m->m[1][0] = 0;
    m->m[2][0] = 0;
    m->m[0][1] = 0;
    m->m[1][1] = y;
    m->m[2][1] = 0;
    m->m[0][2] = 0;
    m->m[1][2] = 0;
    m->m[2][2] = z;
    m->t[2] = 0;
    m->t[1] = 0;
    m->t[0] = 0;
}

void vector_rotate(VECTOR *in, Matrix *m, VECTOR *out) {
    ApplyMatrixLV(m, in, out);
}

/* A place from one coordinate system to another. The processor takes 16 bits, so the 10 lowest are lost on the way. */
void point_transform(VECTOR *in, Matrix *m, VECTOR *out) {
    SVec3 v;
    v.x = in->vx >> 10;
    v.y = in->vy >> 10;
    v.z = in->vz >> 10;
    gte_SetRotMatrix(m);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(out);
    out->vx = (out->vx << 10) + m->t[0];
    out->vy = (out->vy << 10) + m->t[1];
    out->vz = (out->vz << 10) + m->t[2];
}

/* The dot product, done by the GTE as one row of a matrix. */
s32 vector_dot(VECTOR *a, VECTOR *b) {
    Matrix m;
    VECTOR out;
    m.m[0][0] = a->vx;
    m.m[0][1] = a->vy;
    m.m[0][2] = a->vz;
    ApplyMatrixLV(&m, b, &out);
    return out.vx;
}

s32 vertex_dot_vector(s16 *a, VECTOR *b) {
    Matrix m;
    VECTOR out;
    m.m[0][0] = a[0];
    m.m[0][1] = a[1];
    m.m[0][2] = a[2];
    ApplyMatrixLV(&m, b, &out);
    return out.vx;
}

s32 vertex_dot(s16 *a, s16 *b) {
    return (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) >> 6;
}

/* The dot product of two short vectors that are kept as long ones. */
s32 vector_dot_short(VECTOR *a, VECTOR *b) {
    Matrix m;
    SVec3 v;
    VECTOR out;
    m.m[0][0] = a->vx;
    m.m[0][1] = a->vy;
    m.m[0][2] = a->vz;
    v.x = b->vx;
    v.y = b->vy;
    v.z = b->vz;
    gte_SetRotMatrix(&m);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    return out.vx;
}

s32 vertex_dot_vec3(s16 *a, Vec3 *b) {
    return (a[0] * b->x + a[1] * b->y + a[2] * b->z) >> 6;
}

void vertex_cross(s16 *a, VECTOR *b, VECTOR *out) {
    VECTOR v;
    v.vx = a[0];
    v.vy = a[1];
    v.vz = a[2];
    OuterProduct12(&v, b, out);
}

/* An estimate without a square root: about 7/8 of the longest side plus parts of the other two. */
s32 vector_length(VECTOR *v) {
    s32 a = abs(v->vx);
    s32 b = abs(v->vy);
    s32 c = abs(v->vz);
    s32 t;
    if (a < b) {
        t = a;
        a = b;
        b = t;
    }
    if (b < c) {
        t = b;
        b = c;
        c = t;
    }
    if (a < b) {
        t = a;
        a = b;
        b = t;
    }
    return (a >> 1) + (a >> 2) + (a >> 3) + (a >> 4) + (b >> 2) + (b >> 3) + (b >> 6) + (c >> 2) + (c >> 5) + (c >> 6);
}

s32 vector_distance(VECTOR *a, VECTOR *b) {
    VECTOR d;
    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    return vector_length(&d);
}

/* Makes a vector 1 (0x1000) long; returns how long it was. Long ones are made smaller first, or they would overflow. */
s32 vector_normalize(VECTOR *in, VECTOR *out) {
    VECTOR v;
    s32 x = abs(in->vx);
    s32 y = abs(in->vy);
    s32 z = abs(in->vz);
    s32 length = vector_length(in);
    if (x > 0x400000 || y > 0x400000 || z > 0x400000) {
        out->vx = fixed_div(in->vx, length);
        out->vy = fixed_div(in->vy, length);
        out->vz = fixed_div(in->vz, length);
    } else if (x > 0x100000 || y > 0x100000 || z > 0x100000) {
        v.vx = in->vx >> 10;
        v.vy = in->vy >> 10;
        v.vz = in->vz >> 10;
        VectorNormal(&v, out);
    } else if (x > 0x10000 || y > 0x10000 || z > 0x10000) {
        v.vx = in->vx >> 8;
        v.vy = in->vy >> 8;
        v.vz = in->vz >> 8;
        VectorNormal(&v, out);
    } else if (x > 0x1000 || y > 0x1000 || z > 0x1000) {
        v.vx = in->vx >> 4;
        v.vy = in->vy >> 4;
        v.vz = in->vz >> 4;
        VectorNormal(&v, out);
    } else {
        VectorNormal(in, out);
    }
    return length;
}

/* These two were assembly in the original as well. */
asm s32 fixed_mul(s32 a, s32 b) {
    .set noreorder
    mult a0, a1
    mfhi t4
    mflo t5
    srl t7, t5, 12
    sll t6, t4, 20
    or v0, t6, t7
    jr ra
    nop
}

/* 32-bit division that keeps 12 fraction bits, four at a time. */
asm u32 fixed_div_unsigned(u32 a, u32 b) {
    .set noreorder
    move t6, zero
    move t4, zero
    move t0, zero
    move v0, zero
    divu a0, a1
    mfhi t0
    mflo t4
    sll t0, t0, 4
    add v0, v0, t4
    sll v0, v0, 4
    divu t0, a1
    mflo t4
    mfhi t0
    sll t0, t0, 4
    add v0, v0, t4
    sll v0, v0, 4
    divu t0, a1
    mflo t4
    mfhi t0
    sll t0, t0, 4
    add v0, v0, t4
    sll v0, v0, 4
    divu t0, a1
    mflo t4
    add v0, v0, t4
    jr ra
    nop
}

s32 fixed_div(s32 a, s32 b) {
    if (a < 0 && b < 0) {
        return fixed_div_unsigned(-a, -b);
    }
    if (a < 0) {
        return -fixed_div_unsigned(-a, b);
    }
    if (b < 0) {
        return -fixed_div_unsigned(a, -b);
    }
    return fixed_div_unsigned(a, b);
}

/* The angle in catan's units: 1024 = 90 degrees. */
s32 fixed_atan(s32 y, s32 x) {
    if (x == 0) {
        return catan(0x7fffffff);
    }
    return catan(fixed_div(y, x));
}

s32 int_to_fixed(s32 value) {
    return value << 12;
}

s32 fixed_to_int(s32 value) {
    return value >> 12;
}

/* Turns by three angles (4096 = once round). */
void matrix_rotation(s16 x, s16 y, s16 z, Matrix *m) {
    s32 sx = rsin(x);
    s32 sy = rsin(y);
    s32 sz = rsin(z);
    s32 cx = rcos(x);
    s32 cy = rcos(y);
    s32 cz = rcos(z);
    s32 sxsy = (sx * sy) >> 12;
    s32 sxcy = (sx * cy) >> 12;
    m->m[0][0] = ((sxsy * sz) >> 12) + ((cy * cz) >> 12);
    m->m[1][0] = (cx * sz) >> 12;
    m->m[2][0] = ((sxcy * sz) >> 12) - ((sy * cz) >> 12);
    m->m[0][1] = ((sxsy * cz) >> 12) - ((cy * sz) >> 12);
    m->m[1][1] = (cx * cz) >> 12;
    m->m[2][1] = ((sxcy * cz) >> 12) + ((sy * sz) >> 12);
    m->m[0][2] = (cx * sy) >> 12;
    m->m[1][2] = -sx;
    m->m[2][2] = (cx * cy) >> 12;
    m->t[0] = 0;
    m->t[1] = 0;
    m->t[2] = 0;
}
