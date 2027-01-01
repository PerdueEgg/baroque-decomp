#include "globals.h"
#include "palette.h"

/* How enemies and characters find their way to somebody, and the things they carry in front of them. */

typedef struct {
    u16 mode;
    u8 unused_02[0x1e];
    void *room;                 /* 0x20: a PictureRoom (copy.c), here the picture itself */
    s32 unused_24;
} CarriedPicture;               /* 0x28 bytes, the same as an ImagePlace */
typedef struct { s32 at; u16 number; } Loaded;          /* what has been loaded, and as which picture or color table */
typedef struct { u32 pictures; s32 cluts; s32 unused_08; } EnemyFiles;
typedef struct { s32 at; u8 width, height, clut, unused_07; } CarriedPart;     /* clut: bit 7 = ? */

extern __declspec(data) CarriedPicture g_image_places[];
extern __declspec(data) Loaded g_carried_cluts[4];      /* 0x800bf620 */
extern __declspec(data) Loaded g_carried_pictures[8];   /* 0x800bf640 */
extern __declspec(data) EnemyFiles g_enemy_files[];     /* 0x800c060c */
extern u16 g_next_carried_clut, g_next_carried_picture; /* 0x80068eb8, ba */
extern s32 g_carried_unused_a, g_carried_unused_b;
extern u16 g_turns_straight[], g_turns_corner[];      /* 0x8005e808, 810: which ways to try, one after another */
extern void clut_load(s32 index, void *src, u16 count);
extern void picture_room_clear(CarriedPicture *picture);
extern void image_part_load(CarriedPicture *picture, s32 base, s32 at, u16 width, u16 height, u16 fixed);
extern s32 direction_to(Actor *from, Actor *to);
extern void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor);
extern Actor *contact_any(Actor *actor, Actor *first, s32 a2);
extern s32 angle_turn(Actor *actor, s32 to, s16 step);
extern u16 actor_wander(Actor *actor, s32 speed, s32 turn);
extern void actor_walk_away(Actor *actor, s32 speed, s32 turn);
extern s32 map_object_at(Actor *actor);
void actor_walk_to(Actor *actor, Actor *target, s32 speed, s32 turn);

void carried_clear(void) {
    u16 n;
    Loaded *loaded;
    n = 8;
    loaded = g_carried_pictures;
    while (n--) {
        loaded->at = loaded->number = 0;
        loaded++;
    }
    n = 4;
    loaded = g_carried_cluts;
    while (n--) {
        loaded->at = loaded->number = 0;
        loaded++;
    }
    g_next_carried_picture = 0x6f;
    g_next_carried_clut = 0x11;
    g_carried_unused_b = g_carried_unused_a;
}

/* Gives an enemy something that is drawn along with it. */
Actor *carried_add(Actor *owner, CarriedPart *part, void *update) {
    Actor *carried;
    CarriedPicture *picture;
    u32 at;
    u32 clut;
    u16 kind;
    u16 i;
    carried = actor_add(update, 0x49, 0);
    if (!carried) {
        return carried;
    }
    owner->own68 = (s32)carried;
    owner->flags |= 0x40;
    carried->own68 = (s32)owner;
    carried->x = owner->x;
    carried->y = owner->y;
    carried->z = owner->z;
    kind = actor_info(owner)->id >> 10;
    picture = &g_image_places[g_next_carried_picture];
    carried->own6c = 0;
    do {
        at = part->at + g_enemy_files[kind].pictures;
        for (i = 0; i < 8; i++) {
            while (1) {             /* nothing; but with it the compiler does not count this as a loop */
                break;
            }
            if (g_carried_pictures[i].at == 0) {
                if (g_next_carried_picture >= 0x77) {
                    actor_remove(carried);
                    return 0;
                }
                picture->mode = 8;
                picture->room = picture;
                picture_room_clear(picture);
                image_part_load(picture, g_enemy_files[kind].pictures, part->at, part->width, part->height, part->clut & 0x80);
                g_carried_pictures[i].at = at;
                g_carried_pictures[i].number = g_next_carried_picture;
                g_next_carried_picture++;
                break;
            }
            if (at == g_carried_pictures[i].at) {
                break;
            }
            picture++;
        }
        if (i < 8) {
            if (!(carried->own6c & 0xfc00)) {
                carried->own6c = g_carried_pictures[i].number;
            }
        } else {
            actor_remove(carried);
            return 0;
        }
        clut = (u32)((u8 *)g_enemy_files[kind].cluts + ((part->clut & 0x7f) << 5));
        for (i = 0; i < 4; i++) {
            while (1) {
                break;
            }
            if (g_carried_cluts[i].at == 0) {
                if (g_next_carried_clut >= 0x15) {
                    actor_remove(carried);
                    return 0;
                }
                clut_load(g_next_carried_clut, (void *)clut, 1);
                g_carried_cluts[i].at = clut;
                g_carried_cluts[i].number = g_next_carried_clut;
                g_next_carried_clut++;
                break;
            }
            if (clut == g_carried_cluts[i].at) {
                break;
            }
        }
        if (i < 4) {
            if (!(carried->own6c & 0xfc00)) {
                carried->own6c |= g_carried_cluts[i].number << 10;
            }
        } else {
            actor_remove(carried);
            return 0;
        }
        part++;
    } while (part->width);
    return carried;
}

/* One step towards somebody; around what is in the way if need be. turn: how far it can turn in one go, 0 = at once,
 * bit 15 = without walking. info->turn_goal remembers the way last come from, so that it does not go back and forth. */
void actor_walk_to(Actor *actor, Actor *target, s32 speed, s32 turn) {
    s32 old_dx, old_dy, old_dz;
    ActorInfo *info;
    Actor *hit;
    s16 angle;
    u16 way, i, before;
    if (actor->flags & PARALYSED) {
        return;
    }
    if (actor->flags & EXHAUSTED) {
        speed >>= 2;
    }
    if (actor->flags & CONFUSED) {
        actor_wander(actor, speed, turn);
        return;
    }
    if (actor->flags & IN_DARKNESS) {
        actor_walk_away(actor, speed, turn);
        return;
    }
    old_dx = actor->dx;
    old_dy = actor->dy;
    old_dz = actor->dz;
    info = actor_info(actor);
    way = direction_to(actor, target);
    angle = (s16)way * 16;
    actor_set_speed(speed, 0, angle, actor);
    hit = contact_any(actor, g_actors, 0);
    if (hit && hit != target) {
        i = 0;
        before = info->turn_goal;
        if (info->turn_goal != 0xffff) {
            info->turn_goal &= 0xff;
            if (!(before & 0x8000)) {
                angle = info->turn_goal;
                angle ^= 0x80;
                angle *= 16;
                actor_set_speed(speed, 0, angle, actor);
                if (!contact_any(actor, g_actors, 0)) {
                    i = 0xffff;
                }
            }
        }
        way &= 0xe0;
        for (; i < 4; i++) {
            switch (way) {
            case 0x00: angle = g_turns_straight[i]; break;
            case 0x20: angle = g_turns_corner[i] + 0x40; break;
            case 0x40: angle = g_turns_straight[i] + 0x40; break;
            case 0x60: angle = g_turns_corner[i] + 0x80; break;
            case 0x80: angle = g_turns_straight[i] + 0x80; break;
            case 0xa0: angle = g_turns_corner[i] + 0xc0; break;
            case 0xc0: angle = g_turns_straight[i] + 0xc0; break;
            case 0xe0: angle = g_turns_corner[i]; break;
            }
            angle &= 0xff;
            if (angle != info->turn_goal) {
                angle *= 16;
                actor_set_speed(speed, 0, angle, actor);
                if (!contact_any(actor, g_actors, 0)) {
                    break;
                }
            }
        }
        if (i == 4) {
            actor->dz = actor->dy = actor->dx = 0;
            info->turn_goal = 0xffff;
        } else {
            info->turn_goal = (angle ^ 0x800) >> 4;
            info->turn_goal |= before & 4;
        }
    } else {
        if (info->turn_goal == 0xffff || !(info->turn_goal & 0x4000)) {
            if (info->turn_goal & 0x8000) {
                info->turn_goal = 0xffff;
            } else {
                info->turn_goal |= 0x8000;
            }
        }
    }
    if (actor->angle != angle) {
        if (turn == 0) {
            actor->angle = angle;
        } else {
            actor->angle = angle_turn(actor, angle, turn & 0xfff);
        }
        if (!(turn & 0x8000)) {
            actor_set_speed(speed, 0, actor->angle, actor);
            if (!contact_any(actor, g_actors, 0)) {
                actor_move(actor);
            }
        }
        info->turn_goal |= 0x4000;
    } else {
        if (!contact_any(actor, g_actors, 0)) {
            actor_move(actor);
        }
        if (info->turn_goal != 0xffff && (info->turn_goal & 0x4000)) {
            info->turn_goal &= ~0x4000;
        }
    }
    actor->dx = old_dx;
    actor->dy = old_dy;
    actor->dz = old_dz;
}

#define SQUARE 0x80000

/* One step away from somebody: through the door that lies furthest from their direction, or along the corridor. */
void actor_flee(Actor *actor, Actor *from, s32 speed, s32 turn) {
    s32 old_dx, old_dy, old_dz;
    Actor *goal;
    Room *room;
    Doorway *door, *best;
    u16 way, n, left, off, best_off;
    old_dx = actor->dx;
    old_dy = actor->dy;
    old_dz = actor->dz;
    way = direction_to(actor, from);
    goal = actor_find_free(0x41, 0x49);
    if (!goal) {
        actor_wander(actor, speed, turn);
    } else {
        goal->y = 0;
        n = room_inside(actor);
        if (n == 0xffff) {
            goal->x = (actor->x & 0xfff80000) + 0x40000;
            goal->z = (actor->z & 0xfff80000) + 0x40000;
            n = map_object_at(actor) & 0xff;
            switch (n) {
            case 0xec:
            case 0xfb:
            case 0xfc:
                if (way > 0x40 && way < 0xc0) {
                    goal->z += SQUARE;
                } else {
                    goal->z -= SQUARE;
                }
                break;
            case 0xed:
            case 0xfd:
            case 0xfe:
                if (way < 0x80) {
                    goal->x -= SQUARE;
                } else {
                    goal->x += SQUARE;
                }
                break;
            case 0xee:
                if (way > 0x60 && way < 0xe0) {
                    goal->x += SQUARE;
                } else {
                    goal->z -= SQUARE;
                }
                break;
            case 0xef:
                if (way > 0x20 && way < 0xa0) {
                    goal->x -= SQUARE;
                } else {
                    goal->z -= SQUARE;
                }
                break;
            case 0xf0:
                if (way > 0x20 && way < 0xa0) {
                    goal->z += SQUARE;
                } else {
                    goal->x += SQUARE;
                }
                break;
            case 0xf1:
                if (way > 0x60 && way < 0xe0) {
                    goal->z += SQUARE;
                } else {
                    goal->x -= SQUARE;
                }
                break;
            default:
                actor_wander(actor, speed, turn);
                way = 0xffff;
                break;
            }
            if (way != 0xffff) {
                actor_walk_to(actor, goal, speed, turn);
            }
        } else {
            room = room_get(n);
            door = room->doors;
            left = room->door_count;
            best_off = 0;
            best = 0;
            do {
                if (door->flags & 0x2000) {
                    goal->x = (door->x << 19) + (s32)0xff040000;
                    goal->z = -((door->y << 19) + (s32)0xff040000);
                    switch (door->flags & 0x300) {
                    case 0x000: goal->z += SQUARE; break;
                    case 0x200: goal->z -= SQUARE; break;
                    case 0x300: goal->x -= SQUARE; break;
                    case 0x100: goal->x += SQUARE; break;
                    }
                    off = direction_to(actor, goal) - way;
                    off &= 0xff;
                    if (off != 0x80 && (off & 0x80)) {
                        off ^= 0xff;
                        off++;
                    }
                    if (best_off < off || !best) {
                        best = door;
                        best_off = off;
                    }
                }
                door++;
            } while (--left);
            if (best) {
                goal->x = (best->x << 19) + (s32)0xff040000;
                goal->z = -((best->y << 19) + (s32)0xff040000);
                if ((actor->x & 0xfff80000) == (goal->x & 0xfff80000) && (actor->z & 0xfff80000) == (goal->z & 0xfff80000)) {
                    switch (best->flags & 0x300) {
                    case 0x000: goal->z += SQUARE; break;
                    case 0x200: goal->z -= SQUARE; break;
                    case 0x300: goal->x -= SQUARE; break;
                    case 0x100: goal->x += SQUARE; break;
                    }
                }
                actor_walk_to(actor, goal, speed, turn);
            }
        }
        actor_remove(goal);
    }
    actor->dx = old_dx;
    actor->dy = old_dy;
    actor->dz = old_dz;
}
