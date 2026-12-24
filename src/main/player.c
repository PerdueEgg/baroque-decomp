#include "globals.h"
#include "story.h"

/* What the player does: walking and turning, picking things up, striking, and stepping on the lift. */

extern __declspec(data) Pad g_pad;
extern __declspec(data) s32 g_stick_rest;       /* 0x800bf694: how far a stick can move without meaning it */
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) s32 g_story_flags;      /* 0x800bf6b8 */
extern __declspec(data) s16 g_contact_angle;         /* g_contact.angle */
extern __declspec(data) s32 g_contact_distance;         /* g_contact.room */
extern __declspec(data) u16 g_region, g_item_touched, g_button_bag, g_button_map, g_tries, g_region_shot;
extern __declspec(data) u8 g_archangel_heard_on, g_worker_4_no_shooting, g_worker_4_core_broken, g_clone_1_laboratory_found, g_brand;
extern __declspec(data) s32 g_parasite_kinds;
extern __declspec(data) u16 g_weapon;
extern __declspec(data) s16 g_hp;
extern __declspec(data) s32 g_map_objects[];
extern __declspec(data) void *g_task;
extern __declspec(data) u16 g_step_sounds[], g_step_sounds_region[], g_step_sounds_tower[];   /* the sounds of steps */
extern __declspec(data) Model g_player_model;
extern u16 g_step_sounds_no_shoes[2];
extern u32 g_turn_speed;                        /* 0x80068e94: grows while a button is held */
extern u16 g_frames_to_check, g_confusion;             /* 0x80068ef0 */
extern Actor *g_touched;                        /* 0x80068e9c: the item the player walked into */
extern Actor *g_way_out_light;                       /* the lift of this floor */
extern u16 g_sound_wanted;
extern u16 g_map_kind;
extern u8 g_say_picked_up[], g_say_cannot_carry[], g_say_cannot_shoot[], g_say_shot_after[];
extern Actor *contact_any(Actor *actor, Actor *first, s32 a2);
extern void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor);
extern Item *bag_find(u16 id, s32 a1);
extern u16 bag_add_actor(Actor *actor);
extern s32 item_name(Item *item);
extern void attack_start(Actor *actor);
extern void bag_script_start(void);
extern void hp_take(u16 amount);
extern void hp_add(u16 amount);
extern void vt_add(u16 amount);
extern void experience_add(s32 amount);
extern void player_pushed_back(Actor *self, Actor *other);
extern void leave_ask_after(s32 a0);
extern void menu_wait_release(void);
extern void display_off(void);
extern void map_room_show(Room *room, s32 look);
extern void map_square_show(u16 x, u16 y, s32 look);
void lift_leave(Actor *self, Actor *other);
void lift_fade(Actor *self, Actor *other);
void room_mark_seen(void);
void player_update(Actor *self, Actor *other);

/* Moves the player one step. 0 to 2 = something was in the way, 3 = not. */
u16 player_step(Actor *player, s16 angle, s32 speed) {
    Actor *hit;
    actor_set_speed(speed, 0, angle, player);
    hit = contact_any(player, &g_actors[1], 0);
    if (!hit) {
        actor_move(player);
        return 3;
    }
    {
        if (hit != (Actor *)1) {
            hit->flags |= 0x2000;
        } else if (player->bumped == 0) {
            player->bumped = 1;
            if (g_game_flags & 8) {
                sound_play(0x120, 0, 0);
            } else {
                sound_play(0x12c, 0, 0);
            }
        }
        if (g_contact_distance > 0x800) {
            actor_set_speed(g_contact_distance, 0, angle, player);
            if (!contact_any(player, &g_actors[1], 0)) {
                actor_move(player);
            }
        }
        return 1;
    }
}

void player_walk(Actor *player) {
    s32 distance;           /* what the last step was to be */
    s32 slope;
    s32 old_x, old_y, old_z, old_dx, old_dy;
    long slope_before;
    s32 old_dz;
    s32 forward, backward, sideways;
    s32 x, y;
    s16 angle;
    s32 around;                 /* a turn on its way to being added */
    s32 way, turn, other_way;
    s32 length;
    u16 moved;              /* later: which sides are blocked */
    u16 i;
    Actor *hit;

    player->dx = player->dy = player->dz = 0;
    moved = 0;
    distance = 0;
    angle = 0;
    if (player->flags & PARALYSED) {
        forward = backward = sideways = 0;
    } else if (player->flags & EXHAUSTED) {
        forward = 0x4800;
        backward = 0x2000;
        sideways = 0x3000;
    } else {
        forward = 0x9000;
        backward = 0x4000;
        sideways = 0x6000;
    }
    if (g_pad.type == 0x16) {
        if ((player->flags & CONFUSED) && ((g_pad.held & 8) | ((g_pad.held & 4) | ((g_pad.x != 0x80) | (g_pad.y != 0x80))))) {
            /* confused: goes anywhere */
            if (!(g_frames_to_check & 7)) {
                g_confusion = random_range(0, 5);
            }
            g_pad.x = 0x80;
            g_pad.y = 0x80;
            g_pad.right_x = 0;
            g_pad.right_y = 0;
            switch (g_confusion) {
            case 0: g_pad.x = 0; break;
            case 1: g_pad.x = 0xff; break;
            case 2: g_pad.y = 0; break;
            case 3: g_pad.y = 0xff; break;
            case 4: g_pad.held = 4; break;
            default: g_pad.held = 8; break;
            }
        }
        x = (g_pad.x << 12) - 0x80000;
        y = (g_pad.y << 12) - 0x80000;
        switch (g_pad.held & 0xf) {
        case 4:
            angle = (player->turn.y - 0x400) & 0xff0;
            distance = fixed_mul(sideways, 0x1000);
            moved += player_step(player, angle, distance);
            break;
        case 8:
            angle = (player->turn.y + 0x400) & 0xff0;
            distance = fixed_mul(sideways, 0x1000);
            moved += player_step(player, angle, distance);
            break;
        }
        if (y) {
            if (y < 0) {
                if (y < -g_stick_rest) {
                    angle = player->turn.y;
                    distance = fixed_div(fixed_mul(forward, -y - g_stick_rest), 0x80000 - g_stick_rest);
                    moved += player_step(player, angle, distance);
                }
            } else {
                if (y > g_stick_rest) {
                    angle = player->turn.y ^ 0x800;
                    distance = fixed_div(fixed_mul(backward, y - g_stick_rest), 0x7e000 - g_stick_rest);
                    moved += player_step(player, angle, distance);
                }
            }
        }
        if (x) {
            if (x < 0) {
                if (x < -g_stick_rest) {
                    player->turn.y -= (s16)fixed_div(fixed_mul(0x45, -x - g_stick_rest), 0x80000 - g_stick_rest);
                    player->turn.y &= 0xfff;
                }
            } else {
                if (x > g_stick_rest) {
                    player->turn.y += (s16)fixed_div(fixed_mul(0x45, x - g_stick_rest), 0x7e000 - g_stick_rest);
                    player->turn.y &= 0xfff;
                }
            }
        }
        player->angle = player->turn.y;
    }
    if (g_pad.type == 2) {
        if ((player->flags & CONFUSED) && (g_pad.held & 0xf00c)) {
            if (!(g_frames_to_check & 7)) {
                g_confusion = random_range(0, 5);
            }
            switch (g_confusion) {
            case 0: g_pad.held = 0x8000; break;
            case 1: g_pad.held = 0x2000; break;
            case 2: g_pad.held = 0x1000; break;
            case 3: g_pad.held = 0x4000; break;
            case 4: g_pad.held = 4; break;
            default: g_pad.held = 8; break;
            }
        }
        switch (g_pad.held & 0xa000) {
        case 0x8000:
            if (g_pad.pressed & 0x8000) {
                g_turn_speed = 0x400;
            }
            player->turn.y -= (s16)fixed_mul(0x45, g_turn_speed);
            g_turn_speed += 0x10a;
            if (g_turn_speed > 0x1000) {
                g_turn_speed = 0x1000;
            }
            player->turn.y &= 0xff0;
            break;
        case 0x2000:
            if (g_pad.pressed & 0x2000) {
                g_turn_speed = 0x400;
            }
            player->turn.y += (s16)fixed_mul(0x45, g_turn_speed);
            g_turn_speed += 0x10a;
            if (g_turn_speed > 0x1000) {
                g_turn_speed = 0x1000;
            }
            player->turn.y &= 0xff0;
            break;
        default:
            g_turn_speed = 0x1000;
            break;
        }
        player->angle = player->turn.y;
        switch (g_pad.held & 0xc) {
        case 4:
            angle = (player->turn.y - 0x400) & 0xff0;
            distance = fixed_mul(sideways, g_turn_speed);
            moved += player_step(player, angle, distance);
            break;
        case 8:
            angle = (player->turn.y + 0x400) & 0xff0;
            distance = fixed_mul(sideways, g_turn_speed);
            moved += player_step(player, angle, distance);
            break;
        }
        switch (g_pad.held & 0x5000) {
        case 0x1000:
            angle = player->turn.y;
            distance = forward;
            moved += player_step(player, angle, distance);
            break;
        case 0x4000:
            angle = player->turn.y ^ 0x800;
            distance = backward;
            moved += player_step(player, angle, distance);
            break;
        }
    }
    if (moved != 0 && moved < 3) {
        /* against a wall: slides along it */
        i = g_pad.held;
        i &= 0xa000;
        if (i == 0) {
            slope = g_contact_angle;
            if (slope == 0x400) {
                slope = 0;
            }
            slope_before = slope;
            around = 0x400 - slope;
            turn = angle + around;
            turn &= 0xfff;
            around = angle;
            other_way = around - (slope_before + 0x400);
            other_way &= 0xfff;
            if (slope) {
                if (slope < 0) {
                    way = other_way;
                    turn = -0x10;
                } else {
                    way = turn;
                    turn = 0x10;
                }
            } else {
                /* straight on: looks which side is free, further and further away */
                old_x = player->x;
                old_y = player->y;
                old_z = player->z;
                old_dx = player->dx;
                old_dy = player->dy;
                old_dz = player->dz;
                way = 0x80000000;
                length = 0;
                moved = 0;
                for (i = 1; i < 8; i++) {
                    length += distance;
                    if (!(moved & 1)) {
                        actor_set_speed(length, 0, turn, player);
                        if (contact_any(player, &g_actors[1], 0)) {
                            moved |= 1;
                        } else {
                            player->x += player->dx;
                            player->y += player->dy;
                            player->z += player->dz;
                            player->dx = old_dx;
                            player->dy = old_dy;
                            player->dz = old_dz;
                            hit = contact_any(player, &g_actors[1], 0);
                            player->x = old_x;
                            player->y = old_y;
                            player->z = old_z;
                            if (!hit) {
                                way = turn;
                                turn = 0x10;
                                break;
                            }
                        }
                    }
                    if (!(moved & 2)) {
                        actor_set_speed(length, 0, other_way, player);
                        if (contact_any(player, &g_actors[1], 0)) {
                            moved |= 2;
                        } else {
                            player->x += player->dx;
                            player->y += player->dy;
                            player->z += player->dz;
                            player->dx = old_dx;
                            player->dy = old_dy;
                            player->dz = old_dz;
                            hit = contact_any(player, &g_actors[1], 0);
                            player->x = old_x;
                            player->y = old_y;
                            player->z = old_z;
                            if (!hit) {
                                way = other_way;
                                turn = -0x10;
                                break;
                            }
                        }
                    }
                }
            }
            if (!(way & 0x80000000)) {
                if (slope < 0) {
                    slope = (s16)-slope_before;
                }
                length = distance - distance / 72 * (0x40 - (slope >> 4));
                for (i = 0; i < 2; i++) {
                    actor_set_speed(length, 0, way, player);
                    if (!contact_any(player, &g_actors[1], 0)) {
                        actor_move(player);
                        break;
                    }
                    way += turn;
                    way &= 0xfff;
                }
            }
        }
    } else if (moved == 3) {
        player->bumped = 0;
    }
    if (distance) {
        player->own58 = (u32)player->own58 + distance;
    } else {
        player->own58 = 0;
    }
    if ((u32)player->own58 > 0x48000) {
        /* the sound of a step: left or right, by floor */
        player->own58 = 0;
        switch (g_region & 0xff00) {
        case 0:
            sound_play(g_step_sounds_no_shoes[player->foot], 0, 0);
            break;
        case 0x200:
            sound_play(g_step_sounds[player->foot], 0, 0);
            break;
        default:
            if (g_story_flags & STORY_FLOOR_BOTTOM) {
                i = 0x40;
            } else if (g_story_flags & STORY_FLOOR_FALLEN) {
                i = 0x3e;
            } else if (!(g_game_flags & 0x400000) && (g_region == 0x10d || g_region == 0x10e || g_region == 0x10f || g_region == 0x110)) {
                i = ((g_region & 0xff) - 13) * 2;
                i |= 0x8000;
            } else {
                i = (g_region & 0xff) * 2;
            }
            i += player->foot;
            if (i & 0x8000) {
                sound_play(g_step_sounds_tower[i & 0x7fff], 0, 0);
            } else if (room_inside(player) != 0xffff) {
                sound_play(g_step_sounds[i], 0, 0);
            } else {
                sound_play(g_step_sounds_region[i], 0, 0);
            }
            break;
        }
        player->foot = player->foot ^ 1;
    }
    room_mark_seen();
}

/* Picks up what the player walked into. */
void player_pick_up(Actor *player) {
    ActorInfo *info;
    EnemyStats *stats;
    u16 amount;
    s32 what;
    s32 name;
    if (g_touched) {
        info = actor_info(g_touched);
        g_item_touched = info->item.id;
        if ((info->item.id & 0xff00) == 0xe00 && (info->item.id & 0xff) >= 0x80) {
            /* what an enemy leaves: health, vitality or experience */
            stats = &g_enemy_stats[(info->item.id & 0xff) - 0x81];
            amount = stats->drop_chances[3];
            what = amount;
            amount &= 0xfff;
            switch (what & 0xf000) {
            case 0:
                sound_play(0xaa11, 0, 0);
                hp_add(amount);
                break;
            case 0x1000:
                sound_play(0xaa29, 0, 0);
                vt_add(amount);
                break;
            case 0x2000:
                sound_play(0xaa2b, 0, 0);
                experience_add(amount);
                break;
            }
            actor_remove(g_touched);
        } else {
            if ((info->item.flags & 0x8000) || g_brand == 5) {
                info->item.flags |= 0x8000;
            }
            name = item_name(&info->item);
            if (bag_add_actor(g_touched)) {
                sound_play(0xaa22, 0, 0);
                message_show(g_say_picked_up, 0, name);
                actor_remove(g_touched);
            } else if (player->own60 != (s32)g_touched) {
                message_show(g_say_cannot_carry, 0, name);
                player->own60 = (s32)g_touched;
            }
        }
        g_touched = 0;
    } else {
        player->own60 = 0;
    }
}

/* Strikes, or shoots with weapon 0x201. */
void player_strike(Actor *player) {
    Item *gun;
    u16 cost;
    s32 hp;
    if (g_game_flags & 2) {
        if (!(player->flags & 0x40)) {
            g_game_flags &= ~2;
            if (g_weapon == 23 && g_hp > 1) {
                cost = 5;
                hp = g_hp;
                if (g_hp < 6) {
                    cost = hp - 1;
                }
                hp_take(cost);
            }
        }
    } else if (player->wait) {
        player->wait--;
    } else if ((g_pad.pressed & g_state.buttons[0]) && !(g_game_flags & 0x10)) {
        if (g_weapon) {
            if (g_weapon == 0x201) {
                gun = bag_find(0x201, 1);
                if (gun->bonus && g_worker_4_no_shooting == 0 && g_worker_4_core_broken == 0) {
                    if (g_tries || !(g_story_flags & STORY_FLOOR_GOAL)) {
                        gun->bonus--;
                    }
                    player->update = player_pushed_back;
                    player->push = 0x8000;
                    g_game_flags |= GUN_FIRED;
                    g_region_shot = g_region;
                } else {
                    if (g_worker_4_core_broken) {
                        message_show(g_say_shot_after, 0, 0);
                    } else if (g_worker_4_no_shooting) {
                        message_show(g_say_cannot_shoot, 0, 0);
                    }
                    sound_play(0x105, 0, 0);
                    return;
                }
            }
            player->wait = 1;
        } else if (g_parasite_kinds & 0x10000) {
            player->wait = 5;
        } else {
            player->wait = 10;
        }
        if (player->flags & EXHAUSTED) {
            player->wait *= 8;
        }
        player->flags |= 0x40;
        g_game_flags |= 2;
        attack_start(player);
    }
}

#define BETWEEN(v, low, high) ((u32)(v) > (u32)(low) && (u32)(v) < (u32)(high))

/* The places that lead elsewhere. */
void player_find_exit(Actor *player) {
    s32 x, z, lift_x, lift_z;
    if (g_way_out_light) {
        x = player->x & 0xfff80000;
        z = player->z & 0xfff80000;
        lift_z = g_way_out_light->z & 0xfff80000;
        lift_x = g_way_out_light->x & 0xfff80000;
        if (x == lift_x && z == lift_z) {
            if (!(g_game_flags & 1)) {
                x = player->x & 0x7f000;
                z = player->z & 0x7f000;
                if (x > 0x20000 && x < 0x60000 && z > 0x20000 && z < 0x60000) {
                    g_game_flags |= 1;
                    leave_ask_after(0);
                }
            }
            return;
        }
    } else {
        switch (g_region & 0xff00) {
        case 0:
            if (BETWEEN(player->x, 0xff880000, 0xff980000) && BETWEEN(player->z, 0xc80000, 0xd00000)) {
                if (!(g_game_flags & 1)) {
                    g_game_flags |= 1;
                    leave_ask_after(1);
                }
                return;
            }
            if (BETWEEN(player->x, 0xffee0000, 0xfff20000) && BETWEEN(player->z, 0xca0000, 0xce0000)) {
                if (!(g_game_flags & 1)) {
                    g_game_flags |= 1;
                    leave_ask_after(2);
                }
                return;
            }
            if (g_clone_1_laboratory_found == 0 && !(g_story_flags & STORY_END_4) && BETWEEN(player->x, 0xff8e0000, 0xff920000) && BETWEEN(player->z, 0xfffa0000, 0xfffe0000)) {
                if (!(g_game_flags & 1)) {
                    g_game_flags |= 1;
                    leave_ask_after(3);
                }
                return;
            }
            break;
        case 0x200:
            if ((g_story_flags & STORY_FLOOR_GOAL) && BETWEEN(player->x, 0xff1b0000, 0xff1d0000) && BETWEEN(player->z, 0xe30000, 0xe50000)) {
                player->update = lift_leave;
                return;
            }
            break;
        }
    }
    g_game_flags &= ~1;
}

/* Remembers on the map where the player has been. */
void room_mark_seen(void) {
    Room *room;
    u16 n, x, y;
    n = room_inside(g_actors);
    if (n != 0xffff) {
        room = room_get(n);
        if (!(room->flags & 0x4000)) {
            room->flags |= 0x4000;
            map_room_show(room, 4);
        }
    } else {
        x = (s16)(g_player.x >> 19) + 32;
        y = 31 - (s16)(g_player.z >> 19);
        if (x < 64 && y < 64) {
            if (!(g_map_objects[(y << 6) + x] & 0x80000000)) {
                g_map_objects[(y << 6) + x] |= 0x80000000;
                map_square_show(x, y, 4);
            }
        }
    }
}

/* Looks up, and is taken away. */
void lift_leave(Actor *self, Actor *other) {
    if (self->turn.x == 0x400) {
        fade_set_color(0, 0, 0);
        fade_set_layers(0x47, 0);
        self->step = 0;
        self->dy = 0;
        self->update = lift_fade;
    } else {
        self->turn.x += 0x40;
    }
}

void lift_fade(Actor *self, Actor *other) {
    self->y -= self->dy;
    self->dy += 0x400;
    if (self->dy > 0x1000) {
        self->step -= 0x10;
        if (self->step & 0xff) {
            fade_set_color(self->step, self->step, self->step);
        } else {
            g_game_flags |= 0x4000;
            g_story_flags |= STORY_LIFT_DOWN;
            display_off();
        }
    }
}

void player_update(Actor *self, Actor *other) {
    u16 volume;
    if (!(self->flags & 0x1000) && g_task == 0) {
        if (!(g_game_flags & 2)) {
            if (g_pad.pressed & g_button_bag) {
                g_archangel_heard_on |= 1;
                bag_script_start();
                self->wait = 0;
                return;
            }
            if (g_pad.pressed & g_button_map) {
                g_map_kind = 2;
                g_task = menu_wait_release;
                return;
            }
        }
        if (g_sound_wanted) {
            volume = 4;
        } else {
            volume = 0;
        }
        if ((g_story_flags & STORY_FLOOR_FALLEN) && g_sound_wanted != 0x2fcd && room_inside(self) == 7) {
            g_sound_wanted = 0x2fcd;
        } else {
            volume = 0xffff;
        }
        if (volume != 0xffff) {
            sound_play(g_sound_wanted, volume, 0);
        }
        player_walk(self);
        player_pick_up(self);
        player_strike(self);
        player_find_exit(self);
    }
}

Actor * player_create(Actor *) {
    Actor *player = actor_add(player_update, 0, 0);
    player->model = &g_player_model;
    player->y = -0x33000;
    player->wait = 0;
    player->own58 = 0;
    player->foot = 0;
    player->bumped = 0;
    player->own60 = 0;
    g_touched = 0;
    return player;
}
