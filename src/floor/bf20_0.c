#include "creature.h"
extern void carried_leave(Actor *actor, void (*leave)(Actor *carried));
extern void chariot_shell_place(Actor *self);
#include "palette.h"

/* Only in BF20_0: how the floor begins, and copies of creature functions. */

extern __declspec(data) u8 bf20_0_things[];
extern __declspec(data) u8 bf20_0_colors_to[];
extern __declspec(data) s32 *bf20_0_hierophant_scripts[];
extern __declspec(data) s32 *bf20_0_temperance_scripts[];
extern __declspec(data) s32 *bf20_0_chariot_scripts[];
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf20_0_start(void);
void bf20_0_hierophant(Actor *self);
void bf20_0_temperance(Actor *self);
void bf20_0_chariot(Actor *self);
void bf20_0_chariot_shoot(Actor *self);

void bf20_0_start(void) {
    ClutFade fade;
    room_take(6, 1);
    room_take(0, 0);
    room_take(1, 0);
    room_take(2, 0);
    room_take(3, 0);
    room_take(4, 0);
    room_take(5, 0);
    room_take(7, 0);
    rooms_add_things(bf20_0_things, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(bf20_0_colors_to);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

void bf20_0_hierophant(Actor *self) {
    actor_run_script(self, bf20_0_hierophant_scripts);
}

void bf20_0_temperance(Actor *self) {
    actor_run_script(self, bf20_0_temperance_scripts);
}

void bf20_0_chariot(Actor *self) {
    actor_run_script(self, bf20_0_chariot_scripts);
}

void bf20_0_chariot_shoot(Actor *self) {
    carried_leave(self, chariot_shell_place);
}

