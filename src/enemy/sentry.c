#include "creature.h"

/* Number 59: 警備天使, a Sentry Angel. The first steps aside, away from the player. */

CREATURE(Guard, u8 wait; u8 to_the_left; u16 pad5a; u8 placed;)
#define my ((Guard *)self)

extern __declspec(data) Model sentry_body_1;
extern __declspec(data) VECTOR g_other_place;
extern __declspec(data) u8 g_sentry_state;
Actor *sentry_1_make(void);
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) s32 *sentry_1_scripts[];
extern __declspec(data) Model sentry_body_2;
extern __declspec(data) s32 *sentry_2_scripts[];
extern void character_greet(Actor *actor);
void sentry_1(Actor *self);
Actor *sentry_2_make(void);
void sentry_2_collect(Actor *self);
void sentry_2(Actor *self);
void sentry_2_remove(Actor *self);

void sentry_1(Actor *self) {

    character_greet(self);
    actor_run_script(self, sentry_1_scripts);
    if (my->placed & 1) {
        self->x += -0x40000;
        my->placed = 0;
    }
    if (!(g_sentry_state & 0x80) && (g_sentry_state & 2)) {
        if (!(g_sentry_state & 4)) {
            my->wait = 5;
            if (g_player.x > self->x) {
                my->to_the_left = 1;
            }
            g_sentry_state |= 4;
        }
        if (my->to_the_left) {
            self->x += -0x10000;
        } else {
            self->x += 0x10000;
        }
        my->wait--;
        if (my->wait == 0) {
            g_sentry_state |= 0x80;
        }
    }
}

Actor *sentry_2_make(void) {
    Actor *self;
    g_sentry_state |= 1;
    self = actor_add(sentry_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 59);
    actor_reset_info(self);
    self->model = &sentry_body_2;
    return self;
}

void sentry_2_collect(Actor *self) {
    item_collect(self, 0x20);
}

void sentry_2(Actor *self) {
    character_greet(self);
    actor_run_script(self, sentry_2_scripts);
    if (my->placed == 0) {
        self->x += -0x40000;
        my->placed = 1;
    }
}

void sentry_2_remove(Actor *self) {
    actor_remove(self);
}

Actor *sentry_1_make(void) {
    Actor *self = actor_add(sentry_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 59);
    actor_reset_info(self);
    *(u16 *)&g_other_place = 0;
    self->model = &sentry_body_1;
    if (g_sentry_state & 0x80) {
        ((u8 *)self)[0x5c] |= 1;
    }
    return self;
}
