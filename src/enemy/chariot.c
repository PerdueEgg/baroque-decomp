#include "creature.h"
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));

/* The Chariot, number 7. It shoots a shell along the corridor and is thrown back by it. (It takes two slots; the second only
 * keeps the place.) */

CREATURE(Chariot, u8 wait; u8 pad59; u16 pad5a; s32 unused_5c; union { struct { u8 heard; u8 end61; u16 end62; }; s32 heard_s32; }; s32 pad64; s32 from;)
#define my ((Chariot *)self)

extern __declspec(data) s16 g_contact_angle;
extern __declspec(data) u8 chariot_carried[];
extern __declspec(data) u8 chariot_anim[];
extern __declspec(data) Model chariot_body_1;
extern __declspec(data) Model chariot_body_2;
extern __declspec(data) s32 *chariot_scripts[];
extern __declspec(data) s32 chariot_scatter[];
extern __declspec(data) s32 chariot_scatter_y[];
extern u16 g_frame_count;
extern u16 g_turn_count;
extern s32 actor_animate_model(Actor *actor, void *list);
extern s32 actor_is_off_map(Actor *actor);
extern void burst();
extern Actor *carried_add(Actor *owner, void *part, void *update);
extern void actor_animation_start(Actor *actor);
extern void chariot_shell_burst(Actor *self, Actor *more);
extern u8 g_light_model[];
Actor *chariot_make(void);
void chariot(Actor *self);
void chariot_shoot_begin(Actor *self);
void chariot_shoot_wait(Actor *self);
void chariot_aim(Actor *self);
void chariot_shell_make(Actor *self);
void chariot_look_out(Actor *self);
void chariot_recoil_begin(Actor *self);
void chariot_recoil(Actor *self);
void chariot_shoot(Actor *self);
void chariot_shell(Actor *self);
void chariot_shell_place(Actor *self);
void chariot_burst();

EFFECT(ChariotEffect, s32 step; s32 way; s32 n; s32 pad68[4]; s32 delay;)

Actor *chariot_make(void) {
    Actor *second;
    Actor *self;
    ActorInfo *second_info;
    self = actor_add(chariot, 1, 0x8000);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 7);
    actor_reset_info(self);
    self->model = &chariot_body_1;
    second = self + 1;
    second->flags |= 0x1000;
    second_info = actor_info(second);
    second_info->hp = 0x3e7;
    second_info->defence_more = 0x3e7;
    return self;
}

void chariot(Actor *self) {
    actor_run_script(self, chariot_scripts);
}

void chariot_shoot_begin(Actor *self) {
    my->wait = 0xa;
}

void chariot_shoot_wait(Actor *self) {

    if (--my->wait == 0) {
        sound_play(0x1601, 0, (s32)self);
    }
}

void chariot_aim(Actor *self) {
    if (!(self->flags & HELD)) {
        if ((room_inside(self) & 0xffff) == 0xffff) {
            if ((actor_sees_near(self, g_actors, 0xdc000, 0) != 0) && (player_in_way_twin(self) == 0)) {
                chariot_shell_make(self);
            }
        } else if ((actor_sees_near(self, g_actors, 0x280000, 0) != 0) && (player_in_way_twin(self) == 0)) {
            chariot_shell_make(self);
        }
    }
}

void chariot_shell_make(Actor *self) {
    Actor *made;
    made = carried_add(self, chariot_carried, chariot_shell);
    if (made) {
        made->angle = self->angle;
        actor_next_state(self);
    }
}

void chariot_look_out(Actor *self) {
    s32 room;
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if ((g_frame_count & 1) != (g_turn_count & 1)) {
        room = map_room_at(self) & 0xffff;
        if (room == map_room_at(g_actors) || actor_distance(self, g_actors) < 0x140000) {
            actor_next_state(self);
        }
    }
}

void chariot_recoil_begin(Actor *self) {
    actor_set_speed(0x6000, 0, (s16)(self->angle ^ 0x800), self);
    self->step = 2;
}

void chariot_recoil(Actor *self) {
    if ((self->step != 0) && (contact_any(self, g_actors, 0) == 0)) {
        actor_move(self);
        self->step--;
    }
}

void chariot_shoot(Actor *self) {
    carried_leave(self, chariot_shell_place);
}

void chariot_shell(Actor *self) {
    Actor *other = (Actor *)my->from;
    if (self->model == 0) {
        if (other->flags & 0x1000) {
            actor_remove(self);
        }
    } else {
        if (actor_is_off_map(self)) {
            actor_remove(self);
            return;
        }
        if (actor_distance(self, g_actors) >= 0x500001) {
            actor_remove(self);
            return;
        }
        actor_set_speed(0x14000, 0, self->angle, self);
        actor_move(self);
        if ((my->heard == 0) && (actor_distance(self, g_actors) < 0x100000)) {
            my->heard++;
            sound_play(0xaa66, 0, (s32)self);
        }
        other = contact_any(self, g_actors, 1);
        if (other) {
            if (other == (Actor *)1) {
                chariot_shell_burst(self, 0);
                sound_play(0xaa66, 0x100, 0);
                sound_play(0x126, 0x200, (s32)self);
                actor_remove(self);
                return;
            }
            if (!(other->flags & 0x1000)) {
                actor_set_attack(self, g_enemy_powers[7], 1);
                actor_hit(self, other, 0, (s32)self->angle, 0xa000);
                chariot_shell_burst(self, other);
                sound_play(0xaa66, 0x100, 0);
                sound_play(0x126, 0x200, (s32)self);
                actor_remove(self);
                return;
            }
            goto block_15;
        }
block_15:
        actor_animate_model(self, chariot_anim);
    }
}

void chariot_shell_place(Actor *self) {
    Actor *from = (Actor *)my->from;
    actor_set_speed(0x14000, 0, self->angle, self);
    self->x = from->x + self->dx;
    self->z = from->z + self->dz;
    self->y += -0x2b333;
    self->model = &chariot_body_2;
    actor_animation_start(self);
    sound_play(0x1600, 0x200, (s32)self);
    my->unused_5c = 0;
    my->heard_s32 = 0;
}

/* One flash of the burst, after a delay of its own; some turn into something bigger. */
void chariot_burst(ChariotEffect *self) {
    Actor *owner;
    if (!(self->state & STARTED)) {
        if (self->delay == 0) {
            if ((owner = self->owner) == 0) {
                self->at.x += fixed_mul_cos_sin(chariot_scatter[(random_bits() & 7)], 0, (s16)self->way);
                self->at.z += fixed_mul_cos_cos(chariot_scatter[(random_bits() & 7)], 0, (s16)self->way);
                self->at.y += chariot_scatter_y[(random_bits() & 7)];
            } else if (owner->update) {
                self->at.x = owner->x + fixed_mul_cos_sin(0x19000, 0, owner->angle);
                self->at.z = owner->z + fixed_mul_cos_cos(0x19000, 0, owner->angle);
                self->at.x += fixed_mul_cos_sin(chariot_scatter[(random_bits() & 7)], 0, (s16)self->way);
                self->at.z += fixed_mul_cos_cos(chariot_scatter[(random_bits() & 7)], 0, (s16)self->way);
                if (owner == g_actors) {
                    self->at.y = -0x2c000;
                } else {
                    self->at.y = owner->y + actor_middle(owner);
                }
            } else {
                big_effect_clear(self);
                return;
            }
            if ((self->n == 1) && !(random_bits() & 3)) {
                self->update = (void (*)(BigEffect *)) burst;
                self->way = random_bits() & 1;
                return;
            }
        } else {
            self->delay--;
            return;
        }
        self->size.x = self->size.y = self->size.z = 0x2000;
        self->step = 0;
        self->way = 2;
        self->n = 0;
        self->state |= STARTED | MAY_END;
    }
    self->at.y -= 0x1000;
    thing_draw(self, 0, g_light_model, &self->turn, &self->at, &self->size, (self->step + 0x17), 2, 0, 0);
    if (self->step != 8) {
        self->step++;
        return;
    }
    big_effect_clear(self);
}

/* hit = whom it has hit, or 0 for a wall. */
void chariot_shell_burst(Actor *self, Actor *hit) {
    BigEffect *effect;
    s32 delay;
    s32 way;
    s32 turn = g_contact_angle;
    u16 n;
    if (turn < 0) {
        way = ((self->angle << 4) - turn) & 0xff0;
    } else {
        way = ((self->angle << 4) + turn) & 0xff0;
    }
    n = 0;
    delay = 0;
    while (n < 5) {
        if (hit) {
            effect = big_effect_add(hit, chariot_burst);
        } else {
            effect = big_effect_add(self, chariot_burst);
        }
        if (effect) {
            if (hit == 0) {
                effect->owner = 0;
                effect->x = self->x;
                effect->z = self->z;
                effect->y = self->y;
            } else {
                (*(s32 *)((u8 *)effect + 0x60)) = (s32)((self->angle - 0x400) & 0xff0);
            }
            (*(s32 *)((u8 *)effect + 0x60)) = way;
            (*(u32 *)((u8 *)effect + 0x64)) = n;
            (*(s32 *)((u8 *)effect + 0x78)) = delay;
        }
        n++;
        delay += 2;
    }
}

