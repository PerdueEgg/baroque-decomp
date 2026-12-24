#include "creature.h"

/* What several conversations ask. 0 = this text now, 1 = not this one. */

extern __declspec(data) s16 g_vt;
s32 vt_is_low_after_text(void);
s32 bag_lacks_heart_after_text(void);
s32 bag_has_heart_after_text(void);
s32 no_enemy_near_player(s32 self);

s32 bag_lacks_heart_after_text(void) {
    if (text_get_tile()) {
        return 1;
    }
    if (bag_has_kind(0x500)) {
        return 0;
    }
    return 1;
}

s32 bag_has_heart_after_text(void) {
    if (text_get_tile()) {
        return 1;
    }
    if (bag_has_kind(0x500)) {
        return 1;
    }
    return 0;
}

s32 no_enemy_near_player(s32 self) {
    Actor *next;
    Actor *other;
    other = &g_actors[1];
loop_1:
    if (((u32)self != (u32)other) && !(other->flags & 0x1000) && (other->model != 0) && (actor_kind(other) < 0x32) && (actor_distance(other, g_actors) < 0x80001)) {
        return 1;
    }
    next = other + 1;
    other = next;
    if ((u32)next >= (u32)&g_actors[15]) {
        return 0;
    }
    goto loop_1;
}

s32 vt_is_low_after_text(void) {
    if (text_get_tile()) {
        return 1;
    }
    if (g_vt < 0xb) {
        return 0;
    }
    return 1;
}
