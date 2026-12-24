#include "globals.h"

/* Building the picture layers: each is a sheet of small tiles, as on the Saturn. */

extern __declspec(data) ImagePlace g_image_places[];
extern __declspec(data) u32 g_layer_pictures_at[12];
extern u16 g_spare_next;
extern u16 g_layer_last;
extern SPRT *g_layer_sprites_next;                                /* what is left of the room for sprites */
extern DR_MODE *g_layer_modes_next;
extern u16 image_page(s32 index, s32 blend);
extern void image_set_mode(s32 index, u16 mode);
extern void ClearOTag(u32 *table, s32 count);

#define FIRST_LAYER_IMAGE 0x300
#define FIRST_SPARE_IMAGE 0x330

/* Finds the texture pages that hold a layer's pictures; what was put there is known by its Saturn address. */
void layer_find_pictures(u16 layer, u32 address, u32 size) {
    s32 n, k, spare, image;
    s32 count = (g_layers[layer].pictures_size + g_layers[layer].page_size - 1) / g_layers[layer].page_size;
    switch (g_layers[layer].mode) {
    case 0:
    case 8:
        break;
    case 0x20:
        count *= 2;
        break;
    default:
        return;
    }
    for (n = 0; n < 12; n++) {
        if (address == g_layer_pictures_at[n]) {
            for (k = 0; k < count; k++) {
                g_layer_pictures_at[n + k] = address;
                g_image_places[layer * 12 + FIRST_LAYER_IMAGE + k] = g_image_places[n + FIRST_SPARE_IMAGE + k];
                image_set_mode(layer * 12 + FIRST_LAYER_IMAGE + k, g_layers[layer].mode);
                g_layers[layer].pages[k] = image_page(layer * 12 + FIRST_LAYER_IMAGE + k, g_layers[layer].blend);
            }
            break;
        }
    }
    if (n >= 12) {
        for (k = 0; k < count; k++) {
            g_layer_pictures_at[g_spare_next + k] = address;
            g_image_places[layer * 12 + FIRST_LAYER_IMAGE + k] = g_image_places[g_spare_next + FIRST_SPARE_IMAGE + k];
            image_set_mode(layer * 12 + FIRST_LAYER_IMAGE + k, g_layers[layer].mode);
            g_layers[layer].pages[k] = image_page(layer * 12 + FIRST_LAYER_IMAGE + k, g_layers[layer].blend);
        }
        g_spare_next += count;
    }
}

/* Does nothing. */
void layer_moved(s32 layer, u32 pictures_at, u32 pictures_size, u32 pictures_before) {
}

/* Lays out the tiles of a layer. */
s32 layer_build(u16 layer) {
    s16 x, y;
    SPRT *sprite;
    POLY_FT4 *quad;
    ClearOTag(g_layers[layer].order, 2);
    layer_find_pictures(layer, g_layers[layer].pictures_at, g_layers[layer].pictures_size);
    g_layers[layer].priority = 0;
    if (g_layers[layer].map) {
        for (y = 0; y < g_layers[layer].rows; y++) {
            for (x = 0; x < g_layers[layer].columns; x++) {
                g_layers[layer].map[x + y * g_layers[layer].columns] = 0xffff;
            }
        }
    }
    if (g_layers[layer].quads) {
        if (g_layers[layer].tile_size == 8) {
            for (y = 0; y < g_layers[layer].rows; y++) {
                for (x = 0; x < g_layers[layer].columns; x++) {
                    quad = &g_layers[layer].quads[x + y * g_layers[layer].columns];
                    setPolyFT4(quad);
                    quad->x2 = quad->x0 = x * 8;
                    quad->x3 = quad->x1 = x * 8 + 8;
                    quad->y1 = quad->y0 = y * 8;
                    quad->y3 = quad->y2 = y * 8 + 8;
                    AddPrim(g_layers[layer].order, quad);
                }
            }
        } else {
            for (y = 0; y < g_layers[layer].rows; y++) {
                for (x = 0; x < g_layers[layer].columns; x++) {
                    quad = &g_layers[layer].quads[x + y * g_layers[layer].columns];
                    setPolyFT4(quad);
                    quad->x2 = quad->x0 = x * 16;
                    quad->x3 = quad->x1 = x * 16 + 16;
                    quad->y1 = quad->y0 = y * 16;
                    quad->y3 = quad->y2 = y * 16 + 16;
                    AddPrim(g_layers[layer].order, quad);
                }
            }
        }
    } else {
        AddPrim(g_layers[layer].order, &g_layers[layer].env_after);
        if (g_layers[layer].tile_size == 8) {
            for (y = 0; y < g_layers[layer].rows; y++) {
                for (x = 0; x < g_layers[layer].columns; x++) {
                    sprite = &g_layers[layer].sprites[x + y * g_layers[layer].columns];
                    setSprt8(sprite);
                    setRGB0(sprite, 0x80, 0x80, 0x80);
                    setXY0(sprite, x * 8 + 8, y * 8 + 8);
                    setDrawPage(&g_layers[layer].modes[x + y * g_layers[layer].columns], g_layers[layer].pages[0]);
                    AddPrim(g_layers[layer].order, sprite);
                    AddPrim(g_layers[layer].order, &g_layers[layer].modes[x + y * g_layers[layer].columns]);
                }
            }
        } else {
            for (y = 0; y < g_layers[layer].rows; y++) {
                for (x = 0; x < g_layers[layer].columns; x++) {
                    sprite = &g_layers[layer].sprites[x + y * g_layers[layer].columns];
                    setSprt16(sprite);
                    setRGB0(sprite, 0x80, 0x80, 0x80);
                    setXY0(sprite, x * 16 + 8, y * 16 + 8);
                    setDrawPage(&g_layers[layer].modes[x + y * g_layers[layer].columns], g_layers[layer].pages[0]);
                    AddPrim(g_layers[layer].order, sprite);
                    AddPrim(g_layers[layer].order, &g_layers[layer].modes[x + y * g_layers[layer].columns]);
                }
            }
        }
        AddPrim(g_layers[layer].order, &g_layers[layer].env_before);
    }
    g_layer_last = layer;
}

void layer_setup(u16 layer, LayerSetup *setup) {
    s16 n;
    u32 pictures_before = g_layers[layer].pictures_at;
    g_layers[layer].blend = setup->blend;
    g_layers[layer].shown = setup->shown;
    g_layers[layer].tile_count = setup->tile_count;
    switch (setup->colors) {
    case 0:
        g_layers[layer].mode = 0;
        g_layers[layer].pictures_size = (setup->tile_count & 0x7fff) * 32;
        g_layers[layer].page_size = 0x2000;
        break;
    case 1:
        g_layers[layer].mode = 0x20;
        g_layers[layer].pictures_size = (setup->tile_count & 0x7fff) * 64;
        g_layers[layer].page_size = 0x4000;
        break;
    default:
        g_layers[layer].mode = 0x28;
        g_layers[layer].pictures_size = (setup->tile_count & 0x7fff) * 128;
        g_layers[layer].page_size = 0x8000;
        break;
    }
    if (setup->big_tiles == 0) {
        g_layers[layer].tile_size = 8;
        g_layers[layer].maps_size = 0x2000;
    } else {
        g_layers[layer].tile_size = 16;
        g_layers[layer].maps_size = 0x800;
    }
    if (setup->one_word == 0) {
        g_layers[layer].two_words = 1;
        g_layers[layer].maps_size *= 2;
    } else {
        g_layers[layer].two_words = 0;
    }
    g_layers[layer].long_numbers = setup->long_numbers;
    g_layers[layer].clut_bank = setup->pictures;
    if (setup->one_word == 0) {
        g_layers[layer].pictures_at = 0x25e00000;
    } else if (setup->colors == 0) {
        if (setup->long_numbers == 0) {
            g_layers[layer].pictures_at = ((setup->pictures & 0x1f) << 15) + 0x25e00000;
        } else {
            g_layers[layer].pictures_at = ((setup->pictures & 0x1c) << 15) + 0x25e00000;
        }
    } else if (setup->long_numbers == 0) {
        g_layers[layer].pictures_at = ((setup->pictures & 0x1c) << 15) + 0x25e00000;
    } else {
        g_layers[layer].pictures_at = ((setup->pictures & 0x10) << 15) + 0x25e00000;
    }
    layer_moved(layer, g_layers[layer].pictures_at, g_layers[layer].pictures_size, pictures_before);
    for (n = 0; n < 4; n++) {
        g_layers[layer].maps_at[n] = setup->maps_at[n];
    }
    if (setup->big_tiles == 0) {
        g_layers[layer].columns = setup->columns;
        g_layers[layer].rows = setup->rows;
    } else {
        g_layers[layer].columns = setup->columns / 2;
        g_layers[layer].rows = setup->rows / 2;
    }
    if (setup->quads) {
        g_layers[layer].quads = setup->quads;
    } else {
        if (setup->sprites) {
            g_layers[layer].sprites = setup->sprites;
        } else {
            g_layers[layer].sprites = g_layer_sprites_next;
            g_layer_sprites_next += g_layers[layer].columns * g_layers[layer].rows;
        }
        if (setup->modes) {
            g_layers[layer].modes = setup->modes;
        } else {
            g_layers[layer].modes = g_layer_modes_next;
            g_layer_modes_next += g_layers[layer].columns * g_layers[layer].rows;
        }
    }
    g_layers[layer].map = setup->map;
    layer_build(layer);
}
