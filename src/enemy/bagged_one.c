#include "creature.h"

/* Number 64: 袋の者, the Bagged One. It gets thinner; what stays is its crystal, which grows and floats in its place. */

CREATURE(BaggedOne, u16 thin; u16 pad5a; u8 wait; u8 grown; u16 pad5e; s32 crystal; u16 crystal_serial;)
#define my ((BaggedOne *)self)

extern void longneck_2_float_twin_();
extern __declspec(data) Model bagged_one_body_1;
extern __declspec(data) s32 *bagged_one_1_scripts[];
extern __declspec(data) Model bagged_one_body_2;
extern __declspec(data) s32 *bagged_one_2_scripts[];
extern __declspec(data) u16 g_bagged_one_talks_missed;
extern __declspec(data) u8 g_bagged_one_crystal;
extern __declspec(data) u8 g_bagged_one_crystal_out;
extern void character_greet(Actor *actor);
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show(Actor *actor);
Actor *bagged_one_1_make(void);
void bagged_one_1(Actor *self);
void bagged_one_1_crystal(Actor *self);
void bagged_one_1_crystal_watch(Actor *self);
Actor *bagged_one_2_make(void);
void bagged_one_2(Actor *self);
void bagged_one_2_crystal_watch(Actor *self);

Actor *bagged_one_1_make(void) {
    Actor *self;
    Actor *crystal;
    if (g_bagged_one_crystal & 0x80) {
        if (g_bagged_one_crystal_out) {
            return 0;
        }
        crystal = actor_add(bagged_one_1_crystal, 0xf, 0);
        if (crystal) {
            item_make(crystal, 3588);
            crystal->x = -0x240000;
            crystal->y = -0x28000;
            crystal->z = 0x840000;
            item_lie(crystal);
            crystal->update = (void *)bagged_one_1_crystal;
            crystal->dy = 0xccc;
            crystal->scale_x = 0;
            crystal->scale_y = 0;
            crystal->scale_z = 0;
            (*(s8 *)((u8 *)crystal + 0x5c)) = 0x14;
        }
        return 0;
    }
    self = actor_add(bagged_one_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x40);
    actor_reset_info(self);
    g_bagged_one_talks_missed = 0;
    self->model = &bagged_one_body_1;
    return self;
}

void bagged_one_1(Actor *self) {
    s32 less;
    character_greet(self);
    actor_run_script(self, bagged_one_1_scripts);
    less = (my->thin << 12) / 80;
    less >>= 4;
    self->scale_x = 0x1000 - less;
}

void bagged_one_1_crystal(Actor *self) {
    Actor *made;
    if ((my->grown) == 0) {
        my->wait--;
        if (my->wait == 0) {
            my->grown++;
            sound_play(0xaa0e, 0, (s32)self);
            made = actor_add(bagged_one_1_crystal_watch, 1, 0);
            if (made) {
                made->update = (void *)bagged_one_1_crystal_watch;
                made->own60 = (s32)self;
                (*(u16 *)((u8 *)made + 0x64)) = (u16)self->serial;
            }
        }
    } else {
        if ((my->grown) == 1) {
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

void bagged_one_1_crystal_watch(Actor *self) {
    if (((Actor *)my->crystal)->serial != my->crystal_serial) {
        g_bagged_one_crystal_out |= 1;
        actor_remove(self);
    }
}

Actor *bagged_one_2_make(void) {
    Actor *self;
    Actor *crystal;
    if (g_bagged_one_crystal & 0x80) {
        if (g_bagged_one_crystal_out) {
            return 0;
        }
        crystal = actor_add(longneck_2_float_twin_, 0xf, 0);
        if (crystal) {
            item_make(crystal, 3588);
            crystal->x = -0x240000;
            crystal->y = -0x28000;
            crystal->z = 0x840000;
            item_lie(crystal);
            crystal->update = (void *)longneck_2_float_twin_;
            crystal->dy = 0xccc;
        }
        return 0;
    }
    self = actor_add(bagged_one_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x40);
    actor_reset_info(self);
    g_bagged_one_talks_missed = 0;
    self->model = &bagged_one_body_2;
    return self;
}

void bagged_one_2(Actor *self) {
    s32 less;
    actor_run_script(self, bagged_one_2_scripts);
    less = (my->thin << 12) / 80;
    less >>= 4;
    self->scale_x = 0x1000 - less;
}

void bagged_one_2_crystal_watch(Actor *self) {
    if (((Actor *)my->crystal)->serial != my->crystal_serial) {
        actor_remove(self);
    }
}

