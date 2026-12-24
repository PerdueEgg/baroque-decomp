#define quad_draw quad_draw_elsewhere
#include "globals.h"
#undef quad_draw
#include "frame.h"

/* Four-cornered pieces with and without a picture. */

extern __declspec(data) ImagePlace g_image_places[];

#define RED(color) (((u8 *)&color)[0])
#define GREEN(color) (((u8 *)&color)[1])
#define BLUE(color) (((u8 *)&color)[2])

/* Draws a picture into any four corners. depth: 0 = at the back?, up to 15. mode adds to the picture's own:
 * 0x100 = see-through, 0x40 and 0x1000 = darker. colors: one for each corner, or 0. */
void image_draw(s32 depth, s32 a1, u16 mode, u32 clut, u16 image, Point *at, CVECTOR *colors) {
    POLY_GT4 *shaded;
    POLY_FT4 *plain;
    u32 color;
    if (depth >= 16u) {
        depth = 15;
    }
    shaded = (POLY_GT4 *)&g_frame->primitives[g_frame->used];
    plain = (POLY_FT4 *)&g_frame->primitives[g_frame->used];
    if (colors) {
        SetPolyGT4(shaded);
        color = ((u32 *)colors)[0];
        shaded->r0 = RED(color); shaded->g0 = GREEN(color); shaded->b0 = BLUE(color);
        color = ((u32 *)colors)[1];
        shaded->r1 = RED(color); shaded->g1 = GREEN(color); shaded->b1 = BLUE(color);
        color = ((u32 *)colors)[2];
        shaded->r2 = RED(color); shaded->g2 = GREEN(color); shaded->b2 = BLUE(color);
        color = ((u32 *)colors)[3];
        shaded->r3 = RED(color); shaded->g3 = GREEN(color); shaded->b3 = BLUE(color);
        mode |= g_image_places[image].mode;
        if (mode & 0x100) {
            SetSemiTrans(shaded, 1);
        } else {
            SetSemiTrans(shaded, 0);
        }
        if ((mode & 0x38) == 0) {
            shaded->tpage = GetTPage(0, 0, g_image_places[image].x, g_image_places[image].y);
            shaded->clut = GetClut((clut % 16) * 16 + 0x200, clut / 16 + 0xf0);
        } else if ((mode & 0x38) == 8) {
            shaded->tpage = GetTPage(0, 0, g_image_places[image].x, g_image_places[image].y);
            shaded->clut = GetClut((clut % 32) * 16, clut / 32 + 0xf0);
        } else if ((mode & 0x38) == 0x20) {
            shaded->tpage = GetTPage(1, 0, g_image_places[image].x, g_image_places[image].y);
            shaded->clut = GetClut((clut % 32) * 16, clut / 32 + 0xf0);
        } else if ((mode & 0x38) == 0x28) {
            shaded->tpage = GetTPage(1, 0, g_image_places[image].x, g_image_places[image].y);
            shaded->clut = GetClut((clut % 16) * 16, clut / 16 + 0x1f0);
        } else {
            shaded->tpage = GetTPage(2, 0, g_image_places[image].x, g_image_places[image].y);
        }
        shaded->x0 = at[0].x; shaded->y0 = at[0].y;
        shaded->x1 = at[1].x; shaded->y1 = at[1].y;
        shaded->x2 = at[2].x; shaded->y2 = at[2].y;
        shaded->x3 = at[3].x; shaded->y3 = at[3].y;
        shaded->u0 = g_image_places[image].u;
        shaded->v0 = g_image_places[image].v;
        shaded->u1 = g_image_places[image].u + g_image_places[image].width - 1;
        shaded->v1 = g_image_places[image].v;
        shaded->u2 = g_image_places[image].u;
        shaded->v2 = g_image_places[image].v + g_image_places[image].height - 1;
        shaded->u3 = g_image_places[image].u + g_image_places[image].width - 1;
        shaded->v3 = g_image_places[image].v + g_image_places[image].height - 1;
        AddPrim(&g_frame->order[depth + 1], shaded);
    } else {
        SetPolyFT4(plain);
        if ((mode & 0x1040) == 0x1040) {
            plain->r0 = 0x20; plain->g0 = 0x20; plain->b0 = 0x20;
            mode &= ~0x1040;
        } else if (mode & 0x40) {
            plain->r0 = 0x40; plain->g0 = 0x40; plain->b0 = 0x40;
            mode &= ~0x40;
        } else if (mode & 0x1000) {
            plain->r0 = 0x60; plain->g0 = 0x60; plain->b0 = 0x60;
            mode &= ~0x1000;
        } else {
            plain->r0 = 0x80; plain->g0 = 0x80; plain->b0 = 0x80;
        }
        mode |= g_image_places[image].mode;
        if (mode & 0x100) {
            SetSemiTrans(plain, 1);
        } else {
            SetSemiTrans(plain, 0);
        }
        if ((mode & 0x38) == 0) {
            plain->tpage = GetTPage(0, 0, g_image_places[image].x, g_image_places[image].y);
            plain->clut = GetClut((clut % 16) * 16 + 0x200, clut / 16 + 0xf0);
        } else if ((mode & 0x38) == 8) {
            plain->tpage = GetTPage(0, 0, g_image_places[image].x, g_image_places[image].y);
            plain->clut = GetClut((clut % 32) * 16, clut / 32 + 0xf0);
        } else if ((mode & 0x38) == 0x20) {
            plain->tpage = GetTPage(1, 0, g_image_places[image].x, g_image_places[image].y);
            plain->clut = GetClut((clut % 32) * 16, clut / 32 + 0xf0);
        } else if ((mode & 0x38) == 0x28) {
            plain->tpage = GetTPage(1, 0, g_image_places[image].x, g_image_places[image].y);
            plain->clut = GetClut((clut % 16) * 16, clut / 16 + 0x1f0);
        } else {
            plain->tpage = GetTPage(2, 0, g_image_places[image].x, g_image_places[image].y);
        }
        plain->x0 = at[0].x; plain->y0 = at[0].y;
        plain->x1 = at[1].x; plain->y1 = at[1].y;
        plain->x2 = at[2].x; plain->y2 = at[2].y;
        plain->x3 = at[3].x; plain->y3 = at[3].y;
        plain->u0 = g_image_places[image].u;
        plain->v0 = g_image_places[image].v;
        plain->u1 = g_image_places[image].u + g_image_places[image].width - 1;
        plain->v1 = g_image_places[image].v;
        plain->u2 = g_image_places[image].u;
        plain->v2 = g_image_places[image].v + g_image_places[image].height - 1;
        plain->u3 = g_image_places[image].u + g_image_places[image].width - 1;
        plain->v3 = g_image_places[image].v + g_image_places[image].height - 1;
        AddPrim(&g_frame->order[depth + 1], plain);
    }
    g_frame->used++;
}

/* The same with the corners going round instead of row by row, and never darker. */
void quad_draw(s32 depth, s32 a1, u16 mode, s32 clut, u16 image, Point *at, CVECTOR *colors) {
    POLY_GT4 *shaded;
    POLY_FT4 *plain;
    u32 color;
    if (depth >= 14u) {
        depth = 13;
    }
    shaded = (POLY_GT4 *)&g_frame->primitives[g_frame->used];
    plain = (POLY_FT4 *)&g_frame->primitives[g_frame->used];
    if (colors) {
        SetPolyGT4(shaded);
        color = ((u32 *)colors)[0];
        shaded->r0 = RED(color); shaded->g0 = GREEN(color); shaded->b0 = BLUE(color);
        color = ((u32 *)colors)[1];
        shaded->r1 = RED(color); shaded->g1 = GREEN(color); shaded->b1 = BLUE(color);
        color = ((u32 *)colors)[2];
        shaded->r2 = RED(color); shaded->g2 = GREEN(color); shaded->b2 = BLUE(color);
        color = ((u32 *)colors)[3];
        shaded->r3 = RED(color); shaded->g3 = GREEN(color); shaded->b3 = BLUE(color);
        mode |= g_image_places[image].mode;
        if (mode & 0x100) {
            SetSemiTrans(shaded, 1);
        } else {
            SetSemiTrans(shaded, 0);
        }
        if ((mode & 0x38) == 0) {
            shaded->tpage = GetTPage(0, 0, g_image_places[image].x, g_image_places[image].y);
            shaded->clut = GetClut((clut % 16) * 16 + 0x200, clut / 16 + 0xf0);
        } else if ((mode & 0x38) == 8) {
            shaded->tpage = GetTPage(0, 0, g_image_places[image].x, g_image_places[image].y);
            shaded->clut = GetClut((clut % 32) * 16, clut / 32 + 0xf0);
        } else if ((mode & 0x38) == 0x20) {
            shaded->tpage = GetTPage(1, 0, g_image_places[image].x, g_image_places[image].y);
            shaded->clut = GetClut((clut % 32) * 16, clut / 32 + 0xf0);
        } else if ((mode & 0x38) == 0x28) {
            shaded->tpage = GetTPage(1, 0, g_image_places[image].x, g_image_places[image].y);
            shaded->clut = GetClut((clut % 16) * 16, clut / 16 + 0x1f0);
        } else {
            shaded->tpage = GetTPage(2, 0, g_image_places[image].x, g_image_places[image].y);
        }
        shaded->x0 = at[0].x; shaded->y0 = at[0].y;
        shaded->x1 = at[1].x; shaded->y1 = at[1].y;
        shaded->x2 = at[3].x; shaded->y2 = at[3].y;
        shaded->x3 = at[2].x; shaded->y3 = at[2].y;
        /* a slip in the original: these are the places of the kind without colors */
        plain->u0 = g_image_places[image].u;
        plain->v0 = g_image_places[image].v;
        plain->u1 = g_image_places[image].u + g_image_places[image].width - 1;
        plain->v1 = g_image_places[image].v;
        plain->u2 = g_image_places[image].u;
        plain->v2 = g_image_places[image].v + g_image_places[image].height - 1;
        plain->u3 = g_image_places[image].u + g_image_places[image].width - 1;
        plain->v3 = g_image_places[image].v + g_image_places[image].height - 1;
        AddPrim(&g_frame->order[depth + 1], shaded);
    } else {
        SetPolyFT4(plain);
        plain->r0 = 0x80; plain->g0 = 0x80; plain->b0 = 0x80;
        mode |= g_image_places[image].mode;
        if (mode & 0x100) {
            SetSemiTrans(plain, 1);
        } else {
            SetSemiTrans(plain, 0);
        }
        if ((mode & 0x38) == 0) {
            plain->tpage = GetTPage(0, 0, g_image_places[image].x, g_image_places[image].y);
            plain->clut = GetClut((clut % 16) * 16 + 0x200, clut / 16 + 0xf0);
        } else if ((mode & 0x38) == 8) {
            plain->tpage = GetTPage(0, 0, g_image_places[image].x, g_image_places[image].y);
            plain->clut = GetClut((clut % 32) * 16, clut / 32 + 0xf0);
        } else if ((mode & 0x38) == 0x20) {
            plain->tpage = GetTPage(1, 0, g_image_places[image].x, g_image_places[image].y);
            plain->clut = GetClut((clut % 32) * 16, clut / 32 + 0xf0);
        } else if ((mode & 0x38) == 0x28) {
            plain->tpage = GetTPage(1, 0, g_image_places[image].x, g_image_places[image].y);
            plain->clut = GetClut((clut % 16) * 16, clut / 16 + 0x1f0);
        } else {
            plain->tpage = GetTPage(2, 0, g_image_places[image].x, g_image_places[image].y);
        }
        plain->x0 = at[0].x; plain->y0 = at[0].y;
        plain->x1 = at[1].x; plain->y1 = at[1].y;
        plain->x2 = at[3].x; plain->y2 = at[3].y;
        plain->x3 = at[2].x; plain->y3 = at[2].y;
        plain->u0 = g_image_places[image].u;
        plain->v0 = g_image_places[image].v;
        plain->u1 = g_image_places[image].u + g_image_places[image].width - 1;
        plain->v1 = g_image_places[image].v;
        plain->u2 = g_image_places[image].u;
        plain->v2 = g_image_places[image].v + g_image_places[image].height - 1;
        plain->u3 = g_image_places[image].u + g_image_places[image].width - 1;
        plain->v3 = g_image_places[image].v + g_image_places[image].height - 1;
        AddPrim(&g_frame->order[depth + 1], plain);
    }
    g_frame->used++;
}

/* One without a picture: a color for each corner, or the same all over. */
void color_draw(s32 depth, s32 a1, u32 color, Point *at, CVECTOR *colors) {
    if (depth >= 16u) {
        depth = 15;
    }
    if (colors) {
        u32 corner;
        POLY_G4 *p = (POLY_G4 *)&g_frame->primitives[g_frame->used];
        SetPolyG4(p);
        corner = ((u32 *)colors)[0];
        p->r0 = RED(corner); p->g0 = GREEN(corner); p->b0 = BLUE(corner);
        corner = ((u32 *)colors)[1];
        p->r1 = RED(corner); p->g1 = GREEN(corner); p->b1 = BLUE(corner);
        corner = ((u32 *)colors)[2];
        p->r2 = RED(corner); p->g2 = GREEN(corner); p->b2 = BLUE(corner);
        corner = ((u32 *)colors)[3];
        p->r3 = RED(corner); p->g3 = GREEN(corner); p->b3 = BLUE(corner);
        p->x0 = at[0].x; p->y0 = at[0].y;
        p->x1 = at[1].x; p->y1 = at[1].y;
        p->x2 = at[2].x; p->y2 = at[2].y;
        p->x3 = at[3].x; p->y3 = at[3].y;
        AddPrim(&g_frame->order[depth + 1], p);
    } else {
        POLY_F4 *p = (POLY_F4 *)&g_frame->primitives[g_frame->used];
        SetPolyF4(p);
        p->r0 = RED(color); p->g0 = GREEN(color); p->b0 = BLUE(color);
        p->x0 = at[0].x; p->y0 = at[0].y;
        p->x1 = at[1].x; p->y1 = at[1].y;
        p->x2 = at[2].x; p->y2 = at[2].y;
        p->x3 = at[3].x; p->y3 = at[3].y;
        AddPrim(&g_frame->order[depth + 1], p);
    }
    g_frame->used++;
}
