#include "rooms.h"
#include "story.h"
#include "main.h"

/* Making a floor: laying out the rooms and joining their doors. */

/* Puts "count" rooms on the floor, each one at a door of one before it. */
void floor_lay_rooms(u16 count) {
    Doorway *end;
    Doorway *doors;
    u16 side;
    u16 x;
    Doorway *door;
    u16 n;
    Room *room;
    Room *next;
    u16 y;
    u16 left;
    Room *rooms;
    u16 number;
    number = 1;
    switch (g_region & 0xff00) {
    case 0:
    case 0x300:
        x = 0;
        y = 0;
        break;
    default:
        y = x = 3;
        break;
    }
    for (n = 0, room = g_rooms->rooms; n < g_rooms->count; room++, n++) {
        if (room->flags & 1) {
            break;
        }
    }
    if (n == g_rooms->count) {
        n = g_rooms->count;
        rooms = room = g_rooms->rooms;
        next = g_rooms->rooms + n;
        room = rooms + random_range(0, n - 1);
        do {
            if (!(room->flags & 2)) {
                break;
            }
            room++;
            if (room == next) {
                room = g_rooms->rooms;
            }
        } while (--n);
    }
    while (1) {
        switch (g_region & 0xff00) {
        case 0:
        case 0x300:
            while (1) {
                n = room_fits(room, x, y, 7, 7);
                break;
            }
            break;
        default:
            n = room_fits(room, x, y, 6, 6);
            break;
        }
        if (n) {
            room_place(room, x, y);
            count--;
            break;
        }
        n = random_range(0, 31);
        x += n;
        x &= 7;
        if (x == 7) {
            x--;
        } else if (x == 0) {
            x++;
        }
        y += (n & 0x18) >> 3;
        y &= 7;
        if (y == 7) {
            y--;
        } else if (y == 0) {
            y++;
        }
    }
    if (count == 0) {
        return;
    }
    while (1) {
        left = room->door_count;
        if (left == 0) {
            return;
        }
        door = room->doors;
        end = door + left;
        doors = door;
        door = doors + random_range(0, left - 1);
        while (1) {
            if (!(door->flags & 0x3000)) {
                while (1) {
                    side = door->flags & 0x300;
                    break;
                }
                n = (u16)side >> 8;
                x = (door->x >> 3) + g_side_steps[n].x;
                y = (door->y >> 3) + g_side_steps[n].y;
                if (x >= 8 || y >= 8) {
                    door->flags |= 0x1000;
                } else {
                    next = room_find_next(side ^ 0x200, x, y, number);
                    if (next) {
                        if (next != (Room *)1) {
                            door->flags |= number | 0x2000;
                            count--;
                            if (count == 0) {
                                return;
                            }
                            number++;
                            room = next;
                            break;
                        }
                    } else {
                        door->flags |= 0x1000;
                    }
                }
            }
            left--;
            if (left == 0) {
                room->flags |= 0x1000;
                room = room_find_open();
                if (room == 0) {
                    return;
                }
                break;
            }
            door++;
            if (door == end) {
                door = room->doors;
            }
        }
    }
}

/* Digs the corridors: first between the doors that belong together, then from those left over to any that are near. */
void floor_join_rooms(void) {
    Room *room = g_rooms->rooms;
    u16 left = g_rooms->count;
    Doorway *door;
    u16 doors, side;
    do {
        door = room->doors;
        doors = room->door_count;
        while (doors) {
            if (door->flags & 0xff) {
                door_join_same(room, door);
            }
            door++;
            doors--;
        }
        room++;
    } while (--left);
    if ((g_region & 0xff00) != 0x200 || (g_story_flags & STORY_END_4)) {
        room = g_rooms->rooms;
        left = g_rooms->count;
        do {
            if (room->flags & 0x2000) {
                door = room->doors;
                doors = room->door_count;
                while (doors) {
                    if (!(door->flags & 0x2000)) {
                        side = door->flags - 0x100;
                        side &= 0x300;
                        door_join_near(door, side);
                    }
                    door++;
                    doors--;
                }
            }
            room++;
        } while (--left);
    }
    room = g_rooms->rooms;
    left = g_rooms->count;
    do {
        if (room->flags & 0x2000) {
            door = room->doors;
            doors = room->door_count;
            while (doors) {
                if (!(door->flags & 0x2000)) {
                    door_close(door);
                }
                door++;
                doors--;
            }
        }
        room++;
    } while (--left);
}

/* Is there space for the room with its corner there? */
u16 room_fits(Room *room, u16 x, u16 y, u16 x_max, u16 y_max) {
    u8 *place = room->place;
    u16 left = room->place_count;
    u16 at_x, at_y;
    do {
        at_x = x + (*place & 7);
        at_y = y + ((*place & 0xf8) >> 3);
        if (at_x > x_max || at_y > y_max) {
            return 0;
        }
        if (g_room_map[(at_y << 3) + at_x] != 0xff) {
            return 0;
        }
        place++;
    } while (--left);
    return 1;
}

/* Picks a room that has a door on that side and fits with it at (x, y), and puts it there; first of all one that has to be
 * on the floor (flag 1). 0 = there is none, 1 = none that fits now. */
Room *room_find_next(u16 side, u16 x, u16 y, u16 number) {
    Room *room, *end;
    Doorway *door;
    u16 round, left, good;
    s32 seen;
    for (round = 0; round < 2; round++) {
        seen = 0;
        room = g_rooms->rooms;
        left = g_rooms->count;
        end = room + left;
        room += rand() % left;
        do {
            if (round == 0) {
                good = !(room->flags & 2) && !(room->flags & 0x2000) && (room->flags & 1);
            } else {
                if ((g_region & 0xff00) == 0x200 && seen) {
                    return 0;
                }
                good = !(room->flags & 2) && !(room->flags & 0x2000);
            }
            if (good) {
                door = room_find_door(room, side);
                if (door) {
                    u16 at_x = x - (door->x >> 3);
                    u16 at_y = y - (door->y >> 3);
                    if (room_fits(room, at_x, at_y, 7, 7)) {
                        room_place(room, at_x, at_y);
                        door->flags |= number | 0x2000;
                        return room;
                    }
                }
                if (round == 0) {
                    seen = 1;
                }
            }
            room++;
            if (room == end) {
                room = g_rooms->rooms;
            }
        } while (--left);
        if (seen) {
            return (Room *)1;
        }
    }
    return 0;
}

/* A room on the floor that may still have a door to go on from. */
Room *room_find_open(void) {
    Room *room = g_rooms->rooms;
    u16 left = g_rooms->count;
    do {
        if ((u16)(room->flags & 0x3000) == 0x2000) {
            return room;
        }
        room++;
    } while (--left);
    return 0;
}

/* Puts the numbers of models on a patch of the room's squares. */
void room_put_models(Room *room, RoomThing *thing, s32 changed) {
    s32 *square;
    u8 *patch = thing->data;
    u16 from;
    u8 place = room->place[0];
    u16 w, width, h;
    from = (u16)(((u16)place & 7) * 8) + ((u16)(place & 0xf8) * 64);
    from += (u16)(patch[0] + (patch[1] << 6));
    w = patch[2];
    width = w;
    h = patch[3];
    patch += 4;
    do {
        square = &g_map_objects[from];
        do {
            *square &= ~0xff0000;
            *square |= *patch << 16 & 0xff0000;
            if (thing->kind == 1) {
                *square |= 0x400000;
                square_reset_colors(*square, changed);
            }
            square++;
            patch++;
        } while (--w);
        w = width;
        from += 64;
    } while (--h);
}

void room_put_door_marks(Room *room, RoomThing *thing) {
    u8 *patch = thing->data;
    u16 w;
    u16 h;
    s32 *square;
    u16 from;
    s32 width;
    u8 place = room->place[0];
    from = (u16)((place & 7) * 8) + (u16)(place & 0xf8) * 64;
    from += patch[0] + patch[1] * 64;
    w = place = patch[2];
    width = w;
    h = patch[3];
    patch += 4;
    do {
        square = &g_map_objects[from];
        do {
            *square &= ~0x3f00;
            *square |= *patch << 8 & 0x3f00;
            square++;
            patch++;
        } while (--w);
        w = width;
        from += 64;
    } while (--h);
}

Doorway *room_find_door(Room *room, u16 side) {
    u16 left = room->door_count;
    Doorway *door;
    if (left) {
        door = room->doors;
        do {
            if (side == (door->flags & 0x300)) {
                return door;
            }
            door++;
        } while (--left);
    }
    return 0;
}

/* A corridor from this door to the one with the same number. */
void door_join_same(Room *room, Doorway *door) {
    u16 number;
    u16 flags;
    u16 left;
    Doorway *to;
    u16 doors;
    Room *other;
    flags = door->flags;
    number = flags & 0xff;
    other = g_rooms->rooms;
    left = g_rooms->count;
    do {
        if (other != room) {
            to = other->doors;
            doors = other->door_count;
            do {
                if (number == (to->flags & 0xff)) {
                    switch (flags & 0x300) {
                    case UP:
                        corridor_down(to, door);
                        break;
                    case DOWN:
                        corridor_down(door, to);
                        break;
                    case LEFT:
                        corridor_right(to, door);
                        break;
                    case RIGHT:
                        corridor_right(door, to);
                        break;
                    }
                    to->flags &= 0xff00;
                    door->flags &= 0xff00;
                    return;
                }
                to++;
            } while (--doors);
        }
        other++;
    } while (--left);
}
