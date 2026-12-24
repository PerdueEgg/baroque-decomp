#include "globals.h"
#include "before.h"

/* Who hits whom, how hard, and what comes of it. */

extern __declspec(data) u8 g_brand;
extern __declspec(data) u16 g_weapon;                   /* 0x800c05d0: the number of the weapon in hand; 0 = none */
extern __declspec(data) u16 g_coat, g_wing;     /* the numbers of two other things worn */
extern __declspec(data) s16 g_attack, g_defence;        /* 0x800c05de, e0 */
extern __declspec(data) u16 g_attack_effects;           /* 0x800c05e2: bits 0-2 = kinds of force, 8-14 = status effects */
extern __declspec(data) s16 g_critical;                 /* 0x800c05e4: chance in 256 */
extern __declspec(data) u8 g_force_protection[3];       /* 0x800c05e6: 7 = none at all */
extern __declspec(data) u8 g_protection[7];             /* 0x800c05e9 */
extern __declspec(data) u16 g_no_hunger, g_no_tiring;
extern __declspec(data) s16 g_hp;
extern __declspec(data) s32 g_contact_distance, g_events;
extern s32 g_heard;
extern u8 g_say_no_damage[], g_say_old_sword_spent[], g_say_hp_absorbed[], g_say_great_power[], g_say_damage[];
extern void explosion_start(Actor *actor);
extern void actor_set_attack(Actor *actor, u16 power, u16 a2);
extern s32 distance_within(Actor *a, Actor *b, s32 reach);
extern u16 player_values_update(void);
extern void hp_take(u16 amount);
extern void hp_add(u16 amount);
extern void experience_add(s32 amount);
extern Actor *contact_any(Actor *actor, Actor *first, s32 how);
extern void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor);
extern void sprite_draw(Actor *actor);
extern void health_check(Actor *actor);
extern Actor *nearest_target(Actor *from, s32 reach, u16 width, s32 a3);
extern s32 actor_sees_near(Actor *from, Actor *to, s32 reach, u16 width);
extern s32 actor_hit(Actor *from, Actor *to, s32 reach, s32 angle, s32 speed);
extern Item *bag_find(u16 id, s32 a1);
extern void sword_grow(u32 amount);
extern s32 vector_distance(VECTOR *a, VECTOR *b);
extern __declspec(data) u16 g_level;
extern __declspec(data) u32 g_next_level;
extern s32 experience_for_level(u16 level);
extern __declspec(data) u16 g_base_hp, g_attack_grown, g_defence_grown, g_recovery;
extern __declspec(data) Actor *g_task;
s32 attack(Actor *from, Actor *to, s32 reach);
u16 attack_power(Actor *from, Actor *to, s32 reach);
s32 attack_is_critical(Actor *from);
void attack_effects(Actor *from, Actor *to);
u16 actor_protection(Actor *actor);
void experience_for(Actor *enemy);

/* Three ways of being pushed back: until the push dies down, as far as 1.5 squares, or as far as the first wall. */
void push_fading(Actor *actor) {
    u32 flags = actor->flags;
    actor->flags &= ~8;
    actor_set_speed(actor->push, 0, actor->pushed_way, actor);
    if (!contact_any(actor, g_actors, 0)) {
        actor_move(actor);
    } else if (g_contact_distance > 0x800) {
        actor_set_speed(g_contact_distance, 0, actor->pushed_way, actor);
        if (!contact_any(actor, g_actors, 0)) {
            actor_move(actor);
        }
    }
    actor->flags = flags;
    if (actor != g_actors) {
        sprite_draw(actor);
    }
    actor->push >>= 1;
    if (actor->push < 0x10000) {
        health_check(actor);
    }
}

void push_measured(Actor *actor) {
    VECTOR start;
    u32 flags = actor->flags;
    actor->flags &= ~8;
    actor_set_speed(actor->push, 0, actor->pushed_way, actor);
    if (!contact_any(actor, g_actors, 0)) {
        actor_move(actor);
    } else {
        if (g_contact_distance > 0x800) {
            actor_set_speed(g_contact_distance, 0, actor->pushed_way, actor);
            if (!contact_any(actor, g_actors, 0)) {
                actor_move(actor);
            }
        }
        actor->push = 0;
    }
    actor->flags = flags;
    start.vx = actor->start_x << 12;
    start.vy = 0;
    start.vz = actor->start_z << 12;
    if (vector_distance(&start, (VECTOR *)&actor->x) > 0x180000) {
        actor->push = 0;
    }
    if (actor != g_actors) {
        sprite_draw(actor);
    }
    if (actor->push == 0) {
        health_check(actor);
    }
}

void push_to_wall(Actor *actor) {
    u32 flags = actor->flags;
    actor->flags &= ~8;
    actor_set_speed(actor->push, 0, actor->pushed_way, actor);
    if (!contact_any(actor, g_actors, 0)) {
        actor_move(actor);
    } else {
        if (g_contact_distance > 0x800) {
            actor_set_speed(g_contact_distance, 0, actor->pushed_way, actor);
            if (!contact_any(actor, g_actors, 0)) {
                actor_move(actor);
            }
        }
        actor->push = 0;
    }
    actor->flags = flags;
    if (actor != g_actors) {
        sprite_draw(actor);
    }
    if (actor->push == 0) {
        health_check(actor);
    }
}

/* The player strikes. */
void player_attack(void) {
    s32 reach = 0x6c000;
    u16 width = 0x1000;
    s32 speed = 0;
    u16 killed = 0;
    s16 angle;
    u16 damage;
    s32 amount;
    Actor *target;
    Item *item;
    if (g_weapon == 0) {
        if (g_brand == 13 && random_range(0, 2) == 0) {
            angle = g_player.angle;
            speed = 0xc000;
        } else {
            angle = -0x1000;
        }
        target = nearest_target(g_actors, 0x5a000, 0x1000, 0);
        if (target) {
            actor_hit(g_actors, target, 0x5a000, angle, speed);
            if (target->flags & 0x1000) {
                killed++;
            }
        }
    } else {
        if (g_heard & 8) {
            speed = 0xc000;
        }
        if (g_heard & 0x10) {
            reach += 0x6c000;
        }
        if (g_heard & 4) {
            width = 0x2000;
        }
        if (speed) {
            angle = g_player.angle;
        } else {
            angle = -0x1000;
        }
        damage = 0;
        if (reach == 0x6c000 && width == 0x1000) {
            target = nearest_target(g_actors, reach, width, 0);
            if (target) {
                if (g_weapon == 22 && random_range(0, 15) < 9) {
                    message_show(g_say_no_damage, 0, 0);
                    return;
                }
                damage = actor_hit(g_actors, target, reach, angle, speed);
                if (target->flags & 0x1000) {
                    killed++;
                }
            }
        } else {
            target = &g_actors[1];
            do {
                if (target->model && actor_sees_near(g_actors, target, reach, width)) {
                    if (g_weapon == 22 && damage == 0 && random_range(0, 15) < 9) {
                        message_show(g_say_no_damage, 0, 0);
                        return;
                    }
                    damage = damage | actor_hit(g_actors, target, reach, angle, speed);
                    if (target->flags & 0x1000) {
                        killed++;
                    }
                }
            } while (++target < &g_actors[15]);
        }
        if (damage) {
            switch (g_weapon) {
            case 18:
                item = bag_find(g_weapon | 0x100, 1);
                if (!(item->flags & 0x2000) && item->bonus > 0) {
                    item->bonus--;
                    if (item->bonus == 0) {
                        message_show(g_say_old_sword_spent, 0, 0);
                    }
                }
                break;
            case 24:
                if (random_range(0, 15) == 0) {
                    amount = (u16)random_range(5, 15);
                    message_show(g_say_hp_absorbed, amount, 0);
                    sword_grow(amount);
                }
                break;
            }
        }
    }
    item = g_bag;
    do {
        if (item->id == 0x719) {
            item->kills = item->kills + (u32)killed;
            if (item->kills > 99) {
                item->kills = 99;
            }
        }
    } while (++item < &g_bag[20]);
}

/* One hit. Returns the damage; 0x8000 = a critical one. */
s32 attack(Actor *from, Actor *to, s32 reach) {
    u16 result, damage, left;
    if (to != g_actors && actor_kind(to) >= 50) {
        if (from == g_actors) {
            player_values_update();
        }
        attack_power(from, to, 0);
        return 0;
    }
    result = 0;
    if (from == g_actors) {
        result |= player_values_update();
        if (g_weapon == 28 && (result & 0x8000)) {
            message_show(g_say_great_power, 0, 0);
        }
    } else if (to == g_actors) {
        player_values_update();
    }
    damage = attack_power(from, to, reach);
    if (attack_is_critical(from)) {
        damage = damage + (damage >> 1);
        if (from == g_actors) {
            result |= 0x8000;
        }
    }
    if (to == g_actors) {
        hp_take(damage);
        left = g_hp;
    } else {
        heal(to, (s16)-damage);
        left = actor_info(to)->hp;
    }
    if (left == 0) {
        to->flags |= 0x1000;
    } else {
        attack_effects(from, to);
    }
    return (u16)(result | damage);
}

u16 attack_power(Actor *from, Actor *to, s32 reach) {
    ActorInfo *info = actor_info(to);
    EnemyStats *stats;
    u16 power, defence;
    u16 effects, protection, tenth, forces, weakness;
    s32 sizes;
    if (from == g_actors) {
        power = g_attack;
        effects = g_attack_effects;
        protection = actor_protection(to);
        stats = actor_stats(to);
        defence = stats->defence + info->defence_more;
        if ((s16)defence <= 0) {
            defence = 1;
        }
    } else {
        if (from < g_actors || from >= (Actor *)g_small_effects) {
            if (from >= (Actor *)g_small_effects && from < (Actor *)g_hit_effects) {
                power = ((SmallEffect *)from)->power;
                effects = (u32)((SmallEffect *)from)->flags >> 16;
            } else {
                power = 0;
                effects = 0;
            }
        } else {
            effects = from->forces;
            power = from->power;
        }
        protection = actor_protection(to);
        if (to == g_actors) {
            defence = g_defence;
        } else {
            stats = actor_stats(to);
            defence = stats->defence + info->defence_more;
            if ((s16)defence <= 0) {
                defence = 1;
            }
        }
    }
    effects &= 7;
    protection &= 7;
    tenth = power / 10;
    if (!from->model || !to->model) {
        reach = 0;
    }
    if (reach) {
        /* closer is harder */
        sizes = from->model->box[0] + to->model->box[0];
        reach -= sizes;
        sizes = actor_distance(from, to) - sizes;
        if (reach < 0) {
            reach = 0;
        }
        if (sizes < 0) {
            sizes = 0;
        }
        reach /= 3;
        if (sizes < reach) {
            power += tenth;
        } else if (sizes < reach * 2) {
            power += (u16)(tenth >> 1);
        }
    }
    power -= defence;
    if ((s16)power <= 0) {
        power = 1;
    }
    if (effects) {
        forces = effects;
        if (effects & protection) {
            weakness = 7;
            if (to == g_actors) {
                if (g_no_hunger == 0) {
                    if ((effects & 1) && g_force_protection[0] < weakness) {
                        weakness = g_force_protection[0];
                    }
                    if ((effects & 2) && g_force_protection[1] < weakness) {
                        weakness = g_force_protection[1];
                    }
                    if ((effects & 4) && g_force_protection[2] < weakness) {
                        weakness = g_force_protection[2];
                    }
                }
            } else if (info->protected_time == 0) {
                stats = actor_stats(to);
                if ((effects & 1) && stats->force_protection[0] < weakness) {
                    weakness = stats->force_protection[0];
                }
                if ((effects & 2) && stats->force_protection[1] < weakness) {
                    weakness = stats->force_protection[1];
                }
                if ((effects & 4) && stats->force_protection[2] < weakness) {
                    weakness = stats->force_protection[2];
                }
            }
        } else {
            weakness = 0;
        }
        power += (u16)((u16)(power * (7 - weakness)) / 10);
        to->flags |= forces << 16;
    }
    return power;
}

s32 attack_is_critical(Actor *from) {
    ActorInfo *info;
    u16 chance; EnemyStats *stats;
    if (from < g_actors || from >= (Actor *)g_small_effects) {
        return 0;
    }
    if (from == g_actors) {
        chance = g_critical;
    } else {
        if (from < &g_actors[15]) {
            info = actor_info(from);
            stats = actor_stats(from);
        } else {
            return 0;
        }
        chance = stats->critical + info->critical_more;
    }
    if ((u16)random_range(0, 255) < chance) {
        return 1;
    }
    return 0;
}

/* Gives the one who was hit the status effects of the attack. */
void attack_effects(Actor *from, Actor *to) {
    u32 effects;
    if (from < g_actors || from >= (Actor *)g_small_effects) {
        if (from >= (Actor *)g_small_effects && from < (Actor *)g_hit_effects) {
            effects = (u32)((SmallEffect *)from)->flags >> 16;
        } else {
            effects = 0;
        }
    } else {
        if (from == g_actors) {
            effects = g_attack_effects;
            if (g_weapon == 27 && random_range(0, 15) < 13) {
                effects &= ~0x100;
            }
        } else {
            effects = from->forces;
        }
    }
    status_add(to, effects << 16);
}

/* What somebody has any protection against, in the bits of g_attack_effects. */
u16 actor_protection(Actor *actor) {
    EnemyStats *stats;
    u16 bits = 0;
    if (actor == g_actors) {
        if (g_force_protection[0]) {
            bits |= 1;
        }
        if (g_force_protection[1]) {
            bits |= 2;
        }
        if (g_force_protection[2]) {
            bits |= 4;
        }
        if (g_protection[0]) {
            bits |= 0x100;
        }
        if (g_protection[1]) {
            bits |= 0x200;
        }
        if (g_protection[2]) {
            bits |= 0x400;
        }
        if (g_protection[3]) {
            bits |= 0x800;
        }
        if (g_protection[4]) {
            bits |= 0x1000;
        }
        if (g_protection[5]) {
            bits |= 0x2000;
        }
        if (g_protection[6]) {
            bits |= 0x4000;
        }
        if (g_no_hunger) {
            bits |= 7;
        }
    } else {
        stats = actor_stats(actor);
        if (stats) {
            if (stats->force_protection[0]) {
                bits |= 1;
            }
            if (stats->force_protection[1]) {
                bits |= 2;
            }
            if (stats->force_protection[2]) {
                bits |= 4;
            }
            if (stats->protection[0]) {
                bits |= 0x100;
            }
            if (stats->protection[1]) {
                bits |= 0x200;
            }
            if (stats->protection[2]) {
                bits |= 0x400;
            }
            if (stats->protection[3]) {
                bits |= 0x800;
            }
            if (stats->protection[4]) {
                bits |= 0x1000;
            }
            if (stats->protection[5]) {
                bits |= 0x2000;
            }
            if (stats->protection[6]) {
                bits |= 0x4000;
            }
            if (actor_info(actor)->protected_time) {
                bits |= 7;
            }
        }
    }
    return bits;
}

#define GETS_THROUGH(protection) ((u16)random_range(0, 9) < 10 - (protection))

/* Which of the status effects get past somebody's protection. */
u16 effects_that_work(Actor *actor, u16 effects) {
    EnemyStats *stats;
    u16 bits = 0;
    if (actor == g_actors) {
        if ((effects & 0x100) && GETS_THROUGH(g_protection[0])) {
            bits |= 0x100;
        }
        if ((effects & 0x200) && GETS_THROUGH(g_protection[1])) {
            bits |= 0x200;
        }
        if ((effects & 0x400) && GETS_THROUGH(g_protection[2])) {
            bits |= 0x400;
        }
        if ((effects & 0x800) && GETS_THROUGH(g_protection[3])) {
            bits |= 0x800;
        }
        if ((effects & 0x1000) && GETS_THROUGH(g_protection[4])) {
            bits |= 0x1000;
        }
        if ((effects & 0x2000) && GETS_THROUGH(g_protection[5])) {
            bits |= 0x2000;
        }
        if ((effects & 0x4000) && GETS_THROUGH(g_protection[6])) {
            bits |= 0x4000;
        }
    } else {
        stats = actor_stats(actor);
        if ((effects & 0x100) && GETS_THROUGH(stats->protection[0])) {
            bits |= 0x100;
        }
        if ((effects & 0x200) && GETS_THROUGH(stats->protection[1])) {
            bits |= 0x200;
        }
        if ((effects & 0x400) && GETS_THROUGH(stats->protection[2])) {
            bits |= 0x400;
        }
        if ((effects & 0x800) && GETS_THROUGH(stats->protection[3])) {
            bits |= 0x800;
        }
        if ((effects & 0x1000) && GETS_THROUGH(stats->protection[4])) {
            bits |= 0x1000;
        }
        if ((effects & 0x2000) && GETS_THROUGH(stats->protection[5])) {
            bits |= 0x2000;
        }
        if ((effects & 0x4000) && GETS_THROUGH(stats->protection[6])) {
            bits |= 0x4000;
        }
    }
    return bits;
}

/* The experience for killing an enemy: more with some things worn, less with others. */
void experience_for(Actor *enemy) {
    u16 amount;
    if (!(g_player.flags & 0x1000) && actor_kind(enemy) < 50) {
        amount = actor_stats(enemy)->experience;
        if (g_wing == 6) {
            amount += 20;
        }
        if (g_no_tiring) {
            amount *= 2;
        }
        if (g_weapon == 25 && g_coat == 15) {
            amount >>= 3;
        } else if (g_weapon == 25 || g_coat == 15) {
            amount >>= 2;
        }
        if (amount == 0) {
            amount = 1;
        }
        experience_add(amount);
    }
}

void level_up(void) {
    u16 luck, more;
    sound_play(0x12b, 0, 0);
    g_level++;
    if (g_level > 99) {
        g_level = 99;
    }
    g_next_level = experience_for_level(g_level);
    luck = random_range(0, 0xffff);
    more = 5 + ((luck & 0x3000) >> 12) - ((luck & 0x30) >> 4);
    g_base_hp += more;
    if (g_task == 0) {
        hp_add(more);
    } else {
        heal(g_actors, (s16)more);
    }
    if (!(g_level & 1)) {
        g_attack_grown++;
        g_defence_grown++;
        g_recovery++;
        if (g_recovery > 64) {
            g_recovery = 64;
        }
    }
    player_values_update();
}

/* An explosion that hurts every enemy near it. */
void player_blast(Actor *self, Actor *other) {
    Actor *actor;
    explosion_start(g_actors);
    actor_set_attack(self, 100, 1);
    actor = &g_actors[1];
    do {
        if (actor_is_alive(actor) && distance_within(self, actor, 0x300000)) {
            message_show(g_say_damage, actor_hit(self, actor, 0, -0x1000, 0), 0);
        }
    } while (++actor < &g_actors[15]);
    actor_remove(self);
}
