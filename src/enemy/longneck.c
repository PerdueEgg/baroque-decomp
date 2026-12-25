#include "creature.h"

/* Number 62: 首の者, the Longneck. It is wider with every try of the player's, up to the 25th, and swells while it speaks.
 * Afterwards it is gone: things of its lie in a circle around its place, or its crystal floats there. */

CREATURE(Longneck, s32 pad58; union { struct { u8 swelling; s8 swell; u16 pad5e; }; struct { u8 pad5c; u8 swell_u8; u16 pad5e_2; }; }; s32 crystal; u16 crystal_serial;)
#define my ((Longneck *)self)

extern void item_collect(Actor *self, s16 squares);
extern void character_stand(Actor *self);
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) Model longneck_body_1;
extern __declspec(data) s32 *longneck_1_scripts[];
extern __declspec(data) Model longneck_body_2;
extern __declspec(data) u16 g_longneck_talks_missed;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_longneck_talks;
extern __declspec(data) u8 g_longneck_buried;
extern __declspec(data) u8 g_longneck_crystal_taken;
extern __declspec(data) u8 g_longneck_buried_before;
extern void character_greet(Actor *actor);
extern void longneck_2_float(Actor *self);
extern u8 item_fly[];
extern void item_lie();
extern void item_make(void *item, u16 id);
extern u16 text_get_tile(void);
Actor *longneck_1_make(void);
void longneck_1_collect(Actor *self);
void longneck_1(Actor *self);
void longneck_1_remove(Actor *self);
Actor *longneck_2_make(void);
void longneck_2_collect(Actor *self);
void longneck_2_thing(Actor *self);
void longneck_2_crystal_watch(Actor *self);
void longneck_2_remove(Actor *self);

Actor *longneck_1_make(void) {
    Actor *self = actor_add(longneck_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 62);
    actor_reset_info(self);
    g_longneck_talks_missed = 0;
    self->model = &longneck_body_1;
    return self;
}

void longneck_1_collect(Actor *self) {
    item_collect(self, 0x20);
}

void longneck_1(Actor *self) {
    s32 wide;
    character_greet(self);
    actor_run_script(self, longneck_1_scripts);
    if (my->swelling & 0x80) {
        if (self->dy == 0) {
            my->swell += 0x18;
            if (my->swell >= 0x31) {
                self->dy = 1;
            }
        } else {
            my->swell -= 0x18;
            if (my->swell < 0) {
                my->swell = 0;
                if (text_get_tile()) {
                    my->swelling = (u8)(my->swelling ^ 0x80);
                } else {
                    my->swelling = 0;
                }
            }
        }
    }
    wide = g_tries << 0xc;
    if (wide >= 0x19001) {
        wide = 0x19000;
    }
    wide /= 20;
    self->scale_x = wide + 0x1000 + (my->swell_u8 * 0x10);
    self->scale_y = (my->swell_u8 * 0x10) + 0x1000;
}

void longneck_1_remove(Actor *self) {
    actor_remove(self);
}

Actor *longneck_2_make(void) {
    Actor *self;
    u16 n;
    if (g_longneck_crystal_taken & 0x80) {
        if (g_longneck_talks & 0x7fff) {
            return 0;
        }
        self = actor_add(longneck_2_float, 0xf, 0);
        if (self) {
            item_make(self, 3585);
            self->x = -0x440000;
            self->y = -0x28000;
            self->z = 0x640000;
            item_lie(self);
            self->update = (void *)longneck_2_float;
            self->dy = 0xccc;
        }
        return 0;
    }
    if (!(g_longneck_buried_before & 8)) {
        if (!(g_longneck_buried_before & 2)) {
            if (g_longneck_buried_before & 4) {
                g_longneck_buried |= 2;
                self = actor_add(longneck_2_thing, 0xf, 0);
                if (self) {
                    item_make(self, 0x502);
                    self->flags |= 0x220;
                    actor_set_speed(0x23000, 0, random_next(), self);
                    self->x = self->dx - 0x420000;
                    self->y = 0;
                    self->z = self->dz + 0x640000;
                }
            }
        } else {
            g_longneck_buried |= 8;
            for (n = 0; n < 3; n++) {
                self = actor_add(longneck_2_thing, 0xf, 0);
                if (self == 0) {
                    break;
                }
                item_make(self, 0x501);
                self->flags |= 0x220;
                actor_set_speed(0x23000, 0, random_next(), self);
                self->x = self->dx - 0x420000;
                self->y = 0;
                self->z = self->dz + 0x640000;
            }
        }
    } else {
        if (g_longneck_talks & 0x7fff) {
            return 0;
        }
        self = actor_add(longneck_2_float, 0xf, 0);
        if (self) {
            item_make(self, 3585);
            self->x = -0x440000;
            self->y = -0x28000;
            self->z = 0x640000;
            item_lie(self);
            self->update = (void *)longneck_2_float;
            self->dy = 0xccc;
            self = actor_add(longneck_2_thing, 0xf, 0);
            if (self) {
                item_make(self, 0x501);
                self->flags |= 0x220;
                actor_set_speed(0x1e000, 0, random_next(), self);
                self->x = self->dx - 0x420000;
                self->y = 0;
                self->z = self->dz + 0x640000;
            }
        }
        return 0;
    }
    self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 62);
    actor_reset_info(self);
    self->model = &longneck_body_2;
    return self;
}

void longneck_2_collect(Actor *self) {
    item_collect(self, 0x20);
}

/* One of the things: from now on it only lies there. */
void longneck_2_thing(Actor *self) {
    self->dx = 1;
    self->dz = 0;
    item_lie(LEFT_OUT(self));
    self->update = (void *)item_fly;
}

/* Notices when somebody has taken the crystal. */
void longneck_2_crystal_watch(Actor *self) {
    if (((Actor *)my->crystal)->serial != my->crystal_serial) {
        g_longneck_talks++;
        actor_remove(self);
    }
}

void longneck_2_remove(Actor *self) {
    actor_remove(self);
}

