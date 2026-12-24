#define SCENE_MODELS
#include "scene.h"
#include "sdk/gte.h"

/* Models for the picture: each call puts one or more jobs on the list and works them off at once. A place in the world is
 * in 1/4096 of a unit, one in a job's matrix too; the parts of a model of a room are in units of 1/64 of that. */

extern u16 g_job_count;
extern DrawJob *g_next_job;
extern u16 g_far_parts;                                 /* how many parts of a model are drawn when it is far away */
extern s32 g_fog_far, g_parts_far, g_cut_once, g_cut_twice;
extern s32 g_size_scale, g_screen_z, g_scene_floor;
extern s32 g_parts_distance;
extern DepthNode *g_depth_node;
extern __declspec(data) DrawJob g_view;
extern __declspec(data) Matrix g_part_turn, g_model_turn;
extern __declspec(data) VECTOR g_parts_at, g_eye_to_model, g_eye_at, g_eye_way, g_model_at, g_model_way;
extern void point_transform(VECTOR *in, Matrix *m, VECTOR *out);
extern void CompMatrixLV(Matrix *a, Matrix *b, Matrix *out);
extern void job_run(DrawJob *job, Matrix *m);

#define JOB_COUNT 192

void depth_node_add(DepthNode **place, void *primitive, s16 depth);
DrawJob *frame_bend(DrawJob *view, Vec3 *at, Vec3 *way);
s32 model_draw(DrawJob *view, TexturedModel *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode);
s32 model_show(DrawJob *view, TexturedModel *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode);
s32 model_draw_parts(DrawJob *view, FloorModels *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s16 page, s32 *colors);
DrawJob *part_draw(DrawJob *view, TexturedModel *model, Matrix *m, Vec3 *scale, s16 picture, u32 page, s32 colors, u16 mode);
DrawJob *model_draw_tiled(DrawJob *view, FloorModels *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s16 page, s32 *colors);

/* Puts a primitive among those of one depth, the farther one first. */
void depth_node_add(DepthNode **place, void *primitive, s16 depth) {
    while (1) {
        if (*place) {
            if ((*place)->depth > depth) {
                place = &(*place)->next;
                continue;
            }
            g_depth_node->next = *place;
            *place = g_depth_node;
        } else {
            g_depth_node->next = *place;
            *place = g_depth_node;
        }
        break;
    }
    (*place)->primitive = primitive;
    (*place)->depth = depth;
    g_depth_node++;
}

/* A frame of reference around a place, bent by "way": what is drawn in it moves by so much with its height. */
DrawJob *frame_bend(DrawJob *view, Vec3 *at, Vec3 *way) {
    Matrix back;
    DrawJob *job;
    if (g_job_count < JOB_COUNT) {
        job = g_next_job;
        g_next_job++;
        if (view == 0) {
            view = &g_view;
        }
        job->parent = view;
        matrix_scale(0x1000, 0x1000, 0x1000, &job->m);
        matrix_scale(0x1000, 0x1000, 0x1000, &back);
        if (at) {
            job->m.t[0] = at->x;
            job->m.t[1] = at->y;
            job->m.t[2] = at->z;
            back.t[0] = -at->x;
            back.t[1] = -at->y;
            back.t[2] = -at->z;
        } else {
            job->m.t[0] = job->m.t[1] = job->m.t[2] = 0;
            back.t[0] = back.t[1] = back.t[2] = 0;
        }
        job->m.m[1][0] = way->x;
        job->m.m[0][1] = way->y;
        job->m.m[1][2] = way->z;
        CompMatrixLV(&job->m, &back, &job->m);
        job->model = 0;
        job->is_frame = 1;
        g_job_count++;
        job->cut = -1;
        job_run(job, 0);
        return job;
    }
    return 0;
}

/* One model wherever it is; view may be a frame of reference that turns with the camera. */
s32 model_draw(DrawJob *view, TexturedModel *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode) {
    VECTOR unused;
    Vec3 at;
    DrawJob *job;
    (void)&unused;
    if (g_job_count < JOB_COUNT) {
        job = g_next_job;
        g_next_job++;
        if (view == 0) {
            view = &g_view;
        }
        if (turn) {
            matrix_rotation(turn->x, turn->y, turn->z, &job->m);
        } else {
            matrix_rotation(0, 0, 0, &job->m);
        }
        if (pos) {
            at.x = pos->x;
            at.y = pos->y;
            at.z = pos->z;
        } else {
            at.x = at.y = at.z = 0;
        }
        if (view->is_frame & 1) {
            gte_MulMatrix0(&view->m, &job->m, &job->m);
            point_transform((VECTOR *)&at, &view->parent->m, (VECTOR *)job->m.t);
        } else {
            point_transform((VECTOR *)&at, &view->m, (VECTOR *)job->m.t);
        }
        job->model = model;
        if (model) {
            if (scale == 0) {
                job->size_x = job->size_y = job->size_z = 0x1000;
            } else {
                job->size_x = scale->x;
                job->size_y = scale->y;
                job->size_z = scale->z;
            }
            job->picture = picture;
            job->page = page;
            job->colors = colors;
            job->mode = mode;
        }
        job->is_frame = 0;
        g_job_count++;
        job->cut = -1;
        job_run(job, 0);
        return (s32)job;
    }
    return 0;
}

/* One model in the world, unless it is too far away or behind the camera. */
s32 model_show(DrawJob *view, TexturedModel *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 page, s32 colors, u16 mode) {
    DrawJob *job;
    s32 radius, distance, ahead;
    if (g_job_count < JOB_COUNT) {
        job = g_next_job;
        g_next_job++;
        if (view == 0) {
            view = &g_view;
        }
        if (pos == 0 && turn == 0) {
            job->m = view->m;
        } else {
            if (turn) {
                matrix_rotation(turn->x, turn->y, turn->z, &g_model_turn);
            } else {
                matrix_scale(0x1000, 0x1000, 0x1000, &g_model_turn);
            }
            if (pos) {
                g_model_turn.t[0] = pos->x;
                g_model_turn.t[1] = pos->y;
                g_model_turn.t[2] = pos->z;
            } else {
                g_model_turn.t[0] = g_model_turn.t[1] = g_model_turn.t[2] = 0;
            }
            CompMatrixLV(&view->m, &g_model_turn, &job->m);
        }
        if (model) {
            radius = fixed_mul(model->radius, g_size_scale);
            g_eye_at.vx = g_eye_at.vy = g_eye_at.vz = g_eye_way.vx = g_eye_way.vy = 0;
            point_transform(&g_eye_at, &job->m, &g_eye_at);
            g_eye_at.vz += radius;
            g_eye_way.vz = 0x1000;
            distance = vector_normalize(&g_eye_at, &g_eye_to_model) - radius;
            ahead = g_eye_to_model.vz;
            if (distance > g_fog_far || distance < -g_screen_z - model->radius || ahead < 0xd91) {
                model = 0;
            } else if (distance < g_cut_twice) {
                job->cut = 1;
            } else if (distance < g_cut_once) {
                job->cut = 1;
            } else {
                job->cut = 0;
            }
        }
        job->model = model;
        if (model) {
            if (scale == 0) {
                job->size_x = job->size_y = job->size_z = 0x1000;
            } else {
                job->size_x = scale->x;
                job->size_y = scale->y;
                job->size_z = scale->z;
            }
            job->picture = picture;
            job->page = page;
            job->colors = colors;
            job->mode = mode;
        }
        job->is_frame = 0;
        g_job_count++;
        job_run(job, 0);
        return (s32)job;
    }
    return 0;
}

/* The same as model_draw_tiled, with places in 1/4096 of a unit. */
s32 model_draw_parts(DrawJob *view, FloorModels *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s16 page, s32 *colors) {
    SVec3 part_turn;
    Vec3 at;
    VECTOR seen;
    s32 done;
    ModelPart *part = model->parts;
    u8 count = model->count;
    DrawJob *from = view == 0 ? &g_view : view;
    if (pos) {
        at.x = pos->x + (part->x << 12);
        at.y = pos->y + (part->y << 12);
        at.z = pos->z + (part->z << 12);
        point_transform((VECTOR *)&at, &from->m, &seen);
    } else {
        at.x = part->x << 12;
        at.y = part->y << 12;
        at.z = part->z << 12;
        point_transform((VECTOR *)&at, &from->m, &seen);
    }
    if (vector_length(&seen) >= g_fog_far && count > g_far_parts) {
        count = g_far_parts;
    }
    if (turn) {
        part_turn.x = turn->x + part->turn_x;
        part_turn.y = turn->y + part->turn_y;
        part_turn.z = turn->z + part->turn_z;
    } else {
        part_turn.x = part->turn_x;
        part_turn.y = part->turn_y;
        part_turn.z = part->turn_z;
    }
    if (colors) {
        done = model_show(view, part->model, &part_turn, &at, scale, picture, page, *colors, 0);
    } else {
        done = model_show(view, part->model, &part_turn, &at, scale, picture, page, 0, 0);
    }
    for (count--; count && done; count--) {
        part++;
        if (colors) {
            colors++;
        }
        if (pos) {
            at.x = pos->x + (part->x << 12);
            at.y = pos->y + (part->y << 12);
            at.z = pos->z + (part->z << 12);
        } else {
            at.x = part->x << 12;
            at.y = part->y << 12;
            at.z = part->z << 12;
        }
        if (turn) {
            part_turn.x = turn->x + part->turn_x;
            part_turn.y = turn->y + part->turn_y;
            part_turn.z = turn->z + part->turn_z;
        } else {
            part_turn.x = part->turn_x;
            part_turn.y = part->turn_y;
            part_turn.z = part->turn_z;
        }
        if (colors) {
            model_show(view, part->model, &part_turn, &at, scale, picture, page, *colors, 0);
        } else {
            model_show(view, part->model, &part_turn, &at, scale, picture, page, 0, 0);
        }
    }
    return done;
}

/* One part of it. The nearer it is, the finer its faces are cut. */
DrawJob *part_draw(DrawJob *view, TexturedModel *model, Matrix *m, Vec3 *scale, s16 picture, u32 page, s32 colors, u16 mode) {
    s32 radius;
    DrawJob *job;
    s32 distance;
    s32 ahead;
    if (g_job_count < JOB_COUNT) {
        job = g_next_job;
        g_next_job++;
        g_job_count++;
        job->m = view->m;
        if (model) {
            radius = fixed_mul(model->radius, g_size_scale);
            g_model_at.vx = g_model_at.vy = g_model_at.vz = 0;
            point_transform(&g_model_at, m, &g_model_at);
            g_model_at.vx <<= 6;
            g_model_at.vy <<= 6;
            g_model_at.vz <<= 6;
            point_transform(&g_model_at, &job->m, &g_model_at);
            g_model_at.vz += radius;
            distance = vector_normalize(&g_model_at, &g_model_way) - radius;
            ahead = g_model_way.vz;
            if (distance > g_fog_far || distance < -g_screen_z - model->radius) {
                model = 0;
            } else if (ahead < 0xddb) {
                model = 0;
            } else if (g_model_at.vy > g_scene_floor) {
                if (distance < g_cut_twice) {
                    job->cut = 2;
                } else if (distance < g_cut_once) {
                    job->cut = 1;
                } else {
                    job->cut = 0;
                }
            } else {
                if (distance < g_cut_twice / 2) {
                    job->cut = 1;
                } else if (distance < g_cut_once / 2) {
                    job->cut = 1;
                } else {
                    job->cut = 0;
                }
            }
        }
        job->model = model;
        if (model) {
            if (scale == 0) {
                job->size_x = job->size_y = job->size_z = 0x1000;
            } else {
                job->size_x = scale->x;
                job->size_y = scale->y;
                job->size_z = scale->z;
            }
            job->picture = picture;
            job->page = page;
            job->colors = colors;
            job->mode = mode;
        }
        job->is_frame = 0;
        job_run(job, m);
        return job;
    }
    return 0;
}

/* A model of a room: its parts, with their own places. colors = for each part, or 0. */
DrawJob *model_draw_tiled(DrawJob *view, FloorModels *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s16 page, s32 *colors) {
    DrawJob *job;
    Matrix m;
    ModelPart *part = model->parts;
    u8 count = model->count;
    DrawJob *from = view == 0 ? &g_view : view;
    if (turn) {
        matrix_rotation(turn->x, turn->y, turn->z, &g_part_turn);
    } else {
        matrix_rotation(0, 0, 0, &g_part_turn);
    }
    if (pos) {
        g_part_turn.t[0] = pos->x >> 6;
        g_part_turn.t[1] = pos->y >> 6;
        g_part_turn.t[2] = pos->z >> 6;
    } else {
        g_part_turn.t[0] = 0;
        g_part_turn.t[1] = 0;
        g_part_turn.t[2] = 0;
    }
    matrix_rotation(part->turn_x, part->turn_y, part->turn_z, &m);
    m.t[0] = (s32)part->x << 6;
    m.t[1] = part->y << 6;
    m.t[2] = part->z << 6;
    CompMatrixLV(&g_part_turn, &m, &m);
    g_parts_at.vx = g_part_turn.t[0] << 6;
    g_parts_at.vy = g_part_turn.t[1] << 6;
    g_parts_at.vz = g_part_turn.t[2] << 6;
    point_transform(&g_parts_at, &from->m, &g_parts_at);
    g_parts_distance = vector_length(&g_parts_at);
    if (g_parts_distance >= g_parts_far && count > g_far_parts) {
        count = g_far_parts;
    }
    if (colors) {
        job = part_draw(from, part->model, &m, scale, picture, page, *colors, 0);
    } else {
        job = part_draw(from, part->model, &m, scale, picture, page, 0, 0);
    }
    for (count--; count && job; count--) {
        part++;
        if (colors) {
            colors++;
        }
        matrix_rotation(part->turn_x, part->turn_y, part->turn_z, &m);
        m.t[0] = part->x << 6;
        m.t[1] = part->y << 6;
        m.t[2] = part->z << 6;
        CompMatrixLV(&g_part_turn, &m, &m);
        if (colors) {
            part_draw(from, part->model, &m, scale, picture, page, *colors, 0);
        } else {
            part_draw(from, part->model, &m, scale, picture, page, 0, 0);
        }
    }
    return job;
}
