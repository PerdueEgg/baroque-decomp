#include "tables.h"
#include "rooms.h"

/* The corridors between the rooms of a floor. */

/* The shapes of a corridor's squares, by which sides are open. */
enum {
    PIPE_V = 0xec, PIPE_H = 0xed,
    BEND_EE = 0xee, BEND_EF = 0xef, BEND_F0 = 0xf0, BEND_F1 = 0xf1,
    CROSS = 0xf2,
    TEE_F7 = 0xf7, TEE_F8 = 0xf8, TEE_F9 = 0xf9, TEE_FA = 0xfa,
    END_UP = 0xfb, END_DOWN = 0xfc, END_LEFT = 0xfd, END_RIGHT = 0xfe,     /* in front of a door */
    NOTHING = 0xff
};

extern __declspec(data) NearPlace g_near_places[12];     /* 0x800f36b0 */

/* Looks for a free door near this one, around the piece of the floor in front of it, and digs a corridor there. */
void door_join_near(Doorway *door, u16 dir) {
    u16 dig_x;
    u16 dig_y;
    u16 away;
    u16 tries;
    u16 n;
    u16 at_x;
    u16 at_y;
    u16 x;
    u16 y;
    u32 count;
    u16 number;
    u16 turn;
    s32 side;
    Room *room;
    Doorway *other;
    dig_x = door->x;
    dig_y = door->y;
    at_x = dig_x >> 3;
    at_y = dig_y >> 3;
    for (tries = 0; tries < 2; tries++) {
        for (;;) {
            switch (dir) {
            case GO_UP:
                at_y--;
                break;
            case GO_RIGHT:
                at_x++;
                break;
            case GO_DOWN:
                at_y++;
                break;
            case GO_LEFT:
                at_x--;
                break;
            }
            if (at_x >= 8 || at_y >= 8 || g_room_map[(at_y << 3) + at_x] != 0xff) {
                return;
            }
            for (n = 0; n < 12; n++) {
                switch (dir) {
                case GO_UP:
                    x = at_x + g_near_places[n].y;
                    y = at_y - g_near_places[n].x;
                    break;
                case GO_RIGHT:
                    x = at_x + g_near_places[n].x;
                    y = at_y + g_near_places[n].y;
                    break;
                case GO_DOWN:
                    x = at_x - g_near_places[n].y;
                    y = at_y + g_near_places[n].x;
                    break;
                default:
                    x = at_x - g_near_places[n].x;
                    y = at_y - g_near_places[n].y;
                    break;
                }
                if (x < 8 && y < 8) {
                    number = g_room_map[(y << 3) + x];
                    if (number != 0xff) {
                        room = &g_rooms->rooms[number];
                        other = room->doors;
                        turn = g_near_places[n].turn;
                        count = room->door_count;
                        side = (dir + turn) & 0x300;
                        do {
                            away = side;
                            if (!(other->flags & 0x2000) && (u16)away == (other->flags & 0x300) && x == other->x >> 3 &&
                                y == other->y >> 3) {
                                corridor_dig(13, &dig_x, &dig_y, dir, 0);
                                switch (g_near_places[n].turn & 0x300) {
                                case 0:
                                    corridor_dig(1, &dig_x, &dig_y, dir, other);
                                    corridor_dig(2, &dig_x, &dig_y, dir | 2, other);
                                    break;
                                case 0x200:
                                    corridor_dig(1, &dig_x, &dig_y, dir, other);
                                    corridor_dig(0, &dig_x, &dig_y, dir | 2, other);
                                    break;
                                case 0x300:
                                    corridor_dig(1, &dig_x, &dig_y, dir | 1, other);
                                    corridor_dig(1, &dig_x, &dig_y, dir | 2, other);
                                    break;
                                case 0x100:
                                    corridor_dig(1, &dig_x, &dig_y, dir | 1, other);
                                    corridor_dig(3, &dig_x, &dig_y, dir | 2, other);
                                    break;
                                }
                                other->flags |= 0x2000;
                                door->flags |= 0x2000;
                                return;
                            }
                            other++;
                        } while (count = (u16)--count);
                        if (count == 0 && (turn & 0x1000)) {
                            if (n >= 6) {
                                break;
                            }
                            n = 5;
                        }
                    }
                }
            }
            break;
        }
    }
}

/* A door that leads nowhere is walled up. */
void door_close(Doorway *door) {
    u16 square = (door->y << 6) + door->x;
    g_map_objects[square] &= ~0x3f00;
    switch (door->flags & 0x300) {
    case UP:
        g_map_objects[square] |= 0x100;
        break;
    case RIGHT:
        g_map_objects[square] |= 0x1100;
        break;
    case DOWN:
        g_map_objects[square] |= 0x2100;
        break;
    case LEFT:
        g_map_objects[square] |= 0x3100;
        break;
    }
}

/* Straight down from one door to another, with one step to the side where two pieces of the floor meet. */
void corridor_down(Doorway *from, Doorway *to) {
    s16 x, y, left, side;
    x = from->x;
    y = from->y + 1;
    left = to->y - y - 1;
    square_set(x, y, END_UP);
    y++;
    left--;
    while (left) {
        if ((y & 7) == 7) {
            side = to->x - from->x;
            if (side) {
                if (side < 0) {
                    side = -side;
                    square_set(x, y, BEND_F1);
                    x--;
                    side--;
                    while (side) {
                        square_set(x, y, PIPE_H);
                        x--;
                        side--;
                    }
                    square_set(x, y, BEND_EE);
                } else {
                    square_set(x, y, BEND_F0);
                    x++;
                    side--;
                    while (side) {
                        square_set(x, y, PIPE_H);
                        x++;
                        side--;
                    }
                    square_set(x, y, BEND_EF);
                }
                y++;
                left--;
                if (left == 0) {
                    break;
                }
            }
        }
        square_set(x, y, PIPE_V);
        y++;
        left--;
    }
    square_set(x, y, END_DOWN);
}

void corridor_right(Doorway *from, Doorway *to) {
    s16 x, y, left, side;
    x = from->x + 1;
    y = from->y;
    left = to->x - x - 1;
    square_set(x, y, END_LEFT);
    x++;
    left--;
    while (left) {
        if ((x & 7) == 7) {
            side = to->y - from->y;
            if (side) {
                if (side < 0) {
                    side = -side;
                    square_set(x, y, BEND_F1);
                    y--;
                    side--;
                    while (side) {
                        square_set(x, y, PIPE_V);
                        y--;
                        side--;
                    }
                    square_set(x, y, BEND_EE);
                } else {
                    square_set(x, y, BEND_EF);
                    y++;
                    side--;
                    while (side) {
                        square_set(x, y, PIPE_V);
                        y++;
                        side--;
                    }
                    square_set(x, y, BEND_F0);
                }
                x++;
                left--;
                if (left == 0) {
                    break;
                }
            }
        }
        square_set(x, y, PIPE_H);
        x++;
        left--;
    }
    square_set(x, y, END_RIGHT);
}

void square_set(u16 x, u16 y, u16 piece) {
    x += (u16)(y << 6);
    g_map_objects[x] &= ~0xff;
    g_map_objects[x] |= piece;
}

/* Digs a corridor from (*px, *py) and leaves them where it has come to. "what" & 3 = which way, as seen from "dir": 0 = up,
 * 1 = right, 2 = down, 3 = left; & 12 = only the square in front of a door. dir & 3: 2 = up to the door "to"; 1 = as away
 * as its piece of the floor and round the corner; 0 = until it is level with it. */
void corridor_dig(u16 what, u16 *px, u16 *py, u16 dir, Doorway *to) {
    u16 x, y, left;
    left = what & 12;
    switch (dir & 0x300) {
    case GO_UP:
        what += 3;
        break;
    case GO_DOWN:
        what += 1;
        break;
    case GO_LEFT:
        what += 2;
        break;
    }
    what &= 3;
    x = *px;
    y = *py;
    what |= left;
    switch (what) {
    case 0:
        if ((dir & 3) == 2) {
            do {
                corridor_add(0, x, y);
                y--;
            } while ((y & 7) != 7 || to->y >> 3 != y >> 3);
            if (x != to->x) {
                if (x < to->x) {
                    corridor_add(8, x, y);
                    x++;
                    while (x != to->x) {
                        corridor_add(1, x, y);
                        x++;
                    }
                    corridor_add(5, x, y);
                } else {
                    corridor_add(4, x, y);
                    x--;
                    while (x != to->x) {
                        corridor_add(3, x, y);
                        x--;
                    }
                    corridor_add(11, x, y);
                }
                y--;
            }
            while (y != to->y + 1) {
                corridor_add(0, x, y);
                y--;
            }
            square_set(x, y, END_UP);
        } else {
            while (y & 7) {
                corridor_add(0, x, y);
                y--;
            }
            if ((x & 7) != 4) {
                if ((x & 7) < 4) {
                    corridor_add(8, x, y);
                    x++;
                    while ((x & 7) != 4) {
                        corridor_add(1, x, y);
                        x++;
                    }
                    corridor_add(5, x, y);
                } else {
                    corridor_add(4, x, y);
                    x--;
                    while ((x & 7) != 4) {
                        corridor_add(3, x, y);
                        x--;
                    }
                    corridor_add(11, x, y);
                }
                y--;
            }
            do {
                do {
                    corridor_add(0, x, y);
                    y--;
                } while ((y & 7) != 4);
                left = (to->y >> 3) - (y >> 3);
                switch (to->flags & 0x300) {
                case DOWN:
                    left++;
                    break;
                case UP:
                    left--;
                    break;
                }
            } while (left);
            if (x != to->x) {
                if (x < to->x) {
                    corridor_add(8, x, y);
                    x++;
                    if ((dir & 3) == 1) {
                        while ((x & 7) != 4 || to->x >> 3 != x >> 3) {
                            corridor_add(1, x, y);
                            x++;
                        }
                        if (y < to->y) {
                            corridor_add(9, x, y);
                            y++;
                        } else {
                            corridor_add(5, x, y);
                            y--;
                        }
                    }
                } else {
                    corridor_add(4, x, y);
                    x--;
                    if ((dir & 3) == 1) {
                        while ((x & 7) != 4 || to->x >> 3 != x >> 3) {
                            corridor_add(3, x, y);
                            x--;
                        }
                        if (y < to->y) {
                            corridor_add(7, x, y);
                            y++;
                        } else {
                            corridor_add(11, x, y);
                            y--;
                        }
                    }
                }
            }
        }
        break;
    case 2:
        if ((dir & 3) == 2) {
            do {
                corridor_add(2, x, y);
                y++;
            } while ((y & 7) || to->y >> 3 != y >> 3);
            if (x != to->x) {
                if (x < to->x) {
                    corridor_add(6, x, y);
                    x++;
                    while (x != to->x) {
                        corridor_add(1, x, y);
                        x++;
                    }
                    corridor_add(9, x, y);
                } else {
                    corridor_add(10, x, y);
                    x--;
                    while (x != to->x) {
                        corridor_add(3, x, y);
                        x--;
                    }
                    corridor_add(7, x, y);
                }
                y++;
            }
            while (y != to->y - 1) {
                corridor_add(2, x, y);
                y++;
            }
            square_set(x, y, END_DOWN);
        } else {
            while ((y & 7) != 7) {
                corridor_add(2, x, y);
                y++;
            }
            if ((x & 7) != 4) {
                if ((x & 7) < 4) {
                    corridor_add(6, x, y);
                    x++;
                    while ((x & 7) != 4) {
                        corridor_add(1, x, y);
                        x++;
                    }
                    corridor_add(9, x, y);
                } else {
                    corridor_add(10, x, y);
                    x--;
                    while ((x & 7) != 4) {
                        corridor_add(3, x, y);
                        x--;
                    }
                    corridor_add(7, x, y);
                }
                y++;
            }
            do {
                do {
                    corridor_add(2, x, y);
                    y++;
                } while ((y & 7) != 4);
                left = (to->y >> 3) - (y >> 3);
                switch (to->flags & 0x300) {
                case DOWN:
                    left++;
                    break;
                case UP:
                    left--;
                    break;
                }
            } while (left);
            if (x != to->x) {
                if (x < to->x) {
                    corridor_add(6, x, y);
                    x++;
                    if ((dir & 3) == 1) {
                        while ((x & 7) != 4 || to->x >> 3 != x >> 3) {
                            corridor_add(1, x, y);
                            x++;
                        }
                        if (y < to->y) {
                            corridor_add(9, x, y);
                            y++;
                        } else {
                            corridor_add(5, x, y);
                            y--;
                        }
                    }
                } else {
                    corridor_add(10, x, y);
                    x--;
                    if ((dir & 3) == 1) {
                        while ((x & 7) != 4 || to->x >> 3 != x >> 3) {
                            corridor_add(3, x, y);
                            x--;
                        }
                        if (y < to->y) {
                            corridor_add(7, x, y);
                            y++;
                        } else {
                            corridor_add(11, x, y);
                            y--;
                        }
                    }
                }
            }
        }
        break;
    case 3:
        if ((dir & 3) == 2) {
            do {
                corridor_add(3, x, y);
                x--;
            } while ((x & 7) != 7 || to->x >> 3 != x >> 3);
            if (y != to->y) {
                if (y < to->y) {
                    corridor_add(7, x, y);
                    y++;
                    while (y != to->y) {
                        corridor_add(2, x, y);
                        y++;
                    }
                    corridor_add(10, x, y);
                } else {
                    corridor_add(11, x, y);
                    y--;
                    while (y != to->y) {
                        corridor_add(0, x, y);
                        y--;
                    }
                    corridor_add(4, x, y);
                }
                x--;
            }
            while (x != to->x + 1) {
                corridor_add(3, x, y);
                x--;
            }
            square_set(x, y, END_LEFT);
        } else {
            while (x & 7) {
                corridor_add(3, x, y);
                x--;
            }
            if ((y & 7) != 4) {
                if ((y & 7) < 4) {
                    corridor_add(7, x, y);
                    y++;
                    while ((y & 7) != 4) {
                        corridor_add(2, x, y);
                        y++;
                    }
                    corridor_add(10, x, y);
                } else {
                    corridor_add(11, x, y);
                    y--;
                    while ((y & 7) != 4) {
                        corridor_add(0, x, y);
                        y--;
                    }
                    corridor_add(4, x, y);
                }
                x--;
            }
            do {
                do {
                    corridor_add(3, x, y);
                    x--;
                } while ((x & 7) != 4);
                left = (to->x >> 3) - (x >> 3);
                switch (to->flags & 0x300) {
                case RIGHT:
                    left++;
                    break;
                case LEFT:
                    left--;
                    break;
                }
            } while (left);
            if (y != to->y) {
                if (y < to->y) {
                    corridor_add(7, x, y);
                    y++;
                    if ((dir & 3) == 1) {
                        while ((y & 7) != 4 || to->y >> 3 != y >> 3) {
                            corridor_add(2, x, y);
                            y++;
                        }
                        if (x < to->x) {
                            corridor_add(6, x, y);
                            x++;
                        } else {
                            corridor_add(10, x, y);
                            x--;
                        }
                    }
                } else {
                    corridor_add(11, x, y);
                    y--;
                    if ((dir & 3) == 1) {
                        while ((y & 7) != 4 || to->y >> 3 != y >> 3) {
                            corridor_add(0, x, y);
                            y--;
                        }
                        if (x < to->x) {
                            corridor_add(8, x, y);
                            x++;
                        } else {
                            corridor_add(4, x, y);
                            x--;
                        }
                    }
                }
            }
        }
        break;
    case 1:
        if ((dir & 3) == 2) {
            do {
                corridor_add(1, x, y);
                x++;
            } while ((x & 7) || to->x >> 3 != x >> 3);
            if (y != to->y) {
                if (y < to->y) {
                    corridor_add(9, x, y);
                    y++;
                    while (y != to->y) {
                        corridor_add(2, x, y);
                        y++;
                    }
                    corridor_add(6, x, y);
                } else {
                    corridor_add(5, x, y);
                    y--;
                    while (y != to->y) {
                        corridor_add(0, x, y);
                        y--;
                    }
                    corridor_add(8, x, y);
                }
                x++;
            }
            while (x != to->x - 1) {
                corridor_add(1, x, y);
                x++;
            }
            square_set(x, y, END_RIGHT);
        } else {
            while ((x & 7) != 7) {
                corridor_add(1, x, y);
                x++;
            }
            if ((y & 7) != 4) {
                if ((y & 7) < 4) {
                    corridor_add(9, x, y);
                    y++;
                    while ((y & 7) != 4) {
                        corridor_add(2, x, y);
                        y++;
                    }
                    corridor_add(6, x, y);
                } else {
                    corridor_add(5, x, y);
                    y--;
                    while ((y & 7) != 4) {
                        corridor_add(0, x, y);
                        y--;
                    }
                    corridor_add(8, x, y);
                }
                x++;
            }
            do {
                do {
                    corridor_add(1, x, y);
                    x++;
                } while ((x & 7) != 4);
                left = (to->x >> 3) - (x >> 3);
                switch (to->flags & 0x300) {
                case RIGHT:
                    left++;
                    break;
                case LEFT:
                    left--;
                    break;
                }
            } while (left);
            if (y != to->y) {
                if (y < to->y) {
                    corridor_add(9, x, y);
                    y++;
                    if ((dir & 3) == 1) {
                        while ((y & 7) != 4 || to->y >> 3 != y >> 3) {
                            corridor_add(2, x, y);
                            y++;
                        }
                        if (x < to->x) {
                            corridor_add(6, x, y);
                            x++;
                        } else {
                            corridor_add(10, x, y);
                            x--;
                        }
                    }
                } else {
                    corridor_add(5, x, y);
                    y--;
                    if ((dir & 3) == 1) {
                        while ((y & 7) != 4 || to->y >> 3 != y >> 3) {
                            corridor_add(0, x, y);
                            y--;
                        }
                        if (x < to->x) {
                            corridor_add(8, x, y);
                            x++;
                        } else {
                            corridor_add(4, x, y);
                            x--;
                        }
                    }
                }
            }
        }
        break;
    case 12:
        y--;
        square_set(x, y, END_DOWN);
        y--;
        break;
    case 13:
        x++;
        square_set(x, y, END_LEFT);
        x++;
        break;
    case 14:
        y++;
        square_set(x, y, END_UP);
        y++;
        break;
    case 15:
        x--;
        square_set(x, y, END_RIGHT);
        x--;
        break;
    }
    *px = x;
    *py = y;
}

/* One more piece of corridor on a square; with what is there already it can become a T or a crossing. */
void corridor_add(u16 piece, u16 x, u16 y) {
    u16 there = g_map_objects[(y << 6) + x] & 0xff;
    switch (piece) {
    case 0:
    case 2:
        switch (there) {
        case NOTHING:
            square_set(x, y, PIPE_V);
            break;
        case PIPE_H:
        case TEE_FA:
        case TEE_F9:
            square_set(x, y, CROSS);
            break;
        case BEND_F0:
        case BEND_EE:
            square_set(x, y, TEE_F7);
            break;
        case BEND_F1:
        case BEND_EF:
            square_set(x, y, TEE_F8);
            break;
        }
        break;
    case 1:
    case 3:
        switch (there) {
        case NOTHING:
            square_set(x, y, PIPE_H);
            break;
        case PIPE_V:
        case TEE_F8:
        case TEE_F7:
            square_set(x, y, CROSS);
            break;
        case BEND_F0:
        case BEND_F1:
            square_set(x, y, TEE_FA);
            break;
        case BEND_EE:
        case BEND_EF:
            square_set(x, y, TEE_F9);
            break;
        }
        break;
    case 5:
    case 10:
        switch (there) {
        case NOTHING:
            square_set(x, y, BEND_F1);
            break;
        case PIPE_V:
        case BEND_EF:
            square_set(x, y, TEE_F8);
            break;
        case PIPE_H:
        case BEND_F0:
            square_set(x, y, TEE_FA);
            break;
        case BEND_EE:
        case TEE_F7:
        case TEE_F9:
            square_set(x, y, CROSS);
            break;
        }
        break;
    case 4:
    case 9:
        switch (there) {
        case NOTHING:
            square_set(x, y, BEND_EF);
            break;
        case PIPE_H:
        case BEND_EE:
            square_set(x, y, TEE_F9);
            break;
        case BEND_F0:
        case TEE_F7:
        case TEE_FA:
            square_set(x, y, CROSS);
            break;
        case BEND_F1:
            square_set(x, y, TEE_F8);
            break;
        }
        break;
    case 6:
    case 11:
        switch (there) {
        case NOTHING:
            square_set(x, y, BEND_F0);
            break;
        case PIPE_H:
        case BEND_F1:
            square_set(x, y, TEE_FA);
            break;
        case BEND_EE:
            square_set(x, y, TEE_F7);
            break;
        case BEND_EF:
        case TEE_F8:
        case TEE_F9:
            square_set(x, y, CROSS);
            break;
        }
        break;
    case 7:
    case 8:
        switch (there) {
        case NOTHING:
            square_set(x, y, BEND_EE);
            break;
        case PIPE_V:
        case BEND_F0:
            square_set(x, y, TEE_F7);
            break;
        case PIPE_H:
        case BEND_EF:
            square_set(x, y, TEE_F9);
            break;
        case BEND_F1:
        case TEE_F8:
        case TEE_FA:
            square_set(x, y, CROSS);
            break;
        }
        break;
    }
}
