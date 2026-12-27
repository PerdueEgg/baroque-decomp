#include "globals.h"

/* Status effects: bits 24 to 30 of an actor's flags, each with its own countdown. */

extern __declspec(data) u16 g_player_status_time[6];
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) s16 g_player_attack, g_player_defence;
extern __declspec(data) u16 g_base_attack, g_base_defence;
extern u8 g_say_state_ends[], g_say_grotesque_has[], g_say_name_only[];
extern u16 effects_that_work(Actor *actor, u16 effects);
extern void bubbles_start(Actor *actor, s32 a1);
extern s16 g_confusion;
extern __declspec(data) u8 g_protection[7];          /* 0x800c05e9: 10 = safe from it */
extern __declspec(data) s32 g_light;                 /* 0x8010c9e8 */
extern u8 g_say_state_avoided[];
extern void shield_start(Actor *actor);
extern s32 status_try_stomach_ache(Actor *actor);          /* world.c */
s32 status_try_paralyse(Actor *actor);
s32 status_try_confuse(Actor *actor);
s32 status_try_poison(Actor *actor);
s32 status_try_darken(Actor *actor);
s32 status_try_lust(Actor *actor);
s32 status_try_exhaust(Actor *actor);
void status_change_light(void);
extern u16 player_values_update(void);
#define QUIET 0x20      /* in g_game_flags: no messages */

void status_remove(Actor *actor, u32 flags) {
    ActorInfo *info;
    actor->flags &= ~flags;
    if (actor == &g_player) {
        if (flags & PARALYSED) {
            g_player_status_time[0] = 0;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_state_ends, 0, 0x801c1062);
            }
        }
        if (flags & CONFUSED) {
            g_player_status_time[1] = 0;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_state_ends, 0, 0x801c1066);
            }
        }
        if (flags & POISONED) {
            g_player_status_time[2] = 0;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_state_ends, 0, 0x801c106c);
            }
        }
        if (flags & IN_DARKNESS) {
            g_player_status_time[3] = 0;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_state_ends, 0, 0x801c1070);
            }
        }
        if (flags & STOMACH_ACHE) {
            if (g_player_attack < g_base_attack) {
                g_player_attack = g_base_attack;
            }
            if (g_player_defence < g_base_defence) {
                g_player_defence = g_base_defence;
            }
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_state_ends, 0, 0x801c1082);
            }
        }
        if (flags & IN_LUST) {
            g_player_status_time[4] = 0;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_state_ends, 0, 0x801c1076);
            }
        }
        if (flags & EXHAUSTED) {
            g_player_status_time[5] = 0;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_state_ends, 0, 0x801c107c);
            }
        }
        status_change_light();
        player_values_update();
        return;
    }
    info = actor_info(actor);
    if (flags & PARALYSED) {
        info->status_time[0] = 0;
    }
    if (flags & CONFUSED) {
        info->status_time[1] = 0;
    }
    if (flags & POISONED) {
        info->status_time[2] = 0;
    }
    if (flags & IN_DARKNESS) {
        info->status_time[3] = 0;
    }
    if (flags & STOMACH_ACHE) {
        info->status_time[4] = 0;
    }
    if (flags & IN_LUST) {
        info->status_time[5] = 0;
    }
    if (flags & EXHAUSTED) {
        info->status_time[6] = 0;
    }
}

/* These try one effect each on somebody; effects_that_work decides whether it works. */

s32 status_try_paralyse(Actor *actor) {
    s32 result = effects_that_work(actor, CAUSES(PARALYSED));
    ActorInfo *info;
    if (result & 0x100) {
        result <<= 16;
        actor->flags |= result;
        if (actor == &g_player) {
            sound_play(0xaa2c, 0, 0);
            g_player_status_time[0] = 200;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_name_only, 0, 0x801c1062);
            }
        } else {
            sound_play(0xaa2c, 0, (s32)actor);
            info = actor_info(actor);
            info->status_time[0] = 200;
            message_show(g_say_grotesque_has, 0, 0x801c1062);
        }
    }
    return result;
}

s32 status_try_confuse(Actor *actor) {
    s32 result = effects_that_work(actor, CAUSES(CONFUSED));
    ActorInfo *info;
    if (result & 0x200) {
        result <<= 16;
        actor->flags |= result;
        if (actor == &g_player) {
            sound_play(0xaa26, 0, 0);
            g_player_status_time[1] = 300;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_name_only, 0, 0x801c1066);
            }
        } else {
            sound_play(0xaa26, 0, (s32)actor);
            info = actor_info(actor);
            info->status_time[1] = 300;
            message_show(g_say_grotesque_has, 0, 0x801c1066);
        }
        g_confusion = 0;
    }
    return result;
}

s32 status_try_poison(Actor *actor) {
    s32 result = effects_that_work(actor, CAUSES(POISONED));
    ActorInfo *info;
    if (result & 0x400) {
        result <<= 16;
        actor->flags |= result;
        if (actor == &g_player) {
            sound_play(0x110, 0, 0);
            g_player_status_time[2] = 1200;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_name_only, 0, 0x801c106c);
            }
        } else {
            sound_play(0x110, 0, (s32)actor);
            info = actor_info(actor);
            info->status_time[2] = 1200;
            bubbles_start(actor, 1);
            message_show(g_say_grotesque_has, 0, 0x801c106c);
        }
    }
    return result;
}

s32 status_try_darken(Actor *actor) {
    s32 result = effects_that_work(actor, CAUSES(IN_DARKNESS));
    ActorInfo *info;
    if (result & 0x800) {
        result <<= 16;
        actor->flags |= result;
        if (actor == &g_player) {
            sound_play(0xaa28, 0, 0);
            g_player_status_time[3] = 1000;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_name_only, 0, 0x801c1070);
            }
        } else {
            sound_play(0xaa28, 0, (s32)actor);
            info = actor_info(actor);
            info->status_time[3] = 1000;
            message_show(g_say_grotesque_has, 0, 0x801c1070);
        }
    }
    return result;
}

s32 status_try_lust(Actor *actor) {
    s32 result = effects_that_work(actor, CAUSES(IN_LUST));
    ActorInfo *info;
    if (result & 0x2000) {
        result <<= 16;
        actor->flags |= result;
        if (actor == &g_player) {
            sound_play(0xaa25, 0, 0);
            g_player_status_time[4] = 1700;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_name_only, 0, 0x801c1076);
            }
        } else {
            sound_play(0xaa25, 0, (s32)actor);
            info = actor_info(actor);
            info->status_time[5] = 1700;
            message_show(g_say_grotesque_has, 0, 0x801c1076);
        }
    }
    return result;
}

s32 status_try_exhaust(Actor *actor) {
    s32 result = effects_that_work(actor, CAUSES(EXHAUSTED));
    ActorInfo *info;
    if (result & 0x4000) {
        result <<= 16;
        actor->flags |= result;
        if (actor == &g_player) {
            sound_play(0x119, 0, 0);
            g_player_status_time[5] = 400;
            if (!(g_game_flags & QUIET)) {
                message_show(g_say_name_only, 0, 0x801c107c);
            }
        } else {
            sound_play(0x119, 0, (s32)actor);
            info = actor_info(actor);
            info->status_time[6] = 400;
            message_show(g_say_grotesque_has, 0, 0x801c107c);
        }
    }
    return result;
}

/* Puts status effects on somebody. An effect the player is fully protected from only gives a message. */
s32 status_add(Actor *actor, u32 flags) {
    s32 result;
    if (actor == &g_player) {
        player_values_update();
        if (!(g_game_flags & QUIET)) {
            if ((flags & PARALYSED) && g_protection[0] == 10) {
                message_show(g_say_state_avoided, 0, 0x801c1062);
            }
            if ((flags & CONFUSED) && g_protection[1] == 10) {
                message_show(g_say_state_avoided, 0, 0x801c1066);
            }
            if ((flags & POISONED) && g_protection[2] == 10) {
                message_show(g_say_state_avoided, 0, 0x801c106c);
            }
            if ((flags & IN_DARKNESS) && g_protection[3] == 10) {
                message_show(g_say_state_avoided, 0, 0x801c1070);
            }
            if ((flags & STOMACH_ACHE) && g_protection[4] == 10) {
                message_show(g_say_state_avoided, 0, 0x801c1082);
            }
            if ((flags & IN_LUST) && g_protection[5] == 10) {
                message_show(g_say_state_avoided, 0, 0x801c1076);
            }
            if ((flags & EXHAUSTED) && g_protection[6] == 10) {
                message_show(g_say_state_avoided, 0, 0x801c107c);
            }
        }
    } else if (actor_info(actor)->shield_time != 0) {
        shield_start(actor);
        flags = 0;
    }
    result = 0;
    if (flags & PARALYSED) {
        result |= status_try_paralyse(actor);
    }
    if (flags & CONFUSED) {
        result |= status_try_confuse(actor);
    }
    if (flags & POISONED) {
        result |= status_try_poison(actor);
    }
    if (flags & IN_DARKNESS) {
        result |= status_try_darken(actor);
    }
    if (flags & STOMACH_ACHE) {
        result |= status_try_stomach_ache(actor);
    }
    if (flags & IN_LUST) {
        result |= status_try_lust(actor);
    }
    if (flags & EXHAUSTED) {
        result |= status_try_exhaust(actor);
    }
    if (actor == &g_player) {
        status_change_light();
    }
    return result;
}

/* Two of the effects show in the light and how far one can see. */
void status_change_light(void) {
    s32 r, g, b;
    if (g_player_status_time[2] != 0) {
        g = g_light;
        r = b = fixed_mul(g, 0xccc);
    } else {
        r = g = b = g_light;
    }
    if (g_player_status_time[3] != 0) {
        scene_set_depth(0, 0x140000);
        scene_set_light(r, g, b, 0x999, 50, 0, 75);
    } else {
        scene_set_depth(0, 0x280000);
        scene_set_light(r, g, b, 0xb33, 140, 0, 225);
    }
}

extern __declspec(data) u8 g_brand;                  /* what the player wears in one place */
extern __declspec(data) u16 g_no_hunger, g_no_tiring, g_overcharged, g_ears_time;
extern __declspec(data) s16 g_hp;
extern u16 g_shield_time, g_sound_wanted;
extern u8 g_say_effect_over[], g_say_ears_free[];
extern __declspec(data) void *g_shield_effect;
extern void hp_add(u16 amount);
extern void hp_take(u16 amount);
extern void cd_volume_normal(void);
extern void health_check(Actor *actor);
extern Actor *shield_end(void);
extern void death_start(Actor *actor);
extern void *effect_add(void *owner, void *update);

/* Counts one of the player's effects down; gone = the last frames are over. */
#define COUNT_DOWN(time, bit)                   \
    if (actor->flags & bit) {                   \
        time -= speed;                          \
        if ((s16)time <= 0) {                   \
            time = 0;                           \
            status_remove(actor, bit);          \
        }                                       \
    }
/* The same for enemies. */
#define COUNT_DOWN_ENEMY(n, bit)                \
    if (actor->flags & bit) {                   \
        if (info->status_time[n]) {             \
            info->status_time[n]--;             \
        } else {                                \
            status_remove(actor, bit);          \
        }                                       \
    }

/* Once a frame: every status effect runs out in time. */
void status_update(Actor *actor) {
    if (!actor_is_alive(actor)) {
        return;
    }
    if (actor == g_actors) {
        u16 speed;
        u16 ended;
        if (g_brand == 0x16) {
            speed = 2;
        } else {
            speed = 1;
        }
        COUNT_DOWN(g_player_status_time[0], 0x1000000)
        COUNT_DOWN(g_player_status_time[1], 0x2000000)
        if (actor->flags & POISONED) {
            g_player_status_time[2] -= speed;
            if ((s16)g_player_status_time[2] <= 0) {
                g_player_status_time[2] = 0;
                status_remove(actor, POISONED);
                hp_add(0);
            } else if (!(g_player_status_time[2] & 0x3f) && g_overcharged == 0 && g_shield_time == 0) {
                hp_take(1);
                if (g_hp == 0) {
                    actor->flags |= 0x1000;
                    health_check(actor);
                    if (actor->flags & 0x1000) {
                        return;
                    }
                }
            }
        }
        COUNT_DOWN(g_player_status_time[3], 0x8000000)
        COUNT_DOWN(g_player_status_time[4], 0x20000000)
        COUNT_DOWN(g_player_status_time[5], 0x40000000)
        if (g_no_hunger) {
            g_no_hunger--;
            if (g_no_hunger < 50 && !((g_no_hunger + 10) & 15)) {
                sound_play(0xaab7, 0, 0);
            }
            if (g_no_hunger == 0) {
                message_show(g_say_effect_over, 0, 0x801c373a);
            }
        }
        if (g_no_tiring) {
            g_no_tiring--;
            if (g_no_tiring < 50 && !((g_no_tiring + 10) & 15)) {
                sound_play(0xaab7, 0, 0);
            }
            if (g_no_tiring == 0) {
                message_show(g_say_effect_over, 0, 0x801c3770);
            }
        }
        ended = 0;
        if (g_overcharged) {
            g_overcharged--;
            if (g_overcharged == 0) {
                ended++;
            }
        }
        if (g_shield_time) {
            g_shield_time--;
            if (g_shield_time == 0) {
                ended++;
            }
        }
        if (ended && g_overcharged == 0 && g_shield_time == 0) {
            shield_end();
        } else if (g_overcharged || g_shield_time) {
            if (g_overcharged == 0) {           /* (the same variable again: now for the time that is left, the shorter of the two) */
                ended = g_shield_time;
            } else if (g_shield_time == 0) {
                ended = g_overcharged;
            } else if (g_overcharged < g_shield_time) {
                ended = g_overcharged;
            } else {
                ended = g_shield_time;
            }
            if (ended < 50 && !((ended + 10) & 15) && g_sound_wanted) {
                sound_play(0xaab7, 0, 0);
            }
        }
        if (g_ears_time) {
            g_ears_time--;
            if (g_ears_time == 0) {
                cd_volume_normal();
                message_show(g_say_ears_free, 0, 0);
            }
        }
    } else if (actor < &g_actors[15]) {
        ActorInfo *info = actor_info(actor);
        COUNT_DOWN_ENEMY(0, 0x1000000)
        COUNT_DOWN_ENEMY(1, 0x2000000)
        if (actor->flags & POISONED) {
            if (info->status_time[2]) {
                info->status_time[2]--;
                if (!(info->status_time[2] & 0x3f) && info->hp > 0) {
                    heal(actor, -1);
                    bubbles_start(actor, 0);
                    if (info->hp == 0) {
                        actor->flags |= 0x1000;
                        death_start(actor);
                    }
                }
            } else {
                status_remove(actor, POISONED);
            }
        }
        COUNT_DOWN_ENEMY(3, 0x8000000)
        if (actor->flags & IN_LUST) {
            if (info->status_time[5]) {
                info->status_time[5]--;
                if (!(info->status_time[5] & 0x3f)) {
                    BigEffect *effect = effect_add(actor, g_shield_effect);
                    if (effect) {
                        ((Actor **)effect)[0x58 / 4] = actor;
                    }
                }
            } else {
                status_remove(actor, IN_LUST);
            }
        }
        COUNT_DOWN_ENEMY(6, 0x40000000)
        if (info->protected_time) {
            info->protected_time--;
        }
        if (info->shield_time) {
            info->shield_time--;
        }
    }
}
