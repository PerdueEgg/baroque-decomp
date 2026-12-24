#include "creature.h"
#include "palette.h"

/* Number 77: the Little on BF15, flying around the core. */

CREATURE(LittleSwarm, u8 pause; u8 smoke_count; u8 count; u8 after; union { s32 goal_y; struct { u8 shape; u8 fall_wait; u8 falls_never; u8 pad5f; }; }; union { s32 wide_from; struct { u16 pad60; u8 which; u8 steps_flown; }; }; union { s32 goal_x; struct { u8 rays_made; u8 pad65; u8 n; u8 pad67; }; }; s32 pad68[3]; s32 kept_wide; s32 kept_high;)
#define my ((LittleSwarm *)self)

extern __declspec(data) u8 g_worker_4_core_stage;
void little_swarm_fly_off(Actor *self);
extern __declspec(data) s32 little_swarm_places[];
extern u8 feather[];
extern void actor_remove_partner(Actor *actor);
extern void sprite_draw(Actor *actor);
void little_swarm_burst(Actor *self);
extern __declspec(data) u8 bf15_carried[];
extern __declspec(data) u8 little_swarm_model[];
extern __declspec(data) Model little_swarm_body;
extern __declspec(data) u16 little_swarm_waits[];
extern __declspec(data) s32 little_swarm_around_x[];
extern __declspec(data) s32 little_swarm_around_z[];
extern __declspec(data) s32 *little_swarm_scripts[];
extern __declspec(data) s32 *little_swarm_scripts_2[];
extern __declspec(data) u16 little_swarm_pictures[];
extern __declspec(data) u8 little_swarm_colors[];
extern u16 g_little_swarm_picture;
extern __declspec(data) u8 g_worker_4_core_broken;
extern __declspec(data) u8 g_worker_4_pieces;
extern __declspec(data) u8 g_worker_4_core_broken_before;
extern __declspec(data) u8 smoke_model;
extern Actor *carried_add(Actor *owner, void *part, void *update);
extern void death_start(Actor *actor);
extern void little_swarm_rays_add(Actor *self);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
Actor *little_swarm_make(void);
void little_swarm(Actor *self);
void little_swarm_stand(Actor *self);
void little_swarm_bubble(Actor *self);
void little_swarm_crystal(Actor *self);
void little_swarm_melt(Actor *self);
void little_swarm_ray();

EFFECT(LittleSwarmRay, s32 unused_5c; s32 pad60[2]; s32 colors; s32 frames;)

Actor *little_swarm_make(void) {
    Actor *self;
    if (g_worker_4_core_broken_before) {
        return 0;
    }
    self = actor_add(little_swarm, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 77);
    actor_reset_info(self);
    self->flags |= 0x1000;
    if ((u8)g_worker_4_pieces >= 8) {
        g_worker_4_pieces = 0;
    }
    (*(s8 *)((u8 *)self + 0x5d)) = (s8) little_swarm_waits[g_worker_4_pieces];
    self->done[0] = (u8)little_swarm_waits[g_worker_4_pieces];
    (*(u8 *)((u8 *)self + 0x62)) = (u8)g_worker_4_pieces;
    g_worker_4_pieces++;
    self->done[1] = g_worker_4_pieces;
    g_little_swarm_picture = 0;
    return self;
}

void little_swarm(Actor *self) {
    if (g_worker_4_core_stage == 0) {
        actor_run_script(self, little_swarm_scripts);
        return;
    }
    actor_run_script(self, little_swarm_scripts_2);
}

/* When the core is broken: this one (or those with falls_never) ends its scene, the others die one after the other. */
void little_swarm_stand(Actor *self) {
    u8 left;
    if (my->falls_never) {
        if (g_worker_4_core_broken) {
            self->turn.x = 0;
            self->flags |= 0x1000;
            actor_set_state(self, 1);
            g_worker_4_pieces--;
            sound_play(0x118, 0, 0);
        }
    } else if (g_worker_4_core_broken) {
        left = my->fall_wait;
        if (left == 0) {
            self->turn.x = 0;
            self->turn.z = 0;
            self->flags |= 0x1000;
            self->update = (void *)death_start;
            g_worker_4_pieces--;
            if (g_worker_4_pieces == 0) {

            }
        } else {
            my->fall_wait--;
        }
    }
}

/* Swells and shrinks in eight steps while it climbs. */
void little_swarm_bubble(Actor *self) {
    u32 flags;
    u16 id;
    flags = self->flags;
    if (!(flags & 1)) {
        self->flags = flags | 0x1000;
        self->flags |= 1;
    }
    id = self->own6c;
    thing_draw(self, 0, little_swarm_model, &self->turn, (Vec3 *)&self->x, (Vec3 *)&self->scale_x, (id & 0x3ff) + my->count, id >> 10, 0, 0);
    switch (my->shape) {
    case 0:
        my->shape++;
        self->scale_x += 0xcc;
        self->scale_y -= 0xcc;
        break;
    case 1:
        my->shape++;
        self->scale_x += 0xcc;
        break;
    case 2:
        my->shape++;
        self->scale_x -= 0xcc;
        self->scale_y += 0xcc;
        break;
    case 3:
        my->shape++;
        self->scale_x -= 0xcc;
        self->scale_y += 0xcc;
        break;
    case 4:
        my->shape++;
        self->scale_x -= 0xcc;
        self->scale_y += 0xcc;
        break;
    case 5:
        my->shape++;
        self->scale_x -= 0xcc;
        self->scale_y += 0xcc;
        break;
    case 6:
        my->shape++;
        self->scale_x += 0xcc;
        self->scale_y -= 0xcc;
        break;
    case 7:
        my->shape = 0;
        self->scale_x += 0xcc;
        self->scale_y -= 0xcc;
        break;
    }
    self->turn.z += 0x20;
    self->y -= 0x4000;
    if (self->y < -0x8c000) {
        actor_remove(self);
    }
}

/* What is left of it. pause: 0 = climbs out of sight, 1 = comes down behind, 2 = floats about and keeps away from the player.
 * */
void little_swarm_crystal(Actor *self) {
    s32 x;
    s32 z;
    ;
    ;
    if (my->pause == 0) {
        x = self->x;
        z = self->z;
        self->x += fixed_mul_cos_sin(0x6000, 0, g_shake_angle);
        self->z += fixed_mul_cos_cos(0x6000, 0, g_shake_angle);
        my->count = 0x28;
    }
    self->step++;
    if (((u16)self->step >= 0x47) && (my->pause == 0)) {
        if (self->dy >= -0x5fff) {
            self->dy -= 0x800;
        }
    }
    if ((my->pause == 0) && (self->y < -0xc8000)) {
        my->pause = 1;
        self->z += -0xfa000;
        self->dy = 0x2000;
    }
    self->y += self->dy;
    if ((my->pause == 1) && (self->y >= -0x27fff)) {
        my->pause = 2;
        self->model = &little_swarm_body;
        my->smoke_count = 0x1e;
    }
    if (my->pause == 2) {
        if (self->y >= -0x27fff) {
            self->dy -= 0x333;
        } else {
            self->dy += 0x333;
        }
        if (my->smoke_count == 0) {
            if (actor_distance(self, g_actors) < 0x24000) {
                actor_flee(self, g_actors, 0x2000, 0x70);
            } else {
                actor_wander(self, 0x2000, 0x40);
            }
        } else {
            my->smoke_count--;
        }
        if ((actor_distance(self, g_actors) < 0x80000) && (my->count >= 60)) {
            sound_play(0xaa5c, 0, 0);
            my->count = 0;
        }
        if (my->count < 60) {
            my->count++;
        }
    }
    item_show_turned(self);
    if (my->pause == 0) {
        self->x = x;
        self->z = z;
    }
}

/* Comes to rest in the air, makes rays and bubbles, shrinks, and leaves its crystal. */
void little_swarm_melt(Actor *self) {
    Actor *new, *item;
    ActorInfo *info;
    if (self->dy) {
        if (self->dy > 0) {
            self->dy -= 0x51;
        } else {
            self->dy += 0x51;
        }
    } else if (self->y > -0x3d000) {
        self->y -= 0x800;
    } else if (self->y < -0x43000) {
        self->y += 0x800;
    } else {
        if (my->rays_made == 0) {
            my->rays_made = 1;
            little_swarm_rays_add(self);
        }
        if (self->scale_y >= 0x800) {
            self->scale_y -= 0xf5;
            self->scale_x -= 0xa3;
        } else {
            item = actor_add(little_swarm_crystal, 0xf, 0);
            if (item) {
                info = actor_info(item);
                info->item.id = 0xe05;
                item_make(item, info->item.id);
                info->item.flags |= 0x8000;
                item->x = self->x;
                item->y = self->y - 0x4000;
                item->z = self->z;
            }
            actor_remove(self);
            return;
        }
    }
    my->smoke_count++;
    if (my->smoke_count == 0x1e) {
        if (g_little_swarm_picture == 0) {
            new = carried_add(self, bf15_carried, little_swarm_bubble);
            if (new) {
                new->y = -0x32000;
                g_little_swarm_picture = new->own6c;
                my->smoke_count = (random_next() & 3) + 0x1a;
            }
        } else {
            new = actor_add(little_swarm_bubble, 0x49, 0);
            if (new) {
                my->smoke_count = random_next() & 3;
                new->x = self->x + little_swarm_around_x[my->smoke_count];
                new->y = -0x32000;
                new->z = self->z + little_swarm_around_z[my->smoke_count];
                new->own6c = g_little_swarm_picture;
                my->smoke_count = (random_next() & 6) + 0x14;
                switch (random_next() & 3) {
                case 0:
                    new->scale_y = new->scale_x = 0x1000;
                    break;
                case 1:
                    new->scale_y = new->scale_x = 0xccc;
                    break;
                case 2:
                    new->scale_y = new->scale_x = 0x333;
                    break;
                case 3:
                    new->scale_y = new->scale_x = 0x999;
                    break;
                }
            }
        }
    }
    if (self->turn.z > 0) {
        self->turn.z -= 3;
    }
    if (self->turn.z < 0) {
        self->turn.z += 3;
    }
}

void little_swarm_rays_add(Actor *self) {
    BigEffect *made[20];
    my->n = 0;
    while (my->n < 20) {
        made[my->n] = big_effect_add((Actor *)&self, little_swarm_ray);
        if (made[my->n]) {
            made[my->n]->x = self->x;
            made[my->n]->y = self->y - 0x1a000;
            made[my->n]->z = self->z;
        }
        my->n++;
    }
}

#define FLY_OFF(speed, steps) \
    self->flags &= ~2; \
    if (self->x > my->goal_x) { \
        self->dx -= 0x800; \
    } else { \
        self->dx += 0x800; \
    } \
    if (self->y > my->goal_y) { \
        self->dy -= 0x800; \
    } else { \
        self->dy += 0x800; \
    } \
    self->x += self->dx; \
    self->y += self->dy; \
    self->z -= speed; \
    my->steps_flown++; \
    if (my->steps_flown > steps) { \
        self->update = (void *)little_swarm_burst; \
        self->wait = 0; \
        self->step = 0; \
        ((s32 *)self)[24] = my->kept_wide; \
        my->goal_x = my->kept_high; \
        return; \
    }
#define FLY_AFTER(who, stage, pause, speed, steps) \
    if (my->which == who && g_worker_4_core_stage >= stage) { \
        if (my->after > pause) { \
            FLY_OFF(speed, steps) \
        } else { \
            my->after++; \
        } \
    }
/* As the core breaks, one after the other flies off towards the back; which = its number. */
void little_swarm_fly_off(Actor *self) {
    self->flags |= 2;
    if (my->pause == 0) {
        if (my->count == 0) {
            self->y = -(random_range(20, 60) << 12);
            my->goal_x = self->x - (random_range(8, 12) << 12);
            my->goal_y = self->y + 0x6000;
            my->count = 1;
        }
        if (my->which == 0 && g_worker_4_core_stage >= 2) {
            FLY_OFF(0x14000, 50)
        }
        FLY_AFTER(1, 2, 10, 0x14000, 50)
        FLY_AFTER(2, 2, 12, 0x14000, 50)
        FLY_AFTER(3, 3, 2, 0x1e000, 30)
        FLY_AFTER(4, 3, 16, 0x1e000, 20)
        FLY_AFTER(5, 3, 20, 0x1e000, 20)
        FLY_AFTER(6, 3, 24, 0x1e000, 20)
    } else {
        my->pause--;
    }
}

/* The end of one: shrinks after a table, and bursts into feathers. */
void little_swarm_burst(Actor *self) {
    ClutFade fade;
    BigEffect *new;
    s32 y, id;
    u16 n;
    n = self->step;
    if ((little_swarm_places[n + 2] | (little_swarm_places[n] | little_swarm_places[n + 1])) == 0) {
        self->step += 3;
        n = self->step;
        id = actor_info(self)->id & 0x3ff;
        fade.first = ((((id - 0x77) / 18)) * 8) + 0x15;
        fade.count = 8;
        *(s32 *)&fade.to = (0x1810c8);
        fade.speed = 0x401;
        clut_fade_start(&fade);
        y = self->y;
        self->y = -0x1000;
        self->dy = 0x8000;
        if ((contact_standing(self) != 0) && (actor_kind(self) < 0x32)) {
            hit_effect_add(self);
        }
        self->y = y;
    }
    if ((little_swarm_places[n] | little_swarm_places[n + 1]) == 0) {
        actor_remove_partner(self);
        for (n = 0; n < 6; n++) {
            new = big_effect_add(self, feather);
            if (new) {
                new->x = self->x;
                new->y = self->y;
                new->z = self->z;
                new->count = (s32)n;
            }
        }
        actor_remove(self);
        return;
    }
    self->scale_x = fixed_mul(my->wide_from, little_swarm_places[n]);
    self->scale_y = fixed_mul(my->goal_x, little_swarm_places[n + 1]);
    self->y -= little_swarm_places[n + 2];
    self->step += 3;
    sprite_draw(self);
}

void little_swarm_ray(LittleSwarmRay *self) {
    s32 x = self->at.x;
    s32 z = self->at.z;
    self->at.x += fixed_mul_cos_sin(-0x6000, 0, g_shake_angle);
    self->at.z += fixed_mul_cos_cos(-0x6000, 0, g_shake_angle);
    if (!(self->state & STARTED)) {
        self->size.x = 0x199;
        self->size.y = 0x666;
        self->turn.x = random_next() & 0xff0;
        self->turn.y = random_next() & 0xff0;
        self->turn.z = random_next() & 0xff0;
        self->unused_5c = 2;
        self->state |= STARTED;
    }
    self->frames++;
    if (self->frames < 0x28) {
        if (self->size.y < 0x4000) {
            self->size.y += 0x333;
        }
        self->turn.x += 0x40;
        self->turn.y += 0x60;
        if (self->at.y < -0x41fff) {
            self->at.y += 0x800;
        }
    } else if (self->frames < 0x50) {
        if (self->size.y >= 0xe67) {
            self->size.y -= 0x333;
        }
        if (self->size.x < 0x1000) {
            self->size.x += 0xcc;
        }
        self->turn.x = 0;
        self->turn.y = 0;
    } else {
        if (self->size.y > 0) {
            self->size.y -= 0xcc;
        } else {
            big_effect_clear(self);
            return;
        }
        if (self->size.x > 0) {
            self->size.x -= 0xcc;
        } else {
            big_effect_clear(self);
            return;
        }
    }
    self->turn.z += 0x50;
    thing_draw(self, 0, &smoke_model, &self->turn, &self->at, &self->size, (little_swarm_pictures[self->unused_5c] + 0x10), 0, (s32)(little_swarm_colors + (self->colors * 4)), 7);
    self->at.x = x;
    self->at.z = z;
}

