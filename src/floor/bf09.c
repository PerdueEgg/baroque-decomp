#include "creature.h"
#include "rooms.h"

/* Only in BF09: how the floor begins, and copies of creature functions. */

extern __declspec(data) MoreThings bf09_things[];
extern __declspec(data) u8 g_koriels_freed;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(MoreThings *more, u16 count);
void bf09_start(void);
extern __declspec(data) void *bf09_anim[];
extern __declspec(data) s32 *bf09_power_scripts[];
extern __declspec(data) s32 *bf09_devil_scripts[];
void bf09_power(Actor *self);
void bf09_power_draw(Actor *self, s32 more, s32 more_2);
void bf09_devil(Actor *self);
void bf09_remove(Actor *self);

void bf09_power(Actor *self) {
    actor_run_script(self, bf09_power_scripts);
}

/* Put_Body */
void bf09_power_draw(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf09_anim, 0x4008);
}

void bf09_devil(Actor *self) {
    actor_run_script(self, bf09_devil_scripts);
}

void bf09_remove(Actor *self) {
    actor_remove(self);
}

/* One room is only there while Koriel 2 or 4 is the next. */
void bf09_start(void) {
    s32 take;
    if (g_koriels_freed == 2 || g_koriels_freed == 4) {
        take = 1;
    } else {
        take = 0;
    }
    room_take(0, take);
    rooms_add_things(bf09_things, 5);
}
