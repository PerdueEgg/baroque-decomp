#include "globals.h"
#include "frame.h"

/* Once a frame: the picture layers as they stand now, and everything on the list of copies. */

/* What there is to copy. 32 at a time. */
typedef struct {
    u16 kind;                   /* 0x00: 0 = to nowhere, 1 = a map, 2 = pictures, 3 = part of a map, 100, 101 = text */
    u16 layer;
    s16 part;
    u16 at;                     /* 0x06: how far in */
    void *from;
    u32 to;                     /* 0x0c: the Saturn's address */
    s32 size;                   /* 0x10; for a part: the three things given */
    s32 rows, add;
} CopyJob;

extern __declspec(data) ImagePlace g_image_places[];
extern __declspec(data) CopyJob g_copy_jobs[32];
extern __declspec(data) u16 g_priority_depths[8];              /* the depth for each priority */
extern __declspec(data) u8 g_font_cluts[];
extern u16 g_copy_count, g_spare_next;
extern u16 g_font_changed;
extern void AddPrims(void *order, void *first, void *last);
extern s32 fixed_div(s32 a, s32 b);
void map_write(u32 to, u16 *from, u16 column, u16 row, u16 columns, u16 rows, u16 layer, u16 a7);
void map_fill(u32 to, u16 *from, u16 column, u16 row, u16 columns, u16 rows, u16 layer, u16 swapped, u32 add);
void pictures_write(u32 to, u8 *from, u32 size);

/* Keeps a place (20.12) between -32 and 480: a layer is a sheet that repeats every 512. */
#define WRAP(at)                                \
    while (at < -0x20000 || at > 0x1e0000) {    \
        if (at < -0x20000) {                    \
            at += 0x200000;                     \
        }                                       \
        if (at > 0x1e0000) {                    \
            at -= 0x200000;                     \
        }                                       \
    }

/* Puts the tiles of a layer in their places, larger or smaller around a point. */
void layer_scale(u16 layer, s32 scale_x, s32 scale_y, s16 around_x, s16 around_y) {
    s32 y, left, width, column, row, x, bottom;
    u16 same;
    POLY_FT4 *quad;
    if (g_layers[layer].quads) {
        quad = g_layers[layer].quads;
        width = fixed_div(0x1000, scale_x);
        scale_y = fixed_div(0x1000, scale_y);
        left = (around_x << 12) - around_x * width;
        y = (around_y << 12) - around_y * scale_y;
        left -= g_layers[layer].x << 12;
        y -= g_layers[layer].y << 12;
        WRAP(left)
        WRAP(y)
        if (g_layers[layer].tile_size == 8) {
            width *= 8;
            scale_y *= 8;
        } else {
            width *= 16;
            scale_y *= 16;
        }
        for (row = 0; row < g_layers[layer].rows; row++) {
            x = left;
            bottom = y + scale_y;
            same = layer;
            for (column = 0; column < g_layers[same].columns; column++) {
                WRAP(x)
                quad->x0 = x >> 12;
                quad->x2 = x >> 12;
                x += width;
                quad->x1 = x >> 12;
                quad->x3 = x >> 12;
                quad->y0 = y >> 12;
                quad->y1 = y >> 12;
                quad->y2 = bottom >> 12;
                quad->y3 = bottom >> 12;
                quad++;
            }
            y = bottom;
            WRAP(y)
        }
    }
}

/* Puts a run of tiles into the texture page they belong to. */
void tiles_write(s16 layer, u32 at, u8 *from, u32 size) {
    RECT area;
    u16 page;
    s32 x;
    s32 y;
    s32 u;
    u16 v;
    s32 index = (page = (u16)(at >> 13)) + (layer * 12 + 0x300);
    s32 half;
    s32 bytes;
    u16 across;
    s32 count;
    s32 first;
    s32 n;
    x = g_image_places[index].x;
    y = g_image_places[index].y;
    u = g_image_places[index].u;
    v = g_image_places[index].v;
    at &= 0x1fff;
    switch (g_layers[layer].mode) {
    case 0:
    case 8:
        bytes = 32;
        break;
    case 0x20:
        bytes = 64;
        break;
    default:
        bytes = 128;
        break;
    }
    if (g_layers[layer].tile_size != 8) {
        bytes *= 4;
    }
    first = at / bytes;
    count = size / bytes;
    switch (g_layers[layer].mode) {
    case 0:
    case 8:
        across = 32;
        break;
    case 0x20:
        across = 16;
        break;
    }
    if (g_layers[layer].tile_size != 8) {
        across >>= 1;
    }
    for (n = first; n < first + count; n++) {
        area.x = n % across;
        area.y = n / across;
        if (g_layers[layer].tile_size == 8) {
            area.x *= 8;
            area.y *= 8;
            area.w = area.h = 8;
        } else {
            area.x *= 16;
            area.y *= 16;
            area.w = area.h = 8;
        }
        switch (g_layers[layer].mode) {
        case 0:
        case 8:
            area.x /= 4;
            area.w /= 4;
            u /= 4; /* a slip: this is done again for every tile */
            half = 2;
            break;
        case 0x20:
            area.x /= 2;
            area.w /= 2;
            u /= 2;
            half = 4;
            break;
        }
        area.x += (x + u);
        area.y += (y + v);
        if (g_layers[layer].tile_size != 8) {
            LoadImage(&area, from);
            from += bytes / 4;
            area.x += (s16)half;
            LoadImage(&area, from);
            from += bytes / 4;
            area.x -= (s16)half;
            area.y += 8;
            LoadImage(&area, from);
            from += bytes / 4;
            area.x += (s16)half;
            LoadImage(&area, from);
            from += bytes / 4;
        } else {
            LoadImage(&area, from);
            from += bytes;
        }
    }
}

void layers_and_copies(void) {
    DRAWENV env;
    RECT area, upper, lower;
    s16 n, side;
    CopyJob *job = g_copy_jobs;
    env = g_frame->draw;
    if (g_font_changed & 1) {
        area.x = 0x200;
        area.y = 0xf0;
        area.w = 0x100;
        area.h = 16;
        LoadImage(&area, g_font_cluts);
    }
    g_font_changed = 0;
    for (n = 0; n < 4; n++) {
        if (g_layers[n].shown) {
            if (g_layers[n].quads && (g_layers[n].x != g_layers[n].x_max || g_layers[n].y != g_layers[n].y_max
                || g_layers[n].scale_x != g_layers[n].scale_x_before || g_layers[n].scale_y != g_layers[n].scale_y_before)) {
                SetDrawEnv(&g_layers[n].env_after, &env);
                SetDrawEnv(&g_layers[n].env_before, &env);
                layer_scale(n, g_layers[n].scale_x, g_layers[n].scale_y, g_layers[n].center_x, g_layers[n].center_y);
                g_layers[n].x_max = g_layers[n].x;
                g_layers[n].y_max = g_layers[n].y;
                g_layers[n].scale_x_before = g_layers[n].scale_x;
                g_layers[n].scale_y_before = g_layers[n].scale_y;
            } else if (g_layers[n].quads == 0) {
                SetDrawEnv(&g_layers[n].env_after, &env);
                env.offset[0] -= (s16)g_layers[n].x;
                env.offset[1] -= (s16)g_layers[n].y;
                SetDrawEnv(&g_layers[n].env_before, &env);
            }
            AddPrims(&g_frame->order[g_priority_depths[g_layers[n].priority]], &g_layers[n].order[0], &g_layers[n].order[1]);
        }
    }
    for (n = 0; n < g_copy_count; n++) {
        switch (job->kind) {
        case 1:
            if (g_layers[job->layer].tile_size == 8) {
                side = 64;
            } else {
                side = 32;
            }
            map_write(job->to, (u16 *)job->from, 0, job->at / side, side, job->size / side, job->layer, 0);
            break;
        case 2:
            pictures_write(job->to, (u8 *)job->from, job->size);
            break;
        case 3:
            map_fill(job->to, (u16 *)job->from, 0, 0, job->size, job->rows, job->layer, 0, job->add);
            break;
        case 100:
            upper.x = 0x300;
            upper.y = 0;
            upper.w = 0x40;
            upper.h = 0xa8;
            DrawSync(0);
            LoadImage(&upper, job->from);
            break;
        case 101:
            lower.x = 0x300;
            lower.y = 0xa8;
            lower.w = 0x40;
            lower.h = 0x58;
            DrawSync(0);
            LoadImage(&lower, job->from);
            break;
        }
        job++;
    }
    g_copy_count = 0;
    if (g_display_change == 1) {
        SetDispMask(1);
        g_display_change = 0;
    } else if (g_display_change == -1) {
        SetDispMask(0);
        g_display_change = 0;
    }
}

/* A picture of tiles into a layer's map: "add" is where the tiles begin; without "from", all of it is that one tile. */
void map_fill(u32 to, u16 *from, u16 column, u16 row, u16 columns, u16 rows, u16 layer, u16 swapped, u32 add) {
    s16 n, k, x, y;
    u32 at;
    u32 whole;
    u16 *next;
    u16 *map;
    u16 tile, clut, cell;
    u32 u, v;
    u32 *wide;
    u16 across, size;
    POLY_FT4 *quad;
    SPRT *sprite;
    DR_MODE *mode;
    for (n = 0; n < 4; n++) {
        for (k = 0; k < 4; k++) {
            if (to >= g_layers[n].maps_at[k] && to < g_layers[n].maps_size + g_layers[n].maps_at[k]) {
                at = to - g_layers[n].maps_at[k];
                if (g_layers[n].two_words) {
                    at >>= 2;
                } else {
                    at >>= 1;
                }
                if (g_layers[n].tile_size == 8) {
                    row += (u16)(at >> 6);
                    column += (u16)(at & 0x3f);
                } else {
                    row += (u16)(at >> 5);
                    column += (u16)(at & 0x1f);
                }
                next = from;
                wide = (u32 *)from;
                if (g_layers[n].tile_size == 8) {
                    across = 32;
                    size = 8;
                } else {
                    size = across = 16;
                }
                if (g_layers[n].mode == 0x20) {
                    across >>= 1;
                }
                for (y = row; y < row + rows; y++) {
                    for (x = column; x < column + columns; x++) {
                        if (y < g_layers[n].rows && x < g_layers[n].columns) {
                            if (g_layers[n].two_words) {
                                if (from) {
                                    whole = *wide + add;
                                } else {
                                    whole = add;
                                }
                                tile = (whole & 0xffff) + add; /* a slip: it is added twice */
                                clut = (whole >> 16) & 0x7f;
                                wide++;
                            } else {
                                if (from) {
                                    if (g_layers[n].map && *next == g_layers[n].map[x + y * g_layers[n].columns]) {
                                        next++;
                                        continue;
                                    }
                                    if (swapped) {
                                        cell = *next;
                                        cell = (cell >> 8) | (cell << 8);
                                        if (g_layers[n].mode == 0x20) {
                                            cell >>= 1;
                                        }
                                        cell &= 0xfff;
                                        cell += (u16)add;
                                    } else {
                                        cell = *next + add;
                                    }
                                    if (g_layers[n].map) {
                                        g_layers[n].map[x + y * g_layers[n].columns] = *next;
                                    }
                                    next++;
                                } else {
                                    cell = add;
                                }
                                for (;;) {      /* once; it keeps the compiler from rearranging the outer loops */
                                    if (g_layers[n].long_numbers == 0) {
                                        tile = cell & 0x3ff;
                                    } else {
                                        tile = cell & 0xfff;
                                    }
                                    if (g_layers[n].mode == 0) {
                                        clut = cell >> (((g_layers[n].clut_bank >> 1) & 0x70) + 12);
                                    } else {
                                        clut = (cell >> 12) * 16;
                                    }
                                    break;
                                }
                            }
                            for (;;) {      /* once; it keeps the compiler from rearranging the outer loops */
                                if (g_layers[n].quads) {
                                    quad = &g_layers[n].quads[x + y * g_layers[n].columns];
                                    SetSemiTrans(quad, g_layers[n].see_through);
                                    if (g_layers[n].tile_size != 8) {
                                        if (g_layers[n].mode == 0x20) {
                                            quad->tpage = g_layers[n].pages[tile >> 5];
                                            u = g_image_places[(tile >> 5) + (n * 12 + 0x300)].u;
                                            v = g_image_places[(tile >> 5) + (n * 12 + 0x300)].v;
                                            tile &= 0x1f;
                                        } else {
                                            quad->tpage = g_layers[n].pages[tile >> 6];
                                            u = g_image_places[(tile >> 6) + (n * 12 + 0x300)].u;
                                            v = g_image_places[(tile >> 6) + (n * 12 + 0x300)].v;
                                            tile &= 0x3f;
                                        }
                                    } else {
                                        if (g_layers[n].mode == 0x20) {
                                            quad->tpage = g_layers[n].pages[tile >> 7];
                                            u = g_image_places[(tile >> 7) + (n * 12 + 0x300)].u;
                                            v = g_image_places[(tile >> 7) + (n * 12 + 0x300)].v;
                                            tile &= 0x7f;
                                        } else {
                                            quad->tpage = g_layers[n].pages[tile >> 8];
                                            u = g_image_places[(tile >> 8) + (n * 12 + 0x300)].u;
                                            v = g_image_places[(tile >> 8) + (n * 12 + 0x300)].v;
                                            tile &= 0xff;
                                        }
                                    }
                                    setUV4(quad, u + size * (tile % across), v + size * (tile / across),
                                           size + (u + size * (tile % across)) - 1, v + size * (tile / across),
                                           u + size * (tile % across), size + (v + size * (tile / across)) - 1,
                                           size + (u + size * (tile % across)) - 1, size + (v + size * (tile / across)) - 1);
                                    quad->clut = GetClut((clut & 15) * 16 + 0x200, (clut >> 4) + 0xf0);
                                } else {
                                    sprite = &g_layers[n].sprites[x + y * g_layers[n].columns];
                                    mode = &g_layers[n].modes[x + y * g_layers[n].columns];
                                    SetSemiTrans(sprite, g_layers[n].see_through);
                                    if (g_layers[n].tile_size != 8) {
                                        tile >>= 1;
                                        if (g_layers[n].mode == 0x20) {
                                            setDrawPage(mode, g_layers[n].pages[tile >> 5]);
                                            u = g_image_places[(tile >> 5) + (n * 12 + 0x300)].u;
                                            v = g_image_places[(tile >> 5) + (n * 12 + 0x300)].v;
                                            tile &= 0x1f;
                                        } else {
                                            setDrawPage(mode, g_layers[n].pages[tile >> 6]);
                                            u = g_image_places[(tile >> 6) + (n * 12 + 0x300)].u;
                                            v = g_image_places[(tile >> 6) + (n * 12 + 0x300)].v;
                                            tile &= 0x3f;
                                        }
                                    } else {
                                        if (g_layers[n].mode == 0x20) {
                                            setDrawPage(mode, g_layers[n].pages[tile >> 7]);
                                            u = g_image_places[(tile >> 7) + (n * 12 + 0x300)].u;
                                            v = g_image_places[(tile >> 7) + (n * 12 + 0x300)].v;
                                            tile &= 0x7f;
                                        } else {
                                            setDrawPage(mode, g_layers[n].pages[tile >> 8]);
                                            u = g_image_places[(tile >> 8) + (n * 12 + 0x300)].u;
                                            v = g_image_places[(tile >> 8) + (n * 12 + 0x300)].v;
                                            tile &= 0xff;
                                        }
                                    }
                                    setUV0(sprite, u + size * (tile % across), v + size * (tile / across));
                                    sprite->clut = GetClut((clut & 15) * 16 + 0x200, (clut >> 4) + 0xf0);
                                }
                                break;
                            }
                        } else {
                            next++;
                            wide++;
                        }
                    }
                }
                return;
            }
        }
    }
}

/* Pictures for whichever layer keeps them at that address, a texture page (8192 bytes) at a time. */
void pictures_write(u32 to, u8 *from, u32 size) {
    s16 n, k;
    s32 at, before, after;
    for (n = 0; n < 4; n++) {
        if (to >= g_layers[n].pictures_at && to <= g_layers[n].pictures_at + g_layers[n].pictures_size) {
            at = to - g_layers[n].pictures_at;
            before = at & 0x1fff;
            if (size < before) {
                before = size;
                after = 0;
            } else {
                after = (size - before) & 0x1fff;
            }
            if (before) {
                tiles_write(n, at, from, before);
                from += before;
            }
            for (k = 0; k < (size - before - after) >> 13; k++) {
                tiles_write(n, at + before + k * 0x2000, from, 0x2000);
                from += 0x2000;
            }
            if (after) {
                tiles_write(n, at + before + k * g_layers[n].page_size, from, after);
            }
            break;
        }
    }
}

/* Tiles of a layer's map that have changed. A tile's number and its colors share one or two words. */
void map_write(u32 to, u16 *from, u16 column, u16 row, u16 columns, u16 rows, u16 layer, u16 a7) {
    s16 n, k, x, y;
    u32 at;
    u16 *next;
    u16 tile, clut;
    u32 u, v;
    u32 *wide;
    POLY_FT4 *quad;
    SPRT *sprite;
    DR_MODE *mode;
    s32 page;
    s32 index;
    for (n = 0; n < 4; n++) {
        for (k = 0; k < 4; k++) {
            if (to >= g_layers[n].maps_at[k] && to <= g_layers[n].maps_size + g_layers[n].maps_at[k]) {
                at = to - g_layers[n].maps_at[k];
                if (g_layers[n].two_words) {
                    at >>= 2;
                } else {
                    at >>= 1;
                }
                if (g_layers[n].tile_size == 8) {
                    row += (u16)(at >> 6);
                    column += (u16)(at & 0x3f);
                } else {
                    row += (u16)(at >> 5);
                    column += (u16)(at & 0x1f);
                }
                next = from;
                wide = (u32 *)from;
                for (y = row; y < row + rows; y++) {
                    for (x = column; x < column + columns; x++) {
                        if (y < g_layers[n].rows && x < g_layers[n].columns) {
                            if (g_layers[n].two_words) {
                                tile = (u16)(*wide & 0xffff);
                                clut = (*wide >> 16) & 0x7f;
                                wide++;
                            } else {
                                if (g_layers[n].map && *next == g_layers[n].map[x + y * g_layers[n].columns]) {
                                    next++;
                                    continue;
                                }
                                if (g_layers[n].long_numbers == 0) {
                                    tile = *next & 0x3ff;
                                } else {
                                    tile = *next & 0xfff;
                                }
                                if (g_layers[n].mode == 0) {
                                    clut = *next >> (((g_layers[n].clut_bank >> 1) & 0x70) + 12);
                                } else {
                                    clut = (*next >> 12) * 16;
                                }
                                if (g_layers[n].map) {
                                    g_layers[n].map[x + y * g_layers[n].columns] = *next;
                                }
                                next++;
                            }
                            for (;;) {      /* once; it keeps the compiler from rearranging the outer loops */
                                index = (page = tile >> 8) + (n * 12 + 0x300);
                                u = g_image_places[index].u;
                                v = g_image_places[index].v;
                                if (g_layers[n].quads) {
                                    quad = &g_layers[n].quads[x + y * g_layers[n].columns];
                                    SetSemiTrans(quad, g_layers[n].see_through);
                                    quad->tpage = g_layers[n].pages[page];
                                    tile &= 0xff;
                                    if (g_layers[n].tile_size == 8) {
                                        setUVWH(quad, u + (tile & 31) * 8, v + tile / 32 * 8, 7, 7);
                                    } else {
                                        setUVWH(quad, u + (tile & 15) * 16, v + tile / 16 * 16, 15, 15);
                                    }
                                    quad->clut = GetClut((clut & 15) * 16 + 0x200, (clut >> 4) + 0xf0);
                                } else {
                                    sprite = &g_layers[n].sprites[x + y * g_layers[n].columns];
                                    mode = &g_layers[n].modes[x + y * g_layers[n].columns];
                                    SetSemiTrans(sprite, g_layers[n].see_through);
                                    setDrawPage(mode, g_layers[n].pages[page]);
                                    tile &= 0xff;
                                    if (g_layers[n].tile_size == 8) {
                                        setUV0(sprite, u + (tile & 31) * 8, v + tile / 32 * 8);
                                    } else {
                                        setUV0(sprite, u + (tile & 15) * 16, v + tile / 16 * 16);
                                    }
                                    sprite->clut = GetClut((clut & 15) * 16 + 0x200, (clut >> 4) + 0xf0);
                                }
                                break;
                            }
                        } else {
                            next++;
                            wide++;
                        }
                    }
                }
                return;
            }
        }
    }
}
