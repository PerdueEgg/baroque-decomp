#include "creature.h"
extern __declspec(data) u8 g_clone_1_dead;
#include "model.h"

/* Only in LAB, the laboratory: its door, and the copies of the player, who ask to be cleansed. The first one leaves a
 * crystal. */

CREATURE(Thing, u8 which; u8 pad59; u16 pad5a; u8 wait; u8 pad5d; u16 pad5e; s32 crystal; u16 crystal_serial; u8 has_crystal;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x20]; u8 door_wait; };
    struct { u8 padc00[0x5c]; s8 wait_s8; };
} Own;
#define own ((Own *)self)

extern __declspec(data) u8 g_researcher_state;
extern __declspec(data) u8 g_researcher_state_before;
s32 lab_door_right(Actor *self);
extern void square_draw_parts(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors);
s32 lab_door_left(Actor *self);
extern __declspec(data) u8 lab_things[];
extern __declspec(data) u8 clone_1_c_anim_1[];
extern __declspec(data) s32 D32_800c6ab0;
extern __declspec(data) u8 g_clone_1_told_04;
extern __declspec(data) u8 g_clone_1_dead_which;
extern __declspec(data) u8 g_clone_1_crystal;
extern __declspec(data) u8 g_clone_1_gives;
extern __declspec(data) s32 g_work_actor;
extern s32 actor_animate(Actor *actor, s32 list);
extern void death_start(Actor *actor);
extern void clone_1_scene(void);
extern __declspec(data) void (*g_task)(void);
extern u8 item_fly[];
extern void item_lie();
extern void item_make(void *item, u16 id);
extern void item_show(Actor *actor);
extern void rooms_add_things(void *more, u16 count);
void lab_start(s32 self, u16 more);
void lab_throw_out(Actor *self);
s32 lab_wait(Actor *self);
void lab_clone_1_gives(void);
s32 lab_thing_dies(Actor *self);
void lab_gift_begin(Actor *self);
s32 lab_give_back(Actor *self);
void lab_crystal_grow(Actor *self);
void lab_give_crystal(Actor *self);
s32 lab_clone_1_has_said_nothing(void);
s32 lab_view_begin(Actor *self);
void lab_animate(Actor *self);

void lab_start(s32 self, u16 unused) {
    rooms_add_things(lab_things, 1);
}

/* Slides shut behind the player when he has been noticed; next time it is just shut. */
s32 lab_door_left(Actor *self) {
    Vec3 at;
    s32 what;
    if (!(g_researcher_state_before & 1) && (g_researcher_state & 1)) {
        if (self->dy) {
            if (own->door_wait == 0) {
                self->dy -= 0x4000;
            } else {
                own->door_wait--;
            }
        }
    } else {
        self->dy = 0x30000;
        own->door_wait = 1;
    }
    if (g_researcher_state_before & 1) {
        at.x = self->x;
    } else {
        at.x = self->x + self->dy;
    }
    at.y = 0;
    at.z = self->z;
    what = *(s32 *)&self->pushed_way;
    square_draw_parts((void *)&g_floor->models_b[what & 0xff], &self->turn, &at, what & 0xc000, 0);
}

s32 lab_door_right(Actor *self) {
    Vec3 at;
    s32 what;
    if (!(g_researcher_state_before & 1) && (g_researcher_state & 1)) {
        if (self->dy) {
            if (own->door_wait == 0) {
                self->dy += 0x4000;
            } else {
                own->door_wait--;
            }
        }
    } else {
        self->dy = -0x30000;
        own->door_wait = 1;
    }
    if (g_researcher_state_before & 1) {
        at.x = self->x;
    } else {
        at.x = self->x + self->dy;
    }
    at.y = 0;
    at.z = self->z;
    what = *(s32 *)&self->pushed_way;
    square_draw_parts((void *)&g_floor->models_b[what & 0xff], &self->turn, &at, what & 0xc000, 0);
}

void lab_throw_out(Actor *self) {
    if (actor_distance(self, g_actors) < 0x8c000) {
        sound_play(0x12e, 0, 0);
        actor_hit(self, g_actors, 0, (s32)(s16)((direction_to(self, g_actors) << 4) | 0xc000), 0x14000);
    }
    g_researcher_state |= 1;
    my->wait = 0xa;
}

s32 lab_wait(Actor *self) {
    if (!(g_researcher_state & 1)) {
        return 1;
    }
    if (my->wait) {
        my->wait--;
        return 1;
    }
    return 0;
}

void lab_clone_1_gives(void) {
    g_clone_1_gives = 1;
}

s32 lab_thing_dies(Actor *self) {
    if (g_clone_1_dead) {
        return 1;
    }
    g_clone_1_dead++;
    g_clone_1_dead_which |= my->which;
    self->flags |= 0x1000;
    death_start(self);
    return 1;
}

void lab_gift_begin(Actor *self) {
    self->dx = 0x199;
    self->dz = 0;
    item_lie(LEFT_OUT(self));
    self->update = (void *)item_fly;
}

s32 lab_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    u16 n;
    ActorInfo *info;
    info_own = actor_info(self);
    made = actor_add(lab_gift_begin, 0xf, 0);
    if (made) {
        item_make(made, info_own->item.id);
        self->flags |= 0x220;
        actor_set_speed(0x3c000, 0, (s16)((direction_to(self, g_actors) & 0xffff) * 0x10), made);
        made->x = self->x + made->dx;
        made->y = self->y;
        made->z = self->z + made->dz;
        info = actor_info(made);
        for (n = 0; n < 44; n++) {
            ((u8 *)&info->item)[n] = ((u8 *)&info_own->item)[n];
        }
    }
    return 1;
}

/* Grows, and floats between him and the player. */
void lab_crystal_grow(Actor *self) {
    s32 from;
    s32 dy;
    u16 step;
    if ((step = self->step) == 0) {
        my->wait--;
        if (my->wait == 0) {
            sound_play(0xaa0e, 0, 0);
            self->step++;
        }
    } else {
        if (step == 1) {
            self->scale_x += 0x100;
            self->scale_y += 0x100;
            self->scale_z += 0x100;
            if (self->scale_x == 0x1000) {
                self->step++;
            }
        }
        if (self->y >= -0x27fff) {
            self->dy -= 0x199;
        } else {
            self->dy += 0x199;
        }
        self->y += self->dy;
        from = my->crystal;
        dy = self->dy;
        actor_set_speed(0x1000, 0, (s16)((direction_to((Actor *)from, g_actors) & 0xffff) * 0x10), self);
        self->x = ((Actor *)from)->x + self->dx;
        self->z = ((Actor *)from)->z + self->dz;
        self->dy = dy;
        item_show(self);
    }
}

void lab_give_crystal(Actor *self) {
    Actor *made;
    g_clone_1_crystal |= 1;
    g_clone_1_gives++;
    made = actor_add(lab_crystal_grow, 0xf, 0);
    if (made) {
        item_make(made, 3586);
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        item_lie(made);
        made->update = (void *)lab_crystal_grow;
        made->dy = 0xccc;
        made->scale_x = 0;
        made->scale_y = 0;
        made->scale_z = 0;
        made->step = 0;
        ((Own *)made)->wait_s8 = 5;
        made->own60 = (s32)self;
        my->crystal = (s32)made;
        my->crystal_serial = (u16)made->serial;
        my->has_crystal = 1;
    }
}

s32 lab_clone_1_has_said_nothing(void) {
    if ((g_clone_1_told_04 & 2) || (g_clone_1_told_04 & 4) || (g_clone_1_told_04 & 8) || (g_clone_1_told_04 & 0x10) || (g_clone_1_told_04 & 0x20)) {
        return 0;
    }
    return 1;
}

/* When the crystal has been taken the scene begins (clone_1_scene). */
s32 lab_view_begin(Actor *self) {
    if ((my->has_crystal != 0) && (((Actor *)my->crystal)->serial != my->crystal_serial) && (g_task == 0)) {
        g_task = clone_1_scene;
        D32_800c6ab0 = 0;
        g_work_actor = (s32)self;
    }
    return 1;
}

void lab_animate(Actor *self) {
    actor_animate(self, (s32)clone_1_c_anim_1);
}

