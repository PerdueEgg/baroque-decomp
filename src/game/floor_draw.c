#include "rooms.h"
#include "main.h"
#include "math3d.h"
#include "scene.h"

/* Drawing the floor: the squares around the player, each with the models that stand on it. */

extern u16 g_model_colors;
extern __declspec(data) u32 g_colors_done[2][2];
extern __declspec(data) SVec3 g_square_angle;           /* 0x800f36e0 */
extern s32 square_change_colors(s32 square);
extern s32 vector_dot_short(VECTOR *a, VECTOR *b);

extern s32 model_show(DrawJob *view, TexturedModel *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode);
extern s32 model_draw_parts(DrawJob *view, FloorModels *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s16 page, s32 *colors);
extern DrawJob *model_draw_tiled(DrawJob *view, FloorModels *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s16 page, s32 *colors);
extern __declspec(data) Vec3 g_square_corner;

/* A square to be drawn */
extern s16 g_square_last_y, g_square_y, g_square_last_x, g_square_x;
extern s32 g_square_what;
extern u32 g_square_model;
extern void *g_square_colors;
extern u16 g_square_room, g_square_room_x, g_square_room_y;
extern s32 g_square_ahead, g_square_distance;
extern s16 g_square_first_x;
extern s32 g_square_left;
extern s16 g_square_first_y, g_square_here_y, g_square_here_x;
extern s32 g_screen_z, g_eye_back;
extern __declspec(data) Vec3 g_square_at, g_square_eye;
extern __declspec(data) VECTOR g_square_way;

void colors_done_clear(void) {
    g_colors_done[1][1] = 0;
    g_colors_done[1][0] = 0;
    g_colors_done[0][1] = 0;
    g_colors_done[0][0] = 0;
}

void colors_set(s32 changed) {
    if (changed) {
        g_model_colors = 0xa000;
    } else {
        g_model_colors = 0;
    }
}

/* From now on the colors of the models go the other way. */
void colors_turn(void) {
    s32 *square;
    g_model_colors ^= 0x8000;
    square = g_map_objects;
    do {
        if ((*square & 0xff0000) != 0xff0000) {
            *square |= 0x800000;
        }
        square++;
    } while (square < &g_map_objects[0x1000]);
}

void colors_step(u8 step) {
    if (g_model_colors & 0x8000) {
        if ((g_model_colors & 0x3fff) <= 8191) {
            g_model_colors += step;
            if ((g_model_colors & 0x3fff) > 0x2000) {
                g_model_colors = 0xa000;
            }
        }
    } else if (0x3fff & g_model_colors) {
        g_model_colors -= step;
        if ((g_model_colors & 0x3fff) & 0x8000) {
            g_model_colors = 0;
        }
    }
}

/* The corner colors to draw a square's model with; 0 = its own. */
void *square_colors(s32 *square, s32 changed) {
    s32 what = *square;
    u32 which = what & 0x3f0000;
    if (which == 0x3f0000) {
        return 0;
    }
    which >>= 16;
    if (what & 0x400000) {
        if ((what & 0x800000) && square_change_colors(what) == 0) {
            *square &= ~0x800000;
        }
        return g_floor->rooms->colors_now[which];
    }
    if (changed) {
        return g_floor->rooms->colors_from[which];
    }
    return 0;
}

/* Draws one square's models, turned in one of four ways. */
void square_draw(FloorModels *models, void *unused, Vec3 *pos, s32 turned, void *colors) {
    switch (turned) {
    case 0:
        g_square_angle.y = 0;
        break;
    case 0x4000:
        g_square_angle.y = 0x400;
        break;
    case 0x8000:
        g_square_angle.y = 0x800;
        break;
    case 0xc000:
        g_square_angle.y = 0xc00;
        break;
    }
    model_draw_tiled(0, models, &g_square_angle, pos, 0, 0x299, 0x85, colors);
    g_square_angle.y = 0;
}

/* Draws the squares near the player that the camera can see. */
void floor_draw(Vec3 *pos, SVec3 *angle) {
    colors_done_clear();
    g_square_here_x = fixed_to_int(pos->x + 0x1000000) / 128;
    g_square_here_y = -fixed_to_int(pos->z - 0x1000000) / 128;
    g_square_eye.x = pos->x + fixed_mul(g_camera_direction.vx, g_eye_back + g_screen_z - 0x96aed);
    g_square_eye.y = pos->y + fixed_mul(g_camera_direction.vy, g_eye_back + g_screen_z - 0x96aed);
    g_square_eye.z = pos->z + fixed_mul(g_camera_direction.vz, g_eye_back + g_screen_z - 0x96aed);
    g_square_first_x = g_square_here_x - 5;
    g_square_last_x = g_square_here_x + 5;
    g_square_first_y = g_square_here_y - 5;
    g_square_last_y = g_square_here_y + 5;
    g_square_left = int_to_fixed(g_square_first_x * 128) - 0xfc0000;
    g_square_at.y = 0;
    g_square_at.z = -int_to_fixed(g_square_first_y * 128) + 0xfc0000;
    for (g_square_y = g_square_first_y; g_square_y <= g_square_last_y; g_square_y++) {
        if (g_square_y >= 0 && g_square_y < 64) {
            g_square_at.x = g_square_left;
            for (g_square_x = g_square_first_x; g_square_x <= g_square_last_x; g_square_x++) {
                if (g_square_x >= 0 && g_square_x < 64) {
                    g_square_what = g_map_objects[(g_square_y << 6) + g_square_x];
                    g_square_model = g_square_what & 0xff;
                    if (g_square_model != 0xff) {
                        g_square_way.vx = g_square_at.x - g_square_eye.x;
                        g_square_way.vy = -0x40000 - g_square_eye.y;
                        g_square_way.vz = g_square_at.z - g_square_eye.z;
                        g_square_distance = vector_normalize(&g_square_way, &g_square_way) - 0x96aed;
                        g_square_ahead = vector_dot_short(&g_square_way, &g_camera_direction);
                        if (g_square_distance < 0x335c29 && g_square_distance >= -g_screen_z - 0x40000 && g_square_ahead >= 0xd91) {
                            if (g_square_model < 0xec) {
                                g_square_room_x = (s16)(g_square_at.x >> 26) + 4;
                                g_square_room_y = 3 - (s16)(g_square_at.z >> 26);
                                g_square_room = g_room_map[(g_square_room_y << 3) + g_square_room_x];
                                g_square_colors = square_colors(&g_map_objects[(g_square_y << 6) + g_square_x], g_model_colors & 0x8000);
                                square_draw(&g_floor->models_a[g_square_model], 0, &g_square_at, g_square_what & 0xc000, g_square_colors);
                                if ((g_square_what & 0xf00) == 0x100) {
                                    square_draw(&g_floor->models_b[19], 0, &g_square_at, (g_square_what & 0x3000) << 2, 0);
                                }
                            } else {
                                model_draw_tiled(0, &g_floor->models_b[g_square_model - 0xec], &g_square_angle, &g_square_at, 0, 0x299, 0x85, 0);
                            }
                        }
                    }
                }
                g_square_at.x += 0x80000;
            }
        }
        g_square_at.z -= 0x80000;
    }
}

/* The same, not cut up; not used. */
void square_draw_parts(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors) {
    s32 frame;
    switch (way) {
    case 0:
        g_square_angle.y = 0;
        break;
    case 0x4000:
        g_square_angle.y = 0x400;
        break;
    case 0x8000:
        g_square_angle.y = 0x800;
        break;
    case 0xc000:
        g_square_angle.y = 0xc00;
        break;
    }
    frame = model_show(0, 0, &g_square_angle, pos, 0, 0x299, 0x85, 0, 0);
    model_draw_parts((DrawJob *)frame, model, turn, 0, 0, 0x299, 0x85, colors);
    g_square_angle.y = 0;
}

/* The same in another size. */
void square_draw_scaled(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors, s32 x, s32 y, s32 z) {
    s32 frame;
    switch (way) {
    case 0:
        g_square_angle.y = 0;
        break;
    case 0x4000:
        g_square_angle.y = 0x400;
        break;
    case 0x8000:
        g_square_angle.y = 0x800;
        break;
    case 0xc000:
        g_square_angle.y = 0xc00;
        break;
    }
    g_square_corner.x = x;
    g_square_corner.y = y;
    g_square_corner.z = z;
    frame = model_show(0, 0, &g_square_angle, pos, 0, 0x299, 0x85, 0, 0);
    model_draw_parts((DrawJob *)frame, model, turn, 0, &g_square_corner, 0x299, 0x85, colors);
    g_square_angle.y = 0;
}
