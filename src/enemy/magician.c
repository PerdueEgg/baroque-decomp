#include "creature.h"

/* The Magician, number 1. It comes near while its body turns over and over, vanishes, and appears again behind the player; or
 * it leaves a double that slides away. Its blow is the second kind of force. */

CREATURE(Magician, union { struct { u8 wait; u8 has_split; u16 pad5a; }; struct { s8 wait_s8; u8 pad59; u16 pad5a_2; }; }; u16 double_serial; u16 pad5e; s32 double_x; s32 double_z; s32 double_actor;)
#define my ((Magician *)self)

extern __declspec(data) u8 magician_body_model[];
extern s32 actor_draw_if_near(Actor *actor, s32 a1, s32 a2, s32 a3, Vec3 *pos, s32 a5, s16 a6, s16 a7, s32 a8, u16 a9);
extern __declspec(data) u8 magician_anim_1[];
extern __declspec(data) u8 magician_anim_7[];
extern __declspec(data) Model magician_body;
extern __declspec(data) s32 *magician_scripts[];
extern __declspec(data) u16 magician_places_a[];
extern __declspec(data) u16 magician_places_b[];
extern __declspec(data) u16 magician_places_c[];
extern __declspec(data) u8 magician_turns[];
extern __declspec(data) s32 magician_heights[];
extern __declspec(data) u16 magician_ways[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern s32 actor_animate(Actor *actor, s32 list);
void magician_tumble(Actor *self, u16 *);
Actor *magician_make(void);
void magician(Actor *self);
void magician_strike_begin(Actor *self);
void magician_strike_wait(Actor *self);
void magician_vanish_sound(s32 self, s32 more);
s32 magician_is_hidden(Actor *self);
void magician_look_out(Actor *self);
void magician_next(Actor *self);
void magician_hide_picture(Actor *self);
void magician_choose(Actor *self);
void magician_tumble_start(Actor *self);
void magician_tumble_begin(Actor *self);
void magician_tumble_on(Actor *self);
void magician_tumble_stop(Actor *self);
void magician_wait_for_double(Actor *self);
void magician_double(Actor *self);
void magician_appear(Actor *self);
void magician_strike(Actor *self);
s32 magician_double_make(Actor *self);
void magician_go_to_player(Actor *self);

Actor *magician_make(void) {
    Actor *self = actor_add(magician, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 1);
    actor_reset_info(self);
    self->model = &magician_body;
    return self;
}

void magician(Actor *self) {
    actor_run_script(self, magician_scripts);
}

void magician_strike_begin(Actor *self) {
    self->flags &= ~8;
    my->wait = 7;
}

void magician_strike_wait(Actor *self) {

    if (--my->wait == 0) {
        sound_play(0x1000, 0, (s32)self);
    }
    if ((s8) my->wait_s8 < 0) {
        actor_walk_to(self, g_actors, 0x8000, 0);
    }
}

void magician_vanish_sound(s32 self, s32 unused) {
    sound_play(0xaa4e, 0, self);
}

/* Not used by anything that could look at the result. */
s32 magician_is_hidden(Actor *self) {
    if (self->flags & 2) {
        return 1;
    }
    return 0;
}

void magician_look_out(Actor *self) {
    s32 room;
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if ((g_frame_count & 1) != (g_turn_count & 1)) {
        room = map_room_at(self) & 0xffff;
        if (room == map_room_at(g_actors) || actor_distance(self, g_actors) < 0x200000) {
            actor_next_state(self);
        }
    }
}

void magician_next(Actor *self) {
    actor_next_state(self);
}

/* The turning body is drawn by magician_tumble. While the player is in lust it is not hidden. */
void magician_hide_picture(Actor *self) {
    if (!(g_player.flags & IN_LUST)) {
        self->flags |= 2;
    }
    actor_animate(self, (s32)magician_anim_1);
}

/* One time in eight it leaves a double, three times in eight it vanishes, else it strikes. */
void magician_choose(Actor *self) {
    u32 luck;
    if (self->flags & HELD) {
        actor_set_state(self, 3);
        return;
    }
    luck = ((u32)(random_next() & 0x70000) >> 0x10) & 0xffff;
    if (luck == 0) {
        if (magician_double_make(self)) {
            actor_set_state(self, 8);
            return;
        }
        actor_set_state(self, 9);
        return;
    }
    if (luck < 4) {
        actor_set_state(self, 9);
        return;
    }
    actor_set_state(self, 13);
}

void magician_tumble_start(Actor *self) {
    magician_tumble(self, magician_places_a);
    self->step += 4;
    if (self->step == 0x20) {
        self->step = 0;
        self->wait = 0;
        actor_next_state(self);
    }
}

void magician_tumble_begin(Actor *self) {
    self->step = 0;
}

/* Stops for a moment after each half turn. */
void magician_tumble_on(Actor *self) {

    if ((self->step == 0) || (self->step == 0x20)) {
        self->flags |= 8;
        self->wait++;
        if ((u16)self->wait >= 3) {
            self->wait = 0;
            self->flags ^= 8;
        }
    }
    magician_tumble(self, magician_places_b);
    if (self->wait == 0) {
        self->step += 4;
        self->step &= 0x3f;
    }
}

void magician_tumble_stop(Actor *self) {
    u16 wait;
    if (self->flags & 8) {
        wait = self->wait;
        if (wait) {
            self->wait = (u32)wait + 1;
            if ((u16)self->wait > 2) {
                self->wait = 0;
            }
            magician_tumble(self, magician_places_b);
            return;
        }
        magician_tumble(self, magician_places_c);
        self->step += 4;
        self->step &= 0x3f;
        if (((self->step) == 0) || ((self->step) == 0x20)) {
            actor_next_state(self);
        }
    } else {
        magician_tumble_on(self);
    }
}

void magician_wait_for_double(Actor *self) {

    if (((*(s32 *)((u8 *)my->double_actor + 0x0)) != 0) && ((u16)my->double_serial == ((Actor *)my->double_actor)->serial)) {
        if ((*(u8 *)((u8 *)my->double_actor + 0x59)) != 0) {
            actor_set_state(self, 1);
        }
    } else {
        actor_set_state(self, 1);
    }
}

/* The double slides away for six steps and is a Magician of its own from then on. */
void magician_double(Actor *self) {
    s32 z;
    s32 x;
    s32 y;
    if (self->wait) {
        self->wait--;
        return;
    }
    if (self->step) {
        x = self->x;
        y = self->y;
        z = self->z;
        my->double_x += self->dx;
        my->double_z += self->dz;
        self->x = my->double_x;
        self->z = my->double_z;
        actor_animate(self, (s32)magician_anim_7);
        self->x = x;
        self->y = y;
        self->z = z;
        self->step--;
        return;
    }
    my->has_split++;
    self->flags ^= 0x1000;
    actor_set_state(self, 1);
    actor_animate(self, (s32)magician_anim_7);
}

/* Gets thin, and comes back near the player. */
void magician_appear(Actor *self) {
    u32 step;
    step = self->step;
    if (step < 4) {
        self->step = step + 1;
        actor_set_scale(self, 0x1000, magician_heights[step]);
        return;
    }
    magician_go_to_player(self);
    actor_set_scale(self, 0x1000, 0x1000);
    actor_next_state(self);
}

void magician_strike(Actor *self) {
    Actor *target;
    target = nearest_target(self, 0x5a000, 0x2000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[1], 2);
        actor_hit(self, target, 0x5a000, -0x1000, 0);
        sound_play(0x12f, 0, (s32)self);
    }
}

/* Draws the body, turned as the four numbers at self->step say. */
void magician_tumble(Actor *self, u16 *steps) {
    Vec3 at;
    SVec3 turn;
    Vec3 size;
    s32 job;
    s16 id;
    if (!(g_player.flags & IN_LUST)) {
        turn.x = steps[self->step] * 16;
        turn.y = steps[self->step + 1] * 16;
        actor_set_speed(0x10000, turn.x, turn.y, self);
        if (turn.y == 0x400) {
            at.x = self->dx - 0x10000;
        } else {
            at.x = self->dx + 0x10000;
        }
        at.y = self->dy;
        turn.z = steps[self->step + 2] * 16;
        turn.y = steps[self->step + 3] * 16;
        at.z = turn.x = 0;
        id = actor_info(self)->id & 0x3ff;
        job = actor_draw_if_near(self, 0, 0, (s32)&self->turn, (Vec3 *)&self->x, 0, 0, 0, 0, 0);
        size.x = size.y = size.z = 0x1000;
        actor_draw_if_near(self, job, (s32)magician_body_model, (s32)&turn, &at, (s32)&size, id, (id - 119) / 18 * 8 + 21, 0, 0x2000);
    }
}

/* 1 = there was room for one. */
s32 magician_double_make(Actor *self) {
    Actor *made;
    s32 x, z;
    s32 way;
    u16 *turn;
    u16 n, room;
    if (room_inside(self) == 0xffff) {
        return 0;
    }
    way = direction_to(self, g_actors) & 0xffff;
    n = (u32)(random_next() & 0x30000) >> 0x10;
    turn = &((u16 *)magician_turns)[n];
    for (n = 0; n < 4; n++) {
        actor_set_speed(0x80000, 0, (s16)(((way + *turn) & 0xff) * 0x10), self);
        if (contact_any(self, g_actors, 0) == 0) {
            room = room_inside(self);
            x = self->x;
            z = self->z;
            self->x += self->dx;
            self->z += self->dz;
            if (room == room_inside(self)) {
                made = magician_make();
                if (made) {
                    made->flags |= 0x1000;
                    made->x = self->x;
                    made->z = self->z;
                    made->dx = (s32)self->dx >> 3;
                    made->dz = (s32)self->dz >> 3;
                    made->own60 = x;
                    made->own64 = z;
                    made->step = 6;
                    made->wait = 0xa;
                    actor_set_state(made, 7);
                    my->double_actor = (s32)made;
                    my->double_serial = (s16)made->serial;
                    self->x = x;
                    self->z = z;
                    return 1;
                }
                self->x = x;
                self->z = z;
                return 0;
            }
            self->x = x;
            self->z = z;
        }
        turn++;
        if (turn == (u16 *)magician_heights) {
            turn = (u16 *)magician_turns;
        }
    }
    return 0;
}

/* Looks for a free place around the player, behind him first; if there is none it stays. */
void magician_go_to_player(Actor *self) {
    s32 x, y, z;
    u16 room, n;
    x = self->x;
    y = self->y;
    z = self->z;
    self->x = g_player.x;
    self->z = g_player.z;
    room = room_inside(self);
    for (n = 0; n < 0x10; n++) {
        actor_set_speed(0x64000, 0, (s16)((g_shake_angle + (magician_ways[n] << 4)) & 0xff0), self);
        if (contact_any(self, &g_actors[1], 0) == 0) {
            self->x += self->dx;
            self->z += self->dz;
            if (room == room_inside(self)) {
                return;
            }
            self->x = g_player.x;
            self->z = g_player.z;
        }
    }
    self->x = x;
    self->y = y;
    self->z = z;
}

