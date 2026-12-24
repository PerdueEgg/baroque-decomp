#include "creature.h"

/* The Devil, number 15. It hops about, attacks with a leap, and steals from the player's bag: then it runs away.
 * own6c = what it is up to: 0 = nothing, 1 = away with what it has stolen, 2 = after the player. step = hops left. */

enum { ROAMS, FLEES, HUNTS };

extern __declspec(data) Model g_devil_model;
extern __declspec(data) s32 *g_devil_scripts[];
extern __declspec(data) u8 g_devil_bites[], g_devil_steals[];
extern __declspec(data) void *g_devil_crouch[], *g_devil_up[], *g_devil_over[];
extern __declspec(data) s16 g_sines[];
extern u16 g_frame_count, g_turn_count;
extern void actor_way_lock(Actor *actor);
extern s32 actor_animate(Actor *actor, s32 list);
extern s32 bag_steal(Actor *actor);
extern void item_draw_at(Actor *actor, Vec3 *at);
void devil(Actor *self);
void devil_leap(Actor *self);
void devil_run_away(Actor *self);

/* DevilInit */
Actor *devil_make(void) {
    Actor *self = actor_add(devil, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 15);
    actor_reset_info(self);
    self->model = &g_devil_model;
    self->wait = ((random_next() & 0x30000) >> 16) + 1;
    return self;
}

/* Devil */
void devil(Actor *self) {
    actor_run_script(self, g_devil_scripts);
}

/* Is the player there? findDevil */
void devil_find(Actor *self) {
    s32 room;
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if ((g_frame_count & 1) != (g_turn_count & 1)) {
        room = map_room_at(self) & 0xffff;
        if (room == map_room_at(g_actors) || actor_distance(self, g_actors) < 0x100000) {
            actor_next_state(self);
        }
    }
}

/* It crouches, decides where to, and hops. look: low byte = how far through the hop, a sine; high byte = which pictures,
 * bit 15 = they have just changed. Move */
void devil_hop(Actor *self) {
    s32 speed;
    s32 y;
    u16 part, look;
    if (self->dx == 0 && self->dz == 0) {
        self->wait--;
        if (self->flags & IN_LUST) {
            self->own6c = HUNTS;
        }
        self->flags |= 8;
        switch (self->own6c) {
        case ROAMS:
            actor_wander(self, 0x4000, 0x8080);
            break;
        case FLEES:
            actor_flee(self, g_actors, 0x10000, 0x8200);
            if (distance_within(self, g_actors, 0x400000) == 0) {
                self->own6c = ROAMS;
            }
            break;
        default:
            actor_walk_to(self, g_actors, 0x4000, 0x8080);
            break;
        }
        self->flags ^= 8;
        sprite_animate(self, g_devil_crouch, 8);
        if (self->wait == 0) {
            self->step = 0;
            switch (self->own6c) {
            case ROAMS:
                if (distance_within(self, g_actors, 0x100000)) {
                    actor_way_lock(self);
                    self->own6c = HUNTS;
                }
                self->wait = ((random_next() & 0x30000) >> 16) + 4;
                speed = 0x4000;
                break;
            case FLEES:
                self->wait = 1;
                speed = 0x10000;
                break;
            default:
                self->wait = ((random_next() & 0x30000) >> 16) + 2;
                speed = 0x4000;
                break;
            }
            if (self->flags & PARALYSED) {
                speed = 0;
            }
            if (self->flags & EXHAUSTED) {
                speed >>= 2;
            }
            actor_set_speed(speed, 0, self->angle, self);
            self->flags |= 0x20;
            return;
        }
        if (actor_sees_near(self, g_actors, 0x6e000, 0x2000) && !(self->flags & HELD)) {
            if (random_range(0, 4)) {
                actor_next_state(self);
            } else {
                actor_set_state(self, 5);
            }
        }
        return;
    }
    part = self->step & 0xff;
    if (self->own6c == ROAMS) {
        part += 0x10;
        part &= 0xff;
        self->dy = g_sines[part];
        self->dy <<= 5;
    } else {
        part += 0x20;
        part &= 0xff;
        self->dy = g_sines[part];
        self->dy <<= 4;
    }
    look = self->step & 0xff00;
    self->step = look | part;
    if (part < 0x40 && look != 0x200) {
        self->step |= 0x8200;
    } else if (part < 0x80 && look != 0x300) {
        self->step |= 0x8300;
    } else if (part > 0xc0 && look != 0x100) {
        self->step |= 0x8100;
    }
    if (self->step & 0x8000) {
        actor_restart_picture(self);
        self->step ^= 0x8000;
    }
    switch (self->step & 0xff00) {
    case 0x100:
        sprite_animate(self, g_devil_crouch, 8);
        break;
    case 0x200:
        sprite_animate(self, g_devil_up, 8);
        break;
    case 0x300:
        sprite_animate(self, g_devil_over, 8);
        break;
    }
    self->y = -self->dy;
    if (self->step & 0x80) {
        sound_play(0xaa86, 0, (s32)self);
        self->dx = self->dz = 0;
        self->y = 0;
        actor_restart_picture(self);
        self->flags &= ~0x20;
        return;
    }
    self->dy = 0;
    y = self->y;
    self->y = 0;
    if (contact_any(self, g_actors, 0) == 0) {
        actor_move(self);
    }
    self->y = y;
}

/* AttackInitDevil */
void devil_attack_begin(Actor *self) {
    self->own6c = 0;
    TURN_TO_PLAYER(self);
}

/* It leaps until it has hit something. AttackDevil */
void devil_attack(Actor *self) {
    Actor *target;
    if (self->own6c == 0) {
        if (actor_animate(self, (s32)g_devil_bites) == 0xffff) {
            self->own6c = 1;
        }
        target = nearest_target(self, 0x6e000, 0x2000, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[20], 0);
            actor_hit(self, target, 0x6e000, -0x1000, 0);
            sound_play(0x12e, 0, (s32)self);
            self->own6c = 1;
        } else if (self->own6c) {
            sound_play(0xaa89, 0, (s32)self);
        }
        devil_leap(self);
        devil_leap(self);
    } else {
        actor_animate(self, (s32)g_devil_bites);
        self->own6c++;
        if (self->own6c > 10) {
            self->own6c = 0;
            actor_next_state(self);
        }
    }
}

/* AttackMove */
void devil_leap(Actor *self) {
    actor_set_speed(0x5800, 0, self->angle, self);
    if (contact_any(self, g_actors, 0) == 0) {
        actor_move(self);
    }
}

/* Shows what it has got hold of, and is off. Steal */
void devil_steal(Actor *self) {
    Vec3 at;
    if (self->own6c == 1) {
        actor_set_speed(0x4000, 0, direction_to(self, g_actors) << 4, self);
        at.x = self->x + self->dx;
        at.y = self->y - 0x1c000;
        at.z = self->z + self->dz;
        item_draw_at(self, &at);
    }
    if (actor_animate(self, (s32)g_devil_steals) == 0xffff) {
        if (self->own6c == 1) {
            devil_run_away(self);
        } else {
            self->own6c = ROAMS;
        }
        self->dx = self->dy = self->dz = 0;
        actor_next_state(self);
    }
}

/* StealInit */
void devil_steal_begin(Actor *self) {
    self->own6c = 2;
    if (distance_within(self, g_actors, 0x50000) && bag_steal(self)) {
        sound_play(0x1e02, 0, (s32)self);
        self->own6c = 1;
    }
}

/* RunAwayInit */
void devil_run_away(Actor *self) {
    self->angle = (direction_to(self, g_actors) ^ 0x80) << 4;
    self->own6c = FLEES;
    actor_way_lock(self);
}
