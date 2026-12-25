#include "creature.h"

/* Only in GROUND04: how the town begins, the Horned Girl, and its own copy of what the Collector does with an item (see
 * ground_3.c). */

extern u16 chest_next_at(void);
extern void collector_give_back();
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) s32 *ground04_horned_girl_scripts[];
extern s32 collector_6_says;
extern u16 collector_6_new;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_chest_size;
extern u16 chest_count(void);
extern s32 chest_put(Actor *actor);
extern u8 item_is_known(u16 id);
extern s32 items_count(void);
extern u16 items_known_count(void);
extern void layers_set_x(u16 layers, s32 x);
void ground04_background_turn(void);
void ground04_collect_within_32(Actor *self);
void ground04_horned_girl(Actor *self);
void ground04_count_unknown_items(void);
void ground04_count_unknown_items_b(void);
void ground04_collector_take(Actor *self);
void ground04_remove(Actor *self);

void ground04_background_turn(void) {
    u16 way = g_shake_angle >> 4;
    way *= 2;
    layers_set_x(4, way);
}

void ground04_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void ground04_horned_girl(Actor *self) {
    actor_run_script(self, ground04_horned_girl_scripts);
}

void ground04_count_unknown_items(void) {
    collector_6_new = items_count();
    collector_6_new -= items_known_count();
}

void ground04_count_unknown_items_b(void) {
    collector_6_new = chest_next_at();
    collector_6_new -= items_known_count();
}

void ground04_collector_take(Actor *self) {
    u16 temp_v0_3;
    ActorInfo *info;
    collector_6_says &= ~0x68;
    if (0x400 & self->flags) {
        if (g_tries == 0) {
            collector_give_back(LEFT_OUT(self));
            collector_6_says |= 0x40;
            return;
        }
        if (g_chest_size == chest_count()) {
            collector_give_back(self);
            collector_6_says |= 8;
            return;
        }
        info = actor_info(self);
        if ((item_is_known(info->item.id) == 0) && (info->item.flags & 0x8000)) {
            collector_6_says |= 0x20;
        }
        ((info->item.id)) &= 0xffff;
        temp_v0_3 = ((info->item.id)) & 0xff00 & 0xffff;
        if ((temp_v0_3 == 0xe00) || (temp_v0_3 == 0x200)) {
            item_know(((info->item.id)));
            collector_give_back(self);
            return;
        }
        chest_put(self);
    }
}

void ground04_remove(Actor *self) {
    actor_remove(self);
}

