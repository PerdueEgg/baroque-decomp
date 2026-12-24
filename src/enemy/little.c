#include "creature.h"

/* Number 76: the Little, the angel parasites that are nothing but pain and serve as shots for the angel gun. TURO shows them between two
 * tries, BF14 and BF15 have their voices. */

extern __declspec(data) s32 *little_1_scripts[];
extern __declspec(data) u8 little_picture_layer[];
extern __declspec(data) s32 *little_2_scripts[];
extern __declspec(data) u8 g_worker_4_core_broken;
extern __declspec(data) u8 g_worker_4_core_broken_before;
extern __declspec(data) u8 g_little_text;
extern __declspec(data) u8 g_little_made;
typedef struct Wanted { u16 kind; u8 rest[10]; } Wanted;
extern Wanted g_wanted[8];
extern void picture_layer_start(POLY_FT4 *quads);
void little_1(Actor *self);
Actor *little_1_make(void);
void little_2(Actor *self);
Actor *little_2_make(void);

void little_1(Actor *self) {
    actor_run_script(self, little_1_scripts);
}

Actor *little_1_make(void) {
    Actor *self;
    ActorInfo *info;
    u16 n;
    if (g_worker_4_core_broken_before) {
        return 0;
    }
    picture_layer_start((void *)(little_picture_layer));
    self = actor_add(little_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 76);
    actor_reset_info(self);
    self->flags |= 0x1000;
    for (n = 0; n < 8; n++) {
        if (g_wanted[n].kind == 0) {
            info = actor_info(self);
            g_wanted[n].kind = 0x4c;
            info->id = n << 10;
        }
    }
    return self;
}

void little_2(Actor *self) {
    actor_run_script(self, little_2_scripts);
}

Actor *little_2_make(void) {
    Actor *self;
    if (g_worker_4_core_broken) {
        return 0;
    }
    if (g_little_text == 0) {
        return 0;
    }
    self = actor_add(little_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 76);
    actor_reset_info(self);
    self->flags |= 0x1002;
    (*(u8 *)((u8 *)self + 0x5d)) = (u8)g_little_made;
    g_little_made++;
    return self;
}

