#include "creature.h"

/* Only in GROUND07: how the town begins, the sky, the Horned Girl, and its own copy of what the Collector does with an
 * item (see ground_3.c). */

extern void ground_sun_visible(void);
extern void ground_sky_setup(void);
extern void ground_sun_turn(void);
extern u16 chest_next_at(void);
extern void collector_give_back();
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) u8 ground07_things[];
extern __declspec(data) s32 *ground07_horned_girl_scripts[];
extern s32 collector_9_says;
extern u16 collector_9_new;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_chest_size;
extern u16 chest_count(void);
extern s32 chest_put(Actor *actor);
extern u8 item_is_known(u16 id);
extern s32 items_count(void);
extern u16 items_known_count(void);
extern void layers_set_x(u16 layers, s32 x);
extern void rooms_add_things(void *more, u16 count);
void ground07_start(void);
void ground07_background_turn(void);
void ground07_collect_within_32(Actor *self);
void ground07_horned_girl(Actor *self);
void ground07_count_unknown_items(void);
void ground07_count_unknown_items_b(void);
void ground07_collector_take(Actor *self);
void ground07_remove(Actor *self);

void ground07_start(void) {
    SmallEffect *effect;
    SmallEffect *sun;
    scene_nothing(1);
    rooms_add_things(ground07_things, 1);
    ground_sky_setup();
    effect = small_effect_add(ground07_background_turn);
    *(u16 *)&((Actor *)effect)->dy = 0;
    *(u16 *)&((Actor *)effect)->dz = 0;
    effect->power = 0x14;
    sun = small_effect_add(&ground_sun_turn);
    *(u16 *)&((Actor *)sun)->dy = 0;
    *(u16 *)&((Actor *)sun)->dz = 0;
    sun->power = 0x1c;
    actor_add(ground_sun_visible, 0x49, 0);
}

void ground07_background_turn(void) {
    u16 way = g_shake_angle >> 4;
    way *= 2;
    layers_set_x(4, way);
}

void ground07_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void ground07_horned_girl(Actor *self) {
    actor_run_script(self, ground07_horned_girl_scripts);
}

void ground07_count_unknown_items(void) {
    collector_9_new = items_count();
    collector_9_new -= items_known_count();
}

void ground07_count_unknown_items_b(void) {
    collector_9_new = chest_next_at();
    collector_9_new -= items_known_count();
}

void ground07_collector_take(Actor *self) {
    ActorInfo *info;
    u16 kind;
    collector_9_says &= ~0x68;
    if (self->flags & 0x400) {
        if (g_tries == 0) {
            collector_give_back(LEFT_OUT(self));
            collector_9_says |= 0x40;
            return;
        }
        if (g_chest_size == chest_count()) {
            collector_give_back(self);
            collector_9_says |= 8;
            return;
        }
        info = actor_info(self);
        if ((item_is_known(info->item.id) == 0) && (info->item.flags & 0x8000)) {
            collector_9_says |= 0x20;
        }
        kind = (info->item.id) & 0xff00 & 0xffff;
        if ((kind == 0xe00) || (kind == 0x200)) {
            item_know((info->item.id));
            collector_give_back(self);
            return;
        }
        chest_put(self);
    }
}

void ground07_remove(Actor *self) {
    actor_remove(self);
}

