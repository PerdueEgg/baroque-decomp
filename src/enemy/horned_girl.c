#include "creature.h"

/* Number 63: 角女, the Horned Girl. The second leaves her crystal in her place. */

CREATURE(HornedGirl, s32 pad58[2]; s32 crystal; u16 crystal_serial;)
#define my ((HornedGirl *)self)

extern void character_stand_twin__();
extern void longneck_2_float_twin();
extern __declspec(data) Model horned_girl_body_1;
extern __declspec(data) Model horned_girl_body_2;
extern __declspec(data) s32 *horned_girl_2_scripts[];
extern __declspec(data) u8 g_horned_girl_crystal_shown;
extern __declspec(data) u8 g_horned_girl_crystal_out;
extern __declspec(data) u8 g_horned_girl_holds;
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
Actor *horned_girl_1_make(void);
Actor *horned_girl_2_make(void);
void horned_girl_2(Actor *self);
void horned_girl_2_crystal_watch(Actor *self);

Actor *horned_girl_1_make(void) {
    Actor *self = actor_add(character_stand_twin__, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 63);
    actor_reset_info(self);
    self->model = &horned_girl_body_1;
    g_horned_girl_holds = 0;
    return self;
}

Actor *horned_girl_2_make(void) {
    Actor *self;
    Actor *crystal;
    if (g_horned_girl_crystal_shown & 0x80) {
        if (g_horned_girl_crystal_out) {
            return 0;
        }
        crystal = actor_add(longneck_2_float_twin, 0xf, 0);
        if (crystal) {
            item_make(crystal, 3590);
            crystal->x = -0x340000;
            crystal->y = -0x28000;
            crystal->z = 0x740000;
            item_lie(crystal);
            crystal->update = (void *)longneck_2_float_twin;
            crystal->dy = 0xccc;
        }
        return 0;
    }
    g_horned_girl_holds = 0;
    self = actor_add(horned_girl_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 63);
    actor_reset_info(self);
    self->model = &horned_girl_body_2;
    return self;
}

void horned_girl_2(Actor *self) {
    actor_run_script(self, horned_girl_2_scripts);
}

void horned_girl_2_crystal_watch(Actor *self) {
    if (((Actor *)my->crystal)->serial != my->crystal_serial) {
        g_horned_girl_crystal_out |= 1;
        actor_remove(self);
    }
}

