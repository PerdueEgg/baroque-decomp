#define MATRIX_SCALE_WORDS
#include "scene.h"
#include "scratch.h"
#include "frame.h"
#include "sdk/gte.h"

/* The faces of models: cutting up big ones, and what has to be done with one that is finished. */

extern s32 g_order_index, g_depth_job_count;
extern __declspec(data) u32 *g_scene_orders[2];
extern __declspec(data) s32 g_light_table[256];
extern void quad_split(POLY_GT4 *from, POLY_GT4 *a, POLY_GT4 *b, POLY_GT4 *c, POLY_GT4 *d);
extern void depth_node_add(DepthNode **place, void *primitive, s32 depth);
extern __declspec(data) DepthNode *g_depth_order[0x401];
extern DepthJob *g_depth_first;
extern void SetPolyGT4(POLY_GT4 *p);
extern __declspec(data) ImagePlace g_image_places[];
extern __declspec(data) Matrix g_light_colors;          /* 0x800f4b18 */
extern __declspec(data) FaceEntry g_face_list[];        /* 0x8010018c */
extern s32 primitives_left(void);
extern void CompMatrixLV(Matrix *a, Matrix *b, Matrix *out);
extern void SetLineF3(void *p);
extern void depth_job_add(s32 depth, void *primitive, s32 nearest);
extern void depth_job_append(s32 depth, void *primitive, s32 nearest);
extern POLY_GT4 *primitives_take(s32 count);
extern void quad_add_16(POLY_GT4 *from, POLY_GT4 *p, u32 *order);
extern void quad_add_4(POLY_GT4 *from, POLY_GT4 *p, u32 *order);
extern s32 face_finish_picture(s32 cut, POLY_GT4 *p, FaceVert *a, FaceVert *b, FaceVert *c, FaceVert *last);

/* What two and four corners have between them. */
#define MIDDLE(a, b) ((s32)(a) + (s32)(b) >> 1)

#define BYTE_OF(word, n) (((u8 *)&word)[n])

/* The least and the most of four. */
#define BOUNDS(a, b, c, d, least, most, next1, next2) \
    { \
        s32 next_; \
        if ((most = a) > b) { \
            least = b; \
        } else { \
            least = most; \
            most = b; \
        } \
        if (most < (next_ = next1 = c)) { \
            most = next1; \
        } else if (next_ < least) { \
            least = next1; \
        } \
        if (most < (next_ = next2 = d)) { \
            most = next2; \
        } else if (next_ < least) { \
            least = next2; \
        } \
    }

#define SET_VERT(v, n) \
    v.x = verts[n].x; \
    v.y = verts[n].y; \
    v.z = verts[n].z

/* Hangs a primitive in at its depth. */
#define HANG_IN(place, p) \
    { \
        setaddr(p, getaddr(place)); \
        setaddr(place, p); \
    }

void picture_split(POLY_GT4 *from, POLY_GT4 *a, POLY_GT4 *b, POLY_GT4 *c, POLY_GT4 *d);
s32 face_finish_shaded(s32 turn, POLY_G4 *p, FaceVert *a, FaceVert *b, FaceVert *c, FaceVert *last);
s32 face_finish_flat(s32 turn, POLY_F4 *p, FaceVert *a, FaceVert *b, FaceVert *c, SVec3 *last);
s32 color_add_b(u32 a, u32 b);
s32 color_add_g(u32 a, u32 b);
s32 color_add_r(u32 a, u32 b);
void job_run(DrawJob *job, Matrix *m);

/* Cuts a face into sixteen; they need room for 16. */
void quad_add_16(POLY_GT4 *from, POLY_GT4 *p, u32 *order) {
    quad_split(from, &p[0], &p[4], &p[8], &p[12]);
    quad_split(&p[0], &p[0], &p[1], &p[2], &p[3]);
    quad_split(&p[4], &p[4], &p[5], &p[6], &p[7]);
    quad_split(&p[8], &p[8], &p[9], &p[10], &p[11]);
    quad_split(&p[12], &p[12], &p[13], &p[14], &p[15]);
    AddPrim(order, &p[0]);
    AddPrim(order, &p[1]);
    AddPrim(order, &p[2]);
    AddPrim(order, &p[3]);
    AddPrim(order, &p[4]);
    AddPrim(order, &p[5]);
    AddPrim(order, &p[6]);
    AddPrim(order, &p[7]);
    AddPrim(order, &p[8]);
    AddPrim(order, &p[9]);
    AddPrim(order, &p[10]);
    AddPrim(order, &p[11]);
    AddPrim(order, &p[12]);
    AddPrim(order, &p[13]);
    AddPrim(order, &p[14]);
    AddPrim(order, &p[15]);
}

/* Cuts a face into four. */
void quad_add_4(POLY_GT4 *from, POLY_GT4 *p, u32 *order) {
    quad_split(from, &p[0], &p[1], &p[2], &p[3]);
    AddPrim(order, &p[0]);
    AddPrim(order, &p[1]);
    AddPrim(order, &p[2]);
    AddPrim(order, &p[3]);
}

/* Cuts a face into four: a b
 *                        c d */
void quad_split(POLY_GT4 *from, POLY_GT4 *a, POLY_GT4 *b, POLY_GT4 *c, POLY_GT4 *d) {
    POLY_GT4 p = *from;
    s32 x, y, u, v, r, g, bl;
    SetPolyGT4(a);
    a->tpage = p.tpage;
    a->code = p.code;
    a->clut = p.clut;
    SetPolyGT4(b);
    b->tpage = p.tpage;
    b->code = p.code;
    b->clut = p.clut;
    SetPolyGT4(c);
    c->tpage = p.tpage;
    c->code = p.code;
    c->clut = p.clut;
    SetPolyGT4(d);
    d->tpage = p.tpage;
    d->code = p.code;
    d->clut = p.clut;
    a->x0 = p.x0;
    a->y0 = p.y0;
    a->u0 = p.u0;
    a->v0 = p.v0;
    a->r0 = p.r0;
    a->g0 = p.g0;
    a->b0 = p.b0;
    b->x1 = p.x1;
    b->y1 = p.y1;
    b->u1 = p.u1;
    b->v1 = p.v1;
    b->r1 = p.r1;
    b->g1 = p.g1;
    b->b1 = p.b1;
    c->x2 = p.x2;
    c->y2 = p.y2;
    c->u2 = p.u2;
    c->v2 = p.v2;
    c->r2 = p.r2;
    c->g2 = p.g2;
    c->b2 = p.b2;
    d->x3 = p.x3;
    d->y3 = p.y3;
    d->u3 = p.u3;
    d->v3 = p.v3;
    d->r3 = p.r3;
    d->g3 = p.g3;
    d->b3 = p.b3;
    a->x1 = b->x0 = (p.x0 + p.x1) >> 1;
    a->y1 = b->y0 = (p.y0 + p.y1) >> 1;
    a->u1 = b->u0 = (p.u0 + p.u1) >> 1;
    a->v1 = b->v0 = (p.v0 + p.v1) >> 1;
    a->r1 = b->r0 = (p.r0 + p.r1) >> 1;
    a->g1 = b->g0 = (p.g0 + p.g1) >> 1;
    a->b1 = b->b0 = (p.b0 + p.b1) >> 1;
    a->x2 = c->x0 = (p.x0 + p.x2) >> 1;
    a->y2 = c->y0 = (p.y0 + p.y2) >> 1;
    a->u2 = c->u0 = (p.u0 + p.u2) >> 1;
    a->v2 = c->v0 = (p.v0 + p.v2) >> 1;
    a->r2 = c->r0 = (p.r0 + p.r2) >> 1;
    a->g2 = c->g0 = (p.g0 + p.g2) >> 1;
    a->b2 = c->b0 = (p.b0 + p.b2) >> 1;
    c->x1 = b->x2 = a->x3 = d->x0 = (p.x0 + p.x1 + p.x2 + p.x3) >> 2;
    c->y1 = b->y2 = a->y3 = d->y0 = (p.y0 + p.y1 + p.y2 + p.y3) >> 2;
    c->u1 = b->u2 = a->u3 = d->u0 = (p.u0 + p.u1 + p.u2 + p.u3) >> 2;
    c->v1 = b->v2 = a->v3 = d->v0 = (p.v0 + p.v1 + p.v2 + p.v3) >> 2;
    c->r1 = b->r2 = a->r3 = d->r0 = (p.r0 + p.r1 + p.r2 + p.r3) >> 2;
    c->g1 = b->g2 = a->g3 = d->g0 = (p.g0 + p.g1 + p.g2 + p.g3) >> 2;
    c->b1 = b->b2 = a->b3 = d->b0 = (p.b0 + p.b1 + p.b2 + p.b3) >> 2;
    b->x3 = d->x1 = (p.x1 + p.x3) >> 1;
    b->y3 = d->y1 = (p.y1 + p.y3) >> 1;
    b->u3 = d->u1 = (p.u1 + p.u3) >> 1;
    b->v3 = d->v1 = (p.v1 + p.v3) >> 1;
    b->r3 = d->r1 = (p.r1 + p.r3) >> 1;
    b->g3 = d->g1 = (p.g1 + p.g3) >> 1;
    b->b3 = d->b1 = (p.b1 + p.b3) >> 1;
    c->x3 = d->x2 = (p.x2 + p.x3) >> 1;
    c->y3 = d->y2 = (p.y2 + p.y3) >> 1;
    c->u3 = d->u2 = (p.u2 + p.u3) >> 1;
    c->v3 = d->v2 = (p.v2 + p.v3) >> 1;
    c->r3 = d->r2 = (p.r2 + p.r3) >> 1;
    c->g3 = d->g2 = (p.g2 + p.g3) >> 1;
    c->b3 = d->b2 = (p.b2 + p.b3) >> 1;
}

/* Two colors put together: the first one's middle gray changes nothing. */
s32 color_add_r(u32 a, u32 b) {
    s32 sum = BYTE_OF(b, 0) + (BYTE_OF(a, 0) - 0x80);
    if (sum > 255) {
        sum = 255;
    }
    if (sum < 0) {
        sum = 0;
    }
    return sum;
}

s32 color_add_g(u32 a, u32 b) {
    s32 sum = BYTE_OF(b, 1) + (BYTE_OF(a, 1) - 0x80);
    if (sum > 255) {
        sum = 255;
    }
    if (sum < 0) {
        sum = 0;
    }
    return sum;
}

s32 color_add_b(u32 a, u32 b) {
    s32 sum = BYTE_OF(b, 2) + (BYTE_OF(a, 2) - 0x80);
    if (sum > 255) {
        sum = 255;
    }
    if (sum < 0) {
        sum = 0;
    }
    return sum;
}

/* m = the place of a part in its model, or 0. */
void job_run(DrawJob *job, Matrix *m) {
    s32 count;
    u32 color;
    FaceVert v[4];
    s32 least;
    Matrix all;
    s32 unused, unused2;
    s16 next_a, next_b, next_c, next_d;
    Vertex *verts;
    FaceShape *shape;
    TexturedFace *face;
    Color **shades;
    ImagePlace *place;
    u32 *order;
    POLY_GT4 *p;
    s32 most;
    s32 mode;
    u16 joined;
    (void)&unused;
    (void)&next_a;
    (void)&next_b;
    (void)&next_c;
    (void)&next_d;
    (void)&unused2;
    g_work_next = g_face_list;
    g_work_count = 0;
    g_light_colors.m[0][0] = g_work_light_x;
    unused = 0;
    unused2 = 0;
    g_light_colors.m[1][0] = g_work_light_y;
    g_light_colors.m[2][0] = g_work_light_z;
    gte_SetColorMatrix(&g_light_colors);
    if (primitives_left() == 0) {
        return;
    }
    if (job->model == 0) {
        return;
    }
    verts = job->model->verts;
    shape = job->model->shapes;
    face = job->model->faces;
    if (job->colors) {
        shades = (Color **)job->colors;
    } else {
        shades = (Color **)job->model->shades;
    }
    matrix_scale(job->size_x, job->size_y, job->size_z, &all);
    CompMatrixLV(&job->m, &all, &all);
    all.t[0] >>= 6;
    all.t[1] >>= 6;
    all.t[2] >>= 6;
    if (m) {
        CompMatrixLV(&all, m, &all);
    }
    gte_SetRotMatrix(&all);
    gte_SetTransMatrix(&all);
    for (count = job->model->face_count; count; count--) {
        if (g_frame->used >= 1020) {
            break;
        }
        p = &g_frame->primitives[g_frame->used];
        SET_VERT(v[3], shape->vert[2]);
        gte_ldv0(&v[3]);
        gte_rtps();
        SET_VERT(v[0], shape->vert[0]);
        gte_stsxy(&p->x3);
        SET_VERT(v[1], shape->vert[1]);
        SET_VERT(v[2], shape->vert[3]);
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        g_work_flags = face->flags;
        g_work_sort = g_work_flags & 0x600;
        if ((g_work_flags & 0x1040) == 0x1040 || (g_work_flags & 0x1040) == 0) {
            gte_nclip();
            color = face->clut + job->page;
            gte_stopz(&least);
            if (least < 0) {
                goto next;
            }
        } else {
            color = face->clut + job->page;
        }
        gte_stsxy3_gt4(p);
        BOUNDS(p->x0, p->x1, p->x2, p->x3, least, most, next_a, next_b);
        if (most < 0 || least > 384) {
            goto next;
        }
        BOUNDS(p->y0, p->y1, p->y2, p->y3, least, most, next_c, next_d);
        if (most < 0 || least > 240) {
            goto next;
        }
        g_frame->used++;
        mode = (face->mode & ~0x38) | job->mode;
        switch (g_work_flags & 15) {
        case 0:
        case 2:
            /* with a picture */
            setlen(p, 12);
            p->code = 0x3c;
            if (shades && *shades && (face->mode & 7)) {
                v[0].color.all = (*shades)[0].all;
                v[1].color.all = (*shades)[1].all;
                v[2].color.all = (*shades)[3].all;
                v[3].color.all = (*shades)[2].all;
            } else {
                v[0].color.all = v[1].color.all = v[2].color.all = v[3].color.all = 0x3c000000 | GREY;
            }
            if (g_work_flags & 0x2000) {
                p->clut = face->clut;
                p->tpage = face->page;
                if (face->clut & 0x80000000) {
                    p->code |= 2;
                } else {
                    p->code = p->code & ~2;
                }
                *(u16 *)&p->u0 = *(u16 *)&face->u0;
                *(u16 *)&p->u1 = *(u16 *)&face->u1;
                *(u16 *)&p->u2 = *(u16 *)&face->u2;
                *(u16 *)&p->u3 = *(u16 *)&face->u3;
            } else {
                place = &g_image_places[face->page + job->picture];
                mode |= place->mode;
                if (color & 0x80000000) {
                    if (face->page != face->clut) {
                        color &= 0x7fffffff;
                    } else {
                        color = place->number + (job->page & 0x7fffffff);
                    }
                }
                if (job->picture && job->page == 0) {
                    color = 0;
                }
                if ((mode & 0x38) == 8) {
                    p->clut = GetClut((color & 0x1f) * 16, (color >> 5) + 240);
                } else {
                    p->clut = GetClut((color & 0xf) * 16 + 512, (color >> 4) + 240);
                }
                if ((mode & 7) == 3 || (mode & 7) == 7) {
                    p->tpage = GetTPage(0, 1, place->x, place->y);
                    SetSemiTrans(p, 1);
                } else if ((mode & 7) == 1 || (mode & 7) == 6) {
                    p->clut = GetClut(512, 240);
                    p->tpage = GetTPage(0, 0, place->x, place->y);
                    SetSemiTrans(p, 1);
                } else if (mode & 0x100) {
                    p->tpage = GetTPage(0, 0, place->x, place->y);
                    SetSemiTrans(p, 1);
                } else {
                    p->tpage = GetTPage(0, 0, place->x, place->y);
                    SetSemiTrans(p, 0);
                }
                p->u0 = place->u;
                p->v0 = place->v;
                p->u1 = place->u + place->width - 1;
                p->v1 = place->v;
                p->u2 = place->u;
                p->v2 = place->v + place->height - 1;
                p->u3 = place->u + place->width - 1;
                p->v3 = place->v + place->height - 1;
                if (g_work_flags & 0x10) {
                    most = p->u0;
                    p->u0 = p->u1;
                    p->u1 = most;
                    most = p->u2;
                    p->u2 = p->u3;
                    p->u3 = most;
                }
                if (g_work_flags & 0x20) {
                    most = p->v0;
                    p->v0 = p->v2;
                    p->v2 = most;
                    most = p->v1;
                    p->v1 = p->v3;
                    p->v3 = most;
                }
            }
            v[0].color.code = p->code;
            face_finish_picture(job->cut, p, &v[0], &v[1], &v[2], &v[3]);
            break;
        case 4:
            if (!(mode & 4)) {
                /* one color */
                setlen(p, 5);
                p->code = 0x28;
                if ((mode & 7) == 3 || (mode & 7) == 7 || (mode & 0x100)) {
                    p->code |= 2;
                }
                v[0].color.r = BYTE_OF(color, 0);
                v[0].color.g = BYTE_OF(color, 1);
                v[0].color.b = BYTE_OF(color, 2);
                v[0].color.code = p->code;
                face_finish_flat(-1, (POLY_F4 *)p, &v[0], &v[1], &v[2], (SVec3 *)&v[3]);
            } else {
                /* a color at each corner */
                setlen(p, 8);
                p->code = 0x38;
                if ((mode & 7) == 3 || (mode & 7) == 7 || (mode & 0x100)) {
                    p->code |= 2;
                }
                if (shades) {
                    most = (*shades)[0].all;
                    v[0].color.r = color_add_r(most, color);
                    v[0].color.g = color_add_g(most, color);
                    v[0].color.b = color_add_b(most, color);
                    most = (*shades)[1].all;
                    v[1].color.r = color_add_r(most, color);
                    v[1].color.g = color_add_g(most, color);
                    v[1].color.b = color_add_b(most, color);
                    most = (*shades)[3].all;
                    v[2].color.r = color_add_r(most, color);
                    v[2].color.g = color_add_g(most, color);
                    v[2].color.b = color_add_b(most, color);
                    most = (*shades)[2].all;
                    v[3].color.r = color_add_r(most, color);
                    v[3].color.g = color_add_g(most, color);
                    v[3].color.b = color_add_b(most, color);
                } else {
                    v[0].color.all = v[1].color.all = v[2].color.all = v[3].color.all = GREY;
                }
                v[0].color.code = p->code;
                face_finish_shaded(-1, (POLY_G4 *)p, &v[0], &v[1], &v[2], &v[3]);
            }
            break;
        case 5:
            SetLineF3(p);                       /* two lines over three corners; as long as a POLY_F4 */
            v[0].color.code = p->code;
            v[0].color.r = BYTE_OF(color, 0);
            v[0].color.g = BYTE_OF(color, 1);
            v[0].color.b = BYTE_OF(color, 2);
            gte_ldv3(&v[0], &v[1], &v[3]);
            gte_rtpt();
            v[0].color.code = p->code;
            face_finish_flat(-1, (POLY_F4 *)p, &v[0], &v[1], &v[3], (SVec3 *)&v[2]);
            break;
        }
next:
        shape++;
        face++;
        if (shades) {
            shades++;
        }
    }
    /* The faces that have to be sorted, the last one first. */
    count = 0;
    g_work_next = &g_face_list[g_work_count];
    order = g_scene_orders[g_order_index];
    joined = 0;
    for (; count < g_work_count; count++) {
        g_work_next--;
        if ((u32)(p = g_work_next->primitive) & 1) {
            least = (u32)p & ~1;
            g_work_next->primitive = *(POLY_GT4 **)&least;
            if (g_depth_job_count < 255) {
                if (joined) {
                    depth_job_append(g_work_next->depth, g_work_next->primitive, g_work_next->nearest);
                } else {
                    depth_job_add(g_work_next->depth, g_work_next->primitive, g_work_next->nearest);
                    if (g_work_next->sort == 0x600) {
                        joined = 1;
                    }
                }
            } else if (g_work_next->depth < 0) {
                HANG_IN(order - g_work_next->depth, g_work_next->primitive);
            } else {
                HANG_IN(order + g_work_next->depth, g_work_next->primitive);
            }
        } else if (g_work_next->depth < 0) {
            setaddr(p, getaddr(order - g_work_next->depth));
            setaddr(order - g_work_next->depth, g_work_next->primitive);
        } else if ((p->x0 < 0 && p->x3 >= 384) || (p->y0 < 0 && p->y3 >= 240) || (p->x1 < 0 && p->x2 >= 384) || (p->y1 < 0 && p->y2 >= 240)
            || (p->x2 < 0 && p->x1 >= 384) || (p->y2 < 0 && p->y1 >= 240) || (p->x3 < 0 && p->x0 >= 384) || (p->y3 < 0 && p->y0 >= 240)) {
            /* too big for the PlayStation in one piece */
            if ((p = primitives_take(16))) {
                quad_add_16(g_work_next->primitive, p, &order[g_work_next->depth]);
            } else {
                if ((p = primitives_take(4))) {
                    quad_add_4(g_work_next->primitive, p, &order[g_work_next->depth]);
                } else {
                    HANG_IN(order + g_work_next->depth, g_work_next->primitive);
                }
            }
        } else {
            HANG_IN(order + g_work_next->depth, p);
        }
    }
}

/* What lies between two corners. */
#define MID(out, from, to) \
    (out).x = MIDDLE((from)->x, (to)->x); \
    (out).y = MIDDLE((from)->y, (to)->y); \
    (out).z = MIDDLE((from)->z, (to)->z); \
    (out).color.r = MIDDLE((from)->color.r, (to)->color.r); \
    (out).color.g = MIDDLE((from)->color.g, (to)->color.g); \
    (out).color.b = MIDDLE((from)->color.b, (to)->color.b)

/* A face with a picture whose first three corners are in the processor: like the two above. cut = how often it is still to be
 * cut into four first (pictures bend on big faces); 0 = not any more, less = it goes on the list, not into the scene. */
s32 face_finish_picture(s32 cut, POLY_GT4 *p, FaceVert *a, FaceVert *b, FaceVert *c, FaceVert *last) {
    s32 flag;
    s32 depth[4];
    FaceVert mid[4];
    FaceVert *mid1, *mid2;
    POLY_GT4 *more1;
    FaceVert *mid3;
    POLY_GT4 *more2;
    s32 nearest, farthest, place;
    u32 *order;
    POLY_GT4 *more;
    s16 x, y, z;
    u8 r, g, bl;
    (void)&mid1;
    (void)&mid2;
    (void)&more1;
    (void)&mid3;
    (void)&more2;
    if (cut <= 0) {
        order = g_scene_orders[g_order_index];
        gte_stflg(&flag);
        if (flag < 0) {
            return 0;
        }
        gte_stsxy3_gt4(p);
        gte_stsz3c(depth);
        gte_ldv0(last);
        gte_rtps();
        depth[0] >>= 6;
        gte_stflg(&flag);
        if (flag < 0) {
            return 0;
        }
        gte_stsxy(&p->x3);
        gte_stsz(&depth[3]);
        gte_stmac2(&flag);
        gte_lddp(g_light_table[depth[0] >> 2]);
        gte_ldlvl(&g_work_light_x);
        gte_ldrgb(&a->color);
        gte_dpcl();
        farthest = depth[0];
        nearest = farthest;
        depth[1] >>= 6;
        gte_lddp(g_light_table[depth[1] >> 2]);
        gte_ldlvl(&g_work_light_x);
        gte_ldrgb(&b->color);
        gte_dpcl();
        if (farthest < depth[1]) {
            farthest = depth[1];
        }
        if (nearest > depth[1]) {
            nearest = depth[1];
        }
        depth[2] >>= 6;
        gte_lddp(g_light_table[depth[2] >> 2]);
        gte_ldlvl(&g_work_light_x);
        gte_ldrgb(&c->color);
        gte_dpcl();
        if (farthest < depth[2]) {
            farthest = depth[2];
        }
        if (nearest > depth[2]) {
            nearest = depth[2];
        }
        depth[3] >>= 6;
        gte_strgb3_gt4(p);
        gte_lddp(g_light_table[depth[3] >> 2]);
        gte_ldlvl(&g_work_light_x);
        gte_ldrgb(&last->color);
        gte_dpcl();
        if (farthest < depth[3]) {
            farthest = depth[3];
        }
        if (nearest > depth[3]) {
            nearest = depth[3];
        }
        if (g_work_sort == 0) {
            place = nearest;
        } else if (g_work_sort == 0x400) {
            place = farthest;
        } else {
            place = (depth[0] + depth[1] + depth[2] + depth[3]) >> 2;
        }
        gte_strgb(&p->r3);
        if (!(g_work_flags & 0x1000)) {
            depth_node_add(&g_depth_order[place], p, farthest);
            if (cut < 0) {
                g_work_next->primitive = p;
            } else {
                setaddr(p, getaddr(&order[place]));
                setaddr(&order[place], p);
                return 1;
            }
        } else {
            g_work_next->primitive = (POLY_GT4 *)((u32)p | 1);
        }
        g_work_next->sort = g_work_sort;
        g_work_next->nearest = nearest;
        if (g_work_sort == 0x600 && g_work_count) {
            g_work_next->depth = g_work_next[-1].depth;
        } else if (g_work_flags & 0x1000) {
            g_work_next->depth = nearest;
        } else {
            g_work_next->depth = place;
        }
        g_work_next++;
        g_work_count++;
        return 1;
    }
    mid[0].color = mid[1].color = mid[2].color = a->color;
    cut--;
    if (g_frame->used < 1017) {
        flag = 0;
        more = &g_frame->primitives[g_frame->used];
        g_frame->used += 3;
        picture_split(p, p, more, more1 = &more[1], more2 = &more[2]);
        /*  a  0  b
         *  1  2  3
         *  c  .  last */
        MID(mid[0], a, b);
        MID(mid[1], a, c);
        gte_ldv3(a, &mid[0], mid1 = &mid[1]);
        gte_rtpt();
        x = MIDDLE(a->x, last->x);
        y = MIDDLE(a->y, last->y);
        z = MIDDLE(a->z, last->z);
        r = MIDDLE(a->color.r, last->color.r);
        g = MIDDLE(a->color.g, last->color.g);
        bl = MIDDLE(a->color.b, last->color.b);
        MID(mid[3], b, c);
        mid[2].x = MIDDLE(x, mid[3].x);
        mid[2].y = MIDDLE(y, mid[3].y);
        mid[2].z = MIDDLE(z, mid[3].z);
        mid[2].color.r = MIDDLE(r, mid[3].color.r);
        mid[2].color.g = MIDDLE(g, mid[3].color.g);
        mid[2].color.b = MIDDLE(bl, mid[3].color.b);
        gte_stflg(&flag);
        if (flag >= 0) {
            face_finish_picture(cut, p, a, &mid[0], mid1, &mid[2]);
        }
        gte_ldv3(&mid[0], b, mid2 = &mid[2]);
        gte_rtpt();
        MID(mid[3], b, last);
        gte_stflg(&flag);
        if (flag >= 0) {
            face_finish_picture(cut, &more[0], &mid[0], b, mid2, &mid[3]);
        }
        gte_ldv3(mid1, mid2, c);
        gte_rtpt();
        MID(mid[0], c, last);
        gte_stflg(&flag);
        if (flag >= 0) {
            face_finish_picture(cut, more1, mid1, mid2, c, &mid[0]);
        }
        gte_ldv3(mid2, mid3 = &mid[3], &mid[0]);
        gte_rtpt();
        gte_stflg(&flag);
        if (flag >= 0) {
            face_finish_picture(cut, more2, mid2, mid3, &mid[0], last);
        }
        return 1;
    }
    return face_finish_picture(0, p, a, b, c, last);
}

/* A face of one color whose first three corners are in the processor: takes the points and the depths, and puts it on the
 * list. turn = what the processor says about the way it faces; it is seen from both sides. 0 = it is not on the screen. */
s32 face_finish_flat(s32 turn, POLY_F4 *p, FaceVert *a, FaceVert *b, FaceVert *c, SVec3 *last) {
    s32 flag;
    s32 depth[4];
    s32 farthest, nearest;
    if (turn < 0) {
        gte_stflg(&flag);
        if (flag < 0) {
            return 0;
        }
        gte_stsxy3_f4(p);
        gte_stsz3c(depth);
        gte_ldv0(last);
        gte_rtps();
        depth[0] >>= 6;
        gte_stflg(&flag);
        if (flag < 0) {
            return 0;
        }
        gte_stsxy(&p->x3);
        gte_stsz(&depth[3]);
        farthest = depth[0];
        nearest = farthest;
        depth[1] >>= 6;
        if (farthest < depth[1]) {
            farthest = depth[1];
        }
        if (nearest > depth[1]) {
            nearest = depth[1];
        }
        depth[2] >>= 6;
        if (farthest < depth[2]) {
            farthest = depth[2];
        }
        if (nearest > depth[2]) {
            nearest = depth[2];
        }
        depth[3] >>= 6;
        if (farthest < depth[3]) {
            farthest = depth[3];
        }
        if (nearest > depth[3]) {
            nearest = depth[3];
        }
        if (g_work_sort == 0) {
            farthest = nearest;
        } else if (g_work_sort == 0x400) {
            farthest = farthest;
        } else {
            farthest = (depth[0] + depth[1] + depth[2] + depth[3]) >> 2;
        }
        p->r0 = a->color.r;
        p->g0 = a->color.g;
        p->b0 = a->color.b;
        if (!(g_work_flags & 0x1000)) {
            g_work_next->primitive = (POLY_GT4 *)p;
        } else {
            g_work_next->primitive = (POLY_GT4 *)((u32)p | 1);
        }
        g_work_next->sort = g_work_sort;
        g_work_next->nearest = nearest;
        if (g_work_sort == 0x600 && g_work_count) {
            if (g_work_next[-1].depth > 0) {
                g_work_next->depth = -g_work_next[-1].depth;
            } else {
                g_work_next->depth = g_work_next[-1].depth;
            }
        } else {
            g_work_next->depth = -farthest;
        }
        g_work_next++;
        g_work_count++;
        return 1;
    }
    return face_finish_flat(-1, p, a, b, c, last);
}

/* The same for a face with a color at each corner, that gets darker with the distance. */
s32 face_finish_shaded(s32 turn, POLY_G4 *p, FaceVert *a, FaceVert *b, FaceVert *c, FaceVert *last) {
    s32 flag;
    s32 depth[4];
    s32 nearest;
    s32 farthest;
    s32 place;
    u32 *order;
    if (turn < 0) {
        order = g_scene_orders[g_order_index];
        gte_stflg(&flag);
        if (flag < 0) {
            return 0;
        }
        gte_stsxy3_g4(p);
        gte_stsz3c(depth);
        gte_ldv0(last);
        gte_rtps();
        depth[0] >>= 6;
        gte_stflg(&flag);
        if (flag < 0) {
            return 0;
        }
        gte_stsxy(&p->x3);
        gte_stsz(&depth[3]);
        gte_lddp(g_light_table[depth[0] >> 2]);
        gte_ldlvl(&g_work_light_x);
        gte_ldrgb(&a->color);
        gte_dpcl();
        farthest = depth[0];
        nearest = farthest;
        depth[1] >>= 6;
        gte_lddp(g_light_table[depth[1] >> 2]);
        gte_ldlvl(&g_work_light_x);
        gte_ldrgb(&b->color);
        gte_dpcl();
        if (farthest < depth[1]) {
            farthest = depth[1];
        }
        if (nearest > depth[1]) {
            nearest = depth[1];
        }
        depth[2] >>= 6;
        gte_lddp(g_light_table[depth[2] >> 2]);
        gte_ldlvl(&g_work_light_x);
        gte_ldrgb(&c->color);
        gte_dpcl();
        if (farthest < depth[2]) {
            farthest = depth[2];
        }
        if (nearest > depth[2]) {
            nearest = depth[2];
        }
        depth[3] >>= 6;
        gte_strgb3_g4(p);
        gte_lddp(g_light_table[depth[3] >> 2]);
        gte_ldlvl(&g_work_light_x);
        gte_ldrgb(&last->color);
        gte_dpcl();
        if (farthest < depth[3]) {
            farthest = depth[3];
        }
        if (nearest > depth[3]) {
            nearest = depth[3];
        }
        if (g_work_sort == 0) {
            place = nearest;
        } else if (g_work_sort == 0x400) {
            place = farthest;
        } else {
            place = (depth[0] + depth[1] + depth[2] + depth[3]) >> 2;
        }
        gte_strgb(&p->r3);
        if (!(g_work_flags & 0x1000)) {
            setaddr(p, getaddr(&order[place]));
            setaddr(&order[place], p);
            return 1;
        }
        g_work_next->primitive = (POLY_GT4 *)((u32)p | 1);
        g_work_next->sort = g_work_sort;
        g_work_next->nearest = nearest;
        if (g_work_sort == 0x600 && g_work_count) {
            if (g_work_next[-1].depth > 0) {
                g_work_next->depth = -g_work_next[-1].depth;
            } else {
                g_work_next->depth = g_work_next[-1].depth;
            }
        } else {
            g_work_next->depth = -place;
        }
        g_work_next++;
        g_work_count++;
        return 1;
    }
    return face_finish_shaded(-1, p, a, b, c, last);
}

/* The pictures of four faces that one has been cut into: a goes on being the first one. */
typedef union { u16 both; struct { u8 u, v; } one; } Corner;
void picture_split(POLY_GT4 *from, POLY_GT4 *a, POLY_GT4 *b, POLY_GT4 *c, POLY_GT4 *d) {
    SVec3 unused;
    struct { SVec3 at; Corner uv; u16 pad; } at[4];
    (void)&unused;
    (void)&at;
    at[0].uv.both = *(u16 *)&from->u0;
    at[1].uv.both = *(u16 *)&from->u1;
    at[2].uv.both = *(u16 *)&from->u2;
    at[3].uv.both = *(u16 *)&from->u3;
    setlen(b, 12);
    b->code = 0x3c;
    setlen(c, 12);
    c->code = 0x3c;
    setlen(d, 12);
    d->code = 0x3c;
    d->tpage = c->tpage = b->tpage = a->tpage;
    d->code = c->code = b->code = a->code;
    d->clut = c->clut = b->clut = a->clut;
    a->u0 = at[0].uv.one.u;
    a->v0 = at[0].uv.one.v;
    b->u1 = at[1].uv.one.u;
    b->v1 = at[1].uv.one.v;
    c->u2 = at[2].uv.one.u;
    c->v2 = at[2].uv.one.v;
    d->u3 = at[3].uv.one.u;
    d->v3 = at[3].uv.one.v;
    a->u1 = b->u0 = (at[0].uv.one.u + at[1].uv.one.u) >> 1;
    a->v1 = b->v0 = (at[0].uv.one.v + at[1].uv.one.v) >> 1;
    a->u2 = c->u0 = (at[0].uv.one.u + at[2].uv.one.u) >> 1;
    a->v2 = c->v0 = (at[0].uv.one.v + at[2].uv.one.v) >> 1;
    c->u1 = b->u2 = a->u3 = d->u0 = (at[0].uv.one.u + at[1].uv.one.u + at[2].uv.one.u + at[3].uv.one.u) >> 2;
    c->v1 = b->v2 = a->v3 = d->v0 = (at[0].uv.one.v + at[1].uv.one.v + at[2].uv.one.v + at[3].uv.one.v) >> 2;
    b->u3 = d->u1 = (at[1].uv.one.u + at[3].uv.one.u) >> 1;
    b->v3 = d->v1 = (at[1].uv.one.v + at[3].uv.one.v) >> 1;
    c->u3 = d->u2 = (at[2].uv.one.u + at[3].uv.one.u) >> 1;
    c->v3 = d->v2 = (at[2].uv.one.v + at[3].uv.one.v) >> 1;
}

/* The least and the most of four, as short numbers. */
#define SHORT_BOUNDS(a, b, c, d, least, most, next1, next2) \
    { \
        s32 first_, second_; \
        if ((first_ = a) > (second_ = b)) { \
            most = first_; \
            least = second_; \
        } else { \
            least = first_; \
            most = second_; \
        } \
        if (most < (next1 = c)) { \
            most = next1; \
        } else if (next1 < least) { \
            least = next1; \
        } \
        if (most < (next2 = d)) { \
            most = next2; \
        } else if (next2 < least) { \
            least = next2; \
        } \
    }

/* The same, with the first comparison in a variable of its own. */
#define SHORT_BOUNDS_B(a, b, c, d, least, most, next1, next2) \
    { \
        s32 first_, second_, more_; \
        more_ = (first_ = a) > (second_ = b); \
        if (more_) { \
            most = first_; \
            least = second_; \
        } else { \
            least = first_; \
            most = second_; \
        } \
        if (most < (next1 = c)) { \
            most = next1; \
        } else if (next1 < least) { \
            least = next1; \
        } \
        if (most < (next2 = d)) { \
            most = next2; \
        } else if (next2 < least) { \
            least = next2; \
        } \
    }

/* Too big for the PlayStation in one piece? */
#define TOO_BIG(p) \
    (((p)->x0 < 0 && (p)->x3 >= 384) || ((p)->y0 < 0 && (p)->y3 >= 240) || ((p)->x1 < 0 && (p)->x2 >= 384) || ((p)->y1 < 0 && (p)->y2 >= 240) \
        || ((p)->x2 < 0 && (p)->x1 >= 384) || ((p)->y2 < 0 && (p)->y1 >= 240) || ((p)->x3 < 0 && (p)->x0 >= 384) || ((p)->y3 < 0 && (p)->y0 >= 240))

/* Hangs in all the faces that go together. */
#define HANG_IN_ALL() \
    while (same) { \
        if (sign < 0) { \
            HANG_IN(place, p); \
        } else if (TOO_BIG(p)) { \
            POLY_GT4 *pieces; \
            if ((pieces = primitives_take(16))) { \
                quad_add_16(p, pieces, place); \
            } else if ((pieces = primitives_take(4))) { \
                quad_add_4(p, pieces, place); \
            } else { \
                HANG_IN(place, p); \
            } \
        } else { \
            HANG_IN(place, p); \
        } \
        same = same->same; \
        p = same->primitive; \
    }

/* Hangs the half transparent faces in between the others, the farthest first: each right before the first solid face that is
 * nearer and lies beside it on the screen. */
void depth_jobs_place(void) {
    u32 *order;
    DepthJob *job;
    s32 sign;
    s16 last;
    u32 first;
    s16 next1;
    s16 next2;
    s16 next3;
    s16 next4;
    s16 next5;
    s16 next6;
    s16 next7;
    s16 next8;
    s16 next9;
    s16 next10;
    u32 *place;
    s16 right;
    DepthNode **nodes;
    s16 most;
    DepthJob *same;
    s16 least;
    s16 lower;
    POLY_GT4 *other;
    s16 bottom;
    s16 n;
    s16 upper;
    s16 top;
    DepthNode *node;
    s16 left;
    POLY_GT4 *p;
    s16 depth;
    POLY_GT4 *start;
    (void)&next1;
    (void)&next2;
    (void)&next3;
    (void)&next4;
    (void)&next5;
    (void)&next6;
    (void)&next7;
    (void)&next8;
    (void)&next9;
    (void)&next10;
    nodes = g_depth_order;
    order = g_scene_orders[g_order_index];
    first = 0;
    job = g_depth_first;
    while (*nodes == 0) {
        nodes++;
        first++;
    }
    last = 10000;
    for (; job; job = job->next) {
        p = job->primitive;
        start = p;
        SHORT_BOUNDS(p->x0, p->x1, p->x2, p->x3, left, right, next1, next2);
        SHORT_BOUNDS(p->y0, p->y1, p->y2, p->y3, top, bottom, next3, next4);
        for (same = job->same; same; same = same->same) {
            p = same->primitive;
            SHORT_BOUNDS(p->x0, p->x1, p->x2, p->x3, least, most, next5, next6);
            SHORT_BOUNDS(p->y0, p->y1, p->y2, p->y3, upper, lower, next7, next8);
            if (least < left) {
                left = least;
            }
            if (upper < top) {
                top = upper;
            }
            if (right < most) {
                right = most;
            }
            if (bottom < lower) {
                bottom = lower;
            }
        }
        same = job;
        p = start;
        depth = sign = job->depth;
        if (depth < 0) {
            depth = -depth;
        }
        nodes = &g_depth_order[first];
        n = first;
        while (depth >= n && (*nodes == 0 || (*nodes)->depth < depth)) {
            nodes++;
            n++;
        }
        while (1) {
            while (depth >= n && (*nodes == 0 || (*nodes)->depth < depth)) {
                nodes++;
                n++;
            }
            if (depth < n) {
                if (depth >= last) {
                    place = order + last - 1;
                } else {
                    place = order + depth;
                    last = depth + 1;
                }
                HANG_IN_ALL();
                break;
            }
            node = *nodes;
            while (1) {
                if (node->depth < depth) {
                    node = 0;
                    break;
                }
                other = node->primitive;
                SHORT_BOUNDS_B(other->x0, other->x1, other->x2, other->x3, least, most, next9, next10);
                if (most < left || right < least) {
                    node = node->next;
                    if (!node) {
                        break;
                    }
                } else {
                    if (last < n) {
                        place = order + last - 1;
                    } else {
                        place = order + n - 1;
                        last = n;
                    }
                    HANG_IN_ALL();
                    break;
                }
            }
            if (node) {
                break;
            }
            nodes++;
            n++;
        }
    }
}
