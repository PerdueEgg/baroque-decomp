#include "globals.h"

/* Walking into walls, doors and each other. */

/* What something ran into. */
typedef struct {
    u16 hit;                    /* 1 = something is in the way */
    s16 slope;                  /* 0x02 */
    s16 angle;                  /* 0x04: between the way it was going and the wall */
    s32 room;                   /* 0x08: how far it can still go */
} Contact;

/* The shape of a wall: flat pieces of four corners. */
typedef struct { s16 normal[4]; u8 corners[4]; } Face;
typedef struct { s32 radius; s16 (*points)[3]; s32 point_count; Face *faces; u16 count; } Shape;

/* In the order they have in memory, 0x800bf354 to 0x800bf4a8. */
extern __declspec(data) VECTOR g_cross, g_way, g_ahead, g_edge_normal, g_edge, g_here;
extern __declspec(data) VECTOR g_in_square;             /* 0x800bf3b4 */
extern __declspec(data) Contact g_contact2;             /* 0x800bf3c0 */
extern __declspec(data) VECTOR g_way_turned, g_here_turned, g_step;     /* 0x800bf3cc, dc, e8 */
extern __declspec(data) Contact g_contact3;             /* 0x800bf424 */
extern __declspec(data) Vec3 g_door_way, g_door_here;   /* 0x800bf430, 40 */
extern __declspec(data) Vec3 g_old_place;               /* 0x800bf44c */
extern __declspec(data) VECTOR g_other_place, g_place;  /* 0x800bf45c, 6c */
extern __declspec(data) Contact g_contact;              /* 0x800bf49c */
extern __declspec(data) Matrix g_quarter_turns[4];      /* 0x8006390c */
extern __declspec(data) s32 g_map_objects[];
extern __declspec(data) s32 g_game_flags;
extern Actor *g_last_pusher;                            /* 0x80068e98 */
extern u8 g_light_model[];
extern s32 fixed_to_int(s32 value);
extern s32 map_object_at(Actor *actor);
extern s32 map_room_at(Actor *actor);
extern void actor_set_speed(s32 speed, s32 up, s32 angle, Actor *actor);
extern s32 actor_hit(void *from, Actor *to, s32 a2, s32 angle, s32 speed);
extern void big_effect_clear(BigEffect *effect);
extern s32 abs(s32 value);
extern s32 vector_distance(VECTOR *a, VECTOR *b);
extern void actor_update_box(Actor *actor);
extern s32 direction_to(Actor *from, Actor *to);
extern u16 contact_room(Actor *actor);
void contact_find(s32 x, s32 y, s32 z, VECTOR *way, s32 size, Shape *shape, Contact *out);
void contact_with_square(s16 x, s16 y, Actor *actor);
void contact_near(s32 x, s32 z, Actor *actor);
u16 contact_on_way(Actor *actor);

/* Does it hit a wall, at the height of its feet or its head? */
s32 contact_with_walls(Actor *actor) {
    s32 y;
    u16 hit;
    if (actor->model == 0) {
        g_contact.hit = 0;
        return 0;
    }
    y = actor->y;
    if (actor == g_actors) {
        actor->y += 0x33000;
    }
    actor->y -= actor->model->size;
    hit = contact_on_way(actor);
    if (!hit && !(actor->flags & 0x20)) {
        if (actor == g_actors) {
            actor->y = y + 0x33000 + actor->model->size;
        } else {
            actor->y = y + actor->model->size;
        }
        hit = contact_on_way(actor);
    }
    actor->y = y;
    return hit;
}

/* The same for doors and other things that move. */
SmallEffect *contact_with_doors(Actor *actor) {
    SmallEffect *found = 0;
    SmallEffect *door = g_small_effects;
    s32 x;
    do {
        if (door->shape) {
            g_door_here.x = actor->x - door->x;
            if (g_door_here.x <= 0x100000 && g_door_here.x >= -0x100000) {
                g_door_here.z = actor->z - door->z;
                if (g_door_here.z <= 0x100000 && g_door_here.z >= -0x100000) {
                    g_door_here.y = actor->y;
                    if (actor == g_actors) {
                        g_door_here.y += 0x33000;
                    }
                    g_door_here.y -= actor->model->size;
                    g_door_here.y -= door->y;
                    g_door_way.y = actor->dy;
                    switch (door->flags & 0xc000) {
                    case 0:
                        g_door_way.x = actor->dx;
                        g_door_way.z = actor->dz;
                        break;
                    case 0xc000:
                        x = g_door_here.x;
                        g_door_here.x = g_door_here.z;
                        g_door_here.z = -x;
                        g_door_way.x = actor->dz;
                        g_door_way.z = -actor->dx;
                        break;
                    case 0x8000:
                        g_door_here.x = -g_door_here.x;
                        g_door_here.z = -g_door_here.z;
                        g_door_way.x = -actor->dx;
                        g_door_way.z = -actor->dz;
                        break;
                    default:
                        x = g_door_here.x;
                        g_door_here.x = -g_door_here.z;
                        g_door_here.z = x;
                        g_door_way.x = -actor->dz;
                        g_door_way.z = actor->dx;
                        break;
                    }
                    contact_find(g_door_here.x, g_door_here.y, g_door_here.z, (VECTOR *)&g_door_way, actor->model->size, door->shape, &g_contact3);
                    if (g_contact3.hit) {
                        if (g_contact.hit) {
                            if (g_contact.room > g_contact3.room) {
                                g_contact.hit = g_contact3.hit;
                                g_contact.room = g_contact3.room;
                                g_contact.slope = g_contact3.slope;
                                g_contact.angle = g_contact3.angle;
                            found = door;
                            }
                        } else {
                            g_contact.hit = g_contact3.hit;
                            g_contact.room = g_contact3.room;
                            g_contact.slope = g_contact3.slope;
                            g_contact.angle = g_contact3.angle;
                            found = door;
                        }
                    }
                }
            }
        }
    } while (++door < &g_small_effects[30]);
    return found;
}

/* The nearest face of a shape that something of the given size would run into on its next step. */
#define FACE ((Face *)face)
void contact_find(s32 x, s32 y, s32 z, VECTOR *way, s32 size, Shape *shape, Contact *out) {
    u32 count;
    u16 i;
    s32 before, after_best, before_best;
    Face *best;
    s32 after, offset;
    s32 cosine, sine;
    s32 work;
    s32 face;
    u8 *corners;
    s16 (*points)[3];
    u16 a, b, from, to;
    s32 inside;
    before_best = after_best = 0x7fff000;
    count = shape->count;
    best = 0;
    if (count == 0) {
        out->hit = 0;
        return;
    }
    {
        work = (s32)shape->faces;
        points = shape->points;
        g_here.vx = x;
        g_here.vy = y;
        g_here.vz = z;
        for (i = 0, face = work; i < count; i++) {
            corners = FACE->corners;
            offset = -vertex_dot(FACE->normal, points[corners[0]]);
            before = offset + vertex_dot_vector(FACE->normal, &g_here);
            if (before > 0 && before >= size && vertex_dot_vector(FACE->normal, way) < 0) {
                g_ahead.vx = g_here.vx + way->vx;
                g_ahead.vy = g_here.vy + way->vy;
                g_ahead.vz = g_here.vz + way->vz;
                after = offset + vertex_dot_vector(FACE->normal, &g_ahead);
                if (after < size) {
                    a = 0;
                    b = 1;
                    g_ahead.vx -= fixed_mul(FACE->normal[0], after);
                    g_ahead.vy -= fixed_mul(FACE->normal[1], after);
                    g_ahead.vz -= fixed_mul(FACE->normal[2], after);
                    /* inside all four edges? */
                    inside = 1;
                    for (; a < 4; a++, b++) {
                        if (b == 4) {
                            b = 0;
                        }
                        from = corners[a];
                        to = corners[b];
                        g_edge.vx = points[to][0] - points[from][0];
                        g_edge.vy = points[to][1] - points[from][1];
                        g_edge.vz = points[to][2] - points[from][2];
                        vector_normalize(&g_edge, &g_edge);
                        vertex_cross(FACE->normal, &g_edge, &g_edge_normal);
                        vector_normalize(&g_edge_normal, &g_edge_normal);
                        offset = -vertex_dot_vec3(points[to], (Vec3 *)&g_edge_normal);
                        work = offset + vector_dot(&g_edge_normal, &g_ahead);
                        if (work > size) {
                            inside = 0;
                            break;
                        }
                    }
                    if (inside == 1 && after < after_best) {
                        after_best = after;
                        before_best = before;
                        best = FACE;
                    }
                }
            }
            face = (s32)FACE + (s32)sizeof(Face);
        }
        if (best) {
            out->hit = 1;
            g_way.vx = way->vx;
            g_way.vy = 0;
            g_way.vz = way->vz;
            vector_normalize(&g_way, &g_way);
            cosine = -vertex_dot_vector(best->normal, &g_way);
            vertex_cross(best->normal, &g_way, &g_cross);
            sine = vector_length(&g_cross);
            if (g_cross.vy > 0) {
                sine = -sine;
            }
            out->angle = fixed_atan(sine, cosine);
            if (abs(g_way.vx) >= abs(g_way.vz)) {
                g_way.vx = way->vx;
                g_way.vy = way->vy;
                g_way.vz = 0;
                vector_normalize(&g_way, &g_way);
                cosine = -vertex_dot_vector(best->normal, &g_way);
                vertex_cross(best->normal, &g_way, &g_cross);
                sine = vector_length(&g_cross);
                if (g_cross.vz > 0) {
                    sine = -sine;
                }
                out->slope = fixed_atan(sine, cosine);
            } else {
                g_way.vx = 0;
                g_way.vy = way->vy;
                g_way.vz = way->vz;
                vector_normalize(&g_way, &g_way);
                cosine = -vertex_dot_vector(best->normal, &g_way);
                vertex_cross(best->normal, &g_way, &g_cross);
                sine = vector_length(&g_cross);
                if (g_cross.vx > 0) {
                    sine = -sine;
                }
                out->slope = fixed_atan(sine, cosine);
            }
            out->room = before_best - size;
        } else {
            out->hit = 0;
        }
    }
}

/* The walls of one square of the map. */
void contact_with_square(s16 x, s16 y, Actor *actor) {
    u16 square, what;
    if (x >= 0 && x < 64 && y >= 0 && y < 64 && g_contact.hit == 0) {
        square = g_map_objects[(y << 6) + x];
        what = square & 0xff;
        if (what != 0xff) {
            g_in_square.vx = actor->x - (int_to_fixed(x << 7) - 0xfc0000);
            g_in_square.vy = actor->y;
            g_in_square.vz = actor->z - (-int_to_fixed(y << 7) + 0xfc0000);
            if (what < 0xec) {
                if (g_floor->objects[what]) {
                    vector_rotate(&g_in_square, &g_quarter_turns[(u16)(square >> 14 & 3)], &g_here_turned);
                    vector_rotate((VECTOR *)&actor->dx, &g_quarter_turns[(u16)(square >> 14 & 3)], &g_way_turned);
                    contact_find(g_here_turned.vx, g_here_turned.vy, g_here_turned.vz, &g_way_turned, actor->model->size, (Shape *)g_floor->objects[what], &g_contact);
                    if ((square & 0xf00) == 0x100) {
                        vector_rotate(&g_in_square, &g_quarter_turns[(u16)((square >> 12) + 2 & 3)], &g_here_turned);
                        vector_rotate((VECTOR *)&actor->dx, &g_quarter_turns[(u16)((square >> 12) + 2 & 3)], &g_way_turned);
                        if (g_contact.hit == 0) {
                            contact_find(g_here_turned.vx, g_here_turned.vy, g_here_turned.vz, &g_way_turned, actor->model->size, (Shape *)g_floor->shapes[19], &g_contact);
                        } else {
                            contact_find(g_here_turned.vx, g_here_turned.vy, g_here_turned.vz, &g_way_turned, actor->model->size, (Shape *)g_floor->shapes[19], &g_contact2);
                            if (g_contact2.hit && g_contact.room > g_contact2.room) {
                                g_contact.hit = g_contact2.hit;
                                g_contact.slope = g_contact2.slope;
                                g_contact.angle = g_contact2.angle;
                                g_contact.room = g_contact2.room;
                            }
                        }
                    }
                }
            } else {
                what -= 0xec;
                if (g_floor->shapes[what]) {
                contact_find(g_in_square.vx, g_in_square.vy, g_in_square.vz, (VECTOR *)&actor->dx, actor->model->size, (Shape *)g_floor->shapes[what], &g_contact);
                }
            }
        }
    }
}

/* The squares that a place touches: one, two or four. */
void contact_near(s32 x, s32 z, Actor *actor) {
    s16 left = fixed_to_int(x - 0x40000) / 128;
    s16 right = fixed_to_int(x + 0x3f000) / 128;
    s16 top = fixed_to_int(z - 0x40000) / 128;
    s16 bottom = fixed_to_int(z + 0x3f000) / 128;
    if (left == right) {
        contact_with_square(left, top, actor);
        if (top != bottom) {
            contact_with_square(left, bottom, actor);
        }
    } else {
        contact_with_square(left, top, actor);
        contact_with_square(right, top, actor);
        if (top != bottom) {
            contact_with_square(left, bottom, actor);
            contact_with_square(right, bottom, actor);
        }
    }
}

/* Looks at every point of the way it is going. */
u16 contact_on_way(Actor *actor) {
    s32 x, z;
    u16 steps;
    g_contact.hit = 0;
    if (actor->dx || actor->dy || actor->dz) {
        steps = (fixed_to_int(vector_normalize((VECTOR *)&actor->dx, &g_step)) >> 5) + 1;
        g_step.vx <<= 5;
        g_step.vz <<= 5;
        x = actor->x + 0x1000000;
        z = -(actor->z - 0x1000000);
        while (steps && g_contact.hit == 0) {
            contact_near(x, z, actor);
            x += g_step.vx;
            z += -g_step.vz;
            steps--;
        }
    }
    return g_contact.hit;
}

/* A door hurts those who lean on it when it moves. */
void door_hit_pushers(SmallEffect *door) {
    u16 side, i;
    u8 who;
    s16 angle;
    Actor *actor;
    g_last_pusher = 0;
    if (door->flags) {
        door->flags = 0x10000;
        door->power = 60;
        for (side = 0; side < 4; side++) {
            for (i = 0; i < 4; i++) {
                if ((who = door->pushed[side][i]) != 0xff) {
                    actor = &g_actors[who & 0x3f];
                    if (actor->model && !(actor->flags & 0x1000)) {
                        angle = who & 0xc0;
                        angle <<= 4;
                        angle ^= 0x800;
                        actor_hit(door, actor, 0, angle, 0xa000);
                    }
                    door->pushed[side][i] = 0xff;
                }
            }
        }
        door->flags = 0;
    }
}

/* The item or other thing lying where somebody wants to go. */
Actor *contact_with_things(Actor *actor) {
    Actor *other;
    s32 reach;
    g_old_place.x = actor->x;
    g_old_place.y = actor->y;
    g_old_place.z = actor->z;
    actor->x += actor->dx;
    actor->y += actor->dy;
    actor->z += actor->dz;
    actor_update_box(actor);
    g_other_place.vy = 0;
    g_place.vy = 0;
    g_place.vx = actor->x;
    g_place.vz = actor->z;
    other = &g_actors[15];
    do {
        if (other != actor && other->model && !(other->flags & 0x200) && actor->z_max >= other->z_min && actor->z_min <= other->z_max
            && actor->x_min <= other->x_max && actor->x_max >= other->x_min && actor->y_bottom <= other->y_top && actor->y_top >= other->y_bottom) {
            g_other_place.vx = other->x;
            g_other_place.vz = other->z;
            reach = (actor->model->box[0] + other->model->box[0]) << 12;
            if (vector_distance(&g_place, &g_other_place) - reach <= 0) {
                actor->x = g_old_place.x;
                actor->y = g_old_place.y;
                actor->z = g_old_place.z;
                return other;
            }
        }
    } while (++other < &g_actors[65]);
    actor->x = g_old_place.x;
    actor->y = g_old_place.y;
    actor->z = g_old_place.z;
    return 0;
}

/* Dust that falls from a door being pushed. */
void door_dust_update(BigEffect *self) {
    if (self->wait) {
        self->wait--;
        return;
    }
    actor_move((Actor *)self);
    if (position_is_near_camera((Vec3 *)&self->x)) {
        model_draw(0, g_light_model, &self->turn_a, (Vec3 *)&self->x, (Vec3 *)&self->size_x, (s16)(self->count + 0x17), 2, 0, 0);
    }
    if (self->count < 8) {
        self->count++;
    } else {
        big_effect_clear(self);
    }
}

/* Somebody who runs into a door of the right side: remembers who pushes it, and makes some dust. */
void door_push(Actor *actor) {
    s32 square, size;
    long angle;                  /* also the number of the actor */
    u16 side, i, n, number, who;
    u8 *place;
    SmallEffect *door;
    BigEffect *dust;
    if (actor >= &g_actors[1] && actor < &g_actors[15] && actor_kind(actor) >= 50) {
        return;
    }
    if (g_contact.hit && (g_game_flags & 0x400000)) {
        square = map_object_at(actor);
        if ((square & 0xf00) == 0x300 && actor != g_last_pusher) {
            g_last_pusher = actor;
            angle = g_contact.angle == 0x400 ? 0 : g_contact.angle;
            side = 0;
            switch (square & 0x3000) {
            case 0:
                if (actor->dz > 0 && actor->dx == 0) {
                    side = 0x8000;
                } else if (actor->dz > 0 && actor->dx > 0) {
                    if (angle > 0) {
                        side = 0x8000;
                    }
                } else if (actor->dz > 0 && actor->dx < 0) {
                    if (angle < 0) {
                        side = 0x8000;
                    }
                }
                break;
            case 0x1000:
                if (actor->dx > 0 && actor->dz == 0) {
                    side = 0x8040;
                } else if (actor->dx > 0 && actor->dz > 0) {
                    if (angle < 0) {
                        side = 0x8040;
                    }
                } else if (actor->dx > 0 && actor->dz < 0) {
                    if (angle > 0) {
                        side = 0x8040;
                    }
                }
                break;
            case 0x2000:
                if (actor->dz < 0 && actor->dx == 0) {
                    side = 0x8080;
                } else if (actor->dz < 0 && actor->dx > 0) {
                    if (angle < 0) {
                        side = 0x8080;
                    }
                } else if (actor->dz < 0 && actor->dx < 0) {
                    if (angle > 0) {
                        side = 0x8080;
                    }
                }
                break;
            case 0x3000:
                if (actor->dx < 0 && actor->dz == 0) {
                    side = 0x80c0;
                } else if (actor->dx < 0 && actor->dz > 0) {
                    if (angle > 0) {
                        side = 0x80c0;
                    }
                } else if (actor->dx < 0 && actor->dz < 0) {
                    if (angle < 0) {
                        side = 0x80c0;
                    }
                }
                break;
            }
            if (side) {
                if (actor >= g_actors && actor < &g_actors[15]) {
                    who = actor_index(actor);
                    door = g_small_effects;
                    do {
                        number = door->what;
                        if (((long)number & 0xff00) == 0xff00) {
                            if ((number & 0xff) == map_room_at(actor)) {
                                for (n = 0; n < 4; n++) {
                                    for (i = 0; i < 4; i++) {
                                        if ((door->pushed[n][i] & 0x3f) == who) {
                                            who = 0xffff;
                                            n = i = 4;
                                        }
                                    }
                                }
                                if (who == 0xffff) {
                                    break;
                                }
                                for (n = 0; n < 4; n++) {
                                    for (i = 0; i < 4; i++) {
                                        if (door->pushed[n][i] == 0xff) {
                                            door->pushed[n][i] = (long)who | (side & 0xc0);
                                            door->flags = 1;
                                            n = i = 4;
                                        }
                                    }
                                }
                            }
                        }
                    } while (++door < &g_small_effects[30]);
                } else {
                    if (actor >= &g_actors[15] && actor < &g_actors[65]) {
                        actor->flags |= 0x10000;
                    }
                    who = 0;
                }
                if (who != 0xffff) {
                    for (n = 0; n < 5; n++) {
                        dust = big_effect_add(actor, door_dust_update);
                        if (dust == 0) {
                            break;
                        }
                        size = actor->model->size;
                        dust->y = actor->y - size;
                        if (actor == g_actors) {
                            dust->y += 0x33000;
                        }
                        dust->y += (s32)((random_next() & 0xffff) - 0x8000);
                        angle = (random_next() & 0xff) - 0x80;
                        switch (side & 0xff) {
                        case 0:
                            dust->x = actor->x;
                            dust->x += angle;
                            dust->z = actor->z + size;
                            angle = 0x800;
                            break;
                        case 0x40:
                            dust->x = actor->x + size;
                            dust->z = actor->z;
                            dust->z += angle;
                            angle = 0xc00;
                            break;
                        case 0x80:
                            dust->x = actor->x;
                            dust->x += angle;
                            dust->z = actor->z - size;
                            angle = 0;
                            break;
                        case 0xc0:
                            dust->x = actor->x - size;
                            dust->z = actor->z;
                            dust->z += angle;
                            angle = 0x400;
                            break;
                        }
                        angle += (s32)((random_next() & 0x3f0) - 0x200);
                        angle &= 0xff0;
                        size = ((random_next() & 0x3f000) - 0x10000) & 0xff000;
                        actor_set_speed(0xc000, size, angle, (Actor *)dust);
                        dust->wait = n;
                        dust->count = 0;
                        dust->size_x = dust->size_y = dust->size_z = 0x2000;
                    }
                }
            }
        }
    }
}

extern __declspec(data) Vec3 g_was_here;                /* 0x800bf418 */
extern __declspec(data) VECTOR g_near_other, g_near_here;       /* 0x800bf3f8, 0x800bf408 */

/* Which actor from first on is in the way? how: 0 = of all, 1 = of those that live, 2 = also of those not yet there,
 * 3 = where it stands now instead of after the next step. What is known about it goes into g_contact. */
Actor *contact_with_actors(Actor *actor, Actor *other, s32 how) {
    Actor *nearest;
    s32 distance;
    s32 size;
    u16 counts;
    s32 least;
    g_was_here.x = actor->x;
    g_was_here.y = actor->y;
    g_was_here.z = actor->z;
    least = 0;
    nearest = 0;
    if (how != 3) {
        actor->x += actor->dx;
        actor->z += actor->dz;
    }
    g_near_other.vy = 0;
    g_near_here.vy = 0;
    g_near_here.vx = actor->x;
    g_near_here.vz = actor->z;
    size = actor->model->box[0] << 12;
    actor_update_box(actor);
    do {
        switch (how) {
        case 1:
            counts = other->model && other != actor && !(other->flags & 0x1000);
            break;
        case 2:
            counts = other->model && !(other->flags & 0x1020);
            break;
        default:
            counts = other->model && other != actor;
            break;
        }
        if (other != actor && other != g_actors) {
            ActorInfo *info = actor_info(other);
            counts = counts && info->id;
        }
        if (counts) {
            if (actor->z_max >= other->z_min && actor->z_min <= other->z_max && actor->x_min <= other->x_max
                && actor->x_max >= other->x_min && actor->y_bottom <= other->y_top && actor->y_top >= other->y_bottom) {
                s32 both;
                g_near_other.vx = other->x;
                g_near_other.vz = other->z;
                both = size + (other->model->box[0] << 12);
                distance = vector_distance(&g_near_here, &g_near_other) - both;
                if (distance < least) {
                    least = distance;
                    nearest = other;
                }
            }
        }
    } while (++other < &g_actors[15]);
    actor->x = g_was_here.x;
    actor->y = g_was_here.y;
    actor->z = g_was_here.z;
    if (nearest) {
        s32 both;
        g_contact.hit = 1;
        g_near_here.vx = actor->x;
        g_near_here.vz = actor->z;
        g_near_other.vx = nearest->x;
        g_near_other.vz = nearest->z;
        both = size + (nearest->model->box[0] << 12);
        g_contact.room = vector_distance(&g_near_here, &g_near_other) - both;
        g_contact.slope = 0;
        g_contact.angle = actor->angle;
        g_contact.angle -= (s16)(direction_to(actor, nearest) << 4);
        g_contact.angle >>= 1;
        if (g_contact.angle & 0x400) {
            g_contact.angle |= ~0x7ff;
        } else {
            g_contact.angle &= 0x7ff;
        }
    }
    return nearest;
}

/* Does something hit a wall when it only goes up or down? */
u16 contact_standing(Actor *actor) {
    s32 y;
    s32 dx;
    s32 dz;
    u16 hit;
    if (actor->model == 0) {
        g_contact.hit = 0;
        return 0;
    }
    y = actor->y;
    if (actor == g_actors) {
        actor->y += 0x33000;
    }
    actor->y -= actor->model->size;
    dx = actor->dx;
    dz = actor->dz;
    actor->dz = 0;
    actor->dx = 0;
    hit = contact_on_way(actor);
    actor->y = y;
    actor->dx = dx;
    actor->dz = dz;
    return hit;
}

/* The nearest thing in the way of all: another actor, or 1 = a wall. */
Actor *contact_any(Actor *actor, Actor *first, s32 how) {
    s32 room;
    s16 slope, angle;
    Actor *hit = contact_with_actors(actor, first, how);
    if (hit) {
        room = g_contact.room;
        slope = g_contact.slope;
        angle = g_contact.angle;
    } else {
        room = 0;
        slope = 0;
        angle = 0;
    }
    if (contact_room(actor)) {
        if (hit == 0) {
            hit = (Actor *)1;
        } else if (room < g_contact.room) {
            g_contact.room = room;
            g_contact.slope = slope;
            g_contact.angle = angle;
        }
    } else if (hit) {
        g_contact.room = room;
        g_contact.slope = slope;
        g_contact.angle = angle;
    }
    return hit;
}
