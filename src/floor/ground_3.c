#include "creature.h"

/* What the towns (GROUND) share, third part: the Archangel who sends the player down, the Collector, and the Longneck
 * with its crystal. */

CREATURE(Thing, u8 pause; u8 pad59; u16 pad5a; u8 wait; u8 grown; u16 pad5e; u8 heart_state;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padc00[0x5c]; s8 wait_s8; };
    struct { u8 padh00[0x64]; u16 crystal_serial; };
} Own;

extern void character_stand(Actor *self);
extern void actor_animate_height(Actor *actor, s32 *list);
extern void chest_open(void);
extern u16 text_get_tile(void);
extern s32 actor_animate();
void collector_animate(Actor *self);
extern __declspec(data) u8 collector_picture_1[];
extern __declspec(data) u8 collector_picture_2[];
extern __declspec(data) u8 collector_picture_3[];
extern __declspec(data) u8 collector_picture_4[];
extern __declspec(data) u16 ground_3_worths[];
s32 boxbearer_town_give_back(Actor *self);
extern s32 collector_1_says;
extern u16 collector_1_new;
extern __declspec(data) u16 g_button_map;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_archangel_talks;
extern __declspec(data) u8 g_archangel_order_number;
extern __declspec(data) u8 g_archangel_order_given;
extern __declspec(data) u8 g_archangel_gun_given;
extern __declspec(data) u8 g_sentry_told_04;
extern __declspec(data) u8 g_longneck_told_04;
extern __declspec(data) u8 g_longneck_buried;
extern __declspec(data) u8 g_longneck_crystal_taken;
extern __declspec(data) u8 g_longneck_crystal_taken_before;
extern __declspec(data) u8 g_horned_girl_told_04;
extern __declspec(data) u8 g_bagged_one_told_04;
extern __declspec(data) u16 g_collector_part;
extern __declspec(data) s32 g_collector_answers;
extern __declspec(data) u16 g_chest_size;
extern u16 chest_count(void);
extern s32 chest_put(Actor *actor);
extern void death_start(Actor *actor);
extern u16 direction_seen(Actor *from, Actor *to);
extern void collector_watch(Actor *self);
extern void longneck_2_thing(Actor *self);
extern void longneck_2_crystal_watch(Actor *self);
extern s16 g_mark_x;
extern s16 g_mark_z;
extern __declspec(data) s16 g_vt;
extern u8 item_fly[];
extern u8 item_is_known(u16 id);
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show(Actor *actor);
extern s32 items_count(void);
extern u16 items_known_count(void);
extern void text_set_number(s32 number);
void boxbearer_town_gift_update(Actor *self);
void archangel_ground_order_next(void);
void archangel_ground_order(void);
s32 buttons_are_not_40(void);
s32 buttons_are_40(void);
void map_mark_place(void);
s32 no_promises_yet(void);
s32 hp_and_vt_from_11(void);
s32 town_first_item_gone(void);
s32 archangel_give_gun(Actor *self);
void archangel_gun_update(Actor *self);
void archangel_ground_leave(s32 self);
s32 *collector_picture(Actor *self);
s32 chest_has_items(void);
void collector_begin_watch(s32 **self);
s32 chest_is_empty(void);
s32 collector_talk_over(Actor *self, s32 more);
s32 collector_say_room(s32 self, s32 more);
s32 chest_has_not_one_place(void);
s32 chest_is_not_full(void);
s32 ground_is_no_rifle(Actor *self);
s32 ground_knows_20_items(void);
s32 bag_has_less_than_two(void);
s32 ground_knows_5_items(void);
void collector_part_forget(void);
s32 collector_forget_when_away(Actor *self);
void ground_count_unknown_items(void);
void ground_count_unknown_items_b(void);
void collector_note_hit(Actor *self);
void ground_collector_take(Actor *self);
u16 chest_next_at(void);
u16 way_seen(Actor *self, Actor *more, u16 more_2);
void collector_give_back(Actor *self);
void collector_gift_update(Actor *self);
s32 ground_is_not_heart_seed_b(Actor *self);
s16 longneck_town_waits(Actor *self);
s32 ground_is_not_heart_fruit(Actor *self);
s32 ground_is_heart_fruit(Actor *self);
void longneck_give_crystal(Actor *self);
void crystal_grow(Actor *self);
s32 longneck_town_take_item(Actor *self);

s32 boxbearer_town_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    ActorInfo *info;
    u16 n;
    info_own = actor_info(self);
    if (info_own->item.id == 0xe01) {
        return 1;
    } else {
        made = actor_add(boxbearer_town_gift_update, 0xf, 0);
        if (made) {
            item_make(made, info_own->item.id);
            made->flags |= 0x220;
            made->x = self->x;
            made->y = self->y - 0x23000;
            made->z = self->z;
            info = actor_info(made);
            for (n = 0; n < 44; n++) {
                ((u8 *)&info->item)[n] = ((u8 *)&info_own->item)[n];
            }
            made->done[0] = 0xf;
        }
    }
    return 1;
}

void boxbearer_town_gift_update(Actor *self) {
    my->pause--;
    if (my->pause == 0) {
        actor_set_speed(0x7000, 0, 0, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
}

void archangel_ground_order_next(void) {
    g_archangel_order_given = 1;
    g_archangel_order_number++;
    g_archangel_talks = 0x8004;
}

void archangel_ground_order(void) {
    g_archangel_order_given = 1;
    g_archangel_talks = 0x8004;
}

s32 buttons_are_not_40(void) {
    if (g_button_map == 0x40) {
        return 0;
    }
    return 1;
}

s32 buttons_are_40(void) {
    if (g_button_map != 0x40) {
        return 0;
    }
    return 1;
}

void map_mark_place(void) {
    g_mark_x = 0x20;
    g_mark_z = 0x70;
}

s32 no_promises_yet(void) {
    if (g_sentry_told_04 & 1) {
        return 0;
    }
    if (g_horned_girl_told_04 & 1) {
        return 0;
    }
    if (g_longneck_told_04 & 1) {
        return 0;
    }
    if (g_bagged_one_told_04 & 1) {
        return 0;
    }
    return 1;
}

s32 hp_and_vt_from_11(void) {
    if ((g_vt < 0xb) || (g_hp < 0xb)) {
        return 0;
    }
    return 1;
}

/* The item that lies in the town at the very beginning. */
s32 town_first_item_gone(void) {
    Actor *next;
    Actor *item;
    item = &g_actors[15];
loop_1:
    if ((item->update != 0) && (actor_info(item)->item.id == 0xb01) && (item->x == -0x768000) && (item->y == 0) && (item->z == 0xc00000)) {
        return 0;
    }
    next = item + 1;
    item = next;
    if ((u32)next >= (u32)&g_actors[65]) {
        return 1;
    }
    goto loop_1;
}

s32 archangel_give_gun(Actor *self) {
    Actor *made;
    if (g_archangel_gun_given) {
        return 0;
    } else {
        made = actor_add(archangel_gun_update, 0xf, 0);
        if (made) {
            item_make(made, 0x201);
            made->x = self->x;
            made->y = -0x28000;
            made->z = self->z;
            sound_play(0xaaa6, 0, (s32)made);
        }
        g_archangel_gun_given = 1;
    }
    return 0;
}

/* Appears thin and flat, then comes down. */
void archangel_gun_update(Actor *self) {
    if (self->step == 0) {
        self->scale_x = 0;
        self->scale_y = 0x199;
        self->step++;
    }
    if (self->step == 1) {
        self->scale_x += 0x199;
        if (self->scale_x >= 0x1001) {
            self->scale_x = 0x1000;
            self->step++;
        }
    }
    if (self->step == 2) {
        self->scale_y += 0x333;
        self->y += 0x2000;
        if (self->scale_y >= 0x1001) {
            self->scale_y = 0x1000;
            self->step++;
        }
    }
    if (self->step == 3) {
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show(self);
}

void archangel_ground_leave(s32 self) {
    if (g_archangel_order_given) {
        sound_play(0xaa19, 0x200, self);
        actor_next_state((Actor *)self);
    }
}

s32 chest_has_items(void) {
    if (chest_count() == 0) {
        return 0;
    }
    return 1;
}

void collector_begin_watch(s32 **self) {
    *self = (s32 *) collector_watch;
}

s32 chest_is_empty(void) {
    if (chest_count()) {
        return 0;
    }
    return 1;
}

s32 collector_talk_over(Actor *self, s32 how) {
    if (!(how & 4)) {
        self->flags &= ~0x400;
    }
}

s32 collector_say_known(s32 self, s32 how) {
    if (!(how & 4)) {
        text_set_number(items_known_count());
    }
}

s32 collector_say_room(s32 self, s32 how) {
    if (!(how & 4)) {
        text_set_number((g_chest_size - chest_count()) & 0xffff);
    }
}

s32 chest_has_not_one_place(void) {
    u16 left = chest_count();
    left = g_chest_size - left;
    if (left == 1) {
        return 0;
    }
    return 1;
}

s32 chest_is_not_full(void) {
    u16 size;
    size = g_chest_size;
    if (size == chest_count()) {
        return 0;
    }
    return 1;
}

s32 ground_is_no_rifle(Actor *self) {
    if ((actor_info(self)->item.id & 0xff00) == 0x200) {
        return 0;
    }
    return 1;
}

s32 ground_knows_20_items(void) {
    if (items_known_count() < 0x14) {
        return 0;
    }
    return 1;
}

s32 bag_has_less_than_two(void) {
    Item *item;
    u16 n = 0;
    item = g_bag;
    do {
        if (item->id) {
            n++;
        }
    } while (++item < &g_bag[20]);
    if (n < 2) {
        return 1;
    }
    return 0;
}

s32 ground_knows_5_items(void) {
    if (items_known_count() < 5) {
        return 1;
    }
    return 0;
}

void collector_part_forget(void) {
    g_collector_part = 0;
}

void collector_animate(Actor *self) {
    actor_animate(self, collector_picture(self));
}

s32 collector_forget_when_away(Actor *self) {
    if ((actor_distance(self, g_actors) >= 0xc0001) || (way_seen(g_actors, self, 0x1800) == 0xffff)) {
        g_collector_answers &= ~0x10;
    }
}

void ground_count_unknown_items(void) {
    collector_1_new = items_count();
    collector_1_new -= items_known_count();
}

void ground_count_unknown_items_b(void) {
    collector_1_new = chest_next_at();
    collector_1_new -= items_known_count();
}

void collector_note_hit(Actor *self) {

    if ((self->flags & 0x100) && (self->flags & 0x800)) {
        g_collector_answers |= 8;
    }
}

/* What he says about it (collector_1_says): 0x40 = not before the first death, 8 = the chest is full, 0x20 = something new.
 * Guns and crystals come back. */
void ground_collector_take(Actor *self) {
    ActorInfo *info;
    s32 kind;
    collector_1_says &= ~0x68;
    if (self->flags & 0x400) {
        if (g_tries == 0) {
            collector_give_back(self);
            collector_1_says |= 0x40;
            return;
        }
        if (g_chest_size == chest_count()) {
            collector_give_back(self);
            collector_1_says |= 8;
            return;
        }
        info = actor_info(self);
        if ((item_is_known(info->item.id) == 0) && (info->item.flags & 0x8000)) {
            collector_1_says |= 0x20;
        }
        kind = (u16)((info->item.id) & 0xff00 & 0xffff);
        if ((kind == 0xe00) || (kind == 0x200)) {
            item_know((info->item.id));
            collector_give_back(self);
            return;
        }
        chest_put(self);
    }
}

/* How many items the player has to know until the chest grows; 999 = it does not any more. */
u16 chest_next_at(void) {
    u16 n = 0;
    u16 worth;
    if (g_chest_size == 0x32) {
        return 999;
    }
    for (;; n += 2) {
        if (g_chest_size == ground_3_worths[n]) {
            worth = ground_3_worths[n + 1];
            if (worth == 999) {
                worth = items_count();
            }
            return worth;
        }
    }
}

/* Which way somebody sees it, 0xffff = outside the range: from = low byte, how far to each side = high byte. */
u16 way_seen(Actor *self, Actor *other, u16 range) {
    u16 way, from;
    from = range & 0xff;
    range >>= 8;
    range &= 0xff;
    way = direction_seen(self, other);
    from = way - from;
    from += range;
    from &= 0xff;
    range <<= 1;
    if (range < from) {
        return 0xffff;
    }
    return way;
}

/* Waits for the end of the text, then opens the chest; not when the player turns away. */
void collector_watch(Actor *self) {
    actor_animate_height(self, 0);
    actor_animate(self, collector_picture(self));
    if ((actor_distance(self, g_actors) >= 0xc0001) || (way_seen(g_actors, self, 0x1800) == 0xffff)) {
        self->update = (void *)character_stand;
        return;
    }
    if (text_get_tile() == 0) {
        self->update = (void *)character_stand;
        chest_open();
    }
}

void collector_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    u16 n;
    ActorInfo *info;
    info_own = actor_info(self);
    made = actor_add(collector_gift_update, 0xf, 0);
    if (made) {
        item_make(made, info_own->item.id);
        made->flags |= 0x220;
        made->x = self->x;
        made->y = self->y - 0x23000;
        made->z = self->z;
        info = actor_info(made);
        for (n = 0; n < 44; n++) {
            ((u8 *)&info->item)[n] = ((u8 *)&info_own->item)[n];
        }
        made->done[0] = 0xa;
    }
}

void collector_gift_update(Actor *self) {
    my->pause--;
    if (my->pause == 0) {
        actor_set_speed(0x7000, 0, (s16)((direction_to(self, g_actors) & 0xffff) * 0x10), self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
}

s32 ground_is_not_heart_seed_b(Actor *self) {
    if (actor_info(self)->item.id != 0x501) {
        return 1;
    }
    g_longneck_buried |= 4;
    return 0;
}

s16 longneck_town_waits(Actor *self) {
    if (my->heart_state & 2) {
        my->heart_state = 0;
        return 0;
    }
    return 1;
}

s32 ground_is_not_heart_fruit(Actor *self) {
    if (actor_info(self)->item.id != 0x502) {
        return 1;
    }
    return 0;
}

s32 ground_is_heart_fruit(Actor *self) {
    if (actor_info(self)->item.id == 0x502) {
        return 1;
    }
    return 0;
}

void longneck_give_crystal(Actor *self) {
    Actor *made;
    made = actor_add(crystal_grow, 0xf, 0);
    if (made) {
        item_make(made, 3585);
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        item_lie(made);
        made->update = (void *)crystal_grow;
        made->dy = 0xccc;
        made->scale_x = 0;
        made->scale_y = 0;
        made->scale_z = 0;
        ((Own *)made)->wait_s8 = 0x14;
    }
    g_longneck_crystal_taken |= 0x80;
    self->flags |= 0x1000;
    self->update = (void *)death_start;
}

void crystal_grow(Actor *self) {
    Actor *made;
    u8 grown;
    if ((grown = my->grown) == 0) {
        my->wait--;
        if (my->wait == 0) {
            my->grown++;
            sound_play(0xaa0e, 0, 0);
            made = actor_add(longneck_2_crystal_watch, 1, 0);
            if (made) {
                made->update = (void *)longneck_2_crystal_watch;
                made->own60 = (s32)self;
                ((Own *)made)->crystal_serial = (u16)self->serial;
            }
        }
    } else {
        if (grown == 1) {
            self->scale_x += 0x80;
            self->scale_y += 0x80;
            self->scale_z += 0x80;
            if (self->scale_x == 0x1000) {
                my->grown++;
            }
        }
        if (self->y >= -0x27fff) {
            self->dy -= 0x199;
        } else {
            self->dy += 0x199;
        }
        self->y += self->dy;
        item_show(self);
    }
}

s32 longneck_town_take_item(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    ActorInfo *info;
    u16 n;
    info_own = actor_info(self);
    if (!(g_longneck_crystal_taken_before & 1) && (info_own->item.id == 0x501)) {
        return 1;
    } else {
        made = actor_add(longneck_2_thing, 0xf, 0);
        if (made) {
            item_make(made, info_own->item.id);
            made->flags |= 0x220;
            actor_set_speed(0x2d000, 0, (s16)((direction_to(self, g_actors) & 0xffff) * 0x10), made);
            made->x = self->x + made->dx;
            made->y = self->y - 0x11000;
            made->z = self->z + made->dz;
            info = actor_info(made);
            for (n = 0; n < 44; n++) {
                ((u8 *)&info->item)[n] = ((u8 *)&info_own->item)[n];
            }
            made->done[0] = 0xf;
        }
    }
    return 1;
}

/* (Stood in another file: the functions above do not know which registers it leaves alone.) */
s32 *collector_picture(Actor *self) {
    if ((u16)g_chest_size < 10) {
        return (void *)((s32)(collector_picture_1));
    }
    if ((u16)g_chest_size < 30) {
        return (void *)((s32)(collector_picture_2));
    }
    if ((u16)g_chest_size < 0x32) {
        return (void *)((s32)(collector_picture_3));
    }
    return (void *)((s32)(collector_picture_4));
}
