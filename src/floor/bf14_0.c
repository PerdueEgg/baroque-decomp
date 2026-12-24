#include "creature.h"
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));
extern void bf14_0_world_ball_place(Actor *self);

/* Only in BF14_0: copies of a few functions of Judgement, the Sun and the World. */

CREATURE(Thing, s32 turn_x; s32 turn_y; s32 pad60[2]; s32 from;)
#define my ((Thing *)self)

extern __declspec(data) s32 *bf14_0_judgement_scripts[];
extern __declspec(data) s32 *bf14_0_sun_scripts[];
extern __declspec(data) Model bf14_0_body;
extern __declspec(data) s32 *bf14_0_world_scripts[];
extern void actor_animation_start(Actor *actor);
void bf14_0_judgement(Actor *self);
void bf14_0_sun(Actor *self);
void bf14_0_world(Actor *self);
void bf14_0_world_throw(Actor *self);
void bf14_0_world_end_begin(Actor *self, s32 more);
void bf14_0_world_ball_place(Actor *self);

void bf14_0_judgement(Actor *self) {
    actor_run_script(self, bf14_0_judgement_scripts);
}

void bf14_0_sun(Actor *self) {
    actor_run_script(self, bf14_0_sun_scripts);
}

void bf14_0_world(Actor *self) {
    actor_run_script(self, bf14_0_world_scripts);
}

void bf14_0_world_throw(Actor *self) {
    carried_leave(self, bf14_0_world_ball_place);
}

void bf14_0_world_end_begin(Actor *self, s32 unused) {
    self->dy = 0x1000;
    self->dx = 0x1000;
    self->wait = 0x14;
    my->turn_x = 0x20000;
    my->turn_y = 4;
    sound_play(0xaaa0, 0, (s32)self);
}

void bf14_0_world_ball_place(Actor *self) {
    s32 from;
    from = my->from;
    self->x = ((Actor *)from)->x;
    self->z = ((Actor *)from)->z;
    self->y = -0x32000;
    self->model = &bf14_0_body;
    actor_animation_start(self);
}

