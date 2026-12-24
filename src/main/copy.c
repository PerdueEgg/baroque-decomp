#include "globals.h"

/* The Saturn's video memory: what the game "copies" there is put on a list, and carried out when a frame is drawn. */

/* What there is to copy. 32 at a time. */
typedef struct {
    u16 kind;                   /* 0x00: 0 = to nowhere, 1 = pictures, 2 = a map, 3 = part of a picture, 100, 101 = text */
    s16 layer, part;
    u16 at;                     /* 0x06: how far in */
    void *from;
    u32 to;                     /* 0x0c: the Saturn's address */
    s32 size;                   /* 0x10; for a part of a picture: the three things given */
    s32 rows, add;
} CopyJob;

extern __declspec(data) ImagePlace g_image_places[];
extern __declspec(data) CopyJob g_copy_jobs[32];
extern __declspec(data) u16 g_pictures_there[];
extern __declspec(data) u16 g_priority_depths[8];
extern __declspec(data) s32 g_layer_pictures_at[12];
extern __declspec(data) s16 g_fade_colors[][3];
extern u16 g_fade_layers[2];
extern u16 g_copy_count, g_spare_next;
extern s16 g_font_changed;
extern __declspec(data) u8 g_layer_sprites[], g_layer_modes[];
extern u8 *g_layer_sprites_next, *g_layer_modes_next;
extern void image_set_place(u16 x, u16 y);

/* Where a tile of a layer is; returns its color table. */
u16 layer_find_tile(s32 layer, u32 tile, u16 *x, u16 *y, u16 *u, u16 *v) {
    u32 picture;
    s32 index;
    switch (g_layers[layer].mode) {
    case 0:
    case 8:
        picture = tile >> 8;
        break;
    case 0x20:
        picture = tile >> 7;
        break;
    }
    index = picture + (layer * 12 + 0x300);
    *x = g_image_places[index].x;
    *y = g_image_places[index].y;
    *u = g_image_places[index].u;
    *v = g_image_places[index].v;
    return g_layers[layer].pages[picture];
}

void image_mark_place(void) {
    ImagePlace *place = &g_image_places[g_spare_next + 0x330];
    image_set_place(place->x, place->y);
}

s32 vram_copy(s32 to, void *from, s32 size) {
    CopyJob *job;
    s16 layer;
    s16 part;
    u32 address;
    if (g_copy_count >= 32) {
        return 0;
    }
    job = &g_copy_jobs[g_copy_count];
    job->kind = 0;
    address = to;
    job->from = from;
    job->to = to;
    for (layer = 0; layer < 4; layer++) {
        for (part = 0; part < 4; part++) {
            if (address >= g_layers[layer].maps_at[part] && address <= g_layers[layer].maps_size + g_layers[layer].maps_at[part]) {
                job->kind = 1;
                job->layer = layer;
                job->part = part;
                job->at = 0;
                job->size = size;
                if (g_layers[layer].two_words) {
                    job->at >>= 2;
                    job->size >>= 2;
                } else {
                    job->at >>= 1;
                    job->size >>= 1;
                }
                break;
            }
            if (job->kind) {
                break;
            }
        }
        if (job->kind) {
            break;
        }
        if (address >= g_layers[layer].pictures_at && address <= g_layers[layer].pictures_at + g_layers[layer].pictures_size) {
            if (address == 0x25e00000) {
                job->kind = 100;
            } else if (address == 0x25e05400) {
                job->kind = 101;
            } else {
                job->kind = 2;
            }
            job->layer = layer;
            job->at = address - g_layers[layer].pictures_at;
            job->size = size;
            break;
        }
    }
    g_copy_count++;
    return 1;
}

s32 vram_copy_part(s32 to, void *from, s32 a2, s32 a3, s32 a4) {
    CopyJob *job = &g_copy_jobs[g_copy_count];
    s16 layer, part;
    u32 address;
    job->kind = 0;
    job->from = from;
    address = to;
    job->to = to;
    for (layer = 0; layer < 4; layer++) {
        for (part = 0; part < 4; part++) {
            if (address >= g_layers[layer].maps_at[part] && address <= g_layers[layer].maps_size + g_layers[layer].maps_at[part]) {
                job->kind = 3;
                job->layer = layer;
                job->part = part;
                job->at = address - g_layers[layer].maps_at[part];
                job->size = a2;
                job->rows = a3;
                job->add = a4;
                break;
            }
        }
        if (job->kind) {
            break;
        }
    }
    g_copy_count++;
}

void picture_room_clear(ImagePlace *picture) {
    picture->room->used_y = 0;
    picture->room->used_x = 0;
    picture->room->row_width = 0;
    picture->room->count = 0;
}

/* Which of the things already loaded this is; a new one is added to the list. */
s32 picture_find(ImagePlace *picture, s32 what) {
    s32 i;
    for (i = 0; i < picture->room->count; i++) {
        if (what == g_pictures_there[i]) {
            picture->number = i;
            return i;
        }
    }
    g_pictures_there[i] = what;
    picture->room->count++;
    picture->number = i;
    return i;
}

void layers_init(void) {
    s16 i;
    g_copy_count = 0;
    for (i = 0; i < 4; i++) {
        g_layers[i].shown = 0;
        g_layers[i].see_through = 0;
        g_layers[i].pictures_at = -1;
        g_layers[i].quads = 0;
        g_layers[i].sprites = 0;
        g_layers[i].map = 0;
        g_layers[i].modes = 0;
        g_layers[i].scale_x = g_layers[i].scale_y = 0x1000;
        g_layers[i].scale_x_before = g_layers[i].scale_y_before = 0x7fffffff;
        g_layers[i].center_x = g_layers[i].center_y = 0;
        g_layers[i].x = g_layers[i].y = 0;
        g_layers[i].x_max = g_layers[i].y_max = 0x7fffffff;
    }
    for (i = 0; i < 8; i++) {
        g_priority_depths[i] = i;
    }
    g_layer_sprites_next = g_layer_sprites;
    g_font_changed = 0;
    g_layer_modes_next = g_layer_modes;
    for (i = 0; i < 12; i++) {
        image_load((u16)(0x330 + i), 0, 0, 0x100, 0x40);
        g_layer_pictures_at[i] = -1;
    }
    g_spare_next = 0;
    for (i = 0; i < 2; i++) {
        g_fade_layers[i] = 0;
        g_fade_colors[i][0] = 0x80;
        g_fade_colors[i][1] = 0x80;
        g_fade_colors[i][2] = 0x80;
    }
}

/* As layers_init, but leaves the loaded pictures alone. */
void layers_reset(void) {
    s16 i;
    g_layer_sprites_next = g_layer_sprites;
    g_layer_modes_next = g_layer_modes;
    g_copy_count = 0;
    g_font_changed = 0;
    for (i = 0; i < 4; i++) {
        g_layers[i].shown = 0;
        g_layers[i].see_through = 0;
        g_layers[i].pictures_at = -1;
        g_layers[i].quads = 0;
        g_layers[i].sprites = 0;
        g_layers[i].modes = 0;
        g_layers[i].scale_x = g_layers[i].scale_y = 0x1000;
        g_layers[i].scale_x_before = g_layers[i].scale_y_before = 0x7fffffff;
        g_layers[i].center_x = g_layers[i].center_y = 0;
        g_layers[i].x = g_layers[i].y = 0;
        g_layers[i].x_max = g_layers[i].y_max = 0x7fffffff;
    }
    for (i = 0; i < 8; i++) {
        g_priority_depths[i] = i;
    }
    g_font_changed = 0;
    for (i = 0; i < 12; i++) {
        g_layer_pictures_at[i] = -1;
    }
    g_spare_next = 0;
    for (i = 0; i < 2; i++) {
        g_fade_layers[i] = 0;
        g_fade_colors[i][0] = 0x80;
        g_fade_colors[i][1] = 0x80;
        g_fade_colors[i][2] = 0x80;
    }
}
