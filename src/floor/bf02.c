#include "creature.h"

/* Only in BF02: how the floor begins, water, a flat gate, and Eliza. Most of the calls here answer her conversations: 0 =
 * this text now, 1 = not this one. */

CREATURE(Thing, u8 pad58; u8 leg; u8 last_leg; u8 walks; u8 talks; u8 pad5d; u16 pad5e; u8 rises_left; u8 has_heard; u16 pad62; u8 insulted; u8 fades; u8 comes_back;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padh00[0x32]; u16 falls; };
} Own;
#define own ((Own *)self)

extern void square_draw_here(Actor *self);
void gate_flat_update();
void gate_flat_begin(SmallEffect *self);
extern void item_collect(Actor *self, s16 squares);
void bf02_collect_within_32(Actor *self);
extern Actor *archangel_1_make(void);
extern __declspec(data) u8 bf02_things[];
extern __declspec(data) s32 *bf02_hopper_scripts[];
extern __declspec(data) s32 *bf02_wheel_scripts[];
extern __declspec(data) u16 g_pad_pressed;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_eliza_told_04;
extern __declspec(data) u8 g_eliza_met_in_try;
extern __declspec(data) u8 g_eliza_mood;
extern __declspec(data) u8 g_eliza_state;
extern __declspec(data) u8 g_eliza_turn;
extern s32 bag_has_kind(u16 id);
extern void colors_set(s32 changed);
extern void water_wave(Actor *self);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
void bf02_start(void);
SmallEffect *bf02_water_make(void);
void bf02_hopper(Actor *self);
void bf02_wheel(Actor *self);
void bf02_remove(Actor *self);
s32 eliza_met_before(Actor *self);
s32 eliza_is_near_or_spoke(Actor *self);
s32 eliza_has_heard(Actor *self);
void eliza_promise_kept(void);
void eliza_leave_a(Actor *self, s32 more);
s32 eliza_without_crystal(Actor *self);
void eliza_leave_b(Actor *self, s32 more);
void eliza_leave_c(Actor *self, s32 more);
void eliza_heard(Actor *self);
void eliza_talk_counted_a(Actor *self);
void eliza_talk_counted_b(Actor *self);
void eliza_set_out(Actor *self);
s32 eliza_not_threatened_with_weapon(Actor *self);
s32 eliza_not_struck_with_hands(Actor *self);
s32 eliza_not_shot(Actor *self);
s16 eliza_not_given_crystal(Actor *self);
void eliza_leave_d(Actor *self, s32 more);
void eliza_leave_e(Actor *self, s32 more);
s32 eliza_walk_ended(Actor *self);

void bf02_start(void) {
    s32 which;
    room_take(0, 0);
    room_take(1, 0);
    if (g_tries) {
        which = 1;
    } else {
        which = 0;
    }
    room_take(2, which);
    rooms_add_things(bf02_things, 5);
    if (g_game_flags & 0x400000) {
        which = 1;
    } else {
        which = 0;
    }
    colors_set(which);
    archangel_1_make();
}

SmallEffect *bf02_water_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(water_wave);
    do {

    } while (effect == 0);
    effect->pushed[0][0] = (u8)(random_next() >> 0xc);
    effect->pushed[0][1] = (u8)(random_next() >> 0xc);
    effect->pushed[0][2] = (u8)(random_next() >> 0xc);
    effect->pushed[0][3] = ((random_next() >> 0xc) & 3) + 2;
    return effect;
}

void gate_flat_begin(SmallEffect *self) {
    self->shape = g_floor->shapes[self->flags & 0xff];
    self->update = (void *)gate_flat_update;
    gate_flat_update(self);
}

void gate_flat_update(Actor *self) {
    if (own->falls == 1) {
        self->y += 0x1666;
        if (self->y > 0) {
            self->y = 0;
            own->falls = 0;
            self->dx = 0;
        }
    }
    square_draw_here(self);
}

void bf02_hopper(Actor *self) {
    actor_run_script(self, bf02_hopper_scripts);
}

void bf02_wheel(Actor *self) {
    actor_run_script(self, bf02_wheel_scripts);
}

void bf02_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf02_remove(Actor *self) {
    actor_remove(self);
}

/* When she knows the player already, she sets out along her path. */
s32 eliza_met_before(Actor *self) {
    if (my->last_leg) {
        return 1;
    }
    if (my->walks) {
        return 1;
    }
    if (g_eliza_state) {
        my->walks = 1;
        my->leg = 0;
        my->last_leg = 1;
        return 1;
    }
    return 0;
}

s32 eliza_is_near_or_spoke(Actor *self) {
    if ((my->rises_left != 0) || (my->fades != 0)) {
        return 1;
    }
    if (actor_distance(self, g_actors) < 0x80000) {
        return 1;
    }
    if (my->talks) {
        return 1;
    }
    return 0;
}

s32 eliza_has_heard(Actor *self) {
    if ((my->rises_left != 0) || (my->fades != 0)) {
        return 1;
    }
    if (my->has_heard) {
        return 1;
    }
    return 0;
}

void eliza_promise_kept(void) {
    g_eliza_state |= 1;
    g_eliza_told_04 |= 1;
}

/* She rises for 20 frames, then fades. The five differ in what she remembers. */
void eliza_leave_a(Actor *self, s32 unused) {
    g_eliza_mood |= 8;
    self->flags |= 0x1000;
    my->rises_left = 0x14;
    sound_play(0xaa20, 0, (s32)self);
}

s32 eliza_without_crystal(Actor *self) {
    if (my->rises_left) {
        return 1;
    }
    if (my->fades) {
        return 1;
    }
    if (bag_has_kind(3584)) {
        return 1;
    }
    return 0;
}

void eliza_leave_b(Actor *self, s32 unused) {
    g_eliza_mood |= 0x10;
    self->flags |= 0x1000;
    my->rises_left = 0x14;
    sound_play(0xaa20, 0, (s32)self);
}

void eliza_leave_c(Actor *self, s32 unused) {
    g_eliza_mood |= 0x20;
    self->flags |= 0x1000;
    my->rises_left = 0x14;
    sound_play(0xaa20, 0, (s32)self);
}

void eliza_heard(Actor *self) {
    my->has_heard = 1;
}

void eliza_talk_counted_a(Actor *self) {
    (*(u8 *)((u8 *)&g_eliza_mood + 0x1)) |= 2;
    my->talks++;
}

void eliza_talk_counted_b(Actor *self) {
    g_eliza_turn ^= 2;
    my->talks++;
}

void eliza_set_out(Actor *self) {
    g_eliza_met_in_try = (u8)g_tries;
    my->walks = 1;
    my->leg = 0;
    my->last_leg = 1;
}

s32 eliza_not_threatened_with_weapon(Actor *self) {
    u16 weapon;
    if ((my->fades != 0) || (my->rises_left != 0)) {
        return 1;
    }
    if (my->insulted & 1) {
        if (text_get_tile() == 0) {
            my->insulted = (u8)(my->insulted ^ 1);
        }
        return 1;
    }
    if ((g_game_flags & 2) && !(g_pad_pressed & g_state.buttons[0])) {
        if (((weapon = g_weapon) & 0xff00) == 0x200) {
            return 1;
        }
        if (weapon) {
            my->insulted = 1;
            return 0;
        }
    }
    return 1;
}

s32 eliza_not_struck_with_hands(Actor *self) {
    if ((my->fades != 0) || (my->rises_left != 0)) {
        return 1;
    }
    if (my->insulted & 2) {
        if (text_get_tile() == 0) {
            my->insulted = (u8)(my->insulted ^ 2);
        }
        return 1;
    }
    if ((g_game_flags & 2) && !(g_pad_pressed & g_state.buttons[0]) && (g_weapon == 0)) {
        my->insulted = 2;
        return 0;
    }
    return 1;
}

/* Shot with the gun in the same room: she fades and does not come back. */
s32 eliza_not_shot(Actor *self) {
    u8 fades;
    if (((fades = my->fades) != 0) || (my->rises_left != 0) || (my->comes_back != 0)) {
        return 1;
    }
    if (fades & 1) {
        return 1;
    }
    if ((g_game_flags & 2) && !(g_pad_pressed & g_state.buttons[0]) && ((g_weapon & 0xff00) == 0x200) && (same_room(self, g_actors) != 0xffff)) {
        my->walks = 0;
        my->fades |= 1;
        my->comes_back = 0;
        return 0;
    }
    return 1;
}

s16 eliza_not_given_crystal(Actor *self) {
    if (actor_info(self)->item.id == 0xe02) {
        g_eliza_state |= 1;
        g_eliza_told_04 |= 1;
        return 0;
    }
    return 1;
}

void eliza_leave_d(Actor *self, s32 unused) {
    self->flags |= 0x1000;
    my->rises_left = 0x14;
    sound_play(0xaa20, 0, (s32)self);
}

void eliza_leave_e(Actor *self, s32 unused) {
    self->flags |= 0x1000;
    my->rises_left = 0x14;
    sound_play(0xaa20, 0, (s32)self);
}

/* At the end of her path she fades, and comes back in the other place. */
s32 eliza_walk_ended(Actor *self) {
    if (my->leg != 1) {
        return 1;
    }
    if (my->walks) {
        return 1;
    }
    my->fades++;
    my->comes_back++;
    return 1;
}

