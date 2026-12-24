#include "creature.h"

/* Number 78: 物の者, the one with the things: it keeps items from one try to the next. The chest grows with the number of items
 * the player knows. The nine kinds differ in nothing but their data. */

extern void character_stand();
extern __declspec(data) Model collector_body_9;
extern s32 collector_9_says;
extern u16 collector_9_chest_a;
extern u16 collector_9_chest_b;
Actor *collector_9_make(void);
extern __declspec(data) Model collector_body_8;
extern s32 collector_8_says;
extern u16 collector_8_chest_a;
extern u16 collector_8_chest_b;
Actor *collector_8_make(void);
extern __declspec(data) Model collector_body_7;
extern s32 collector_7_says;
extern u16 collector_7_chest_a;
extern u16 collector_7_chest_b;
Actor *collector_7_make(void);
extern __declspec(data) Model collector_body_6;
extern s32 collector_6_says;
extern u16 collector_6_chest_a;
extern u16 collector_6_chest_b;
Actor *collector_6_make(void);
extern __declspec(data) Model collector_body_5;
extern s32 collector_5_says;
extern u16 collector_5_chest_a;
extern u16 collector_5_chest_b;
Actor *collector_5_make(void);
extern __declspec(data) Model collector_body_4;
extern s32 collector_4_says;
extern u16 collector_4_chest_a;
extern u16 collector_4_chest_b;
Actor *collector_4_make(void);
extern __declspec(data) Model collector_body_3;
extern s32 collector_3_says;
extern u16 collector_3_chest_a;
extern u16 collector_3_chest_b;
Actor *collector_3_make(void);
extern __declspec(data) Model collector_body_2;
extern s32 collector_2_says;
extern u16 collector_2_chest_a;
extern u16 collector_2_chest_b;
extern __declspec(data) s32 g_collector_answers;
extern __declspec(data) u16 g_chest_size;
Actor *collector_2_make(void);
extern u16 ground_3_worths[];
extern __declspec(data) Model collector_body_1;
extern s16 g_chest_place;
extern s32 collector_1_says;
extern u16 collector_1_chest_a;
extern u16 collector_1_chest_b;
extern __declspec(data) u16 g_chest_size;
extern u16 bag_remove(u16 which, s32 any, Item *items, s32 count, u16 *place);
void collector_1(Actor *self);
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern s32 items_count(void);
extern u16 items_known_count(void);
Actor *collector_1_make(void);
s32 chest_grows(void);
void collector_put_out(Actor *self);
void collector_item(Actor *self);

Actor *collector_1_make(void) {
    Actor *self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_1;
    collector_1_chest_a = 0;
    collector_1_chest_b = 0;
    collector_1_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_1_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_1_chest_b = g_chest_size;
    }
    if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_1_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_1_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_1_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_1_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_1_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_1_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_1_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_1_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_1_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_1_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_1_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_1_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_1_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_1_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_1_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

void collector_1(Actor *self) {
    collector_put_out(self);
    self->update = character_stand;
}

/* 1 = the chest has got bigger now. */
s32 chest_grows(void) {
    u16 before, known, n, need;
    if ((before = g_chest_size) == 0x32) {
        return 0;
    }
    known = items_known_count();
    for (n = 0; ; n += 2) {
        need = ground_3_worths[n + 1];
        if (need == 0x3e7) {
            need = items_count();
        }
        if (known < need) {
            g_chest_size = ground_3_worths[n];
            if (before < g_chest_size) {
                return 1;
            }
            return 0;
        }
    }
}

/* Puts down what was given to it, and all of kind 2 out of the chest. */
void collector_put_out(Actor *self) {
    Actor *made;
    ActorInfo *info;
    Item *item;
    u16 n, k;
    item = (Item *)0x8010d97c;
    n = 20;
    do {
        if (item->id) {
            made = actor_add(collector_item, 0xf, 0);
            if (made) {
                item_make(made, item->id);
                made->flags |= 0x220;
                made->x = self->x;
                made->y = self->y - 0x23000;
                made->z = self->z;
                info = actor_info(made);
                for (k = 0; k < 44; k++) {
                    ((u8 *)&info->item)[k] = ((u8 *)item)[k];
                }
            }
            item->id = 0;
        }
        item++;
    } while (--n);
    do {
        item = (Item *)0x8010bf10;
        n = 0;
        do {
            if ((item->id & 0xff00) == 0x200) {
                made = actor_add(collector_item, 0xf, 0);
                if (made) {
                    item_make(made, item->id);
                    made->flags |= 0x220;
                    made->x = self->x;
                    made->y = self->y - 0x23000;
                    made->z = self->z;
                    info = actor_info(made);
                    for (k = 0; k < 44; k++) {
                        ((u8 *)&info->item)[k] = ((u8 *)item)[k];
                    }
                    bag_remove(n, 0, (Item *)0x8010bf10, g_chest_size, (u16 *)&g_chest_place);
                    break;
                }
            }
            item++;
        } while (++n < g_chest_size);
    } while (n < g_chest_size);
}

void collector_item(Actor *self) {
    actor_set_speed(0x7000, 0, (s16)((random_range(0x40, 0x80) & 0xffff) * 0x10), self);
    item_lie(self);
    self->update = (void *)item_fly;
}

Actor *collector_2_make(void) {
    Actor *self;
    self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_2;
    collector_2_chest_a = 0;
    collector_2_chest_b = 0;
    collector_2_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_2_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_2_chest_b = g_chest_size;
    }
       if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_2_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_2_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_2_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_2_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_2_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_2_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_2_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_2_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_2_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_2_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_2_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_2_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_2_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_2_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_2_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

Actor *collector_3_make(void) {
    Actor *self;
    self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_3;
    collector_3_chest_a = 0;
    collector_3_chest_b = 0;
    collector_3_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_3_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_3_chest_b = g_chest_size;
    }
    if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_3_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_3_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_3_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_3_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_3_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_3_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_3_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_3_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_3_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_3_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_3_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_3_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_3_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_3_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_3_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

Actor *collector_4_make(void) {
    Actor *self;
    self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_4;
    collector_4_chest_a = 0;
    collector_4_chest_b = 0;
    collector_4_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_4_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_4_chest_b = g_chest_size;
    }
    if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_4_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_4_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_4_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_4_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_4_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_4_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_4_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_4_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_4_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_4_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_4_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_4_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_4_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_4_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_4_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

Actor *collector_5_make(void) {
    Actor *self;
    self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_5;
    collector_5_chest_a = 0;
    collector_5_chest_b = 0;
    collector_5_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_5_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_5_chest_b = g_chest_size;
    }
    if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_5_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_5_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_5_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_5_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_5_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_5_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_5_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_5_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_5_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_5_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_5_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_5_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_5_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_5_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_5_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

Actor *collector_6_make(void) {
    Actor *self;
    self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_6;
    collector_6_chest_a = 0;
    collector_6_chest_b = 0;
    collector_6_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_6_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_6_chest_b = g_chest_size;
    }
    if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_6_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_6_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_6_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_6_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_6_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_6_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_6_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_6_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_6_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_6_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_6_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_6_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_6_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_6_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_6_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

Actor *collector_7_make(void) {
    Actor *self;
    self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_7;
    collector_7_chest_a = 0;
    collector_7_chest_b = 0;
    collector_7_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_7_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_7_chest_b = g_chest_size;
    }
    if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_7_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_7_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_7_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_7_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_7_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_7_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_7_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_7_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_7_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_7_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_7_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_7_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_7_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_7_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_7_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

Actor *collector_8_make(void) {
    Actor *self;
    self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_8;
    collector_8_chest_a = 0;
    collector_8_chest_b = 0;
    collector_8_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_8_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_8_chest_b = g_chest_size;
    }
    if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_8_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_8_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_8_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_8_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_8_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_8_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_8_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_8_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_8_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_8_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_8_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_8_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_8_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_8_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_8_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

Actor *collector_9_make(void) {
    Actor *self;
    self = actor_add(collector_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 78);
    actor_reset_info(self);
    self->model = &collector_body_9;
    collector_9_chest_a = 0;
    collector_9_chest_b = 0;
    collector_9_says = 0;
    if (g_collector_answers & 0x4000) {
        g_collector_answers &= ~0x4000;
        collector_9_chest_a = g_chest_size;
    }
    if (g_collector_answers & 0x8000) {
        g_collector_answers &= -0x8001;
        collector_9_chest_b = g_chest_size;
    }
    if (g_collector_answers & 2) {
        if (!(g_collector_answers & 1)) {
            g_collector_answers |= 1;
            collector_9_says |= 1;
        }
        if (g_collector_answers & 4) {
            collector_9_says |= 2;
        }
    }
    if (g_collector_answers & 0x20) {
        collector_9_says |= 4;
    }
    if (g_collector_answers & 0x100) {
        collector_9_says |= 0x100;
    }
    if (g_collector_answers & 0x200) {
        collector_9_says |= 0x200;
    }
    if (g_collector_answers & 0x400) {
        collector_9_says |= 0x400;
    }
    if (g_collector_answers & 0x800) {
        collector_9_says |= 0x800;
    }
    if (g_collector_answers & 0x1000) {
        collector_9_says |= 0x1000;
    }
    if (g_collector_answers & 0x2000) {
        collector_9_says |= 0x2000;
    }
    if (g_collector_answers & 0x10000) {
        collector_9_says |= 0x4000;
    }
    if (g_collector_answers & 0x20000) {
        collector_9_says |= 0x8000;
    }
    if (g_collector_answers & 0x40000) {
        collector_9_says |= 0x10000;
    }
    if (g_collector_answers & 0x80000) {
        collector_9_says |= 0x20000;
    }
    if (g_collector_answers & 0x100000) {
        collector_9_says |= 0x40000;
    }
    if (chest_grows()) {
        collector_9_says |= 0x10;
    }
    g_collector_answers &= ~6;
    return self;
}

