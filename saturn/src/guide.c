#include "saturn.h"
/* The guide of the training dungeon: the Coffin Man's voice, which explains the game on the first floors. The PlayStation version has three lessons instead
 * (../../src/floor/trn00.c and so on); its disc still has an older form of this file, unused (../../src/floor/train.c). What he says is a list of 23 texts in the same
 * words as everywhere (../../include/script.h); here is what the list asks for and does. 0 = yes, as in all lists. */

typedef struct Guide {
    ACTOR_HEAD(Guide)
    u8 told, pause, unused_62, chosen;  /* 0x60 */
} Guide;
typedef struct {
    u8 unused_000[0x448];
    u8 guide_told[4];           /* one bit for each text; in the saved game, so nothing is said twice */
    u8 unused_44c[0x368];
    s16 hp;                     /* 0x7b4 */
    u16 hp_max;
    s16 vt;
} State;
#define STOMACH_ACHE 0x10000000

extern State g_state;
extern Script guide_scripts;
extern u16 bag_has_kind(s32 kind);
extern void actor_remove(void *actor);
void guide(Guide *self);

#define TOLD(name, note, bit)                                                                                   \
    void name(Guide *self) {                                                                                    \
        g_state.guide_told[note] |= bit;                                                                        \
        self->told++;                                                                                           \
    }

Guide *guide_make(void) {
    Guide *self = actor_add(guide, 1, 0);
    if (self == 0) {
        return 0;
    }
    self->pause = 4;
    return self;
}

TOLD(guide_told_1, 0, 0x1)

/* On each floor only the first line that fits. */
s32 guide_first_here(Guide *self) {
    if (self->told == 0) {
        if (self->chosen == 0) {
            self->chosen = 1;
            return 0;
        }
    }
    return 1;
}

TOLD(guide_told_2, 2, 0x1)
TOLD(guide_told_3, 2, 0x2)
TOLD(guide_told_4, 2, 0x4)
TOLD(guide_told_5, 2, 0x8)
TOLD(guide_told_6, 2, 0x10)
TOLD(guide_told_7, 2, 0x20)
TOLD(guide_told_8, 2, 0x40)
TOLD(guide_told_9, 2, 0x80)
TOLD(guide_told_10, 3, 0x1)
TOLD(guide_told_11, 3, 0x2)
TOLD(guide_told_12, 0, 0x2)
TOLD(guide_told_13, 0, 0x4)
TOLD(guide_told_14, 0, 0x8)
TOLD(guide_told_15, 0, 0x10)

s32 guide_no_sword(void) {
    if (bag_has_kind(0x100)) {
        return 0;
    }
    return 1;
}

TOLD(guide_told_16, 0, 0x20)

s32 guide_no_coat(void) {
    if (bag_has_kind(0x300)) {
        return 0;
    }
    return 1;
}

TOLD(guide_told_17, 0, 0x40)
TOLD(guide_told_18, 0, 0x80)

s32 guide_player_hurt(void) {
    if (g_state.hp_max / 3 > g_state.hp) {
        return 0;
    }
    return 1;
}

TOLD(guide_told_19, 1, 0x1)

s32 guide_player_tired(void) {
    if (g_state.vt <= 20) {
        return 0;
    }
    return 1;
}

TOLD(guide_told_20, 1, 0x2)

s32 guide_player_strange(void) {
    if (g_player.flags & 0x7f000000) {
        return 0;
    }
    return 1;
}

TOLD(guide_told_21, 1, 0x4)

s32 guide_player_ache(void) {
    if (g_player.flags & STOMACH_ACHE) {
        return 0;
    }
    return 1;
}

TOLD(guide_told_22, 1, 0x8)

s32 guide_player_hungry(void) {
    if (g_state.vt <= 30) {
        return 0;
    }
    return 1;
}

TOLD(guide_told_23, 1, 0x10)

s32 guide_told_nothing(Guide *self) {
    self->told++;
    return 1;
}

/* Nobody sees him: he waits a moment, says his line and is gone. */
void guide(Guide *self) {
    if (self->pause) {
        self->pause--;
        return;
    }
    if (self->told) {
        actor_remove(self);
    }
    actor_run_script(self, guide_scripts);
}
