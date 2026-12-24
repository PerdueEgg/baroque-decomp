#include "creature.h"

/* Number 55: the player's twin brother, who died when the two were separated. He appears on BF01 and speaks of what they were to each
 * other. bf01.c has his scenes. */

extern __declspec(data) s32 *brother_scripts[];
extern __declspec(data) u8 brother_picture_layer[];
extern __declspec(data) u8 g_brother_met_flags;
typedef struct Wanted { u16 kind; u8 rest[10]; } Wanted;
extern Wanted g_wanted[8];
extern void picture_layer_start(POLY_FT4 *quads);
void brother(Actor *self);
Actor *brother_make(void);

void brother(Actor *self) {
    actor_run_script(self, brother_scripts);
}

Actor *brother_make(void) {
    Actor *self;
    ActorInfo *info;
    u16 n;
    if (g_brother_met_flags & 0x80) {
        return 0;
    }
    picture_layer_start((void *)(brother_picture_layer));
    self = actor_add(brother, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x37);
    actor_reset_info(self);
    self->flags |= 0x1000;
    for (n = 0; n < 8; n++) {
        if (g_wanted[n].kind == 0) {
            info = actor_info(self);
            g_wanted[n].kind = 0x37;
            info->id = n << 10;
        }
    }
    return self;
}

