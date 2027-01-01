#include "globals.h"
#include "palette.h"

/* The color tables, the fades that run on them, and where pictures lie in video memory. */

#define CLUT_COUNT 384

typedef struct { s16 a, b, c, d; } VramSpan;

extern __declspec(data) ClutFade g_clut_fades[32];
extern __declspec(data) u16 g_cluts[CLUT_COUNT][16];
extern __declspec(data) VramSpan g_spans_saved[], g_spans[];
extern __declspec(data) ImagePlace g_image_places[0x300];
extern u16 g_span_y_saved, g_span_y, g_span_x_saved, g_span_x, g_span_count_saved, g_span_count;
extern s16 g_first_image, g_page_next_x;
ClutFade *clut_fade_get(s32 index);
void clut_fade_clear(ClutFade *fade);

/* One step through a list of tables, over and over. */
void clut_fade_through(ClutFade *self) {
    s32 blue_step;
    s32 red_step;
    u16 *to;
    u16 i;
    u16 *clut;
    s32 red;
    s32 green;
    s32 green_step;
    s32 blue;
    s32 to_red;
    s32 to_green;
    s32 to_blue;
    s32 changed;
    if (self->first + self->count < 0x100) {
        i = (self->speed >> 8) & 0xff;
        if (i) {
            green_step = (red_step = i) << 5;
            blue_step = i << 10;
        } else {
            red_step = 1;
            green_step = 0x20;
            blue_step = 0x400;
        }
        to = self->to.list[self->count];
        if (to == 0) {
            if (self->done & 1) {
                clut_fade_clear(self);
                return;
            }
            self->count = 0;
            to = self->to.list[0];
        }
        clut = g_cluts[self->first];
        changed = 0;
        for (i = 0; i < 16; i++) {
            if (i) {
                red = *clut & 0x1f;
                green = *clut & 0x3e0;
                blue = *clut & 0x7c00;
                to_red = *to & 0x1f;
                to_green = *to & 0x3e0;
                to_blue = *to & 0x7c00;
                if (red != to_red) {
                    changed = 1;
                    if (red < to_red) {
                        red += red_step;
                        if (red > to_red) {
                            red = to_red;
                        }
                    } else {
                        red -= red_step;
                        if (red < to_red) {
                            red = to_red;
                        }
                    }
                }
                if (green != to_green) {
                    changed = 1;
                    if (green < to_green) {
                        green += green_step;
                        if (green > to_green) {
                            green = to_green;
                        }
                    } else {
                        green -= green_step;
                        if (green < to_green) {
                            green = to_green;
                        }
                    }
                }
                if (blue != to_blue) {
                    changed = 1;
                    if (blue < to_blue) {
                        blue += blue_step;
                        if (blue > to_blue) {
                            blue = to_blue;
                        }
                    } else {
                        blue -= blue_step;
                        if (blue < to_blue) {
                            blue = to_blue;
                        }
                    }
                }
                *clut = red | green | blue | 0x8000;
            }
            to++;
            clut++;
        }
        if (!changed) {
            self->count++;
        }
    }
}

void clut_fades_clear(void) {
    ClutFade *fade = g_clut_fades;
    do {
        clut_fade_clear(fade);
    } while (++fade < &g_clut_fades[32]);
}

void clut_fade_clear(ClutFade *fade) {
    u16 i;
    for (i = 0; i < sizeof(ClutFade); i++) {
        ((u8 *)fade)[i] = 0;
    }
}

void clut_fades_update(void) {
    ClutFade *fade = g_clut_fades;
    do {
        if (fade->update) {
            fade->wait--;
            if (fade->wait == 0) {
                fade->wait = fade->speed & 0xff;
                fade->update(fade);
            }
        }
    } while (++fade < &g_clut_fades[32]);
}

ClutFade *clut_fade_find_free(void) {
    ClutFade *fade = g_clut_fades;
    do {
        if (fade->update == 0) {
            return fade;
        }
    } while (++fade < &g_clut_fades[32]);
    return 0;
}

u16 clut_fade_index(ClutFade *fade) {
    if (fade == 0) {
        return 0xffff;
    }
    return ((u32)fade - (u32)g_clut_fades) / sizeof(ClutFade);
}

/* One step towards a color or towards given tables. */
void clut_fade_to(ClutFade *self) {
    u32 nt_0;
    s32 red_step;
    s32 blue;
    s32 green_step;
    s32 blue_step;
    u16 *clut, *to;
    s32 red;
    s32 green;
    s32 to_red;
    s32 to_green;
    s32 to_blue;
    u16 left;
    u16 i;
    if (self->first + self->count < 0x100) {
        if (self->done & 1) {
            clut_fade_clear(self);
            return;
        }
        self->done |= 1;
        i = (self->speed >> 8) & 0xff;
        if (i) {
            red_step = i;
            nt_0 = i;
            green_step = nt_0 << 5;
            blue_step = i << 10;
        } else {
            red_step = 1;
            green_step = 0x20;
            blue_step = 0x400;
        }
        to = self->to.cluts;
        if ((u32)to & 0xff000000) {
            left = self->count;
            clut = g_cluts[self->first];
            do {
                if (self->to.color & 1) {
                    to = (u16 *)(self->to.color & ~1);
                }
                for (i = 0; i <= 15; i++) {
                    if (i) {
                        red = *clut & 0x1f;
                        green = *clut & 0x3e0;
                        blue = *clut & 0x7c00;
                        to_red = *to & 0x1f;
                        to_green = *to & 0x3e0;
                        to_blue = *to & 0x7c00;
                        if (red != to_red) {
                            self->done &= ~1;
                            if (red < to_red) {
                                red += red_step;
                                if (red > to_red) {
                                    red = to_red;
                                }
                            } else {
                                red -= red_step;
                                if (red < to_red) {
                                    red = to_red;
                                }
                            }
                        }
                        if (green != to_green) {
                            self->done &= ~1;
                            if (green < to_green) {
                                green += green_step;
                                if (green > to_green) {
                                    green = to_green;
                                }
                            } else {
                                green -= green_step;
                                if (green < to_green) {
                                    green = to_green;
                                }
                            }
                        }
                        if (blue != to_blue) {
                            self->done &= ~1;
                            if (blue < to_blue) {
                                blue += blue_step;
                                if (blue > to_blue) {
                                    blue = to_blue;
                                }
                            } else {
                                blue -= blue_step;
                                if (blue < to_blue) {
                                    blue = to_blue;
                                }
                            }
                        }
                        *clut = red | green | blue | 0x8000;
                    }
                    clut++;
                    to++;
                }
            } while (--left);
        } else {
            to_red = ((u32)to & 0xff) >> 3;
            to_green = (((u32)to & 0xff00) >> 8 >> 3) << 5;
            to_blue = (((u32)to & 0xff0000) >> 16 >> 3) << 10;
            left = self->count;
            clut = g_cluts[self->first];
            do {
                for (i = 0; i < 16; i++) {
                    if (i) {
                        red = *clut & 0x1f;
                        green = *clut & 0x3e0;
                        blue = *clut & 0x7c00;
                        if (red != to_red) {
                            self->done &= ~1;
                            if (red < to_red) {
                                red += red_step;
                                if (red > to_red) {
                                    red = to_red;
                                }
                            } else {
                                red -= red_step;
                                if (red < to_red) {
                                    red = to_red;
                                }
                            }
                        }
                        if (green != to_green) {
                            self->done &= ~1;
                            if (green < to_green) {
                                green += green_step;
                                if (green > to_green) {
                                    green = to_green;
                                }
                            } else {
                                green -= green_step;
                                if (green < to_green) {
                                    green = to_green;
                                }
                            }
                        }
                        if (blue != to_blue) {
                            self->done &= ~1;
                            if (blue < to_blue) {
                                blue += blue_step;
                                if (blue > to_blue) {
                                    blue = to_blue;
                                }
                            } else {
                                blue -= blue_step;
                                if (blue < to_blue) {
                                    blue = to_blue;
                                }
                            }
                        }
                        *clut = red | green | blue | 0x8000;
                    }
                    clut++;
                }
            } while (--left);
        }
    }
}

s32 clut_fade_is_running(s32 index) {
    return clut_fade_get(index)->update ? 1 : 0;
}

/* Lets a fade stop when it is done. */
void clut_fade_finish(s32 index) {
    clut_fade_get(index)->done |= 1;
}

/* Starts a fade; returns its number. */
u16 clut_fade_start(ClutFade *what) {
    ClutFade *fade = clut_fade_find_free();
    if (fade) {
        fade->wait = 1;
        fade->update = clut_fade_to;
        fade->first = what->first;
        fade->count = what->count;
        fade->to.color = what->to.color;
        fade->speed = what->speed;
    }
    return clut_fade_index(fade);
}

u16 clut_fade_start_list(ClutFade *what) {
    ClutFade *fade = clut_fade_find_free();
    if (fade) {
        fade->wait = 1;
        fade->update = clut_fade_through;
        fade->first = what->first;
        fade->to.list = what->to.list;
        fade->speed = what->speed;
        fade->count = 0;
    }
    return clut_fade_index(fade);
}

/* Forgets all pictures; the first number that is free is "first". */
void images_forget(s16 first) {
    s16 i;
    g_span_x = 0x300;
    g_first_image = first;
    g_span_count = 0;
    g_span_y = 0;
    g_page_next_x = 0x400;
    for (i = 0; i < 256; i++) {
        g_spans[i].a = 0;
        g_spans[i].b = 0;
        g_spans[i].c = 0;
        g_spans[i].d = 0;
    }
    for (i = 0; i < 0x300; i++) {
        g_image_places[i].height = 0;
        g_image_places[i].width = 0;
    }
}

void clut_load(s32 index, void *src, u16 count) {
    u16 i, color;
    u16 *from = src;
    u16 *to = g_cluts[index];
    while (count--) {
        for (i = 16; i; i--) {
            color = *from++;
            *to++ = color;
        }
    }
}

/* Fills tables with one color. */
void clut_fill(s32 index, s32 color, u16 count) {
    u16 *to = g_cluts[index];
    u16 i;
    while (count--) {
        for (i = 16; i; i--) {
            if (i == 16) {
                *to++ = 0;
            } else {
                *to++ = color;
            }
        }
    }
}

/* Remembers how video memory is used, and goes back to that. */
void images_mark(void) {
    s32 i;
    g_span_count_saved = g_span_count;
    g_span_x_saved = g_span_x;
    g_span_y_saved = g_span_y;
    for (i = 0; i < g_span_count; i++) {
        g_spans_saved[i] = g_spans[i];
    }
}

void images_back_to_mark(void) {
    s32 i;
    g_span_count = g_span_count_saved;
    g_span_x = g_span_x_saved;
    g_span_y = g_span_y_saved;
    for (i = 0; i < g_span_count; i++) {
        g_spans[i] = g_spans_saved[i];
    }
}

u16 image_page(s32 index, s32 blend) {
    s32 depth;
    switch (g_image_places[index].mode & 0x38) {
    case 0:
    case 8:
        depth = 0;
        break;
    case 0x20:
    case 0x28:
        depth = 1;
        break;
    default:
        depth = 2;
        break;
    }
    return GetTPage(depth, blend, g_image_places[index].x, g_image_places[index].y);
}

/* Changes how many colors a picture has, and works out its place anew. */
void image_set_mode(s32 index, u16 mode) {
    u16 old = g_image_places[index].mode & 0x38;
    s32 x, y;
    if (old == 8 || old == 0) {
        x = g_image_places[index].x + g_image_places[index].u / 4;
        y = g_image_places[index].y + g_image_places[index].v;
    } else if (old == 0x20 || old == 0x28) {
        x = g_image_places[index].x + g_image_places[index].u / 2;
        y = g_image_places[index].y + g_image_places[index].v;
    } else {
        x = g_image_places[index].x + g_image_places[index].u;
        y = g_image_places[index].y + g_image_places[index].v;
    }
    if (mode == 8 || mode == 0) {
        g_image_places[index].u = x % 64;
        g_image_places[index].v = y % 256;
        g_image_places[index].x = x - g_image_places[index].u;
        g_image_places[index].y = y - g_image_places[index].v;
        g_image_places[index].u *= 4;
    } else if (mode == 0x20 || mode == 0x28) {
        g_image_places[index].u = x % 128;
        g_image_places[index].v = y % 256;
        g_image_places[index].x = x - g_image_places[index].u;
        g_image_places[index].y = y - g_image_places[index].v;
        g_image_places[index].u *= 2;
    } else {
        g_image_places[index].u = x % 256;
        g_image_places[index].v = y % 256;
        g_image_places[index].x = x - g_image_places[index].u;
        g_image_places[index].y = y - g_image_places[index].v;
    }
    g_image_places[index].mode = mode;
    g_image_places[index].u2 = g_image_places[index].u;
    g_image_places[index].v2 = g_image_places[index].v;
}
