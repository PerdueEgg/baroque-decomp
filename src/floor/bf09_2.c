#include "creature.h"
#include "palette.h"

/* Only in BF09_2: how the floor begins, and copies of creature functions. */

extern __declspec(data) u8 bf09_2_things[];
extern __declspec(data) u8 bf09_2_colors_to[];
extern __declspec(data) void *bf09_2_anim_1[];
extern __declspec(data) s32 *bf09_2_power_scripts[];
extern __declspec(data) void *bf09_2_anim_2[];
extern __declspec(data) s32 *bf09_2_reaper_scripts[];
extern __declspec(data) s32 *bf09_2_justice_scripts[];
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf09_2_start(void);
void bf09_2_power(Actor *self);
void bf09_2_power_draw(Actor *self, s32 more, s32 more_2);
void bf09_2_reaper(Actor *self);
void bf09_2_reaper_walk(Actor *self, s32 more, s32 more_2);
void bf09_2_justice(Actor *self);

void bf09_2_start(void) {
    ClutFade fade;
    room_take(2, 1);
    room_take(0, 0);
    room_take(1, 0);
    room_take(3, 0);
    room_take(4, 0);
    room_take(5, 0);
    room_take(6, 0);
    room_take(7, 0);
    rooms_add_things(bf09_2_things, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(bf09_2_colors_to);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

void bf09_2_power(Actor *self) {
    actor_run_script(self, bf09_2_power_scripts);
}

/* Put_Body */
void bf09_2_power_draw(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf09_2_anim_1, 0x4008);
}

void bf09_2_reaper(Actor *self) {
    actor_run_script(self, bf09_2_reaper_scripts);
}

/* Put_Blade */
void bf09_2_reaper_walk(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, bf09_2_anim_2, 0x4008);
}

void bf09_2_justice(Actor *self) {
    actor_run_script(self, bf09_2_justice_scripts);
}

