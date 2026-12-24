#include "creature.h"

/* The same as item_follow in bf06.c, but coming nearer. */

extern void belt_item_let_go_b(Actor *self);
extern __declspec(data) u8 g_say_belt_takes;
extern __declspec(data) u8 g_say_belt_no;
extern __declspec(data) u8 g_say_belt_refuses;
extern __declspec(data) u16 g_region;
extern s32 item_name(Item *item);
extern void item_show_turned(Actor *item);
extern u16 keeper_take(Actor *actor);
void item_follow_fast(Actor *self);

void item_follow_fast(Actor *self) {
    Actor *to = (Actor *)self->scale_z;
    s32 x, z;
    if (actor_distance(to, self) > 0xa000) {
        if ((self->x > to->x + 0x3000) || (self->x < to->x - 0x3000)) {
            if (to->x < self->x) {
                self->x -= 0x3000;
            } else {
                self->x += 0x3000;
            }
        }
        if ((self->z > to->z + 0x3000) || (self->z < to->z - 0x3000)) {
            if (to->z < self->z) {
                self->z -= 0x3000;
            } else {
                self->z += 0x3000;
            }
        }
    }
    if ((self->y > to->y + 0x5000) || (self->y < to->y - 0x5000)) {
        if (to->y < self->y) {
            self->y -= 0x3000;
        } else {
            self->y += 0x3000;
        }
    }
    if (self->scale_y) {
        self->scale_y -= 0x100;
        if (self->scale_y == 0) {
            self->y = to->y;
            if (g_region == 0) {
                message_show(&g_say_belt_no, 0, 0);
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)belt_item_let_go_b;
            } else if (((u8 *)to)[0x24]) {
                message_show(&g_say_belt_no, 0, 0);
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)belt_item_let_go_b;
            } else if (keeper_take(self)) {
                message_show((void *)(&g_say_belt_takes), 0, item_name(&actor_info(self)->item));
                sound_play(0xaaa6, 0x200, (s32)self);
                actor_remove(self);
                ((u8 *)to)[0x24]++;
            } else {
                message_show(&g_say_belt_refuses, 0, 0);
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)belt_item_let_go_b;
            }
            return;
        }
    }
    self->turn.z += 0x200;
    x = self->scale_x;
    z = self->scale_z;
    self->scale_x = self->scale_y;
    self->scale_z = self->scale_y;
    item_show_turned(self);
    self->scale_x = x;
    self->scale_z = z;
}

