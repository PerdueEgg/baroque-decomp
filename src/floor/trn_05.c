#include "creature.h"
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));
extern void trn_05_world_ball_place(Actor *self);

/* Only in TRN_05: its own copies of a few functions of the World. */

CREATURE(Thing, s32 turn_x; s32 turn_y; s32 pad60[2]; s32 from;)
#define my ((Thing *)self)

extern __declspec(data) Model trn_05_body;
extern __declspec(data) s32 *trn_05_world_scripts[];
extern void actor_animation_start(Actor *actor);
void trn_05_world(Actor *self);
void trn_05_world_throw(Actor *self);
void trn_05_world_end_begin(Actor *self, s32 more);
void trn_05_world_ball_place(Actor *self);

void trn_05_world(Actor *self) {
    actor_run_script(self, trn_05_world_scripts);
}

void trn_05_world_throw(Actor *self) {
    carried_leave(self, trn_05_world_ball_place);
}

void trn_05_world_end_begin(Actor *self, s32 unused) {
    self->dy = 0x1000;
    self->dx = 0x1000;
    self->wait = 0x14;
    my->turn_x = 0x20000;
    my->turn_y = 4;
    sound_play(0xaaa0, 0, (s32)self);
}

void trn_05_world_ball_place(Actor *self) {
    s32 from;
    from = my->from;
    self->x = ((Actor *)from)->x;
    self->z = ((Actor *)from)->z;
    self->y = -0x32000;
    self->model = &trn_05_body;
    actor_animation_start(self);
}

