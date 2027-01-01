#include "rooms.h"

/* The rooms of a floor and what is in them. */

#include "bag.h"
#include "before.h"

extern s32 actor_put_in_room(Actor *actor, u16 room);
extern void item_lie(Actor *actor);
extern Actor *enemy_create(void);
extern void door_hit_pushers(SmallEffect *self);
s32 colors_mix();
extern u16 g_model_colors;                              /* 0x80069010: 0x8000 = towards the second set; & 0x3fff = how far */
extern __declspec(data) u32 g_colors_done[2][2];

/* Takes over the corner colors of a square's model, from the changed set or its own. */
void square_reset_colors(s32 square, s32 changed) {
    u32 ***other;
    u32 **from;
    u32 **to;
    u16 parts;
    ModelPart *part;
    u32 ***now;
    FloorModels *models;
    u32 which;
    u32 n;
    u32 *a;
    u32 *b;
    u16 faces;
    which = square & 0x3f0000;
    if (which == 0x3f0000) {
        return;
    }
    which >>= 16;
    now = g_rooms->colors_now[which];
    other = g_rooms->colors_from[which];
    n = square & 0xff;
    parts = ENTRY(FloorModels, g_floor->models_a, n, 3)->count;
    part = ENTRY(FloorModels, g_floor->models_a, n, 3)->parts;
    do {
        faces = part->model->face_count;
        if (changed) {
            from = *other;
        } else {
            from = part->model->shades;
        }
        to = *now;
        do {
            a = *from;
            b = *to;
            from++;
            to++;
            b[0] = a[0];
            b[1] = a[1];
            b[2] = a[2];
            b[3] = a[3];
        } while (--faces);
        part++;
        other++;
        now++;
    } while (--parts);
}

/* The same a little at a time, between the model's own colors and the other set. Every model is done once per picture;
 * 1 = still on its way. */
s32 square_change_colors(s32 square) {
    u32 ***other;
    u32 which;
    s32 bit;
    u32 ***now;
    FloorModels *models;
    ModelPart *part;
    u32 **from;
    u32 **to;
    u32 **mixed;
    u16 parts;
    u16 faces;
    u16 moving;
    which = (u32)(square & 0x3f0000) >> 16;
    bit = 1;
    if (which < 32) {
        if (which) {
            bit <<= which;
        }
        if (g_colors_done[0][0] & bit) {
            return 0;
        }
        if (g_colors_done[0][1] & bit) {
            return 1;
        }
    } else {
        if (which != 32) {
            bit <<= which - 32;
        }
        if (g_colors_done[1][0] & bit) {
            return 0;
        }
        if (g_colors_done[1][1] & bit) {
            return 1;
        }
    }
    now = g_rooms->colors_now[which];
    other = g_rooms->colors_from[which];
    moving = square & 0xff;
    models = ENTRY(FloorModels, g_floor->models_a, moving, 3);
    parts = models->count;
    part = models->parts;
    moving = 0;
    do {
        to = *other;
        faces = part->model->face_count;
        from = part->model->shades;
        mixed = *now;
        do {
            moving = moving | colors_mix(*from, *to, *mixed);
            from++;
            to++;
            mixed++;
        } while (--faces);
        part++;
        other++;
        now++;
    } while (--parts);
    if (moving) {
        if (which < 32) {
            g_colors_done[0][1] |= bit;
        } else {
            g_colors_done[1][1] |= bit;
        }
        return 1;
    }
    if (which < 32) {
        g_colors_done[0][0] |= bit;
    } else {
        g_colors_done[1][0] |= bit;
    }
    return 0;
}

/* Four colors between two sets, as far as g_model_colors says. */
s32 colors_mix(s32 *from, s32 *to, s32 *out) {
    s32 part;
    s32 red;
    s32 green;
    s32 blue;
    s32 there;
    u32 i;
    if ((g_model_colors & 0x3fff) < 0x2000) {
        part = (g_model_colors & 0x3fff) >> 8;
        for (i = 0; i < 4; i++) {
            if (*from != *to) {
                red = *from & 0xff;
                green = *from & 0xff00;
                blue = *from & 0xff0000;
                there = *to & 0xff;
                if (red < there) {
                    there -= red;
                    there += 1;
                    there *= part;
                    there >>= 5;
                    there &= 0xff;
                    red += there;
                } else {
                    there = red - there;
                    there += 1;
                    there *= part;
                    there >>= 5;
                    there &= 0xff;
                    red -= there;
                }
                red &= 0xff;
                there = *to & 0xff00;
                if (green < there) {
                    there -= green;
                    there += 0x100;
                    there *= part;
                    there >>= 5;
                    there &= 0xff00;
                    green += there;
                } else {
                    there = green - there;
                    there += 0x100;
                    there *= part;
                    there >>= 5;
                    there &= 0xff00;
                    green -= there;
                }
                green &= 0xff00;
                there = *to & 0xff0000;
                if (blue < there) {
                    there -= blue;
                    there += 0x10000;
                    there *= part;
                    there >>= 5;
                    there &= 0xff0000;
                    blue += there;
                } else {
                    there = blue - there;
                    there += 0x10000;
                    there *= part;
                    there >>= 5;
                    there &= 0xff0000;
                    blue -= there;
                }
                blue &= 0xff0000;
                *out = red | green | blue;
            } else {
                *out = *to;
            }
            from++;
            to++;
            out++;
        }
        return 1;
    }
    for (i = 0; i < 4; i++) {
        *out++ = *to++;
    }
    return 0;
}

void rooms_use(RoomSet *set) {
    g_rooms = set;
}

Room *room_get(u32 n) {
    if (n >= g_rooms->count) {
        return 0;
    }
    return &g_rooms->rooms[n];
}

u16 room_number(Room *room) {
    return ((u32)room - (u32)g_rooms->rooms) / sizeof(Room);
}

u16 room_count(void) {
    return g_rooms->count;
}

/* Has a room to be on the floor, or must it not? */
void room_take(u16 n, s32 take) {
    Room *room;
    if (n < g_rooms->count) {
        room = &g_rooms->rooms[n];
        if (take) {
            room->flags &= 0xff00;
            room->flags |= 0x71;
        } else {
            room->flags |= 2;
        }
    }
}

/* Adds to what is in some rooms; the longer lists go to where there is space. */
void rooms_add_things(MoreThings *more, u16 count) {
    u16 round;
    RoomThing *to;
    Room *room;
    RoomThing *from;
    u16 n;
    RoomThing *start;
    to = (RoomThing *)0x801e9800;
    do {
        if (more->room >= g_rooms->count) {
            return;
        }
        {
            start = to;
            room = &g_rooms->rooms[more->room];
            for (round = 0; round < 2; round++) {
                if (round == 0) {
                    from = room->things;
                    n = room->thing_count;
                } else {
                    from = more->things;
                    n = more->count;
                }
                while (n) {
                    to->kind = from->kind;
                    to->data = from->data;
                    to++;
                    from++;
                    n--;
                }
            }
            room->things = start;
            room->thing_count += more->count;
            more++;
        }
    } while (--count);
}

void floor_make(u16 count) {
    rooms_clear();
    floor_lay_rooms(count);
    floor_join_rooms();
}

/* Takes all rooms off the floor again. */
void rooms_clear(void) {
    u16 n;
    u16 left;
    Doorway *door;
    Room *room;
    s32 *p;
    u8 y;
    u8 *place;
    u8 x;
    u8 first;
    p = (s32 *)g_room_map;
    for (n = 0; n < 16; n++) {
        *p++ = -1;
    }
    p = g_map_objects;
    for (n = 0; n < 0x1000; n++) {
        *p++ = 0xffffff;
    }
    room = g_rooms->rooms;
    n = g_rooms->count;
    do {
        room->flags &= 0xff;
        place = room->place;
        left = room->place_count;
        first = *place;
        x = (first & 7) * 8;
        y = first & 0xf8;
        do {
            *place -= first;
            place++;
        } while (--left);
        door = room->doors;
        left = room->door_count;
        while (left) {
            door->flags &= 0x300;
            door->x -= x;
            door->y -= y;
            door++;
            left--;
        }
        room++;
    } while (--n);
}

/* Puts a room on the floor: its number, its doors, its squares, and what lies and stands in it. */
void room_place(Room *room, u16 x, u16 y) {
    SmallEffect *effect;
    u8 *look;
    u16 at;
    Doorway *door;
    RoomFinds *finds;
    RoomFind *find;
    u8 *place;
    s32 here_x;
    s32 number;
    u16 turn;
    u16 tries;
    SmallEffect *(*make)(void);
    u16 n;
    u16 left_x;
    u8 *square;
    RoomSpot *spot;
    u16 first;
    s32 here_z;
    u32 *to;
    Actor *actor;
    s32 down;
    u16 chance;
    RoomThing *thing;
    u16 height;
    RoomShape *shape;
    u16 here;
    u16 what;
    room->flags |= 0x2000;
    number = (u8)room_number(room);
    first = x + (down = y * 8);
    place = room->place;
    n = room->place_count;
    do {
        *place += first;
        g_room_map[*place] = number;
        place++;
    } while (--n);
    left_x = x * 8;
    height = (u16)down;
    door = room->doors;
    for (n = room->door_count; n; n--) {
        door->x += left_x;
        door->y += height;
        door++;
    }
    here_x = left_x << 19;
    at = left_x + height * 64;
    here_z = height << 19;
    shape = room->shape;
    at += (u16)(shape->x + shape->y * 64);
    left_x = shape->w;
    n = left_x;
    height = shape->h;
    look = room->looks;
    square = (u8 *)((s32)shape + 4);
    turn = 0;
    do {
        to = (u32 *)&g_map_objects[at];
        do {
            *to &= 0xffff0000;
            *to |= *square;
            switch (turn) {
            case 0:
                *to |= (*look << 8) & 0xc000;
                break;
            case 1:
                *to |= (*look << 10) & 0xc000;
                break;
            case 2:
                *to |= (*look << 12) & 0xc000;
                break;
            case 3:
                *to |= (*look << 14) & 0xc000;
                look++;
                break;
            }
            turn++;
            turn &= 3;
            square++;
            to++;
        } while (--left_x);
        at += 64;
        left_x = n;
    } while (--height);
    if ((thing = room->things) == 0) {
        return;
    }
    n = room->thing_count;
    here = number;
    do {
        switch (thing->kind) {
        case 0:
        case 1:
            if (g_region == 0x102 || g_region == 0x103) {
                room_put_models(room, thing, g_game_flags & 0x400000);
            } else {
                room_put_models(room, thing, 0);
            }
            break;
        case 2:
            if (g_floor->spawns) {
                spot = thing->data;
                if (g_floor->spawns[spot->what].create) {
                    actor = g_floor->spawns[spot->what].create();
                    if (actor) {
                        actor->x = (spot->x << 12) + here_x - 0x1000000;
                        actor->y = (spot->y << 16) >> 4;
                        actor->z = -((spot->z << 12) + here_z - 0x1000000);
                        if (spot->angle == 0xff) {
                            actor->angle = random_next() & 0xc00;
                        } else {
                            actor->angle = spot->angle * 16;
                        }
                    }
                }
            }
            break;
        case 3:
            if (g_floor->effects) {
                spot = thing->data;
                make = g_floor->effects[spot->what];
                if (make) {
                    effect = make();
                    if (effect) {
                        effect->x = (spot->x << 12) + here_x - 0x1000000;
                        effect->y = (spot->y << 16) >> 4;
                        effect->z = -((spot->z << 12) + here_z - 0x1000000);
                        effect->flags = spot->angle;
                        effect->what = spot->what;
                    }
                }
            }
            break;
        case 4:
            /* one of several lists, by chance */
            finds = thing->data;
            chance = random_range(0, 15);
            for (; (find = finds->finds); finds++) {
                if (finds->story == 0 || (finds->story & (u16)g_story_flags)) {
                    if (chance < finds->chance) {
                        for (; find->what != 0xffff; find++) {
                            if (find->what & 0xf00) {
                                actor = actor_add(item_lie, 15, 0);
                                if (actor) {
                                    what = find->what;
                                    if (what == 0xf00) {
                                        what = item_pick();
                                    } else if ((what & 0xff) == 0) {
                                        what = item_pick_kind(what);
                                    }
                                    item_make(actor, what);
                                    item_lie(actor);
                                    if (find->anywhere) {
                                        if (actor_put_in_room(actor, here) == 0) {
                                            actor_remove(actor);
                                        }
                                    } else {
                                        actor->x = (find->x << 12) + here_x - 0x1000000;
                                        actor->z = -((find->z << 12) + here_z - 0x1000000);
                                    }
                                }
                            } else {
                                if (find->what == 0xff) {
                                    for (tries = 0; tries < 10; tries++) {
                                        actor = enemy_create();
                                        what = actor_kind(actor);
                                        if (what != 0x10 && what != 0x13) {
                                            break;
                                        }
                                        actor_remove(actor);
                                        actor = 0;
                                    }
                                } else {
                                    if (g_floor->spawns[find->what].create) {
                                        actor = g_floor->spawns[find->what].create();
                                    } else {
                                        actor = 0;
                                    }
                                }
                                if (actor) {
                                    if (find->anywhere) {
                                        if (actor_put_in_room(actor, here) == 0) {
                                            actor_remove(actor);
                                        }
                                    } else {
                                        actor->x = (find->x << 12) + here_x - 0x1000000;
                                        actor->z = -((find->z << 12) + here_z - 0x1000000);
                                    }
                                }
                            }
                        }
                        break;
                    }
                    chance -= finds->chance;
                }
            }
            break;
        case 5:
            room_put_door_marks(room, thing);
            effect = small_effect_add(door_hit_pushers);
            if (effect) {
                effect->what = number | 0xff00;
                for (turn = 0; turn < 4; turn++) {
                    *(s32 *)effect->pushed[turn] = -1;
                }
            }
            break;
        }
        thing++;
    } while (--n);
}
