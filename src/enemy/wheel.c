#include "creature.h"

/* The Wheel of Fortune, number 10. It strikes from a distance with its long arm; when the player is far away it lets a hopper
 * out, into a direction where there is room. */

CREATURE(Wheel, u8 wait; u8 count; u16 pad5a; u16 make_wait; u16 pad5e; s32 pad60; union { struct { u8 hoppers_made; u8 hopper_wait; u16 way; }; struct { u16 pad64; s16 way_s16; }; }; s32 place;)
#define my ((Wheel *)self)

extern __declspec(data) Model wheel_body_1;
extern __declspec(data) Model wheel_body_2;
extern __declspec(data) s32 *wheel_scripts[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern Actor *hopper_make(void);
extern void do_nothing(void);
Actor *wheel_make(void);
void wheel(Actor *self);
void wheel_strike_begin(Actor *self);
void wheel_approach(Actor *self);
void wheel_let_hopper_out(Actor *self);
void wheel_strike_end(Actor *self);
void wheel_look_out(Actor *self);
void wheel_strike(Actor *self);

/* ColielInit */
Actor *wheel_make(void) {
    Actor *self = actor_add(wheel, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 10);
    actor_reset_info(self);
    self->model = &wheel_body_1;
    self->start_x = (random_bits() & 0x1f) + 1;
    (*(s8 *)((u8 *)self + 0x64)) = 0;
    return self;
}

void wheel(Actor *self) {
    actor_run_script(self, wheel_scripts);
}

void wheel_strike_begin(Actor *self) {
    my->wait = 0xf;
    my->count = 0;
}

void wheel_approach(Actor *self) {
    Actor *made;
    s32 left;
    s32 right;
    s32 way;
    s32 angle;
    u16 n;
    u16 found;
    if (!(self->flags & HELD)) {
        if (actor_distance(self, g_actors) < 0x78000) {
            if (actor_sees_near(self, g_actors, 0x64000, 0x800)) {
                actor_next_state(self);
            }
        } else {
            if (--*(u16 *)&my->make_wait == 0) {
                my->make_wait = (random_bits() & 0x3f) + 0x23;
                made = actor_add(do_nothing, 1, 0);
                if (made) {
                    made->flags |= 0x1000;
                    angle = self->angle;
                    found = 0;
                    left = right = 0;
                    self->model = &wheel_body_2;
                    for (n = 0; n < 6; n++) {
                        way = (angle + left) & 0xff0;
                        actor_set_speed(0x73000, 0, (s16)way, self);
                        if (contact_any(self, g_actors, 0) == 0) {
                            found++;
                            break;
                        }
                        way = (angle + right) & 0xff0;
                        actor_set_speed(0x73000, 0, (s16)way, self);
                        if (contact_any(self, g_actors, 0) == 0) {
                            found++;
                            break;
                        }
                        left -= 0x4000;
                        right += 0x4000;
                    }
                    self->model = &wheel_body_1;
                    if (found) {
                        my->place = (s32)made;
                        actor_set_state(self, 6);
                        my->hoppers_made++;
                        my->hopper_wait = 0x13;
                        my->way_s16 = way >> 4;
                        made->x = self->x + self->dx;
                        made->y = -0xa000;
                        made->z = self->z + self->dz;
                        return;
                    }
                    actor_remove(made);
                }
            }
        }
    }
}

/* Turns the right way first. place = an actor without a picture that kept the spot free. */
void wheel_let_hopper_out(Actor *self) {
    Actor *hopper;
    s16 way;
    way = my->way * 0x10;
    if (self->angle != way) {
        self->angle = way;
        return;
    }
    if (--my->hopper_wait == 0) {
        actor_remove((Actor *)my->place);
        hopper = hopper_make();
        if (hopper) {
            sound_play(0x1901, 0, (s32)self);
            hopper->flags |= 0x1000;
            way = my->way * 0x10;
            actor_set_speed(0x1a000, 0, way, self);
            hopper->x = self->x + self->dx;
            hopper->z = self->z + self->dz;
            hopper->y = -0x3a000;
            hopper->model = 0;
            actor_set_speed(0x8000, 0, way, hopper);
            hopper->dy = 0;
            return;
        }
    }
    if (my->hopper_wait == 0xa) {
        sound_play(0x1900, 0, (s32)self);
    }
}

void wheel_strike_end(Actor *self) {
    if (self->flags & HELD) {
        actor_next_state(self);
        return;
    }
    if ((actor_distance(self, g_actors) < 0x78000) && (actor_sees_near(self, g_actors, 0x64000, 0x800) != 0)) {
        actor_set_state(self, 3);
        return;
    }
    actor_next_state(self);
}

void wheel_look_out(Actor *self) {
    s32 room;
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if (((g_frame_count & 1) != (g_turn_count & 1)) && ((room = map_room_at(self) & 0xffff, (room == map_room_at(g_actors))) || (actor_sees_near(self, g_actors, 0x400000, 16128) != 0))) {
        actor_next_state(self);
    }
}

/* One time in eight the blow is poison. */
void wheel_strike(Actor *self) {
    Actor *target;
    u16 luck;
    u32 wait;
    my->count++;
    if ((my->count > 12) && (my->count < 0x12)) {
        actor_walk_to(self, g_actors, 0x7000, 0x30);
    }
    wait = my->wait;
    wait -= 1;
    my->wait = wait;
    if (wait & 0xff) {
        if (my->wait == 1) {
            sound_play(0x1902, 0, (s32)self);
        }
    } else {
        target = nearest_target(self, 0x82000, 0x1000, self->model->size);
        if (target) {
            luck = random_bits() & 0xf & 0xffff;
            if ((luck == 5) || (luck == 0xd)) {
                actor_set_attack(self, g_enemy_powers[11], CAUSES(POISONED));
            } else {
                actor_set_attack(self, g_enemy_powers[11], 0);
            }
            actor_hit(self, target, 0x82000, -0x1000, 0);
        }
    }
}

