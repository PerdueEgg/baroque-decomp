#include "creature.h"
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));
extern void chariot_shell_place(Actor *self);
#include "palette.h"

/* Only in BF20: how the floor begins, and copies of creature functions. */

extern __declspec(data) u8 bf20_things[];
extern __declspec(data) u8 bf20_colors_to[];
extern __declspec(data) s32 *bf20_empress_scripts[];
extern __declspec(data) s32 *bf20_temperance_scripts[];
extern __declspec(data) s32 *bf20_chariot_scripts[];
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf20_start(void);
void bf20_empress(Actor *self);
void bf20_empress_strike_end(Actor *self, u16 more);
void bf20_temperance(Actor *self);
void bf20_chariot(Actor *self);
void bf20_chariot_shoot(Actor *self);

void bf20_start(void) {
    ClutFade fade;
    room_take(7, 0);
    rooms_add_things(bf20_things, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(bf20_colors_to);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

void bf20_empress(Actor *self) {
    actor_run_script(self, bf20_empress_scripts);
}

void bf20_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void bf20_temperance(Actor *self) {
    actor_run_script(self, bf20_temperance_scripts);
}

void bf20_chariot(Actor *self) {
    actor_run_script(self, bf20_chariot_scripts);
}

void bf20_chariot_shoot(Actor *self) {
    carried_leave(self, chariot_shell_place);
}

