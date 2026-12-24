#include "creature.h"
#include "rooms.h"

/* Only in BF11: how the floor begins, and copies of creature functions. */

CREATURE(Thing, s32 pad58[3]; s32 way;)
#define my ((Thing *)self)

extern __declspec(data) MoreThings bf11_things[];
extern __declspec(data) u8 g_koriels_freed;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(MoreThings *more, u16 count);
void bf11_start(void);
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) void *bf11_anim[];
extern __declspec(data) s32 *bf11_reaper_scripts[];
extern __declspec(data) u8 bf11_animate_anim_1[];
extern __declspec(data) s32 *bf11_tower_scripts[];
extern s32 actor_animate(Actor *actor, s32 list);
void bf11_reaper(Actor *self);
void bf11_reaper_walk(Actor *self, s32 more, s32 more_2);
void bf11_tower(Actor *self);
void bf11_tower_put(Actor *self);
void bf11_collect_within_32(Actor *self);
void bf11_remove(Actor *self);

void bf11_reaper(Actor *self) {
    actor_run_script(self, bf11_reaper_scripts);
}

/* Put_Blade */
void bf11_reaper_walk(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf11_anim, 0x4008);
}

void bf11_tower(Actor *self) {
    actor_run_script(self, bf11_tower_scripts);
}

/* Tower_put */
void bf11_tower_put(Actor *self) {
    self->turn.y = self->angle ^ my->way;
    actor_animate(self, (s32)bf11_animate_anim_1);
}

void bf11_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf11_remove(Actor *self) {
    actor_remove(self);
}

/* One room is only there while Koriel 3 or 6 is the next. */
void bf11_start(void) {
    s32 take;
    scene_set_floor(0x20000);
    if (g_koriels_freed == 3 || g_koriels_freed == 6) {
        take = 1;
    } else {
        take = 0;
    }
    room_take(4, take);
    rooms_add_things(bf11_things, 6);
}
