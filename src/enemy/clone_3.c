#include "creature.h"
extern __declspec(data) u8 g_clone_1_dead;

/* Number 72, in the laboratory: a copy of the player, and the one that comes when all five are dead and gives him his own crystal. */

CREATURE(Character72, u8 wait_58; u8 wait_59; u16 pad5a; u8 count;)
#define my ((Character72 *)self)

extern __declspec(data) Model clone_1_body;
extern __declspec(data) s32 *clone_3_1_scripts[];
extern __declspec(data) s32 *clone_3_2_scripts[];
extern __declspec(data) u16 g_clone_3_talks_missed;
extern __declspec(data) u8 g_clone_1_dead_which;
extern __declspec(data) u8 g_clone_1_crystal;
extern void death_start(Actor *actor);
Actor *clone_3_1_make(void);
void clone_3_1(Actor *self);
void clone_3_2(Actor *self);
s32 clone_3_2_make(Actor *self);

Actor *clone_3_1_make(void) {
    Actor *self;
    if (g_clone_1_crystal) {
        return 0;
    }
    self = actor_add(clone_3_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x48);
    actor_reset_info(self);
    g_clone_3_talks_missed = 0;
    self->done[0] = 4;
    self->done[1] = 0xa;
    self->model = &clone_1_body;
    return self;
}

void clone_3_1(Actor *self) {
    actor_run_script(self, clone_3_1_scripts);
}

void clone_3_2(Actor *self) {

    if (my->wait_58) {
        my->wait_58--;
        my->wait_59 = 4;
        if (my->wait_58 == 0) {
            sound_play(0xaa20, 0, 0);
        }
    } else {
        if (my->wait_59) {
            my->wait_59--;
            self->scale_x += 0x400;
            self->scale_y -= 0x400;
        }
        actor_run_script(self, clone_3_2_scripts);
    }
}

s32 clone_3_2_make(Actor *self) {
    Actor *made;
    if (g_clone_1_dead_which & my->wait_59) {
        my->count++;
        if (my->count >= 0x15) {
            g_clone_1_dead++;
            g_clone_1_dead_which |= my->wait_58;
            if (g_clone_1_dead == 5) {
                made = actor_add(clone_3_2, 1, 0);
                if (made) {
                    actor_find_files(made, 0x48);
                    actor_reset_info(made);
                    made->x = -0xdc0000;
                    made->z = 0xe40000;
                    made->scale_x = 0;
                    made->scale_y = 0x2000;
                    made->done[0] = 0x28;
                    made->flags |= 0x1000;
                }
            }
            self->flags |= 0x1000;
            death_start(self);
        }
    }
    return 1;
}

