#include "creature.h"

/* Only in BF19: how the floor begins. */

extern __declspec(data) u8 bf19_things[];
extern __declspec(data) u8 g_koriel_which;
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
void bf19_start(void);

/* One room is only there while the tenth Koriel is. */
void bf19_start(void) {
    s32 take;
    if (g_koriel_which == 0xa) {
        take = 1;
    } else {
        take = 0;
    }
    room_take(0, take);
    rooms_add_things(bf19_things, 6);
}

