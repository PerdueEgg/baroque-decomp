#include "creature.h"

/* The Sun, number 19. It is two actors: a gate of four parts, which cannot be hurt, and the face in it, which can and does
 * all the thinking. The gate stands in the corridor and shoots a ray; when it is pushed, or below three quarters of its health,
 * the gate breaks down and the face jumps about on its own until it gets the player from above. */

CREATURE(Sun, union { struct { u8 step; u8 count; u8 done; s8 flicker_s8; }; struct { u16 pad58; u8 pad5a; u8 wait; }; }; s32 kept; u32 roll; s32 pad64; s32 from; s32 pad6c[27]; u8 padd8; u8 gate_breaks;)
#define my ((Sun *)self)

typedef struct { void (*update)(); s32 w[24]; s32 lit; s32 pad[3]; Actor *of; s32 way; } SunFlash;
extern __declspec(data) s32 sun_colors_2[], sun_colors_1[];
extern __declspec(data) s32 sun_model_1[], sun_model_2[], sun_model_3[], sun_model_4[];
void sun_ray_shoot(Actor *self);
void sun_ray_begin(Actor *self);
extern __declspec(data) u8 sun_pieces_1[];
extern __declspec(data) Model sun_body_1;
extern __declspec(data) ImagePlace g_image_places[];
extern void sprite_load_parts(Actor *actor, void *part);
Actor *sun_make(void);
extern __declspec(data) u8 sun_anim_1[];
extern __declspec(data) u8 sun_colors_4[];
extern __declspec(data) u8 sun_model_6[][0x24];
extern __declspec(data) u8 sun_spots[];
extern s32 actor_animate(Actor *actor, s32 list);
extern s32 actor_draw_near(Actor *actor, s32 a1, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, void *colors, u16 mode);
void sun_gate(Actor *self);
extern __declspec(data) u8 sun_colors_3[];
extern __declspec(data) u8 sun_model_5[];
extern __declspec(data) Model sun_body_2;
extern __declspec(data) Model sun_body_3;
extern __declspec(data) Model sun_body_4;
extern __declspec(data) s32 *sun_b_scripts[];
extern __declspec(data) u8 sun_model_7[];
extern __declspec(data) u8 sun_model_8[];
extern __declspec(data) u8 sun_colors_5[];
extern __declspec(data) u8 sun_colors_6[];
extern __declspec(data) s32 sun_distances[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern u16 actor_health_percent(Actor *actor);
extern u16 contact_on_way(Actor *actor);
extern Actor *contact_with_actors(Actor *actor, Actor *other, s32 how);
u16 sun_ray_draw(Actor *self, Vec3 *from);
extern s32 map_object_at(Actor *actor);
extern s32 model_draw_near(s32 a0, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, void *colors, u16 mode);
void sun_face(Actor *self);
void sun_face_corridor(Actor *self);
void sun_guard(Actor *self);
void sun_eye_light();
void sun_ray_charge(Actor *self);
void sun_drop_begin(Actor *self);
void sun_drop(Actor *self);
void sun_flee(Actor *self);
void sun_jump_begin(Actor *self);
void sun_jump(Actor *self);
void sun_drop_small(Actor *self);
void sun_drop_throw(Actor *self);
void sun_on_face(Actor *self);
void sun_ray(Actor *self);
void sun_sparks();
void sun_ray_hit(Actor *self);
void sun_gate_piece(Actor *self);

EFFECT(SunEffect, s32 unused_5c;)
EFFECT(SunEffectB, s32 picture; s32 picture_wait; s32 placed; u32 far_x; u32 far_y; u32 far_z; s32 pad74; s32 way;)

void sun_face(Actor *self) {
    actor_run_script(self, sun_b_scripts);
}

/* Faces the player, but only along the corridor. */
void sun_face_corridor(Actor *self) {
    if ((map_object_at(self) & 0xff) == 0xec) {
        if (g_player.z > self->z) {
            self->angle = 0;
        } else {
            self->angle = 0x800;
        }
    } else {
        if (g_player.x < self->x) {
            self->angle = 0xc00;
        } else {
            self->angle = 0x400;
        }
    }
    self->turn.y = self->angle ^ 0x800;
}

void sun_guard(Actor *self) {
    Actor *gate;
    u16 moved;
    moved = 0;
    self->serial &= 0x7fff;
    gate = self + 1;
    if ((gate->x | gate->z) != 0) {
        if ((gate->x != self->x) || (gate->z != self->z)) {
            moved++;
        }
        if ((moved != 0) || (actor_health_percent(self) < 76)) {
            actor_set_state(self, 4);
            return;
        }
        sun_face_corridor(self);
        if (!(self->flags & HELD) && (actor_sees_near(self, g_actors, 0x180000, 0x8000) != 0)) {
            actor_next_state(self);
        }
    }
}

void sun_eye_light(SunEffect *self) {
    s32 size;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x8000;
        self->at.x += fixed_mul_cos_sin(0x4000, 0, self->turn.y);
        self->at.z += fixed_mul_cos_cos(0x4000, 0, self->turn.y);
        self->at.y = -0x30000;
        self->turn.y ^= 0x800;
        self->state |= STARTED;
    }
    model_draw_near(0, sun_model_5, &self->turn, &self->at, &self->size, 0, 0, sun_colors_3, 0);
    if (self->size.x < 0x2000) {
        big_effect_clear(self);
        return;
    }
    size = self->size.y - 0x1800;
    self->size.y = size;
    self->size.x = size;
}

void sun_ray_charge(Actor *self) {
    BigEffect *effect;
    if (my->step) {
        if (--my->count == 0) {
            my->step--;
            my->count = 8;
            effect = big_effect_add(self, sun_eye_light);
            if (effect) {
                effect->x = self->x;
                effect->z = self->z;
                ((SunEffect *)effect)->turn.y = (s16)self->angle;
            }
        }
    }
}

void sun_drop_begin(Actor *self) {
    my->gate_breaks = 1;
    self->dy = 0;
    my->step = 0;
    my->count = 0xa;
    self->model = &sun_body_3;
    self->turn.y = 0;
}

/* The face falls out of the gate. */
void sun_drop(Actor *self) {

    switch (my->step) {                              /* irregular */
    case 0:
        if (--my->count == 0) {
            my->step = 1;
            return;
        }
        return;
    case 1:
        self->dy += 0x666;
        self->y += self->dy;
        if (self->y > 0) {
            self->y = 0;
            self->scale_y = 0xccc;
            my->step = 2;
            return;
        }
        break;
    case 2:
        self->scale_y += 0x199;
        if (self->scale_y >= 0x1001) {
            self->scale_y = 0x1000;
        }
        break;
    }
}

void sun_flee(Actor *self) {
    actor_flee(self, g_actors, 0x6000, 0x40);
    if (((g_frame_count & 1) != (g_turn_count & 1)) && !(self->flags & HELD) && (distance_within(self, g_actors, 0x64000) != 0)) {
        actor_next_state(self);
    }
}

void sun_jump_begin(Actor *self) {
    TURN_TO_PLAYER(self);
    my->step = 0;
    my->count = 5;
}

void sun_jump(Actor *self) {
    Actor *hit;
    switch (my->step) {                              /* irregular */
    case 0:
        if (--my->count == 0) {
            my->step = 1;
            actor_set_speed(0xa000, 0, self->angle, self);
            my->kept = -0xc000;
            sound_play(0xaa9a, 0, (s32)self);
            return;
        }
        return;
    case 1:
        if ((hit = contact_any(self, g_actors, 0)) == 0) {
            actor_move(self);
            goto block_10;
        }
        if (hit == g_actors) {
            if ((self->y < -0x1e000) && (self->y >= -0x27fff)) {
                self->flags |= 0x1000;
                self->model = 0;
                my->step = 0;
                actor_set_state(self, 8);
                self->y = -0x1c000;
                sound_play(0x112, 0, (s32)self);
                return;
            }
        }
block_10:
        self->y += my->kept;
        my->kept += 0x18cc;
        if (self->y > 0) {
            self->y = 0;
            actor_next_state(self);
            sound_play(0xaa27, 0, (s32)self);
        }
        break;
    }
}

/* A drop that it throws off; on the player's face it runs down. */
void sun_drop_small(Actor *self) {
    Vec3 off;
    Actor *hit;
    if (!(self->flags & 1)) {
        self->flags |= 0x1000;
        self->y -= 0x4000;
        self->scale_x = self->scale_y = self->scale_z = 0x2800;
        actor_set_speed(0x3000, 0, (s16)((random_next() & 0x3f) << 6), self);
        self->dy = -0x7000 - (random_next() & 0x3000);
        self->model = &sun_body_2;
        my->step = 6;
        my->count = 3;
        my->done = 0;
        actor_set_attack(self, 0, CAUSES(EXHAUSTED));
        self->flags |= 1;
    }
    if (g_player.flags & 0x1000) {
        actor_remove(self);
        return;
    }
    switch (my->done) {                              /* irregular */
    case 0:
        actor_move(self);
        if (self->y < -0x23000) {
            hit = contact_any(self, g_actors, 1);
            if (hit) {
                if (hit == g_actors) {
                    if (!(hit->flags & 0x100)) {
                        actor_hit(self, hit, 0x50000, -0x1000, 0);
                        sound_play(0xaa85, 0, (s32)self);
                    }
                    my->step = (random_bits() & 1) + 6;
                    self->scale_x = 0x1333;
                    self->scale_x = 0x1ccc;
                    my->done = 1;
                    self->model = 0;
                    self->dx = self->x - hit->x;
                    self->dz = self->z - hit->z;
                    my->kept = (s32)hit->angle;
                    return;
                }
                actor_remove(self);
                return;
            }
        }
        self->dy += 0x999;
        if (--my->count == 0) {
            my->count = 3;
            if (++my->step == 8) {
                actor_remove(self);
                return;
            }
        }
        thing_draw(self, 0, sun_model_7, &self->turn, (Vec3 *)&self->x, &self->scale_x, my->step, 2, (s32)sun_colors_6, 0);
        return;
    case 1:
        self->x = g_player.x;
        self->z = g_player.z;
        vector_turn(&off, self->dx, 0, self->dz, 0, 0, (s16)(g_player.angle - *(u32 *)&my->kept));
        self->x += off.x;
        self->z += off.z;
        self->y += 0x480;
        self->scale_y += 0x4cc;
        if (self->y >= -0x1dfff) {
            actor_remove(self);
            return;
        }
        thing_draw(self, 0, sun_model_8, &self->turn, (Vec3 *)&self->x, &self->scale_x, my->step, 2, (s32)sun_colors_6, 0);
        return;
    }
}

void sun_drop_throw(Actor *self) {
    Actor *made;
    if (!(self->flags & HELD)) {
        made = actor_add(sun_drop_small, 0x49, 0);
        if (made) {
            made->own68 = (s32)self;
            made->x = self->x;
            made->y = self->y;
            made->z = self->z;
            made->angle = self->angle;
        }
    }
}

/* step 0: flies at the player's head; 1: sits on it; 2: falls off; 3: melts away and throws off drops. */
void sun_on_face(Actor *self) {
    Vec3 at;
    Actor *player;
    s32 size;
    switch (my->step) {                              /* irregular */
    case 0:
        TURN_TO_PLAYER(self);
        actor_set_speed(0xd000, 0, self->angle, self);
        actor_move(self);
        if (actor_distance(self, g_actors) < 0xf000) {
            my->step = 1;
            my->count = 0x1e;
            my->done = 0;
            self->dx = self->x - g_player.x;
            self->dz = self->z - g_player.z;
            my->kept = (s32)g_player.angle;
            self->model = &sun_body_3;
            actor_set_attack(self, g_enemy_powers[28], 0);
            actor_hit(self, g_actors, 0x50000, -0x1000, 0);
            return;
        }
        return;
    case 1:
        self->x = g_player.x;
        self->z = g_player.z;
        player = g_actors;
        if (my->done) {
            size = (random_bits() & 0x1c0) + 0xf20;
        } else {
            size = 0x1000;
        }
        my->done ^= 1;
        self->scale_x = size;
        self->scale_y = size;
        vector_turn(&at, self->dx, 0, self->dz, 0, 0, (player->angle - *(u32 *)&my->kept));
        self->x += at.x;
        self->z += at.z;
        if (--my->count == 0) {
            my->step = 2;
            my->count = 0xa;
            self->angle ^= 0x800;
            actor_set_speed(0x1000, 0, self->angle, self);
            self->dy = 0x199;
            actor_next_state(self);
            return;
        }
        break;
    case 2:
        if (my->count) {
            my->count--;
            self->y += 0x199;
            self->x = g_player.x;
            self->z = g_player.z;
            vector_turn(&at, self->dx, 0, self->dz, 0, 0, (g_player.angle - *(u32 *)&my->kept));
            self->x += at.x;
            self->z += at.z;
            return;
        }
        self->model = 0;
        actor_move(self);
        if (self->y < 0) {
            self->dy += 0x333;
            return;
        }
        self->y = 0;
        my->step = 3;
        my->count = 1;
        my->done = 0x5a;
        return;
    case 3:
        if (my->done) {
            my->done--;
            if (--my->count == 0) {
                self->scale_x = self->scale_y ^= 0x100;
                my->count = (random_bits() & 3) + 4;
                sun_drop_throw(self);
                return;
            }
        } else {
            self->scale_x = self->scale_y -= 0x60;
            if (self->scale_y < 0x60) {
                actor_remove(self);
            }
        }
        break;
    }
}

/* step 0: gets longer; 1: flies on, and gets shorter where it meets something. kept = whom it has hit last. */
void sun_ray(Actor *self) {
    Vec3 at;
    Actor *found, *new;
    Actor *from;
    if (!(self->flags & 1)) {
        self->flags |= 0x1000;
        self->y = -0x30000;
        my->step = 0;
        my->count = 1;
        my->done = 0;
        my->flicker_s8 = 0;
        my->kept = 0;
        vector_turn(&at, 0, 0, 0x18000, 0, 0, self->turn.y);
        self->x += self->dx = at.x;
        self->z += self->dz = at.z;
        self->model = &sun_body_2;
        self->flags |= 1;
    }
    self->scale_x = self->scale_y = self->scale_z = 0x1000;
    self->turn.z = 0;
    from = (Actor *)my->from;
    switch (my->step) {
    case 0:
        sun_ray_draw(self, &at);
        if (contact_on_way(self)) {
            my->step++;
            my->done = 1;
        } else if (++my->count == 10) {
            my->step++;
        }
        self->x -= self->dx;
        self->z -= self->dz;
        found = contact_with_actors(self, g_actors, 1);
        if (found && ((Actor *)my->kept != found) && (found != from)) {
            my->kept = (s32)found;
            actor_set_attack(self, g_enemy_powers[27], 0);
            actor_hit(self, found, 0x50000, -0x1000, 0);
            new = actor_add(sun_ray_hit, 0x49, 0);
            if (new) {
                new->x = found->x;
                new->y = self->y;
                new->z = found->z;
                new->dx = self->dx;
                new->dz = self->dz;
                new->turn.y = self->turn.y;
                new->angle = self->turn.y;
                new->own68 = (s32)found;
            }
        }
        self->x = at.x;
        self->z = at.z;
        break;
    case 1:
        self->x += self->dx;
        self->z += self->dz;
        sun_ray_draw(self, &at);
        if (contact_on_way(self)) {
            my->done = 1;
        }
        if (my->done) {
            if (--my->count == 0) {
                actor_remove(self);
                return;
            }
        }
        self->x -= self->dx;
        self->z -= self->dz;
        if (my->done == 0) {
            found = contact_with_actors(self, g_actors, 1);
            if (found && ((Actor *)my->kept != found) && !(found->flags & 0x1000)) {
                my->kept = (s32)found;
                actor_set_attack(self, g_enemy_powers[27], 0);
                actor_hit(self, found, 0x50000, -0x1000, 0);
                new = actor_add(sun_ray_hit, 0x49, 0);
                if (new) {
                    new->x = found->x;
                    new->y = self->y;
                    new->z = found->z;
                    new->dx = self->dx;
                    new->dz = self->dz;
                    new->turn.y = self->turn.y;
                    new->angle = self->turn.y;
                    new->own68 = (s32)found;
                }
            }
        }
        self->x = at.x;
        self->z = at.z;
        break;
    }
    my->roll = (my->roll + 0x20000) & 0xff000;
    my->flicker_s8 = (u8)(my->wait ^ 1);
}

/* Two sparks that fly apart from the ray. */
void sun_sparks(SunEffectB *self) {
    Vec3 at;
    Actor *owner;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x2800;
        owner = self->owner;
        if (self->placed == 0) {
            self->at.x = owner->x + fixed_mul_cos_sin(0x4000, 0, owner->angle);
            self->at.z = owner->z + fixed_mul_cos_cos(0x4000, 0, owner->angle);
        }
        vector_turn(&at, 0, -0x3000, 0, (random_next() & 0xff0), 0, 0);
        self->speed.y = at.y;
        vector_turn(&at, at.x, 0, at.z, 0, 0, self->way);
        self->speed.x = at.x;
        self->speed.z = at.z;
        self->far_x = self->at.x;
        self->far_y = self->at.y;
        self->far_z = self->at.z;
        self->picture = 5;
        self->picture_wait = 3;
        self->state |= STARTED | MAY_END;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    thing_draw(self, 0, sun_model_7, &self->turn, &self->at, &self->size, self->picture, 0, (s32)sun_colors_5, 0);
    at.x = *(s32 *)&self->far_x -= self->speed.x;
    at.y = *(s32 *)&self->far_y -= self->speed.y;
    at.z = *(s32 *)&self->far_z -= self->speed.z;
    thing_draw(self, 0, sun_model_7, &self->turn, &at, &self->size, self->picture, 0, (s32)sun_colors_5, 0);
    if (--self->picture_wait == 0) {
        self->picture_wait = 3;
        if (++self->picture == 8) {
            big_effect_clear(self);
        }
    }
}

/* Sparks on somebody whom the ray has hit, while it goes through. */
void sun_ray_hit(Actor *self) {
    Actor *hit;
    BigEffect *effect;
    u32 flags;
    flags = self->flags;
    if (!(flags & 1)) {
        self->flags = flags | 0x1000;
        self->model = &sun_body_2;
        self->x += (self->dx / 2);
        self->z += (self->dz / 2);
        my->step = 0xd;
        my->count = 0;
        self->flags |= 1;
    }
    if (--my->step == 0) {
        actor_remove(self);
        return;
    }
    hit = contact_with_actors(self, g_actors, 1);
    if (hit) {
        if (my->from == (u32)hit) {
            if ((my->step & 2) && !(hit->flags & 0x100) && (my->count == 0)) {
                sound_play(0x12e, 0, (s32)self);
                my->count++;
            }
            effect = big_effect_add(self, sun_sparks);
            if (effect) {
                effect->owner = (Actor *)my->from;
                ((SunEffectB *)effect)->way = (s32)self->turn.y;
            }
        }
    } else {
        actor_remove(self);
    }
}

/* A piece of the gate that comes down. done: 0 = falls, 1 = lies there, 2 = runs down the player's face. */
void sun_gate_piece(Actor *self) {
    Vec3 at;
    Actor *found;
    if (!(self->flags & 1)) {
        self->flags |= 0x1000;
        self->y = -0x80000;
        self->scale_x = self->scale_y = self->scale_z = 0x3800;
        vector_turn(&at, sun_distances[my->count], 0, 0, 0, 0, self->turn.y);
        self->x += at.x;
        self->z += at.z;
        self->model = &sun_body_4;
        my->step = (random_bits() & 1) + 6;
        my->done = 0;
        my->wait = (u8)((random_bits() & 0xf) + 4);
        self->dx = (random_bits() & 0x3c0) + 0x300;
        self->dy = 0x1000;
        actor_set_attack(self, 0, CAUSES(EXHAUSTED));
        self->flags |= 1;
    }
    if (g_player.flags & 0x1000) {
        actor_remove(self);
        return;
    }
    switch (my->done) {
    case 0:
        if (my->wait) {
            my->wait--;
            break;
        }
        if (self->scale_y < 0x5000) {
            self->scale_y += self->dx;
            break;
        }
        self->dy += 0x666;
        self->y += self->dy;
        if (self->y < -0x28000) {
            found = contact_any(self, g_actors, 1);
            if ((found != 0) && (found != (Actor *)1) && (found->model != 0) && !(found->flags & 0x1000)) {
                actor_hit(self, found, 0x50000, -0x1000, 0);
                sound_play(0xaa85, 0, (s32)self);
                if (found == g_actors) {
                    my->done = 2;
                    self->model = 0;
                    self->dx = self->x - found->x;
                    self->dz = self->z - found->z;
                    my->kept = (s32)found->angle;
                } else {
                    actor_remove(self);
                    return;
                }
            }
        }
        if (self->y >= -0x7fff) {
            self->y = 0;
            my->step = 8;
            self->scale_x = self->scale_y = self->scale_z += random_bits() & 0x1c00;
            self->turn.x = 0x400;
            self->turn.z = random_bits() & 0xf80;
            my->done++;
            my->wait = (u8)((random_bits() & 0x1f) + 0x50);
            sound_play(0x111, 0x200, (s32)self);
        }
        break;
    case 1:
        if (my->wait) {
            my->wait--;
        } else {
            self->scale_x = self->scale_y = self->scale_z -= 0x333;
            if (self->scale_x < 0) {
                actor_remove(self);
                return;
            }
        }
        break;
    case 2:
        self->turn.y = g_player.angle;
        self->x = g_player.x;
        self->z = g_player.z;
        vector_turn(&at, self->dx, 0, self->dz, 0, 0, (s16)(g_player.angle - *(u32 *)&my->kept));
        self->x += at.x;
        self->z += at.z;
        self->y += 0x480;
        self->scale_y += 0x4cc;
        if (self->y >= -0x1dfff) {
            actor_remove(self);
            return;
        }
        break;
    }
    switch (my->done) {
    case 2:
    case 0:
        model_draw_near(0, sun_model_8, &self->turn, (Vec3 *)&self->x, &self->scale_x, my->step, 2, sun_colors_6, 0);
        break;
    case 1:
        model_draw_near(0, sun_model_7, &self->turn, (Vec3 *)&self->x, &self->scale_x, my->step, 2, sun_colors_6, 0);
        break;
    }
}

typedef struct Spots { s16 n[8]; } Spots;             /* where its four parts sit */

/* The four parts of the gate. It follows the face; count = the face is gone. */
void sun_gate(Actor *self) {
    Spots spots = *(Spots *)sun_spots;
    Vec3 at;
    Actor *head, *new;
    ActorInfo *info;
    u16 n;
    s32 id;
    head = self - 1;
    info = actor_info(self);
    if (my->step == 0) {
        my->step++;
        my->done = 0;
        self->x = head->x;
        self->z = head->z;
        self->scale_x = self->scale_y = 0x1000;
        actor_animate(self, (s32)sun_anim_1);
        my->kept = 0x80;
        return;
    }
    if (my->count) {
        if (my->done == 0) {
            my->done++;
            n = 6;
            while (n) {
                n--;
                new = actor_add(sun_gate_piece, 0x49, 0);
                if (new) {
                    new->own68 = (s32)self;
                    new->x = self->x;
                    new->z = self->z;
                    new->turn.y = self->angle;
                    new->done[1] = n;
                }
            }
        }
        self->scale_x = self->scale_y -= my->kept;
        if (self->scale_y < 0x20) {
            actor_remove(self);
            return;
        }
        if (my->kept != 0x28) {
            *(u32 *)&my->kept -= 4;
        }
    } else {
        sun_face_corridor(self);
        if (head->flags & 0x1000) {
            my->count = 1;
        }
    }
    for (n = 0; n < 4; n++) {
        at.x = spots.n[n * 2] << 0xc;
        at.z = -0x1000;
        vector_turn(&at, at.x, 0, at.z, 0, 0, self->turn.y);
        at.x += self->x;
        at.y = spots.n[n * 2 + 1] << 0xc;
        at.z += self->z;
        id = info->id & 0x3ff;
        actor_draw_near(self, 0, sun_model_6[n], &self->turn, &at, &self->scale_x, (s16)id, (s16)(u16)(((((u16)id - 0x77) / 18) * 8) + 0x15), sun_colors_4, 0);
    }
}

Actor *sun_make(void) {
    Actor *gate;
    Actor *self;
    ActorInfo *gate_info;
    ActorInfo *face_info;
    u16 n;
    self = actor_add(sun_face, 1, 0x8000);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x13);
    actor_reset_info(self);
    gate = self + 1;
    gate->update = (void *)sun_gate;
    gate->scale_x = gate->scale_y = gate->scale_z = 0x1000;
    gate->flags |= 0x1000;
    face_info = actor_info(self);
    gate_info = actor_info(gate);
    n = actor_index(gate) - 1;
    gate_info->id = face_info->id & 0xfc00;
    gate_info->id |= n * 0x12 + 0x77;
    gate_info->rooms = &g_image_places[n + 0x26f];
    gate_info->hp = 0x3e7;
    gate_info->defence_more = 0x3e7;
    self->model = &sun_body_1;
    self->y = -0x16800;
    sun_face_corridor(self);
    actor_restart_picture(gate);
    sprite_load_parts(gate, sun_pieces_1);
    return self;
}

void sun_ray_begin(Actor *self) {
    BigEffect *effect;
    sound_play(0x2200, 0, (s32)self);
    my->step = 2;
    my->count = 8;
    effect = big_effect_add((Actor *)self, sun_eye_light);
    if (effect) {
        effect->x = self->x;
        effect->z = self->z;
        (*(s16 *)((u8 *)effect + 0x6)) = (s16)self->angle;
    }
}

void sun_ray_shoot(Actor *self) {
    Actor *made;
    s16 way;
    sound_play(0x2201, 0, (s32)self);
    made = actor_add(sun_ray, 0x49, 0);
    if (made) {
        made->x = self->x;
        made->z = self->z;
        made->own68 = (s32)(self);
        way = self->angle;
        made->turn.y = way;
        made->angle = way;
    }
}

/* Draws the ray piece by piece. from = where it begins; how many pieces. */
u16 sun_ray_draw(Actor *self, Vec3 *from) {
    u16 i;
    SunFlash *flash;
    from->x = self->x;
    from->y = self->y;
    from->z = self->z;
    for (i = 0; i < my->count; i++) {
        if (i < 4) {
            if (i == 0) {
                model_draw_near(0, sun_model_4, &self->turn, (Vec3 *)&self->x, &self->scale_x, 0, 0, sun_colors_2, 0);
            } else {
                model_draw_near(0, sun_model_2, &self->turn, (Vec3 *)&self->x, &self->scale_x, 0, 0, &sun_colors_2[i * 4 + 5], 0);
            }
        } else {
            model_draw_near(0, sun_model_3, &self->turn, (Vec3 *)&self->x, &self->scale_x, 0, 0, 0, 0);
        }
        self->x += self->dx;
        self->z += self->dz;
    }
    self->x -= self->dx;
    self->z -= self->dz;
    if (my->wait == 0) {
        self->scale_x = self->scale_y = 0x800;
        self->scale_z = 0x2000;
    } else {
        self->scale_x = self->scale_y = 0xb33;
        self->scale_z = 0x2333;
    }
    self->turn.z = my->roll >> 8;
    if (my->done == 0) {
        model_draw_near(0, sun_model_1, &self->turn, (Vec3 *)&self->x, &self->scale_x, 0, 0, sun_colors_1, 0);
    } else {
        flash = (SunFlash *)big_effect_add(self, sun_sparks);
        if (flash) {
            flash->of = self;
            ((BigEffect *)flash)->x = self->x;
            ((BigEffect *)flash)->y = self->y;
            ((BigEffect *)flash)->z = self->z;
            flash->way = self->turn.y;
            flash->lit = 1;
        }
    }
    return i;
}
