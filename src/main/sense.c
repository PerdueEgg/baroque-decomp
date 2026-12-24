#include "globals.h"
#include "math3d.h"

/* Directions, and sending things to other places. */

extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_map_objects[];
extern u32 room_find_other(Actor *actor, u16 room);
extern s32 actor_put_in_room(Actor *actor, u16 room);
extern void actor_put_on_square(Actor *actor, u16 square);
extern s32 square_is_free(Actor *actor, u16 square, void *map);

/* The way from one actor to another, in 256 steps. The angle within an eighth of a circle comes from a table. */
typedef union { s16 value; s8 part[2]; } Split;
extern s16 g_angle_steps_too[32];                           /* 0x8005e764 */
#define UNITS(x) (((x) >> 12) + 1 + 0x7fff)

s32 direction_to(Actor *from, Actor *to) {
    Split across, along;
    u16 way, n;                 /* n is also used for swapping the two */
    way = 0x40;
    across.value = UNITS(to->x) - UNITS(from->x);
    if (across.value < 0) {
        across.value = -across.value;
        way = 0x80;
    }
    along.value = UNITS(from->z) - UNITS(to->z);
    if (along.value < 0) {
        along.value = -along.value;
        way ^= 0x40;
    }
    if (!(way & 0x40)) {
        n = across.value;
        across.value = along.value;
        along.value = n;
    }
    if (along.value >= across.value) {
        way |= 0x20;
        if (across.value == along.value) {
            return way;
        }
        n = across.value;
        across.value = along.value;
        along.value = n;
    }
    while (across.part[1] | along.part[1]) {
        across.value >>= 1;
        along.value >>= 1;
    }
    across.value = (along.value << 8) / across.value;
    n = 0;
    while (across.value >= g_angle_steps_too[(u32)n]) {
        n++;
        if (n >= 32) {
            if ((long)way & 0x20) {
                return way;
            }
            way = ((long)way + n) & 0xff;
            return way;
        }
    }
    if (way & 0x20) {
        n = (n ^ 0x1f) + 1;
    }
    way = (way + n) & 0xff;
    return way;
}

/* The same, seen from where the first one looks: 0 = straight ahead. */
u16 direction_seen(Actor *from, Actor *to) {
    u16 way, facing;
    way = direction_to(from, to);
    facing = from->angle >> 4;
    way -= facing;
    way &= 0xff;
    return way;
}

/* Lets an actor go in a direction. up: 0 = level. */
void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor) {
    actor->dx = fixed_mul(speed, fixed_mul(rcos(up), rsin(angle)));
    actor->dy = fixed_mul(speed, -rsin(up));
    actor->dz = fixed_mul(speed, fixed_mul(rcos(up), rcos(angle)));
}

/* Sends something to another place on the floor, usually into another room. */
s32 actor_put_anywhere(Actor *actor, u16 room) {
    u16 kind, square, skip;
    u16 tries;
    s32 angle;
    u16 other = g_region & 0xff00;
    if (other == 0 || other == 0x300) {
        return 0;
    }
    kind = actor_kind(actor);
    if (random_range(0, 255) < 25 || kind == 0x10 || kind == 0x13) {
        other = 0xffff;
    } else {
        other = room_find_other(actor, room | 0x4000);
    }
    if (other != 0xffff) {
        if (actor_put_in_room(actor, other)) {
            return 1;
        }
    } else {
        angle = random_next() & 0xc00;
        if (actor == g_actors) {
            actor->turn.y = angle;
        } else {
            actor->angle = angle;
        }
    }
    square = random_range(0x208, 0xdf8);
    skip = random_range(4, 16);
    tries = 0x2000;
    do {
        other = g_map_objects[square] & 0xff;
        if (kind == 0x10 || kind == 0x13) {
            other = other == 0xec || other == 0xed;
        } else {
            other = other != 0xff && other >= 0xec;
        }
        if (other) {
            actor_put_on_square(actor, square);
            if (square_is_free(actor, square, g_map_objects)) {
                if (skip) {
                    skip--;
                } else {
                    return 1;
                }
            }
        }
        square++;
        square &= 0xfff;
    } while (--tries);
    return 0;
}
