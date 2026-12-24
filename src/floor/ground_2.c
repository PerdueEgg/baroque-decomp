#include "creature.h"
#include "story.h"
extern void gift_fly_after(Actor *self);

/* What the towns (GROUND) share, second part: what the talks ask (0 = this text now, 1 = not this one), and what the
 * characters there give back. Where an item is asked for by _b, _c or _d, it is noted as well that this character has seen it.
 * */

CREATURE(Thing, u8 wait; u8 pad59; u16 pad5a; union { s32 from; struct { u8 swelling; u8 end5d; u16 end5e; }; };)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padc00[0x5c]; s8 wait_s8; };
} Own;

extern void gift_fly_after_twin();
extern void gift_fly_after(Actor *self);
extern __declspec(data) u8 longneck_animate_anim_1[];
extern __declspec(data) u16 ground_2_kind_texts[];
extern __declspec(data) u8 longneck_1_anim_2[];
s32 ground_bag_lacks_heart_seed(void);
s32 longneck_early_or_heart(void);
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_death_region;
extern __declspec(data) u8 g_brother_seen;
extern __declspec(data) u8 g_mind_reader_told_04;
extern __declspec(data) u16 g_mind_reader_met_in_try;
extern __declspec(data) u16 g_sentry_talks;
extern __declspec(data) u8 g_sentry_crystal_shown;
extern __declspec(data) u8 g_longneck_told_04;
extern __declspec(data) u8 g_longneck_told_07;
extern __declspec(data) u8 g_longneck_fluid_shown;
extern __declspec(data) u8 g_longneck_crystal_taken;
extern __declspec(data) u16 g_longneck_buried_in_try;
extern __declspec(data) u8 g_longneck_told_04_before;
extern __declspec(data) u8 g_longneck_told_07_before;
extern __declspec(data) u8 g_longneck_buried_before;
extern __declspec(data) u16 g_horned_girl_talks;
extern __declspec(data) u8 g_horned_girl_told_04;
extern __declspec(data) u8 g_horned_girl_crystal_shown;
extern __declspec(data) u8 g_horned_girl_holds;
extern __declspec(data) u8 g_bagged_one_crystal;
extern __declspec(data) u8 g_bagged_one_crystal_shown;
extern __declspec(data) u8 g_little_scene_try;
extern s32 actor_animate(Actor *actor, s32 list);
extern s32 bag_has(u16 id);
extern s32 bag_has_kind(u16 id);
extern void death_start(Actor *actor);
extern void bagged_one_1_crystal(Actor *self);
extern __declspec(data) s32 g_story_flags;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
void longneck_note_buried(void);
s16 ground_is_not_culture_fluid(Actor *self);
s32 ground_is_not_angelic_rifle(Actor *self);
s32 longneck_told_nothing_4(void);
s32 longneck_wants_heart(Actor *self);
s32 ground_is_not_heart_seed(Actor *self);
s32 ground_is_no_crystal(Actor *self);
s32 ground_bag_lacks_rifle(void);
s32 longneck_give_back(Actor *self);
void longneck_animate(Actor *self);
s32 horned_girl_holds_nothing(void);
void horned_girl_lets_go(void);
s32 horned_girl_note_told(void);
s32 died_low_in_tower_b(void);
s32 horned_girl_give_back(Actor *self);
s32 horned_girl_wait(Actor *self);
s32 ground_is_not_bone_lust(Actor *self);
s16 ground_is_not_crystal_koriel_b(Actor *self);
s32 ground_is_not_crystal_longneck_b(Actor *self);
s32 story_or_not_low_in_tower(void);
s32 little_scene_not_last_time(void);
s32 has_not_died_yet(void);
s32 ground_bag_lacks_culture_fluid(void);
void horned_girl_gift_update(Actor *self);
s32 ground_bag_lacks_heart(void);
s32 ground_bag_lacks_bone(void);
s32 ground_is_not_crystal_longneck_c(Actor *self);
s32 mind_reader_not_heard_of(void);
s32 longneck_tells_of_mind_reader(void);
s32 mind_reader_met_last_time(void);
s32 died_below_with_story(void);
s32 ground_is_not_crystal_boxbearer_b(Actor *self);
void bagged_one_give_crystal(Actor *self);
s32 bagged_one_give_back(Actor *self);
s32 ground_is_not_bone_faster_steps(Actor *self);
s32 ground_is_not_winged_insect(Actor *self);
s32 longneck_is_there(void);
s32 tried_and_died_from_4(void);
s32 tried_and_died_below_3(void);
s32 ground_is_not_crystal_longneck_d(Actor *self);
s32 ground_is_not_crystal_koriel_c(Actor *self);
s32 ground_is_not_crystal_bagged_one_b(Actor *self);
s32 ground_is_not_crystal_horned_girl_b(Actor *self);
void sentry_throw_back(Actor *self);

s32 ground_bag_lacks_heart_seed(void) {
    if (bag_has(0x501)) {
        return 0;
    }
    return 1;
}

s32 longneck_early_or_heart(void) {
    if ((u16)g_tries < 3) {
        return 1;
    }
    if (bag_has_kind(0x500)) {
        return 1;
    }
    return 0;
}

void longneck_note_buried(void) {
    g_longneck_buried_in_try = g_tries;
}

s16 ground_is_not_culture_fluid(Actor *self) {
    if (actor_info(self)->item.id == 0x817) {
        g_longneck_fluid_shown |= 0x48;
        return 0;
    }
    return 1;
}

s32 ground_is_not_angelic_rifle(Actor *self) {
    if (actor_info(self)->item.id == 0x201) {
        return 0;
    }
    return 1;
}

s32 longneck_told_nothing_4(void) {
    if ((g_longneck_told_04 & 4) || (g_longneck_told_04_before & 2) || (g_longneck_told_04_before & 8) || (g_longneck_told_04_before & 0x10)) {
        return 0;
    }
    return 1;
}

s32 longneck_wants_heart(Actor *self) {
    ActorInfo *info;
    info = actor_info(self);
    if ((longneck_told_nothing_4() == 0) && (info->item.id == 0x501)) {
        return 1;
    }
    return 0;
}

s32 ground_is_not_heart_seed(Actor *self) {
    if (actor_info(self)->item.id == 0x501) {
        return 0;
    }
    return 1;
}

s32 ground_is_no_crystal(Actor *self) {
    if ((actor_info(self)->item.id & 0xff00) == 0xe00) {
        return 0;
    }
    return 1;
}

s32 ground_bag_lacks_rifle(void) {
    if (bag_has_kind(0x200)) {
        return 0;
    }
    return 1;
}

/* When it has been told so, a heart seed comes back as flesh. */
s32 longneck_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    ActorInfo *info_made;
    u16 n;
    info = actor_info(self);
    made = actor_add(gift_fly_after, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        made->flags |= 0x220;
        made->x = self->x;
        made->y = self->y - 0x23000;
        made->z = self->z;
        info_made = actor_info(made);
        if ((longneck_told_nothing_4() == 0) && (info->item.id == 0x501)) {
            info_made->item.id = 0x603;
        } else {
            for (n = 0; n < 44; n++) {
                ((u8 *)&info_made->item)[n] = ((u8 *)&info->item)[n];
            }
        }
        made->done[0] = 0xf;
    }
    return 1;
}

void longneck_animate(Actor *self) {
    if (my->swelling & 0x80) {
        actor_animate(self, (s32)longneck_1_anim_2);
        return;
    }
    actor_animate(self, (s32)longneck_animate_anim_1);
}

s32 horned_girl_holds_nothing(void) {
    g_horned_girl_holds = 0;
    return 0;
}

void horned_girl_lets_go(void) {
    g_horned_girl_holds &= 0xfd;
}

s32 horned_girl_note_told(void) {
    g_horned_girl_told_04 |= 1;
    return 1;
}

s32 died_low_in_tower_b(void) {
    if ((g_death_region & 0xff00) != 0x100) {
        return 1;
    }
    if ((g_death_region & 0xff) < 3) {
        return 0;
    }
    return 1;
}

s32 horned_girl_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    ActorInfo *info;
    u16 id;
    u16 n;
    if (!(self->flags & 0x400)) {
        return 1;
    }
    info_own = actor_info(self);
    made = actor_add(horned_girl_gift_update, 0xf, 0);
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
        made->own5c = (s32)self;
    }
    if ((id = info_own->item.id) == 0xc0c) {
        return 1;
    }
    if ((id != 0xe07) && ((id & 0xff00) == 0xe00)) {
        return 1;
    }
    g_horned_girl_talks = 0;
    g_horned_girl_holds |= 3;
    return 0;
}

s32 horned_girl_wait(Actor *self) {

    if (g_horned_girl_holds != 1) {
        return 1;
    }
    if (my->wait) {
        my->wait--;
        return 1;
    }
    g_horned_girl_holds = 0;
    return 0;
}

s32 ground_is_not_bone_lust(Actor *self) {
    if (actor_info(self)->item.id == 0xc0c) {
        return 0;
    }
    return 1;
}

s16 ground_is_not_crystal_koriel_b(Actor *self) {
    if (actor_info(self)->item.id == 0xe03) {
        g_brother_seen |= 1;
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_longneck_b(Actor *self) {
    if (actor_info(self)->item.id != 0xe01) {
        return 1;
    }
    g_horned_girl_crystal_shown |= 1;
    return 0;
}

s32 story_or_not_low_in_tower(void) {
    if (!(g_story_flags & STORY_DIED)) {
        return 1;
    }
    if ((g_death_region & 0xff00) != 0x100) {
        return 1;
    }
    if ((g_death_region & 0xff) < 3) {
        return 0;
    }
    return 1;
}

s32 little_scene_not_last_time(void) {
    if ((g_little_scene_try != 0) && ((g_little_scene_try + 1) == g_tries)) {
        return 0;
    }
    return 1;
}

s32 has_not_died_yet(void) {
    if (g_story_flags & STORY_DIED) {
        return 0;
    }
    return 1;
}

s32 ground_bag_lacks_culture_fluid(void) {
    if (bag_has(0x817)) {
        return 0;
    }
    return 1;
}

void horned_girl_gift_update(Actor *self) {
    my->wait--;
    if (my->wait == 0) {
        g_horned_girl_holds &= 0xfd;
        (*(s8 *)((u8 *)my->from + 0x58)) = 0x14;
        actor_set_speed(0x7000, 0, (s16)(((direction_to(self, g_actors) + 0x50) & 0xff) * 0x10), self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
}

s32 ground_bag_lacks_heart(void) {
    if (bag_has_kind(0x500)) {
        return 0;
    }
    return 1;
}

s32 ground_bag_lacks_bone(void) {
    if (bag_has_kind(3072)) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_longneck_c(Actor *self) {
    if (actor_info(self)->item.id != 0xe01) {
        return 1;
    }
    g_bagged_one_crystal_shown |= 1;
    return 0;
}

s32 mind_reader_not_heard_of(void) {
    if ((g_longneck_told_07 & 0x20) || (g_mind_reader_told_04 & 4)) {
        return 0;
    }
    return 1;
}

s32 longneck_tells_of_mind_reader(void) {
    if (!(g_longneck_told_07_before & 0x20)) {
        return 0;
    }
    if (g_mind_reader_told_04 & 4) {
        return 0;
    }
    return 1;
}

s32 mind_reader_met_last_time(void) {
    if (((g_mind_reader_met_in_try + 1) & 0xffff) == g_tries) {
        return 0;
    }
    return 1;
}

s32 died_below_with_story(void) {
    if ((g_death_region & 0xff00) != 0x200) {
        return 1;
    }
    if (g_story_flags & STORY_DIED) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_boxbearer_b(Actor *self) {
    if (actor_info(self)->item.id != 0xe07) {
        return 1;
    }
    return 0;
}

void bagged_one_give_crystal(Actor *self) {
    Actor *made;
    made = actor_add(bagged_one_1_crystal, 0xf, 0);
    if (made) {
        item_make(made, 3588);
        made->x = self->x;
        made->y = -0x28000;
        made->z = self->z;
        item_lie(made);
        made->update = (void *)bagged_one_1_crystal;
        made->dy = 0xccc;
        made->scale_x = 0;
        made->scale_y = 0;
        made->scale_z = 0;
        ((Own *)made)->wait_s8 = 0x14;
    }
    g_bagged_one_crystal |= 0x80;
    self->flags |= 0x1000;
    self->update = (void *)death_start;
}

s32 bagged_one_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    ActorInfo *info;
    u16 id;
    u16 n;
    info_own = actor_info(self);
    made = actor_add(gift_fly_after_twin, 0xf, 0);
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
        made->done[0] = 0x1e;
    }
    if (((id = info_own->item.id) != 0xe01) && (id != 0xe07)) {
        text_start((void *)(ground_2_kind_texts[(((s32)(id & 0xff00) >> 8) - 1)] + 0x801b6800), 65535, 0x13, 2, 0, 1, 90);
        self->flags &= ~0x700;
    }
    return 1;
}

s32 ground_is_not_bone_faster_steps(Actor *self) {
    if (actor_info(self)->item.id != 0xc0f) {
        return 1;
    }
    return 0;
}

s32 ground_is_not_winged_insect(Actor *self) {
    if (actor_info(self)->item.id != 0xd15) {
        return 1;
    }
    return 0;
}

s32 longneck_is_there(void) {
    if ((g_longneck_crystal_taken & 0x80) || (g_longneck_buried_before & 8)) {
        return 0;
    }
    return 1;
}

s32 tried_and_died_from_4(void) {
    if ((u16)g_tries < 2) {
        return 1;
    }
    if ((g_death_region & 0xff00) != 0x100) {
        return 1;
    }
    if ((g_death_region & 0xff) >= 4) {
        return 0;
    }
    return 1;
}

s32 tried_and_died_below_3(void) {
    if ((u16)g_tries < 2) {
        return 1;
    }
    if ((g_death_region & 0xff00) != 0x100) {
        return 1;
    }
    if (!(g_story_flags & STORY_DIED)) {
        return 1;
    }
    if ((g_death_region & 0xff) < 3) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_longneck_d(Actor *self) {
    if (actor_info(self)->item.id != 0xe01) {
        return 1;
    }
    g_sentry_crystal_shown |= 1;
    return 0;
}

s32 ground_is_not_crystal_koriel_c(Actor *self) {
    if (actor_info(self)->item.id != 0xe03) {
        return 1;
    }
    return 0;
}

s32 ground_is_not_crystal_bagged_one_b(Actor *self) {
    if (actor_info(self)->item.id != 0xe04) {
        return 1;
    }
    return 0;
}

s32 ground_is_not_crystal_horned_girl_b(Actor *self) {
    if (actor_info(self)->item.id != 0xe06) {
        return 1;
    }
    return 0;
}

/* The sentry pushes the player away and does not talk any more. */
void sentry_throw_back(Actor *self) {
    sound_play(0x12e, 0, 0);
    actor_hit(self, g_actors, 0, (s32)(s16)((direction_to(self, g_actors) << 4) | 0xc000), 0xc000);
    g_sentry_talks |= 0x8000;
}

