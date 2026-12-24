#include "creature.h"

/* Temperance, number 14: the kinds that come in other places. The rest is in temperance.c. */

extern __declspec(data) Model temperance_b_body;
extern __declspec(data) s32 *temperance_b_scripts[];
Actor *temperance_b_make(void);
void temperance_b(Actor *self);
void temperance_b_hit(Actor *self, s32 more);

Actor *temperance_b_make(void) {
    Actor *self = actor_add(temperance_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x28);
    actor_reset_info(self);
    self->model = &temperance_b_body;
    return self;
}

void temperance_b(Actor *self) {
    actor_run_script(self, temperance_b_scripts);
}

/* effects: see temperance_hit. */
void temperance_b_hit(Actor *self, s32 effects) {
    Actor *target;
    if ((effects != 0) && (g_player.flags & CONFUSED)) {
        effects = 0;
    }
    target = nearest_target(self, 0x70000, 0x2000, 0);
    if (target) {
        actor_set_attack(self, g_enemy_powers[55], effects);
        actor_hit(self, target, 0x70000, -0x1000, 0);
    }
}

