#include "globals.h"

/* The map that can be laid over the picture: 64 x 64 squares, two dots wide and high. */

extern s16 g_arrow_angle;                               /* 0x80068e5c */
extern u16 g_map_kind;                                  /* 0x80068e6c: 0 = none, 1 = small, 2 = large, 3, 4 = turned */
extern s16 g_mark_z, g_mark_x;                          /* 0x80068e6e: something else to be shown; -1 = nothing */
extern u16 g_map_page_x, g_map_page_y;                  /* 0x80068e74, 72: where the map is in video memory */
extern u16 g_map_u, g_map_v;                            /* 0x80068e78, 76 */
extern u8 *g_map_squares;                               /* 0x80068524: what each square looks like, 0 = not known yet */
extern u16 g_map_dots[2];                               /* 0x80068e60 */
extern Actor *g_way_out_light;                               /* the exit */
extern __declspec(data) s32 g_map_objects[];
extern __declspec(data) DR_MODE g_map_mode_first, g_map_mode_last, g_map_mode_before;
extern __declspec(data) POLY_FT4 g_map_halves[2];       /* 0x800bdb38 */
extern __declspec(data) POLY_F4 g_mark_arrow, g_exit_arrow, g_player_arrow;
extern void frame_add_primitive(void *primitive, s32 depth);
extern void arrow_make(POLY_F4 *arrow, Actor *actor, u16 x, u16 y, s32 a4, s32 size);

/* A turning square, three dots from the middle to the corners. */
void arrow_place(POLY_F4 *p, u16 x, u16 y, s32 color) {
    s32 x0 = rcos(g_arrow_angle) * 3;
    s32 y0 = rsin(g_arrow_angle) * 3;
    s32 x1 = rcos(g_arrow_angle + 0x400) * 3;
    s32 y1 = rsin(g_arrow_angle + 0x400) * 3;
    s32 x2 = rcos(g_arrow_angle + 0xc00) * 3;
    s32 y2 = rsin(g_arrow_angle + 0xc00) * 3;
    s32 x3 = rcos(g_arrow_angle + 0x800) * 3;
    s32 y3 = rsin(g_arrow_angle + 0x800) * 3;
    SetPolyF4(p);
    switch (color) {
    case 0:
        p->r0 = 0xc0;
        p->g0 = 0xc0;
        p->b0 = 0;
        break;
    case 1:
        p->r0 = 0;
        p->g0 = 0;
        p->b0 = 0xc0;
        break;
    case 2:
        p->r0 = 0x60;
        p->g0 = 0x60;
        p->b0 = 0;
        break;
    }
    SetSemiTrans(p, 1);
    p->x0 = x + (x0 >> 12);
    p->y0 = y + (y0 >> 12);
    p->x1 = x + (x1 >> 12);
    p->y1 = y + (y1 >> 12);
    p->x2 = x + (x2 >> 12);
    p->y2 = y + (y2 >> 12);
    p->x3 = x + (x3 >> 12);
    p->y3 = y + (y3 >> 12);
    g_arrow_angle += 0x20;
}

/* From the small map to the kind that is wanted. */
void map_turn_point(s16 *x, s16 *y) {
    s16 dx, dy;
    switch (g_map_kind) {
    case 1:
        break;
    case 2:
        dx = *x - 0xc0;
        dy = *y - 0x78;
        dx = dx * 3 >> 1;
        dy = dy * 3 >> 1;
        *x = dx + 0xc0;
        *y = dy + 0x80;
        break;
    case 3:
        dx = *x - 0xc0;
        dy = *y - 0x78;
        dx = dx * 3 >> 1;
        dy = dy * 3 >> 1;
        *x = dx - dy + 0xc0;
        *y = ((dx + dy) >> 1) + 0x80;
        break;
    case 4:
        dx = *x - 0xc0;
        dy = *y - 0x78;
        dx = dx * 3 >> 1;
        *x = dx + 0xc0 - (dy * 3 >> 1);
        *y = dy + 0x80;
        break;
    }
}

void map_draw(void) {
    s32 x, y, at_y;
    frame_add_primitive(&g_map_mode_before, 6);
    SetPolyFT4(&g_map_halves[0]);
    SetPolyFT4(&g_map_halves[1]);
    g_map_halves[0].x0 = g_map_halves[0].x2 = 0x80;
    g_map_halves[0].x1 = g_map_halves[0].x3 = 0x100;
    g_map_halves[1].x0 = g_map_halves[1].x2 = 0x80;
    g_map_halves[1].x1 = g_map_halves[1].x3 = 0x100;
    g_map_halves[0].y0 = g_map_halves[0].y1 = 0x38;
    g_map_halves[0].y2 = g_map_halves[0].y3 = 0x78;
    g_map_halves[1].y0 = g_map_halves[1].y1 = 0x78;
    g_map_halves[1].y2 = g_map_halves[1].y3 = 0xb8;
    g_map_halves[0].u0 = g_map_halves[0].u2 = g_map_u;
    g_map_halves[0].u1 = g_map_halves[0].u3 = g_map_u + 0x7f;
    g_map_halves[1].u0 = g_map_halves[1].u2 = g_map_u + 0x80;
    g_map_halves[1].u1 = g_map_halves[1].u3 = g_map_u + 0xff;
    g_map_halves[0].v0 = g_map_halves[0].v1 = g_map_v;
    g_map_halves[0].v2 = g_map_halves[0].v3 = g_map_v + 0x3f;
    g_map_halves[1].v0 = g_map_halves[1].v1 = g_map_v;
    g_map_halves[1].v2 = g_map_halves[1].v3 = g_map_v + 0x3f;
    g_map_halves[0].tpage = g_map_halves[1].tpage = GetTPage(0, 0, g_map_page_x, g_map_page_y);
    g_map_halves[0].clut = g_map_halves[1].clut = GetClut(0x260, 0xf0);
    g_map_halves[0].r0 = 0x80;
    g_map_halves[0].g0 = 0x80;
    g_map_halves[0].b0 = 0x80;
    g_map_halves[1].r0 = 0x80;
    g_map_halves[1].g0 = 0x80;
    g_map_halves[1].b0 = 0x80;
    SetSemiTrans(&g_map_halves[0], 1);
    SetSemiTrans(&g_map_halves[1], 1);
    map_turn_point(&g_map_halves[0].x0, &g_map_halves[0].y0);
    map_turn_point(&g_map_halves[0].x1, &g_map_halves[0].y1);
    map_turn_point(&g_map_halves[0].x2, &g_map_halves[0].y2);
    map_turn_point(&g_map_halves[0].x3, &g_map_halves[0].y3);
    map_turn_point(&g_map_halves[1].x0, &g_map_halves[1].y0);
    map_turn_point(&g_map_halves[1].x1, &g_map_halves[1].y1);
    map_turn_point(&g_map_halves[1].x2, &g_map_halves[1].y2);
    map_turn_point(&g_map_halves[1].x3, &g_map_halves[1].y3);
    x = (s16)(g_player.x >> 18) + 0x40;
    y = (s16)(g_player.z >> 18) + 0x40;
    arrow_make(&g_player_arrow, g_actors, x + 0x80, 0xb8 - y, 0, 4);
    map_turn_point(&g_player_arrow.x0, &g_player_arrow.y0);
    map_turn_point(&g_player_arrow.x1, &g_player_arrow.y1);
    map_turn_point(&g_player_arrow.x2, &g_player_arrow.y2);
    map_turn_point(&g_player_arrow.x3, &g_player_arrow.y3);
    frame_add_primitive(&g_player_arrow, 6);
    if (g_way_out_light) {
        x = (s16)(g_way_out_light->x >> 19) + 32;
        do {
        y = 31 - (s16)(g_way_out_light->z >> 19);
        } while (0);
        if (g_map_objects[x + (y << 6)] & 0x80000000) {
            x = (s16)(g_way_out_light->x >> 18) + 0x40;
            at_y = (s16)(g_way_out_light->z >> 18) + 0x40;
            arrow_place(&g_exit_arrow, x += 0x80, 0xb8 - at_y, 0);
            at_y = 0xb8 - at_y;             /* nobody needs it; probably left by a macro */
            map_turn_point(&g_exit_arrow.x0, &g_exit_arrow.y0);
            map_turn_point(&g_exit_arrow.x1, &g_exit_arrow.y1);
            map_turn_point(&g_exit_arrow.x2, &g_exit_arrow.y2);
            map_turn_point(&g_exit_arrow.x3, &g_exit_arrow.y3);
            frame_add_primitive(&g_exit_arrow, 6);
        }
    }
    if (g_mark_x >= 0) {
        arrow_place(&g_mark_arrow, g_mark_x + 0x80, 0xb8 - g_mark_z, 2);
        map_turn_point(&g_mark_arrow.x0, &g_mark_arrow.y0);
        map_turn_point(&g_mark_arrow.x1, &g_mark_arrow.y1);
        map_turn_point(&g_mark_arrow.x2, &g_mark_arrow.y2);
        map_turn_point(&g_mark_arrow.x3, &g_mark_arrow.y3);
        frame_add_primitive(&g_mark_arrow, 6);
    }
    frame_add_primitive(&g_map_mode_first, 6);
    frame_add_primitive(&g_map_halves[0], 6);
    frame_add_primitive(&g_map_halves[1], 6);
    frame_add_primitive(&g_map_mode_last, 6);
}

/* Draws one square into the picture of the map. */
void map_square_show(s32 x, s32 y, s32 look) {
    RECT area;
    s32 row;
    if ((*(g_map_objects + (x + (y << 6))) & 0xffff) != 0xffff) {
        *(g_map_squares + x + (y << 6)) = look;
        x &= ~1;
        g_map_dots[1] = g_map_dots[0] = g_map_squares[x + (y << 6)] * 0x11 + g_map_squares[x + (y << 6) + 1] * 0x1100;
        if (y >= 32) {
            x += 64;
            y -= 32;
        }
        area.x = x / 2 + (g_map_page_x + g_map_u / 4);
        area.y = g_map_page_y + g_map_v + y * 2;
        area.w = 1;
        area.h = 2;
        DrawSync(0);
        LoadImage(&area, g_map_dots);
    }
}

/* Shows a whole room, and the squares outside its doors, unless it is on the map already. */
void map_room_show(Room *room, s32 look) {
    u8 *square; /* first the room's shape: x, y, width, height */
    s32 *object;
    Doorway *door;
    u16 at, n, left, width, height, x, y;
    square = (u8 *)room->shape;
    x = (*room->place & 7) * 8;
    x += square[0];
    y = *room->place & 0xf8;
    y += square[1];
    at = (y << 6) + x;
    width = square[2];
    height = square[3];
    square += 4;
    do {
        object = &g_map_objects[(u32)at];
        left = width;
        n = 0;
        do {
            for (;;) {      /* once; it keeps the compiler from rearranging the outer loops */
                if (*square != 0xff) {
                    if (*object & 0x80000000) {
                        height = 1;
                        goto out;
                    }
                    *object |= 0x80000000;
                    map_square_show((at + n) % 64, (at + n) / 64, look);
                }
                break;
            }
            n++;
            square++;
            object++;
        } while (--left);
    out:
        at += 64;
    } while (--height);
    if (left == 0) {
        left = room->door_count;
        if (left) {
            door = room->doors;
            do {
                if (door->flags & 0x2000) {
                    at = (door->y << 6) + door->x;
                    switch (door->flags & 0x300) {
                    case 0x000:
                        at -= 64;
                        break;
                    case 0x100:
                        at += 1;
                        break;
                    case 0x200:
                        at += 64;
                        break;
                    case 0x300:
                        at -= 1;
                        break;
                    }
                    g_map_objects[at] |= 0x80000000;
                    map_square_show(at % 64, at / 64, look);
                }
                door++;
            } while (--left);
        }
    }
}
