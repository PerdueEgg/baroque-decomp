#define colors_load colors_load_elsewhere
#include "globals.h"
#include "model.h"
#undef colors_load

/* The pictures of a floor, and the models that use them. */

#define FLOOR_CLUTS 0x85
#define FLOOR_IMAGES 0x299

extern __declspec(data) ImagePlace g_image_places[];
extern void clut_load(s32 index, void *src, u16 count);
extern void images_back_to_mark(void);
extern void image_mark_place(void);

/* Decimal digits, one to a byte; count - 1 zeros first. */
void number_to_digits(u32 number, u8 *digits, s32 count) {
    u16 n;
    u32 rest;
    for (n = 0; n < count - 1; n++) {
        *digits = 0;
        digits++;
    }
    while (number > 9) {
        rest = number;
        number /= 10;
        *digits = rest - number * 10;
        digits--;
    }
    *digits = number;
}

void models_find_images(FloorModels *models) {
    s32 n, k;
    TexturedModel *model;
    TexturedFace *face;
    ImagePlace *image;
    u32 clut;
    u16 swap;
    for (n = 0; n < models->count; n++) {
        model = models->parts[n].model;
        face = model->faces;
        for (k = 0; k < model->face_count; k++, face++) {
            if (!(face->flags & 0x2000)) {
                image = &g_image_places[face->page + FLOOR_IMAGES];
                clut = (u32)face->clut + FLOOR_CLUTS;
                face->clut = GetClut((clut & 0x1f) * 16, (clut >> 5) + 0xf0);
                if ((face->mode & 7) == 3 || (face->mode & 7) == 7) {
                    face->page = GetTPage(0, 1, image->x, image->y);
                    face->clut |= 0x80000000;
                } else if ((face->mode & 7) == 1 || (face->mode & 7) == 6) {
                    face->page = GetTPage(0, 0, image->x, image->y);
                    face->clut |= 0x80000000;
                } else if (face->mode & 0x100) {
                    face->page = GetTPage(0, 0, image->x, image->y);
                    face->clut |= 0x80000000;
                } else {
                    face->page = GetTPage(0, 0, image->x, image->y);
                }
                face->u0 = image->u;
                face->v0 = image->v;
                face->u1 = image->u + image->width - 1;
                face->v1 = image->v;
                face->u2 = image->u;
                face->v2 = image->v + image->height - 1;
                face->u3 = image->u + image->width - 1;
                face->v3 = image->v + image->height - 1;
                if (face->flags & 0x10) {
                    swap = face->u0;
                    face->u0 = face->u1;
                    face->u1 = swap;
                    swap = face->u2;
                    face->u2 = face->u3;
                    face->u3 = swap;
                }
                if (face->flags & 0x20) {
                    swap = face->v0;
                    face->v0 = face->v2;
                    face->v2 = swap;
                    swap = face->v1;
                    face->v1 = face->v3;
                    face->v3 = swap;
                }
                face->flags |= 0x2000;
            }
        }
    }
}

void floor_models_find_images(FloorData *floor) {
    FloorModels *models;
    for (models = floor->models_a; models->parts; models++) {
        models_find_images(models);
    }
    for (models = floor->models_b; models->parts; models++) {
        models_find_images(models);
    }
}

/* Loads the floor's color tables and pictures from the file at 0x80181800. */
void floor_images_load(FloorData *floor) {
    FloorImage *image;
    ImagePlace *place;
    u16 left;
    images_back_to_mark();
    image_mark_place();
    clut_load(FLOOR_CLUTS, (void *)(floor->cluts + 0x80181800), floor->clut_count);
    image = floor->images;
    left = floor->image_count;
    place = &g_image_places[FLOOR_IMAGES];
    do {
        place->mode = 8;
        place->width = image->width;
        place->height = image->height;
        image_load(floor->image_count + FLOOR_IMAGES - left, (void *)(image->at + 0x80181800), place->mode, place->width, place->height);
        place++;
        image++;
    } while (--left);
    floor_models_find_images(floor);
}

/* Colors for the text and the gauges: a stretch of color tables, 256 colors to a line. */
void colors_load(u16 at, void *colors, u16 left, s32 a3) {
    u16 *from = colors;
    RECT area;
    u16 x, line, lines;
    s32 room;
    x = at % 256;
    line = at / 256;
    if (x) {
        if ((room = 0x100 - x) >= left) {
            area.x = x + 0x200;
            area.y = line + 0xf0;
            area.w = left;
            area.h = 1;
            LoadImage(&area, from);
            DrawSync(0);
            return;
        }
        area.x = x + 0x200;
        area.y = line + 0xf0;
        area.w = room;
        area.h = 1;
        LoadImage(&area, from);
        from += room;
        left -= room;
        at += room;
    }
    lines = left / 256;
    line = at / 256;
    if (left >= 256) {
        area.x = 0x200;
        area.y = line + 0xf0;
        area.w = 0x100;
        area.h = lines;
        LoadImage(&area, from);
        from += lines << 8;
        line += lines;
    }
    left &= 0xff;
    if (left) {
        area.x = 0x200;
        area.y = line + 0xf0;
        area.w = left;
        area.h = 1;
        LoadImage(&area, from);
    }
}
