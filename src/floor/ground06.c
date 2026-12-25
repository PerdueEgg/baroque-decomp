#include "creature.h"

/* Only in GROUND06: its own copy of what the Collector does with an item (see ground_3.c). */

extern u16 chest_next_at(void);
extern void collector_give_back();
extern void item_collect(Actor *self, s16 squares);
extern s32 collector_8_says;
extern u16 collector_8_new;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_chest_size;
extern u16 chest_count(void);
extern s32 chest_put(Actor *actor);
extern u8 item_is_known(u16 id);
extern s32 items_count(void);
extern u16 items_known_count(void);
void ground06_collect_within_32(Actor *self);
void ground06_count_unknown_items(void);
void ground06_count_unknown_items_b(void);
void ground06_collector_take(Actor *self);

void ground06_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void ground06_count_unknown_items(void) {
    collector_8_new = items_count();
    collector_8_new -= items_known_count();
}

void ground06_count_unknown_items_b(void) {
    collector_8_new = chest_next_at();
    collector_8_new -= items_known_count();
}

void ground06_collector_take(Actor *self) {
    ActorInfo *info;
    u16 kind;
    collector_8_says &= ~0x68;
    if (self->flags & 0x400) {
        if (g_tries == 0) {
            collector_give_back(LEFT_OUT(self));
            collector_8_says |= 0x40;
            return;
        }
        if (g_chest_size == chest_count()) {
            collector_give_back(self);
            collector_8_says |= 8;
            return;
        }
        info = actor_info(self);
        if ((item_is_known(info->item.id) == 0) && (info->item.flags & 0x8000)) {
            collector_8_says |= 0x20;
        }
        kind = info->item.id & 0xff00;
        if ((kind == 0xe00) || (kind == 0x200)) {
            item_know(info->item.id);
            collector_give_back(self);
        } else {
            chest_put(self);
        }
    }
}

