#define image_load image_load_elsewhere
#include "globals.h"
#undef image_load

/* Loading pictures, and finding room for them in video memory. */

/* A column of video memory in which pictures are put one below the other. */
typedef struct { s16 x, y, width, used; } VramSpan;

/* Where in its texture pages a small picture belongs. */
typedef struct { u32 at : 20; u32 u : 4; u32 v : 7; u32 page : 1; } PartPlace;

extern __declspec(data) ImagePlace g_image_places[];
extern __declspec(data) VramSpan g_spans[];
extern u16 g_span_y, g_span_x, g_span_count;
extern u16 g_first_image, g_page_next_x, g_image_room;
extern u16 g_images_y, g_images_x;

/* Without a size, the picture is another name for the one loaded last. */
void image_load(u16 index, void *src, u16 mode, u16 width, u16 height) {
    s16 span, i, shift, column, w, room, used;
    s32 left;
    RECT area;
    if (width == 0 || height == 0) {
        g_image_places[index] = g_image_places[g_image_room];
        g_image_places[index].room = &g_image_places[g_image_room];
        return;
    }
    g_image_room = index;
    g_image_places[index].room = &g_image_places[index];
    g_image_places[index].pages = &g_image_places[index];
    if ((mode & 0x38) == 8 || (mode & 0x38) == 0) {
        w = width / 4;
        column = 64;
        shift = 4;
    } else if ((mode & 0x38) == 0x20 || (mode & 0x38) == 0x28) {
        w = width / 2;
        column = 128;
        shift = 2;
    } else {
        w = width;
        column = 256;
        shift = 1;
    }
    if (w > 48) {
        room = w;
    } else if (w > 32) {
        room = w;
    } else if (w > 24) {
        room = 32;
    } else if (w > 20) {
        room = 24;
    } else if (w > 16) {
        room = 20;
    } else if (w > 12) {
        room = 16;
    } else if (w > 8) {
        room = 12;
    } else if (w > 6) {
        room = 8;
    } else if (w > 4) {
        room = 6;
    } else if (w > 2) {
        room = 4;
    } else {
        room = 2;
    }
    span = g_span_count;
    for (i = 0; i < g_span_count; i++) {
        if (room == g_spans[i].width && height + g_spans[i].used <= 256) {
            span = i;
            break;
        }
    }
    if (span == g_span_count) {
        for (i = 0; i < g_span_count; i++) {
            if (w >= g_spans[i].width / 2 + g_spans[i].width / 4 && g_spans[i].width >= w && height + g_spans[i].used <= 256) {
                span = i;
                break;
            }
        }
    }
    if (span == g_span_count && g_page_next_x + room <= 1024) {
        g_spans[span].x = g_page_next_x;
        g_spans[span].y = 0;
        g_spans[span].width = room;
        g_spans[span].used = 0;
        g_span_count++;
        g_page_next_x += room;
    }
    if (span == g_span_count) {
        if (g_span_x + room >= 1024) {
            if (g_span_y < 256) {
                g_page_next_x = g_span_x;
                g_span_x = g_first_image;
                g_span_y = 256;
            } else {
                for (i = 0; i < g_span_count; i++) {
                    if (g_spans[i].width >= w && height + g_spans[i].used <= 256) {
                        span = i;
                        break;
                    }
                }
                if (span == g_span_count) {
                    used = left = 0;
                    for (i = g_span_count - 1; i >= 0; i--) {
                        if (used < g_spans[i].used) {
                            used = g_spans[i].used;
                        }
                        if (used + height <= 256 && room + g_spans[i].x <= 1024) {
                            g_spans[span].x = g_spans[i].x;
                            g_spans[span].y = used;
                            g_spans[span].width = room;
                            g_spans[span].used = used;
                            g_span_count++;
                            break;
                        }
                    }
                    if (span == g_span_count) {
                        g_span_x = g_images_x;
                        g_span_y = g_images_y;
                    }
                }
            }
        } else {
            if (column - g_span_x % column < room) {
                g_span_x += column - g_span_x % column;
            }
        }
        if (span == g_span_count) {
            g_spans[span].x = g_span_x;
            g_spans[span].y = g_span_y;
            g_spans[span].width = room;
            g_spans[span].used = 0;
            g_span_count++;
            g_span_x += room;
        }
    }
    g_image_places[index].mode = mode;
    g_image_places[index].width = width;
    g_image_places[index].room_x = width;
    g_image_places[index].height = height;
    g_image_places[index].room_y = height;
    g_image_places[index].x = g_spans[span].x - g_spans[span].x % column;
    g_image_places[index].u = shift * (g_spans[span].x % column);
    g_image_places[index].y = g_spans[span].y + g_spans[span].used - (g_spans[span].y + g_spans[span].used) % 256;
    g_image_places[index].v = (g_spans[span].y + g_spans[span].used) % 256;
    g_spans[span].used += (s16)height;
    if (src) {
        area.x = g_spans[span].x;
        area.y = g_image_places[index].y + g_image_places[index].v;
        area.w = w;
        area.h = height;
        LoadImage(&area, src);
    }
    g_image_places[index].u2 = g_image_places[index].u;
    g_image_places[index].v2 = g_image_places[index].v;
}

/* Puts a small picture into the room of another, or, with its own place given, where it belongs. Returns 0 when there
 * is no room left. */
s32 image_part_load(ImagePlace *image, u32 base, s32 at, u16 width, u16 height, u16 fixed) {
    PartPlace place;
    RECT area;
    ImagePlace *page;
    u16 x, y;
    u32 offset;
    u16 w = width;
    u16 left, below;
    switch (image->mode & 0x38) {
    case 0:
    case 8:
        width = (width + 3) >> 2;
        x = (u16)(image->room->x + ((image->room->u + 3) >> 2));
        break;
    case 0x20:
        width = (width + 1) >> 1;
        x = (u16)(image->room->x + ((image->room->u + 1) >> 1));
        break;
    default:
        x = (u16)(image->room->x + image->room->u);
        break;
    }
    if (fixed) {
        *(s32 *)&place = at;
        page = &image->pages[place.page];
        image->y = page->y;
        image->x = page->x;
        image->u = page->u2 + place.u * 8;
        image->v = page->v2 + place.v;
        switch (image->mode & 0x38) {
        case 0:
        case 8:
            offset = image->u >> 2;
            break;
        case 0x20:
            offset = image->u >> 1;
            break;
        }
        area.x = page->x + offset;
        area.y = page->y + image->v;
        area.w = width;
        area.h = height;
        LoadImage(&area, (void *)(base + place.at));
    } else {
        y = (u16)(image->room->y + image->room->v);
        base += at;
        left = image->room->room_x - image->room->used_x;
        below = image->room->room_y - image->room->used_y;
        if (below >= height) {
            if (image->room->row_width < width) {
                image->room->used_x += (u16)(width - image->room->row_width);
                image->room->row_width = width;
            }
        } else if (left >= width) {
            image->room->used_x += width;
            image->room->row_width = width;
            image->room->used_y = 0;
        } else {
            return 1;
        }
        image->room->used_y += height;
        area.x = x + image->room->used_x - width;
        area.y = y + image->room->used_y - height;
        area.w = width;
        area.h = height;
        LoadImage(&area, (void *)base);
        image->u = x + image->room->used_x - width - image->x;
        image->v = y + image->room->used_y - height - image->y;
        switch (image->mode & 0x38) {
        case 0:
        case 8:
            image->u *= 4;
            break;
        case 0x20:
            image->u *= 2;
            break;
        }
    }
    image->width = w;
    image->height = height;
    return 1;
}
