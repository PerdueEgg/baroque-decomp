#include "creature.h"

/* The Reaper (Death), number 13: the kinds that come in other places. The rest is in reaper.c. */

CREATURE(ReaperB, u8 wait; u8 turn_wait; u8 has_hit;)
#define my ((ReaperB *)self)

extern void reaper_blade_thrown();
extern void reaper_blade();
extern void reaper_claw_hit(Actor *self);
extern __declspec(data) void *reaper_b_anim[];
extern __declspec(data) Model reaper_b_body;
extern __declspec(data) s32 *reaper_b_scripts[];
Actor *reaper_b_make(void);
void reaper_b(Actor *self);
void reaper_b_walk(Actor *self, s32 more, s32 more_2);
void reaper_b_scythe(Actor *self);
void reaper_b_claw(Actor *self);

Actor *reaper_b_make(void) {
    Actor *self = actor_add(reaper_b, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x27);
    actor_reset_info(self);
    self->model = &reaper_b_body;
    self->flags |= 0x20;
    return self;
}

void reaper_b(Actor *self) {
    actor_run_script(self, reaper_b_scripts);
}

/* Put_Blade */
/* Put_Blade */
void reaper_b_walk(Actor *self, s32 unused, s32 unused_2) {
    sprite_animate(self, reaper_b_anim, 0x4008);
}

/* Attack_Kama */
/* Attack_Kama */
void reaper_b_scythe(Actor *self) {
    Actor *target;
    BigEffect *effect;
    BigEffect *thrown;
    s32 way;
    u16 n;
    TURN_TO_PLAYER(self);
    if (my->wait < 5) {
        actor_walk_to(self, g_actors, 0x6000, 0x80);
    }
    if (--my->wait == 0) {
        target = nearest_target(self, 0x6e000, 0x2800, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[53], 0);
            actor_hit(self, target, 0x28000, (s32)self->angle, 0x12000);
            sound_play(0x113, 0, (s32)self);
            way = direction_to(self, g_actors) << 4;
            for (n = 0; n < 5; n++) {
                effect = big_effect_add(self, &reaper_blade);
                if (effect) {
                    (*(u32 *)((u8 *)effect + 0x60)) = n;
                    (*(s32 *)((u8 *)effect + 0x78)) = way;
                }
            }
            thrown = big_effect_add(self, &reaper_blade_thrown);
            if (thrown) {
                (*(s32 *)((u8 *)thrown + 0x78)) = way;
                thrown->owner = self;
            }
            my->has_hit = 1;
            return;
        }
        sound_play(0xaaa5, 0, (s32)self);
        my->has_hit = 0;
    }
}

/* Attack_Tume */
/* Attack_Tume */
void reaper_b_claw(Actor *self) {
    Actor *target;
    TURN_TO_PLAYER(self);
    if (my->wait < 5) {
        actor_walk_to(self, g_actors, 0x7800, 0x80);
    }
    if (--my->wait == 0) {
        target = nearest_target(self, 0x6e000, 0x2800, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[54], 0);
            actor_hit(self, target, 0x6e000, -0x1000, 0);
            sound_play(0x1c00, 0, (s32)self);
            reaper_claw_hit(self);
        } else {
            sound_play(0x1c01, 0, (s32)self);
        }
    }
    if (self->turn.y) {
        if (--my->turn_wait == 0) {
            self->turn.y = 0;
        }
    }
}

