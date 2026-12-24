#include "creature.h"
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));

/* The World, number 21: the kinds that come in other places. They throw balls that turn towards the player, and keep some
 * that circle around them. */

CREATURE(WorldB, union { u32 turn_x; s32 speed; }; union { u32 turn_y; struct { u8 aim_wait; u8 on_wall; u8 pictures_left; u8 picture_wait; }; }; union { struct { s8 hit_wait_s8; s8 spark_wait_s8; u8 has_hit; u8 pad63; }; struct { u8 hit_wait; u8 spark_wait; u16 pad62; }; }; s32 pad64; s32 other;)
#define my ((WorldB *)self)

extern __declspec(data) s16 g_contact_angle;
extern void world_ball_on_wall(Actor *self);
extern __declspec(data) u8 world_b_anim[];
extern s32 angle_towards(Actor *actor, s32 to, s32 step);
void world_b_ball(Actor *self);
extern void world_spark();
extern __declspec(data) Model world_b_body_1;
extern __declspec(data) Model world_b_body_2;
extern __declspec(data) s32 *world_b_scripts[];
extern s32 actor_animate_model(Actor *actor, void *list);
extern void actor_animation_start(Actor *actor);
Actor *world_b_make(void);
void world_b(Actor *self);
void world_b_throw(Actor *self);
void world_b_end_begin(Actor *self, s32 more);
void world_b_burst(Actor *self);
void world_b_ball_place(Actor *self);
void world_b_sentry_ball(Actor *self);

Actor *world_b_make(void) {
    Actor *self = actor_add(world_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 47);
    actor_reset_info(self);
    self->model = &world_b_body_1;
    self->flags |= 0x20;
    self->y = 0;
    actor_restart_picture(self);
    return self;
}

void world_b(Actor *self) {
    actor_run_script(self, world_b_scripts);
}

void world_b_throw(Actor *self) {
    carried_leave(self, world_b_ball_place);
}

void world_b_end_begin(Actor *self, s32 unused) {
    self->dy = 0x1000;
    self->dx = 0x1000;
    self->wait = 0x14;
    my->turn_x = 0x20000;
    my->turn_y = 4;
    sound_play(0xaaa0, 0, (s32)self);
}

/* Hits everybody near it once, while it goes. */
void world_b_burst(Actor *self) {
    Actor *other;
    Actor *next;
    BigEffect *effect;
    if (my->turn_x == 0x80000) {
        actor_remove(self);
        return;
    }
    my->turn_x += 0x10000;
    if (--my->turn_y == 0) {
        my->turn_y = (random_bits() & 3) + 1;
        effect = big_effect_add(self, &world_spark);
        if (effect) {
            (*(s32 *)((u8 *)effect + 0x64)) = 0;
        }
    }
    if (my->has_hit == 0) {
        actor_set_attack(self, g_enemy_powers[62], 4);
        other = g_actors;
loop_7:
        other = first_within(self, other, 0xa6666, 0);
        if (other) {
            actor_hit(self, other, 0xa6666, -0x1000, 0);
            my->has_hit++;
            next = other + 1;
            other = next;
            if (next != &g_actors[15]) {
                goto loop_7;
            }
        }
        my->has_hit = 1;
    }
}

void world_b_ball(Actor *self) {
    Actor *hit;
    s32 way;
    s32 from;
    u32 flags;
    from = my->other;
    if (self->model == 0) {
        if (((Actor *)from)->flags & 0x1000) {
            actor_remove(self);
        }
    } else {
        if (actor_distance(self, g_actors) >= 0x500001) {
            actor_remove(self);
            return;
        }
        flags = self->flags;
        if (!(flags & 1)) {
            self->flags = flags | 1;
            my->hit_wait = 0;
            if (((Actor *)from)->flags & CONFUSED) {
                self->angle = random_next() & 0xfc0;
            } else {
                TURN_TO_PLAYER(self);
            }
            actor_set_speed(0xc000, 0, self->angle, self);
            my->aim_wait = 1;
            sound_play(0x2402, 0x200, (s32)self);
        }
        self->x += self->dx;
        self->y += self->dy;
        self->z += self->dz;
        if ((my->hit_wait == 0) && (actor_distance(self, g_actors) < 0x80000)) {
            my->hit_wait++;
            sound_play(0x116, 0, (s32)self);
        }
        hit = contact_any(self, g_actors, 1);
        if (((u32)hit != 0) && ((u32)hit != my->other)) {
            if (hit == (Actor *)1) {
                actor_set_speed(g_contact_distance, 0, self->angle, self);
                self->update = (void *)world_ball_on_wall;
                if (g_contact_angle < 0) {
                    my->speed = ((self->angle * 0x10) - g_contact_angle) & 0xff0;
                } else {
                    my->speed = ((self->angle << 4) + g_contact_angle) & 0xff0;
                }
                self->x += fixed_mul_cos_sin(0x2000, 0, (s16)my->speed);
                self->z += fixed_mul_cos_cos(0x2000, 0, (s16)my->speed);
                my->aim_wait = (u8)(random_bits() & 7);
                my->on_wall = 1;
                my->pictures_left = 8;
                my->picture_wait = 1;
                sound_play(0xaaa1, 0x200, (s32)self);
                return;
            }
            if (!(hit->flags & 0x1000)) {
                actor_set_attack(self, g_enemy_powers[61], 4);
                actor_hit(self, hit, 0, (s32)self->angle, 0xa000);
                actor_remove(self);
                return;
            }
            goto block_22;
        }
block_22:
        if (my->aim_wait) {
            my->aim_wait--;
            way = direction_to(self, g_actors) << 4;
            self->turn.y = self->angle;
            self->angle = angle_towards(self, way, 0x100);
            self->turn.y = 0;
            actor_set_speed(0xc000, 0, self->angle, self);
        }
        actor_animate_model(self, world_b_anim);
    }
}

void world_b_ball_place(Actor *self) {
    s32 from;
    from = my->other;
    self->x = ((Actor *)from)->x;
    self->z = ((Actor *)from)->z;
    self->y = -0x32000;
    self->model = &world_b_body_2;
    actor_animation_start(self);
}

/* Circles around the one it belongs to; sparks where there is something to spark on. */
void world_b_sentry_ball(Actor *self) {
    Vec3 at;
    Actor *other;
    BigEffect *new;
    s32 way;
    u16 n;
    other = (Actor *)my->other;
    if ((other->flags & 0x1000) || (actor_distance(self, g_actors) > 0x500000)) {
        actor_remove(self);
        return;
    }
    if (self->model) {
        vector_turn(&at, 0, -0x30000, 0, my->turn_x, my->turn_y, 0);
        other = (Actor *)my->other;
        if (other->flags & 0x1000) {
            actor_remove(self);
            return;
        }
        self->x = at.x + other->x;
        self->y = at.y - 0x32000;
        self->z = at.z + other->z;
        actor_animate_model(self, world_b_anim);
        my->turn_x += 0x100;
        my->turn_y += 0x80;
        if (--my->hit_wait == 0) {
            my->hit_wait_s8 = 2;
            other = g_actors;
            do {
                other = first_within(self, other, 0x30000, 0);
                if (other == 0) {
                    break;
                }
                if (other != (Actor *)my->other) {
                    my->hit_wait_s8 = 4;
                    actor_set_attack(self, g_enemy_powers[61], 4);
                    actor_hit(self, other, 0x8000, -0x1000, 0);
                }
            } while (++other != &g_actors[15]);
        }
        if (my->spark_wait == 0) {
            for (n = 8, way = 0; n; n--) {
                vector_turn(&at, 0, 0, -0x30000, 0, 0, (s16)way);
                self->dx = at.x;
                self->dz = at.z;
                if (contact_room_level(self)) {
                    new = big_effect_add(self, &world_spark);
                    if (new) {
                        (*(s32 *)((u8 *)new + 0x64)) = 1;
                        my->spark_wait_s8 = 1;
                        return;
                    }
                }
                way += 0x200;
            }
            return;
        }
        my->spark_wait--;
    }
}

