#include "saturn.h"
/* The Tower, number 16: what it does until the player is near. As long as it shakes, one hears it rumble; the PlayStation version has left that out
 * (../../src/enemy/tower.c, tower_choose). */

typedef struct Tower {
    ACTOR_HEAD(Tower)
    u8 dust_wait, rumble_wait;  /* 0x60 */
} Tower;

extern u16 room_inside(void *actor);
extern void *effect_add(void *owner, void *update);
extern void tower_dust();

/* The player comes near: attack. Until then it shakes, and dust comes down. */
void tower_choose(Tower *self) {
    if (!(self->flags & HELD) && actor_sees_near(self, g_actors, 0x820000, 0)) {
        actor_next_state(self);
        self->rumble_wait = 0;
        return;
    }
    if (self->rumble_wait == 0) {
        self->rumble_wait = 15;
        sound_play(0xaa7c, 0, self);
    } else {
        self->rumble_wait--;
    }
    if (room_inside(self) == 0xffff) {
        if (--self->dust_wait == 0) {
            self->dust_wait = (random_bits() & 7) + 4;
            effect_add(self, tower_dust);
        }
    }
    if (self->y) {
        self->y = 0;
    } else if ((random_bits() & 3) == 0) {
        self->y = random_next() & 0x1c000;
    }
}
