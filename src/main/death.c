#include "globals.h"
#include "story.h"
#include "palette.h"

/* Being hit, and dying. */

extern __declspec(data) s32 g_game_flags;
extern u16 g_sound_wanted;
extern __declspec(data) s16 g_shake_x, g_shake_y;       /* 0x800c0670, 74 */
extern s32 g_shakes[][2];                               /* 0x80061ee8 */
extern s32 g_death_sounds[];                            /* 0x80061f18: one for each kind of enemy */
extern s32 g_death_shapes[];                            /* 0x80061fdc: width, height, how far it rises; 0, 0 = the end */
extern s32 g_vanish_shapes[];                           /* 0x80062078 */

extern void fade_set_color(s16 r, s16 g, s16 b);
extern void fade_set_layers(u16 layers, s32 which);
extern void fade_clear_layers(u16 layers);
extern void layers_hide(u16 layers);
extern void display_off(void);
extern void shelf_fill(void);
extern void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor);
extern u16 contact_standing(Actor *actor);
extern void sprite_draw(Actor *actor);
extern void actor_remove_partner(Actor *actor);
extern void experience_for(Actor *enemy);
extern void actor_become_item(Actor *actor, u16 item, s32 flags);
extern u16 item_pick(void);
extern void item_lie(Actor *actor);
extern void item_go_away(Actor *actor);
extern void actor_restore(Actor *actor);
extern u8 item_fly[], feather[], g_say_old_coat_spent[];
extern void *g_force_effects[];                              /* what is seen for each kind of force */
extern __declspec(data) u8 g_brand;
extern __declspec(data) u16 g_weapon, g_coat, g_overcharged, g_attack_effects;
extern __declspec(data) s16 g_hp, g_hp_max;
extern u16 g_shield_time;
extern s32 g_heard;
extern Actor *g_shaker;                                 /* 0x80068e14: shake_update belongs to it */
extern s32 attack(Actor *from, Actor *to, s32 reach);
extern Item *bag_find(u16 id, s32 a1);
extern void *effect_add(void *owner, void *update);
extern void shield_start(Actor *actor);
extern void health_check(Actor *actor);
extern void player_blast_add(void);
extern void vanish_start(Actor *self);
extern void actor_wait(Actor *self, Actor *other);
extern void actor_save(Actor *actor);
extern void push_fading(Actor *actor);
extern void push_measured(Actor *actor);
extern void push_to_wall(Actor *actor);
extern s32 motor_set(u8 strength, s16 frames);
extern s32 motor_ready();                  /* takes nothing, but is given the time here */

void player_dying(Actor *player);
void enemy_dying(Actor *enemy);

/* An enemy sinks into itself, and leaves behind what it had. */
void enemy_dying(Actor *enemy) {
    s32 old_y, width;
    s32 x, z;
    u16 i, n;
    EnemyStats *stats;
    ActorInfo *info;
    u16 *drop, *flags, *chance;
    if (enemy->wait) {
        enemy->wait--;
        if (enemy->wait == 0) {
            old_y = enemy->y;
            enemy->y = -0x1000;
            enemy->dy = 0x8000;
            if (contact_standing(enemy) && actor_kind(enemy) < 50) {
                hit_effect_add(enemy);
            }
            enemy->y = old_y;
        }
    } else {
        i = enemy->step;
        if (!(g_death_shapes[i] | g_death_shapes[i + 2]) && actor_kind(enemy) < 50) {
            n = actor_kind(enemy) - 1;
            sound_play(g_death_sounds[n], 0x200, (s32)enemy);
        }
        if (!(g_death_shapes[i] | g_death_shapes[i + 1])) {
            if (enemy->flags & 0x800) {
                experience_for(enemy);
                g_progress.events |= 2;
            }
            if (actor_kind(enemy) >= 50) {
                actor_remove(enemy);
                return;
            }
            enemy->y = enemy->own58;
            n = random_range(0, 0xff);
            stats = actor_stats(enemy);
            drop = stats->drops;
            flags = stats->drop_flags;
            chance = stats->drop_chances;
again:
              if (n < *chance) {
                    info = actor_info(enemy);
                    if (info->item.id) {
                        x = enemy->x;
                        old_y = enemy->y + (enemy->model->box[1] >> 1);
                        z = enemy->z;
                        for (n = 0; n < sizeof(Actor); n++) {
                            ((u8 *)enemy)[n] = 0;
                        }
                        info->id = 0;
                        enemy->x = x;
                        enemy->y = old_y;
                        enemy->z = z;
                        item_lie(enemy);
                        enemy->update = (void *)item_fly;
                        enemy->flags |= 0x220;
                        return;
                    }
                    if (*drop == 0) {
                        actor_become_item(enemy, item_pick(), 0);
                    } else {
                        n = *drop;
                        if (*drop == 0xe00) {
                            n |= (u16)(actor_kind(enemy) + 0x80);
                            actor_become_item(enemy, n, *flags);
                            item_go_away(enemy);
                        } else {
                            actor_become_item(enemy, *drop, *flags);
                        }
                    }
                    return;
                }
                n -= *chance;
                drop++;
                flags++;
                chance++;
                goto again;
        }
        width = g_death_shapes[i];
        if (g_death_shapes[i] == 0) {
            width = 0x51;
        }
        enemy->scale_x = fixed_mul(enemy->own60, width);
        enemy->scale_y = fixed_mul(enemy->own64, g_death_shapes[i + 1]);
        enemy->y -= g_death_shapes[i + 2];
        enemy->step += 3;
    }
    sprite_draw(enemy);
}

/* An enemy dissolves: into nothing, or, if it was not dead, back into what it was before. */
void enemy_vanishing(Actor *self, Actor *other) {
    ClutFade fade;
    BigEffect *spark;
    s32 old_y, n, width;
    u16 i, k;
    i = self->step;
    if (!(g_vanish_shapes[i] | g_vanish_shapes[i + 1] | g_vanish_shapes[i + 2])) {
        if ((self->flags & 0x1000) && actor_kind(self) < 50) {
            self->step += 3;
            i = self->step;
            n = actor_info(self)->id & 0x3ff;
            fade.first = (n - 0x77) / 18 * 8 + 0x15;
            fade.count = 8;
            fade.to.color = 0x1810c8;
            fade.speed = 0x401;
            clut_fade_start(&fade);
            old_y = self->y;
            self->y = -0x1000;
            self->dy = 0x8000;
            if (contact_standing(self) && actor_kind(self) < 50) {
                hit_effect_add(self);
            }
            self->y = old_y;
        } else {
            self->flags &= ~0x800;
            actor_restore(self);
            sprite_draw(self);
            return;
        }
    }
    if (!(g_vanish_shapes[i] | g_vanish_shapes[i + 2])) {
        k = actor_kind(self) - 1;
        sound_play(g_death_sounds[k], 0x200, (s32)self);
    }
    if (!(g_vanish_shapes[i] | g_vanish_shapes[i + 1])) {
        actor_remove_partner(self);
        if (self->flags & 0x800) {
            experience_for(self);
            g_progress.events |= 2;
        }
        for (k = 0; k < 6; k++) {
            spark = big_effect_add(self, feather);
            if (spark) {
                spark->x = self->x;
                spark->y = self->y;
                spark->z = self->z;
                spark->count = k;
            }
        }
        actor_remove(self);
        return;
    }
    width = g_vanish_shapes[i];
    if (g_vanish_shapes[i] == 0) {
        width = 0x51;
    }
    self->scale_x = fixed_mul(self->own60, width);
    self->scale_y = fixed_mul(self->own64, g_vanish_shapes[i + 1]);
    self->y -= g_vanish_shapes[i + 2];
    self->step += 3;
    sprite_draw(self);
}

/* The player falls over backwards while the picture goes dark. */
void player_dying(Actor *player) {
    switch (player->wait) {
    case 0:
        player->y += player->dy;
        player->dy += 0x400;
        if (player->y >= (s32)0xfffd7339) {
            player->dy = 2;
            player->wait++;
        }
        player->step -= 1;
        break;
    case 1:
        player->dy--;
        if (player->dy == 0) {
            player->own58 = player->x;
            player->own5c = player->z;
            player->own60 = -player->y;
            player->own64 = 8;
            player->wait++;
            sound_play(0, g_sound_wanted ? 4 : 0, 0);
        }
        player->step -= 2;
        break;
    case 2:
        player->turn.x -= (s16)player->own64;
        player->turn.x &= 0xff0;
        if (player->turn.x < 0xc00) {
            player->turn.x = 0xc00;
        } else {
            player->own64 = player->own64 + 1u;
        }
        actor_set_speed(player->own60, (s16)((player->turn.x + 0x400) & 0xff0), player->turn.y, player);
        player->x = *(u32 *)&player->own58 + player->dx;
        player->y = player->dy;
        player->z = *(u32 *)&player->own5c + player->dz;
        player->step -= 6;
        break;
    }
    if (player->step > 0xff00) {
        fade_set_color(player->step, player->step, player->step);
    } else {
        g_game_flags |= 0x6000;
        display_off();
        layers_hide(0xf);
        fade_clear_layers(0x47);
        sound_play(0, 0, 0);
    }
}

/* Hits somebody or something. angle: the way it is pushed, or 0xf000 = not pushed, 0xe000 = ?, 0xd000 and 0xcnnn = no
 * attack of its own: the harm has been done already, and "reach" says what force it was. speed: bits 31 and 30 choose how
 * far it is pushed. Returns the damage; bit 15 = a critical hit. */
s32 actor_hit(Actor *from, Actor *to, s32 reach, s16 angle, s32 speed) {
    ActorInfo *info;
    Item *worn;
    BigEffect *effect;
    u16 damage, forces, bit, wait, kind;
    info = actor_info(to);
    if (to == g_actors) {
        if (g_overcharged || g_shield_time) {
            return 0;
        }
    } else {
        if (!info) {
            return 0;
        }
        if (info->shield_time) {
            shield_start(to);
            return 0;
        }
    }
    to->flags |= 0x100;
    damage = 0;
    if ((u16)angle == 0xd000) {
        g_attack_effects = (reach >> 4) & 0xff;
        angle = 0xf000;
        if (to == g_actors) {
            if (g_hp <= 0) {
                to->flags |= 0x1000;
            }
        } else if (info->hp <= 0) {
            to->flags |= 0x1000;
        }
    } else if (((u16)angle & 0xf000) == 0xc000) {
        g_attack_effects = (reach >> 4) & 0xff;
        angle = angle & 0xfff;
        if (to == g_actors) {
            if (g_hp <= 0) {
                to->flags |= 0x1000;
            }
        } else if (info->hp <= 0) {
            to->flags |= 0x1000;
        }
    } else {
        damage = attack(from, to, reach);
    }
    if (to == g_actors) {
        if (g_coat == 0xd) {
            worn = bag_find(g_coat | 0x300, 1);
            if (!(worn->flags & 0x2000) && worn->bonus > 0) {
                worn->bonus--;
                if (worn->bonus == 0) {
                    message_show(g_say_old_coat_spent, 0, 0);
                }
            }
        }
        if (g_brand == 3 && (u16)angle != 0xe000) {
            angle = 0xf000;
            speed = 0;
        }
    }
    if ((u16)angle == 0xe000) {
        to->flags |= 0x200;
        if (to->flags & 0x1000) {
            to->flags |= 0x800;
        }
    } else if (actor_kind(to) == 0x13 && info->state < 5) {
        angle = 0xf000;
        speed = 0;
    }
    if (to->flags & 0x1000) {
        /* killed: did the player do it? */
        if (from == g_actors) {
            to->flags |= 0x800;
        }
        if (from >= &g_actors[15] && from < &g_actors[65]) {
            info = actor_info(from);
            if ((info->item.id & 0xff00) != 0xb00) {
                to->flags |= 0x800;
            }
        }
    }
    if (to == g_actors) {
        bit = 1;
    } else if (actor_kind(to) < 50) {
        bit = 1;
    } else {
        if (from == g_actors) {
            to->flags |= 0x800;
        } else {
            to->flags &= ~0x800;
        }
        bit = 0;
    }
    if (bit) {
        actor_save(to);
        if ((u16)angle == 0xf000) {
            if (to == g_actors && g_shaker->own6c != 0xffff) {
                g_shaker->own6c = 1;
            }
            health_check(to);
        } else if ((u16)angle == 0xe000) {
            vanish_start(to);
        } else {
            if (speed & 0x80000000) {
                to->update = (void *)push_to_wall;
                speed ^= 0x80000000;
            } else if (speed & 0x40000000) {
                to->update = (void *)push_measured;
                speed ^= 0x40000000;
                to->start_x = from->x >> 12;
                to->start_z = from->z >> 12;
            } else {
                to->update = (void *)push_fading;
                speed *= 4;
            }
            to->push = speed;
            to->pushed_way = angle;
            if (to == g_actors && g_shaker->own6c != 0xffff) {
                g_shaker->own6c = 1;
            }
        }
    }
    if (from == g_actors) {
        forces = g_attack_effects;
    } else if (from < g_actors || from >= (Actor *)g_small_effects) {
        if (from >= (Actor *)g_small_effects && from < (Actor *)g_hit_effects) {
            forces = (u32)((SmallEffect *)from)->flags >> 16;
        } else {
            forces = 0;
        }
    } else {
        forces = from->forces;
    }
    if (to != g_actors) {
        if (g_weapon && g_weapon != 0x201) {
            if (damage & 0x8000) {
                sound_play(0x113, 0, (s32)to);
            } else {
                sound_play(0x112, 0, (s32)to);
            }
        }
        bit = 1;
        wait = 1;
        for (;;) {
            if (forces == 0) {
                if (from == g_actors) {
                    switch (g_weapon) {
                    case 0: kind = 3; break;
                    case 0x201: kind = 0xffff; break;
                    default: kind = 0; break;
                    }
                } else {
                    kind = 0xffff;
                }
            } else {
                switch (forces & bit) {
                case 1: kind = 1; break;
                case 2: kind = 2; break;
                case 4: kind = 7; break;
                default:
                    kind = (forces & bit) && from == g_actors ? 0 : 0xffff;
                    break;
                }
            }
            if (kind != 0xffff) {
                effect = effect_add(to, actor_wait);
                if (effect) {
                    effect->count = (s32)g_force_effects[kind];
                    effect->wait = wait;
                    effect->owner = to;
                    wait += 3;
                }
            }
            if (damage & 0x8000) {
                damage &= 0x7fff;
                effect = effect_add(to, g_force_effects[5]);
                if (effect) {
                    effect->owner = to;
                }
            }
            forces &= ~bit;
            if (forces == 0) {
                break;
            }
            bit <<= 1;
        }
    } else {
        if (g_hp <= g_hp_max / 3) {
            g_heard &= ~3;
            g_heard |= 2;
            sound_play(0xaa03, 0, 0);
        } else {
            g_heard &= ~3;
            g_heard |= 1;
            sound_play(0xaa01, 0, 0);
        }
        bit = 1;
        wait = 1;
        for (;;) {
            if (forces == 0) {
                kind = 0xffff;
            } else {
                switch (forces & bit) {
                case 1: kind = 1; break;
                case 2: kind = 2; break;
                case 4: kind = 7; break;
                default: kind = 0xffff; break;
                }
            }
            if (kind != 0xffff) {
                effect = effect_add(to, actor_wait);
                if (effect) {
                    effect->count = (s32)g_force_effects[kind];
                    effect->wait = wait;
                    effect->owner = to;
                    wait += 3;
                }
            }
            forces &= ~bit;
            if (forces == 0) {
                break;
            }
            bit <<= 1;
        }
        if (g_brand == 0x12 && random_range(0, 0x31) == 0) {
            player_blast_add();
        }
    }
    if (to == g_actors) {
        motor_set(0x70, 10);
        motor_ready(10);
    }
    return damage;
}

/* Shakes the picture when the player is hit. unused_6c: 0 = idle, 1 = start, 0xffff = never again */
void shake_update(Actor *self) {
    s32 x, y;
    switch (self->own6c) {
    case 1:
        self->step = 0;
        self->own6c++;
    case 2:
        if (g_player.flags & 0x1000) {
            self->own6c = 0xffff;
            return;
        }
        x = g_shakes[0][self->step];
        y = g_shakes[0][self->step + 1];
        if (x == -1 && y == -1) {
            self->own6c = 0;
        } else {
            g_shake_x = x;
            g_shake_y = y;
            self->step += 2;
        }
        break;
    }
}

void player_die(Actor *player) {
    u16 floor;
    player->update = (void *)player_dying;
    player->flags |= 0x1000;
    player->wait = 0;
    player->dy = 0x1000;
    player->turn.x &= 0xff0;
    player->turn.y &= 0xff0;
    player->turn.z &= 0xff0;
    player->step = 0;
    fade_set_color(0, 0, 0);
    fade_set_layers(0x47, 0);
    shelf_fill();
    g_progress.death_region = g_progress.region;
    g_progress.death_x = player->x;
    g_progress.death_z = player->z;
    floor = g_progress.region & 0xff;
    switch (g_progress.region & 0xff00) {
    case 0x100:
        if (g_progress.deepest < floor) {
            g_progress.deepest = floor;
        }
        break;
    case 0x200:
        if (g_progress.highest < floor) {
            g_progress.highest = floor;
        }
        break;
    }
    g_progress.flags |= STORY_DIED;
}

void enemy_die(Actor *enemy) {
    ClutFade fade;
    s32 n;
    enemy->wait = 10;
    enemy->step = 0;
    enemy->own58 = enemy->y;
    enemy->update = (void *)enemy_dying;
    n = actor_info(enemy)->id & 0x3ff;
    fade.first = (n - 0x77) / 18 * 8 + 0x15;
    fade.count = 8;
    fade.to.color = 0xa0e0f8;
    fade.speed = 0x201;
    clut_fade_start(&fade);
    enemy->own60 = enemy->scale_x;
    enemy->own64 = enemy->scale_y;
}
