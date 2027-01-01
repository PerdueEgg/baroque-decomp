#include "tables.h"
#include "story.h"
#include "globals.h"
#include "item.h"

/* Bones: the items of kind 0x0c. Thrown, they fly after the nearest enemy. */

extern __declspec(data) Actor g_actors[];
extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_story_flags;
extern __declspec(data) ItemShape g_item_shapes[13];    /* 0x800f6570 */
extern __declspec(data) u16 g_item_falls[13];
extern __declspec(data) ItemAction g_item_hits[13];
extern __declspec(data) u8 g_eliza_state, g_alice_state;
extern __declspec(data) u16 g_say_lowest_floor[], g_say_on_the_surface[];
extern __declspec(data) u8 g_little_crystal_taken;
extern void sound_play(s32 id, s32 a1, s32 a2);
extern void actor_set_speed(s32 speed, s32 up, s32 angle, Actor *actor);
extern s32 actor_hit(Actor *from, Actor *to, s32 reach, s16 angle, s32 speed);
extern void light_cross(Actor *item);
extern void item_show(Actor *item);
extern Actor *nearest_target(Actor *actor, s32 reach, u16 view, s32 a3);
extern Actor *contact_any(Actor *actor, Actor *first, s32 how);
extern s32 direction_to(Actor *from, Actor *to);
void bone_fly(Actor *self);

/* Gives an item its size, for walking into it. */
void item_set_shape(Actor *item) {
    item->model = (Model *)&g_item_shapes[(u16)(((actor_info(item)->item.id & 0xff00) >> 8) - 1)];
    item->flags |= 0x1000;
}

void bone_home_begin(Actor *self) {
    self->update = (void *)bone_fly;
    self->push = 0x10000 - ((u32)g_item_falls[11] << 8);
    actor_set_speed(self->push, 0, (s16)self->angle, self);
    self->wait = 0;
    self->pushed_way = 0;
    sound_play(0xaa21, 0, 0);
}

/* It hits somebody who carries things: that one has it now. */
void bone_hit(Actor *self, Actor *hit) {
    u16 n;
    Item *from, *to;
    if (actor_kind(hit) >= 50) {
        from = &actor_info(self)->item;
        to = &actor_info(hit)->item;
        for (n = 0; n < sizeof(Item); n++) {
            ((u8 *)to)[n] = ((u8 *)from)[n];
        }
        hit->flags |= 0x400;
        actor_hit(self, hit, 0, -0x3000, 0);
        actor_remove(self);
    }
}

/* What one does when it is used up; 0xc17 tells where to go next. */
void bone_tell(Actor *self, ActorInfo *info) {
    if (info->item.id == 0xc04) {
        g_item_hits[11](self, self);
        return;
    } else if (info->item.id == 0xc13) {
        light_cross(self);
        g_item_hits[11](self, self);
        return;
    } else if (info->item.id == 0xc17) {
        sound_play(0xaa0e, 0, 0);
        switch (g_region & 0xff00) {
        case 0:
            message_show(g_say_on_the_surface, 0, 0);
            break;
        case 0x100:
            if (g_progress.tries == 0) {
                message_show(g_say_lowest_floor, 5, 0);
            } else if (!(g_eliza_state & 0x80)) {
                message_show(g_say_lowest_floor, 17, 0);
            } else if (!(g_little_crystal_taken & 1)) {
                message_show(g_say_lowest_floor, 22, 0);
            } else if (!(g_alice_state & 2)) {
                message_show(g_say_lowest_floor, 24, 0);
            } else {
                message_show(g_say_lowest_floor, 32, 0);
            }
            break;
        case 0x200:
            if (g_story_flags & STORY_END_4) {
                message_show(g_say_lowest_floor, 100, 0);
            } else {
                message_show(g_say_lowest_floor, 7, 0);
            }
            break;
        }
    }
    sound_play(0x109, 0x200, (s32)self);
    light_cross(self);
    actor_remove(self);
}

/* Flies straight on at first, then turns towards the nearest enemy, a little faster every time. */
void bone_fly(Actor *self) {
    Actor *target;
    Actor *hit;
    s32 flags;
    s32 way;
    s32 to;
    self->wait++;
    if (self->wait >= 4) {
        flags = g_player.flags;
        g_player.flags |= 0x1000;
        target = nearest_target(self, 0x180000, 0x8000, 0);
        g_player.flags = flags;
        if (target && target->model && actor_kind(target) < 50) {
            way = direction_to(self, target);
            way *= 16;
            to = way;
            way = (way - self->angle) & 0xff0;
            if (way) {
                if (way > 0x800) {
                    self->pushed_way -= 24;
                    if (self->pushed_way < -0x100) {
                        self->pushed_way = -0x100;
                    }
                    self->angle += self->pushed_way;
                    if (((self->angle - to) & 0xff0) > 0x800) {
                        self->angle = to;
                    }
                } else {
                    self->pushed_way += 24;
                    if (self->pushed_way > 0x100) {
                        self->pushed_way = 0x100;
                    }
                    self->angle += self->pushed_way;
                    if (((self->angle - to) & 0xff0) < 0x800) {
                        self->angle = to;
                    }
                }
                self->angle &= 0xff0;
                actor_set_speed(self->push, 0, self->angle, self);
            }
            if (actor_distance(self, target) < 0x100000) {
                if (self->y < target->y) {
                    self->dy += 0x1800;
                    if (self->dy > 0x8000) {
                        self->dy = 0x8000;
                    }
                } else {
                    self->dy -= 0x1800;
                    if (self->dy < -0x8000) {
                        self->dy = -0x8000;
                    }
                }
            }
        }
    }
    actor_move(self);
    item_show(self);
    hit = contact_any(self, &g_actors[1], 1);
    if (hit == (Actor *)1 || self->wait > 60) {
        g_item_hits[11](self, self);
    } else if (hit) {
        bone_hit(self, hit);
        if (self->update) {
            g_item_hits[11](self, hit);
        }
    }
}
