#include "creature.h"

/* Only in GROUND00: the sky, and its own copy of what the Collector does with an item (see ground_3.c). */

extern u16 chest_next_at(void);
extern void collector_give_back();
extern s32 collector_2_says;
extern u16 collector_2_new;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_chest_size;
extern u16 chest_count(void);
extern s32 chest_put(Actor *actor);
extern u8 item_is_known(u16 id);
extern s32 items_count(void);
extern u16 items_known_count(void);
extern void layers_set_x(u16 layers, s32 x);
void ground00_background_turn(void);
void ground00_count_unknown_items(void);
void ground00_count_unknown_items_b(void);
void ground00_collector_take(Actor *self);

void ground00_background_turn(void) {
    u16 way = g_shake_angle >> 4;
    way *= 2;
    layers_set_x(4, way);
}

void ground00_count_unknown_items(void) {
    collector_2_new = items_count();
    collector_2_new -= items_known_count();
}

void ground00_count_unknown_items_b(void) {
    collector_2_new = chest_next_at();
    collector_2_new -= items_known_count();
}

void ground00_collector_take(Actor *self) {
    u16 kind;
    ActorInfo *info;
    Actor *keeper;
    keeper = self;
    collector_2_says &= ~0x68;
    if (keeper->flags & 0x400) {
        if (g_tries == 0) {
            collector_give_back(LEFT_OUT(self));
            collector_2_says |= 0x40;
            return;
        }
        if (g_chest_size == chest_count()) {
            collector_give_back(keeper);
            collector_2_says |= 8;
            return;
        }
        info = actor_info(keeper);
        if ((item_is_known(info->item.id) == 0) && (info->item.flags & 0x8000)) {
            collector_2_says |= 0x20;
        }
        kind = (info->item.id) & 0xff00 & 0xffff;
        if ((kind == 0xe00) || (kind == 0x200)) {
            item_know((info->item.id));
            collector_give_back(keeper);
            return;
        }
        chest_put(keeper);
    }
}

