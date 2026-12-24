#include "globals.h"

/* Color added to the whole picture or to single layers, and the fades between scenes. */

typedef struct { s32 *place; u8 width, height; u8 pad[2]; } ImageEntry;
typedef struct { s32 cluts; u16 clut_count; ImageEntry *images; u16 image_count; } ImageList;

extern __declspec(data) s16 g_fade_colors[][3];         /* 0x800bdb14: 0x80 = no change */
extern u16 g_fade_layers[2];                            /* 0x80068e4c: the layers that use each color */
extern __declspec(data) Pad g_pad;
extern __declspec(data) u16 g_scene_fade;                     /* 0x800c6ab0 */
extern __declspec(data) void (*g_task)(void);
extern __declspec(data) s32 g_game_flags;
extern void frame_swap(void);
extern void scene_begin(void);
extern void world_update(void);
extern void floor_draw(Vec3 *pos, SVec3 *angle);
extern void display_off(void);
extern void display_on_soon(void);
extern void display_off_soon(void);
extern void layers_hide(u16 layers);
extern void text_erase(u16 x0, u16 y0, u16 x1, u16 y1);
extern void clut_fill(s32 index, s32 color, u16 count);
extern void images_mark(void);
void fade_set_layers(u16 layers, s32 color);
void fade_clear_layers(u16 layers);
void fade_in_update(void);

void layer_setup_clear(LayerSetup *setup) {
    u16 i;
    setup->shown = 0;
    setup->colors = 0;
    setup->unused_90 = 0;
    setup->big_tiles = 0;
    setup->one_word = 0;
    setup->long_numbers = 0;
    setup->pictures = 0;
    setup->unused_a4 = 0;
    setup->unused_9a = 0;
    setup->unused_a6 = 0;
    setup->unused_9c = 0;
    setup->unused_a8 = 0;
    setup->unused_9e = 0;
    for (i = 0; i < 16; i++) {
        setup->maps_at[i] = 0;
        setup->unused_4c[i] = 0;
    }
    setup->tile_count = 0x400;
    setup->modes = 0;
    setup->sprites = 0;
    setup->map = 0;
    setup->quads = 0;
    setup->columns = setup->rows = 64;
    setup->blend = 0;
}

/* Darkens a layer: 0 = as it is, 32 = black. */
void layer_darken(s32 layer, s16 amount) {
    POLY_FT4 *quad;
    SPRT *sprite;
    s32 i;
    amount = (32 - amount) * 4;
    if (amount < 0) {
        amount = 0;
    }
    if (g_layers[layer].quads) {
        quad = g_layers[layer].quads;
        for (i = 0; i < g_layers[layer].columns * g_layers[layer].rows; i++) {
            quad->r0 = amount;
            quad->g0 = amount;
            quad->b0 = amount;
            quad++;
        }
    } else if (g_layers[layer].sprites) {
        sprite = g_layers[layer].sprites;
        for (i = 0; i < g_layers[layer].columns * g_layers[layer].rows; i++) {
            sprite->r0 = amount;
            sprite->g0 = amount;
            sprite->b0 = amount;
            sprite++;
        }
    }
}

void layer_darken_shown(u32 layer, s16 amount) {
    POLY_FT4 *quad;
    SPRT *sprite;
    s32 i;
    amount = (32 - amount) * 4;
    if (amount < 0) {
        amount = 0;
    }
    if (layer < 4 && g_layers[layer].shown) {
        if (g_layers[layer].quads) {
            quad = g_layers[layer].quads;
            for (i = 0; i < g_layers[layer].columns * g_layers[layer].rows; i++) {
                quad->r0 = amount;
                quad->g0 = amount;
                quad->b0 = amount;
                quad++;
            }
        } else {
            sprite = g_layers[layer].sprites;
            for (i = 0; i < g_layers[layer].columns * g_layers[layer].rows; i++) {
                sprite->r0 = amount;
                sprite->g0 = amount;
                sprite->b0 = amount;
                sprite++;
            }
        }
    }
}

/* color: -1 = as the pictures are */
void layer_set_color(s32 layer, s16 color) {
    POLY_FT4 *quad;
    s32 i;
    SPRT *sprite;
    if (layer < 4 && g_layers[layer].shown) {
        if (g_layers[layer].quads) {
            quad = g_layers[layer].quads;
            for (i = 0; i < g_layers[layer].columns * g_layers[layer].rows; i++) {
                if (color >= 0) {
                    quad->r0 = g_fade_colors[color][0];
                    quad->g0 = g_fade_colors[color][1];
                    quad->b0 = g_fade_colors[color][2];
                } else {
                    quad->r0 = 0x80;
                    quad->g0 = 0x80;
                    quad->b0 = 0x80;
                }
                quad++;
            }
        } else {
            sprite = g_layers[layer].sprites;
            for (i = 0; i < g_layers[layer].columns * g_layers[layer].rows; i++) {
                if (color >= 0) {
                    sprite->r0 = g_fade_colors[color][0];
                    sprite->g0 = g_fade_colors[color][1];
                    sprite->b0 = g_fade_colors[color][2];
                } else {
                    sprite->r0 = 0x80;
                    sprite->g0 = 0x80;
                    sprite->b0 = 0x80;
                }
                sprite++;
            }
        }
    }
}

void layers_darken_off(u16 layers) {
    if (layers & 1) {
        layer_darken(0, 0);
        g_layers[0].see_through = 0;
    }
    if (layers & 2) {
        layer_darken(1, 0);
        g_layers[1].see_through = 0;
    }
    if (layers & 4) {
        layer_darken(2, 0);
        g_layers[2].see_through = 0;
    }
    if (layers & 8) {
        layer_darken(3, 0);
        g_layers[3].see_through = 0;
    }
}

void layers_darken_shown(u16 layers, s32 a1) {
    if (layers & 1) {
        layer_darken_shown(0, a1);
    }
    if (layers & 2) {
        layer_darken_shown(1, a1);
    }
    if (layers & 4) {
        layer_darken_shown(2, a1);
    }
    if (layers & 8) {
        layer_darken_shown(3, a1);
    }
}

/* Lets layers (0x40 = the scene itself) use one of the colors. */
void fade_set_layers(u16 layers, s32 color) {
    if (layers & 1) {
        layer_set_color(0, color);
    }
    if (layers & 2) {
        layer_set_color(1, color);
    }
    if (layers & 4) {
        layer_set_color(2, color);
    }
    if (layers & 8) {
        layer_set_color(3, color);
    }
    if (layers & 0x40) {
        g_scroll_743a = color;
        if (g_fade_colors[color][0] < 0x80 || g_fade_colors[color][1] < 0x80 || g_fade_colors[color][2] < 0x80) {
            g_scroll_743a |= 0x10;
        }
    }
    g_fade_layers[color] |= layers;
}

/* Back to the colors as they are. All four layers go by bit 0: a slip in the original. */
void fade_clear_layers(u16 layers) {
    if (layers & 1) {
        layer_set_color(0, -1);
    }
    if (layers & 1) {
        layer_set_color(1, -1);
    }
    if (layers & 1) {
        layer_set_color(2, -1);
    }
    if (layers & 1) {
        layer_set_color(3, -1);
    }
    if (layers & 0x40) {
        g_scroll_743a = 0x100;
    }
    g_fade_layers[0] &= layers ^ 0xffff;
    g_fade_layers[1] &= layers ^ 0xffff;
}

/* -256 = black, 0 = no change, 255 = white */
void fade_set_color(s16 r, s16 g, s16 b) {
    s16 color[3];
    s16 i;
    color[0] = r / 2 + 0x80;
    color[1] = g / 2 + 0x80;
    color[2] = b / 2 + 0x80;
    for (i = 0; i < 3; i++) {
        if (color[i] < 0) {
            color[i] = 0;
        }
        if (color[i] >= 0x100) {
            color[i] = 0xff;
        }
        g_fade_colors[0][i] = color[i];
    }
    fade_set_layers(g_fade_layers[0], 0);
}

void fade_in_start(void) {
    frame_swap();
    draw_set_corner(0xff, 0x15f, 0xdf);
    draw_set_clip(0xfe, 0, 0, 0x15f, 0xdf);
    draw_set_offset(0xfd, 0xb0, 0x70);
    scene_begin();
    world_update();
    floor_draw(&g_camera->pos, &g_camera->angle);
    fade_set_color(-0x100, -0x100, -0x100);
    fade_set_layers(0x4f, 0);
    g_task = fade_in_update;
    g_scene_fade = 0xff00;
    display_off();
}

void fade_in_update(void) {
    display_on_soon();
    g_scene_fade += 0x10;
    if (g_scene_fade) {
        fade_set_color(g_scene_fade, g_scene_fade, g_scene_fade);
        if (g_scene_fade == 0xff10) {
        }
    } else {
        g_task = 0;
        fade_clear_layers(0x4f);
    }
}

void fade_out_update(void) {
    g_scene_fade -= 0x10;
    if (g_scene_fade & 0xff) {
        fade_set_color(g_scene_fade, g_scene_fade, g_scene_fade);
    } else {
        text_erase(0, 0, 0x3f, 0x3f);
        layers_hide(0xf);
        frame_swap();
        frame_draw();
        frame_swap();
        frame_draw();
        g_task = 0;
        g_game_flags |= 0x4000;
        display_off();
        display_off_soon();
        fade_clear_layers(0x4f);
    }
}

/* Reads the pad; an old pad, or none, counts as one whose sticks are at rest. */
void pad_update_sticks(void) {
    s32 kind = pad_get(0, 0);
    if (kind) {
        pad_read(kind, &g_pad);
        if (g_pad.type == 2) {
            g_pad.x = g_pad.y = g_pad.right_x = g_pad.right_y = g_pad.stick_held = g_pad.stick_pressed = g_pad.stick_repeated = 0;
        } else if (g_pad.type != 0x16) {
            g_pad.held = g_pad.pressed = g_pad.repeated = 0;
            g_pad.x = g_pad.y = g_pad.right_x = g_pad.right_y = g_pad.stick_held = g_pad.stick_pressed = g_pad.stick_repeated = 0;
        }
    } else {
        g_pad.held = g_pad.pressed = g_pad.repeated = 0;
        g_pad.x = g_pad.y = g_pad.right_x = g_pad.right_y = g_pad.stick_held = g_pad.stick_pressed = g_pad.stick_repeated = g_pad.type = 0;
    }
}

/* Loads the pictures of a list, numbered from "first", and their color tables. */
void images_load(ImageList *list, u32 file, u16 first, s32 clut) {
    ImageEntry *image;
    u16 left;
    clut_load(clut, (void *)(list->cluts + file), list->clut_count);
    image = list->images;
    left = list->image_count;
    do {
        image_load(first, (void *)((u32)image->place + file), 8, image->width, image->height);
        image++;
        first++;
    } while (--left);
}

/* Reserves room for the game's own pictures. */
void images_reserve(void) {
    u16 i;
    for (i = 0; i < 14; i++) {
        image_load((u16)(0x26f + i), 0, 8, 0x80, 0x80);
    }
    for (i = 0; i < 14; i++) {
        image_load((u16)(0x27d + i), 0, 8, 0x80, 0x80);
    }
    for (i = 0; i < 8; i++) {
        image_load((u16)(0x6f + i), 0, 8, 0x80, 0x80);
    }
    clut_fill(0, 0x421, 8);
    images_mark();
}
