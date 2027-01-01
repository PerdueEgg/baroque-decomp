#include "tables.h"
#include "story.h"
#include "globals.h"
#include "item.h"
#define g_chest_size (*(u16 *)0x8010bf0c)              /* how many of its places can be used; a fixed place that all programs share */

/* What items are worth: for the player who wears or uses them, and in the bag, the chests and the list of known items. */

extern __declspec(data) Actor g_actors[];
extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_game_flags, g_story_flags;
extern __declspec(data) s16 g_hp, g_vt, g_player_attack, g_player_defence;
extern __declspec(data) s16 g_hp_max, g_vt_max, g_attack, g_defence, g_critical;
extern __declspec(data) u16 g_attack_effects;
extern __declspec(data) u16 g_weapon, g_coat, g_wing;   /* the weapon, coat and wing that are worn */
extern __declspec(data) s16 g_attack_more, g_defence_more;     /* what they add to attack and defence */
extern __declspec(data) u8 g_brand;                  /* the brand on the player */
extern __declspec(data) s32 g_parasite_kinds;
extern __declspec(data) u8 g_force_protection[3], g_protection[7];
/* The player's own values, without anything that is worn. */
extern __declspec(data) u16 g_base_hp, g_base_vt, g_base_attack, g_attack_grown, g_base_defence, g_defence_grown, g_recovery;
extern __declspec(data) s16 g_base_critical;
extern __declspec(data) u8 g_base_force_protection[3], g_base_protection[7];
extern __declspec(data) u16 g_first_recovery;
extern __declspec(data) u16 g_overcharged, g_no_hunger;
extern u16 g_shield_time;
extern s32 g_heard;                                  /* which of the two sounds of the player's health was last */
extern s16 g_vt_part;
extern __declspec(data) s32 g_scale_kept[3];
extern __declspec(data) s32 g_mixed_name[2];            /* 0x8010a518 */
extern __declspec(data) SVec3 g_item_no_turn;
extern __declspec(data) u8 g_item_models[][0x1c];
extern __declspec(data) s32 g_item_pages[];
extern __declspec(data) ItemInfo *g_item_infos[13];     /* 0x800f7abc */
extern __declspec(data) u16 *g_kind_chances[4];         /* 0x800f7b64 */
extern __declspec(data) u16 g_kind_counts[13];          /* 0x800f676c: how many items there are of each kind */
extern __declspec(data) u16 g_kinds_to_tell[13];             /* the kinds in the order that somebody tells of them */
extern __declspec(data) s32 g_unknown_names[13];
extern __declspec(data) ItemHabit g_item_habits[];      /* 0x800f6788: what items do by themselves in the bag */
extern __declspec(data) u16 g_say_breaks[], g_say_evolves[], g_say_splits[], g_say_grotesque_has[], g_say_hp_all[], g_say_hp_up[], g_say_hp_down[],
    g_say_vt_up[], g_say_vt_down[], g_say_damage[], g_say_hp_left[], g_say_flies_away[], g_say_larva_becomes[], g_say_name_only[];

/* The chests. */
#define CHEST ((Item *)0x8010bf10)
#define THINGS ((Item *)0x8010d97c)                     /* for things of the story */
#define g_items_known ((u8 *)0x8010c7a8)                /* 40 bytes: one bit for each item */
extern __declspec(data) u8 g_archangel_heard_on, g_collector_full;
extern __declspec(data) s32 g_collector_answers;

extern void sound_play(s32 id, s32 a1, s32 a2);
extern void player_parasite_power(ItemPower *out);
extern void weapon_parasite_power(ItemPower *out, Item *item);
extern void coat_parasite_power(ItemPower *out, Item *item);
extern s32 actor_hit(Actor *from, Actor *to, s32 reach, s16 angle, s32 speed);
extern void enemies_wake(u16 which);
extern void actor_set_attack(Actor *actor, u16 power, u16 a2);
extern void player_blast(Actor *self, Actor *other);
extern void healing_lights(Actor *actor);
extern void item_update(Actor *item, s32 turned);
extern void item_set_shape(Actor *item);
extern void item_fade_away(Actor *item);
extern u16 actor_kind(Actor *actor);
extern s32 thing_draw(Actor *actor, s32 a1, void *model, void *turn, Vec3 *pos, void *scale, s16 a6, s16 a7, s32 a8, u16 a9);
extern void shelf_forget(Item *item);
extern void items_remove(Item *items, s32 count, u16 *place);
extern Actor *item_lay_down(Item *item, s32 x, s32 z, s32 speed, s32 angle);
extern u16 parasite_is_mixed(Item *parasite);
extern u16 g_bag_place;

u16 item_level(void);
s32 item_name(Item *item);
u16 player_values_update(void);
u16 bag_remove(u16 which, s32 any, Item *items, s32 count, u16 *place);

/* (Stands in front of item_info, against the order of the addresses: the original does not know here what item_info does.) */
u16 item_pick_kind(u16 kind) {
    u16 level = item_level();
    u16 luck = random_range(0, 255);
    u16 count = g_kind_counts[(kind >> 8) - 1];
    u16 n, chance, which;
    for (n = 1; n <= count; n++) {
        which = n;
        if (luck < (chance = item_info(kind + which)->chances[level])) {
            return kind + n;
        }
        luck -= chance;
    }
    return kind + 1;
}

/* What is always so for an item: its texts, its values, how often it is found. */
ItemInfo *item_info(u16 id) {
    s16 kind = (id >> 8) - 1;
    ItemInfo *info;
    if (kind < 0) {
        return 0;
    }
    info = g_item_infos[kind];
    info += (id & 0xff) - 1;
    return info;
}

/* What a weapon adds. all = with the parasite that lives on it. Returns 0x8000 for a hit of four times the strength. */
u16 weapon_power(ItemPower *out, Item *item, s32 all) {
    ItemInfo *info;
    u16 third;
    u16 strong = 0;
    info = item_info(item->id);
    out->power += info->values[2];
    out->critical += info->values[3];
    out->effects |= *(u32 *)info->values >> 16;
    if (all) {
        weapon_parasite_power(out, item);
    }
    out->attack += item->bonus;
    switch (item->id & 0xff) {
    case 8:
        out->hp += ((s16 *)info->values)[5];
        break;
    case 9:
        out->vt += ((s16 *)info->values)[5];
        break;
    case 10:
        out->defence += ((s16 *)info->values)[5];
        break;
    case 11:
        out->critical_more += ((s16 *)info->values)[5];
        break;
    case 20:
        third = g_hp_max / 3;
        if (g_hp < third) {
            out->power += (u16)(out->power >> 1);
            out->attack += out->attack >> 1;
        } else if (g_hp < third * 2) {
            out->power += (u16)(out->power / 10 * 2);
            out->attack += out->attack / 10 * 2;
        }
        break;
    case 27:
        if (random_range(0, 49) == 0) {
            out->effects |= 0x100;
        }
        break;
    case 28:
        if ((g_game_flags & 2) && random_range(0, 7) == 0) {
            out->power *= 4;
            out->attack *= 4;
            strong |= 0x8000;
        }
        break;
    }
    return strong;
}

/* Everything that the player wears, has eaten and suffers from, put together. */
u16 player_values_update(void) {
    ItemPower parasite;
    ItemPower weapon;
    ItemPower coat;
    ItemPower wing;
    u16 number;
    s32 twice;
    u16 strong;
    Item *item;
    g_weapon = g_coat = g_wing = 0;
    g_force_protection[0] = g_base_force_protection[0];
    g_force_protection[1] = g_base_force_protection[1];
    g_force_protection[2] = g_base_force_protection[2];
    g_protection[0] = g_base_protection[0];
    g_protection[1] = g_base_protection[1];
    g_protection[2] = g_base_protection[2];
    g_protection[3] = g_base_protection[3];
    g_protection[4] = g_base_protection[4];
    g_protection[5] = g_base_protection[5];
    g_protection[6] = g_base_protection[6];
    g_recovery = g_first_recovery;
    item = g_bag;
    do {
        if (item->flags & 1) {
            number = item->id & 0xff;
            switch (item->id & 0xff00) {
            case SWORD:
                twice = number;
                if (number == 0x13) {
                    if (g_weapon == number) {
                        g_weapon |= twice << 8;
                    } else {
                        g_weapon = number;
                    }
                } else {
                    g_weapon = number;
                }
                break;
            case RIFLE:
                g_weapon = item->id;
                break;
            case COAT:
                g_coat = number;
                break;
            case WING:
                g_wing = number;
                break;
            }
        }
    } while (++item < &g_bag[20]);
    if (g_brand == 1) {
        g_recovery += 10;
    }
    item = bag_find(0x719, 0);
    if (item) {
        g_recovery >>= 1;
    }
    player_parasite_power(&parasite);
    strong = player_weapon_power(&weapon, 0xffff);
    player_coat_power(&coat);
    player_wing_power(&wing);
    g_hp_max = (u16)g_base_hp + (long)parasite.hp;
    g_vt_max = (u16)g_base_vt + (long)parasite.vt;
    g_attack_more = parasite.attack;
    g_defence_more = parasite.defence;
    g_critical = (s16)g_base_critical + (long)parasite.critical + parasite.critical_more;
    g_attack_effects = parasite.effects;
    number = parasite.protects;      /* from here on: what the player is protected against */
    g_hp_max += weapon.hp + coat.hp + wing.hp;
    g_vt_max += weapon.vt + coat.vt + wing.vt;
    g_attack_more += weapon.power + weapon.attack + coat.attack + wing.attack;
    g_defence_more += weapon.defence + (coat.power + coat.defence) + wing.defence;
    g_critical += weapon.critical + weapon.critical_more + coat.critical + coat.critical_more + wing.critical + wing.critical_more;
    g_attack_effects |= (u16)(weapon.effects | coat.effects | wing.effects);
    number |= (u16)(weapon.protects | coat.protects | wing.protects);
    if (g_weapon == 20) {
        player_weapon_power(&weapon, 0);
        g_hp_max += weapon.hp;
        g_vt_max += weapon.vt;
        g_attack_more += weapon.power + weapon.attack;
        g_defence_more += weapon.defence;
        g_critical += weapon.critical + weapon.critical_more;
        g_attack_effects |= weapon.effects;
        number |= weapon.protects;
    }
    if (g_overcharged || g_shield_time) {
        number |= 0x7f00;
    }
    if (g_no_hunger) {
        number |= 7;
    }
    if (number & 1) {
        g_force_protection[0] = 7;
    }
    if (number & 2) {
        g_force_protection[1] = 7;
    }
    if (number & 4) {
        g_force_protection[2] = 7;
    }
    if (number & 0x100) {
        g_protection[0] = 10;
    }
    if (number & 0x200) {
        g_protection[1] = 10;
    }
    if (number & 0x400) {
        g_protection[2] = 10;
    }
    if (number & 0x800) {
        g_protection[3] = 10;
    }
    if (number & 0x1000) {
        g_protection[4] = 10;
    }
    if (number & 0x2000) {
        g_protection[5] = 10;
    }
    if (number & 0x4000) {
        g_protection[6] = 10;
    }
    if (g_weapon == 12) {
        g_critical >>= 1;
    }
    if (g_coat == 11) {
        g_critical >>= 1;
    }
    if ((g_player.flags & IN_LUST) && g_brand == 20) {
        g_critical = 99;
    }
    if (g_attack_more > 99) {
        g_attack_more = 99;
    } else if (g_attack_more < -99) {
        g_attack_more = -99;
    }
    if (g_defence_more > 99) {
        g_defence_more = 99;
    } else if (g_defence_more < -99) {
        g_defence_more = -99;
    }
    if (g_base_attack > 99) {
        g_base_attack = 99;
    }
    if (g_base_defence > 99) {
        g_base_defence = 99;
    }
    if (g_attack_grown > 99) {
        g_attack_grown = 99;
    }
    if (g_defence_grown > 99) {
        g_defence_grown = 99;
    }
    if (g_player_attack > g_base_attack) {
        g_player_attack = g_base_attack;
    } else if (g_player_attack < 0) {
        g_player_attack = 0;
    }
    if (g_player_defence > g_base_defence) {
        g_player_defence = g_base_defence;
    } else if (g_player_defence < 0) {
        g_player_defence = 0;
    }
    g_attack = g_attack_grown + (g_player_attack + g_attack_more);
    g_defence = g_defence_grown + (g_player_defence + g_defence_more);
    if (g_hp_max > 999) {
        g_hp_max = 999;
    } else if (g_hp_max < 0) {
        g_hp_max = 0;
    }
    if (g_vt_max > 999) {
        g_vt_max = 999;
    } else if (g_vt_max < 0) {
        g_vt_max = 0;
    }
    if (g_attack > 999) {
        g_attack = 999;
    } else if (g_attack < 0) {
        g_attack = 0;
    }
    if (g_defence > 999) {
        g_defence = 999;
    } else if (g_defence < 0) {
        g_defence = 0;
    }
    if (g_critical > 99) {
        g_critical = 99;
    } else if (g_critical < 0) {
        g_critical = 0;
    }
    if (g_hp > g_hp_max) {
        g_hp = g_hp_max;
    } else if (g_hp < 0) {
        g_hp = 0;
    }
    if (g_vt > g_vt_max) {
        g_vt = g_vt_max;
    } else if (g_vt < 0) {
        g_vt = 0;
    }
    return strong;
}

void coat_power(ItemPower *out, Item *item, s32 all) {
    ItemInfo *info = item_info(item->id);
    out->power += info->values[2];
    out->protects |= *(u32 *)info->values >> 16;
    if (all) {
        coat_parasite_power(out, item);
    }
    out->defence += item->bonus;
    switch (item->id & 0xff) {
    case 7:
        out->hp += ((s16 *)info->values)[3];
        break;
    case 8:
        out->vt += ((s16 *)info->values)[3];
        break;
    case 9:
        out->attack += ((s16 *)info->values)[3];
        break;
    case 10:
        out->critical_more += ((s16 *)info->values)[3];
        break;
    }
    if ((item->flags & 1) && g_wing == 12 && (item->id & 0xff) == 16) {
        out->power *= 2;
        out->defence *= 2;
    }
}

/* A thrown item hits somebody. */
void item_hit(Actor *item, Actor *hit) {
    Actor *actor;
    ActorInfo *info;
    switch (actor_info(item)->item.id) {
    case 0x11a:
    case 0x312:
    case 0x40d:
    case 0x70d:
    case 0x70e:
    case 0x70f:
        sound_play(0x11c, 0x200, (s32)item);
        break;
    case 0x716:
        sound_play(0x131, 0x200, (s32)item);
        enemies_wake(1);
        break;
    case 0x110:
        sound_play(0x132, 0x200, (s32)item);
        break;
    case 0x905:
        health_tell(hit);
        actor_remove(item);
        return;
    case 0x90d:
        sound_play(0x130, 0x200, (s32)item);
        message_show(g_say_damage, actor_hit(item, hit, 0, item->angle, 0xc000), 0);
        actor_remove(item);
        return;
    case 0x912:
        actor = actor_add(player_blast, 15, 0);
        if (actor) {
            actor->x = item->x;
            actor->z = item->z;
        }
        actor_remove(item);
        return;
    case 0x913:
        actor_set_attack(item, 80, 1);
        break;
    case 0x914:
        status_add(hit, IN_LUST);
        actor_remove(item);
        return;
    case 0x915:
        message_show(g_say_grotesque_has, 0, (s32)TEXT(0x52c));
        sound_play(0xaa29, 0x200, (s32)item);
        info = actor_info(hit);
        info->shield_time = 300;
        actor_remove(item);
        return;
    case 0x916:
        healing_lights(hit);
        heal(hit, 999);
        message_show(g_say_hp_all, 0, 0);
        sound_play(0xaa11, 0, (s32)hit);
        actor_remove(item);
        return;
    default:
        sound_play(0x130, 0x200, (s32)item);
        break;
    }
    message_show(g_say_damage, actor_hit(item, hit, 0, -0x1000, 0), 0);
    actor_remove(item);
}

void item_show(Actor *item) {
    item_update(item, 0);
}

/* Makes a new item of this number, in the bag or as an actor: known or not, good or bad, sometimes cursed. */
void item_make(void *place, u16 id) {
    Item *item;
    ItemInfo *info;
    u16 bonus;
    u16 luck;
    u16 n;
    s32 flags;
    bonus = item_level();
    info = item_info(id);
    flags = 0;
    if ((id & 0xff00) == 0xe00) {
        flags = 0x8000;
        bonus = 0;
    } else {
        luck = random_range(0, 255);
        if (luck < (bonus + info->chances)[4]) {
            flags |= 0x8000;
        }
        if ((g_region & 0xff00) == 0x200) {
            flags |= 0x8000;
        }
        if (info->bonuses) {
            luck = random_range(0, 15);
            n = 0;
            while (1) {
                bonus = info->bonuses[n].bonus;
                if (luck < info->bonuses[n].chance) {
                    break;
                }
                luck -= info->bonuses[n].chance;
                n++;
            }
        } else {
            bonus = 0;
        }
        switch (id & 0xff00) {
        case SWORD:
            flags |= *(s32 *)info->values;
            break;
        case COAT:
            flags |= *(s32 *)info->values;
            break;
        case WING:
            flags |= *(s32 *)info->values;
            break;
        case HEART:
        case FLESH:
            flags |= bonus;
            bonus = 0;
            if (id != 0x503 && id != 0x604 && !(g_story_flags & STORY_FLOOR_FALLEN)
                && (g_region == 0x10d || g_region == 0x10e || g_region == 0x10f || g_region == 0x110)) {
                if (g_game_flags & 0x400000) {
                    flags |= 0x1000;
                } else {
                    flags &= ~0x1000;
                }
            }
            break;
        }
    }
    if ((Actor *)place >= g_actors && (u8 *)place < (u8 *)g_small_effects) {
        item = &actor_info(place)->item;
    } else {
        item = place;
    }
    item->flags = flags;
    item->id = id;
    item->bonus = bonus;
    for (n = 0; n < 8; n++) {
        item->powers[n] = 0;
    }
    item->kills = 0;
    item->lasts = random_range(64, 192);
    switch (id & 0xff00) {
    case SWORD:
        if (random_range(0, 255) < info->values[6]) {
            item->brand = 11;
        }
        if ((id & 0xff) == 27) {
            item->time = random_range(60, 900);
        }
        break;
    case COAT:
        if (random_range(0, 255) < info->values[4]) {
            item->brand = 11;
        }
        break;
    case WING:
        if (random_range(0, 255) < info->values[2]) {
            item->brand = 11;
        }
        break;
    case BOX:
        switch (id & 0xff) {
        case 21:
            item->time = random_range(60, 600);
            break;
        case 22:
            item->time = random_range(60, 600);
            break;
        case 23:
            item->time = random_range(60, 600);
            break;
        }
        luck = random_range(0, 15);
        if (*(s32 *)&info->values && luck < info->values[0]) {
            item->trapped = luck + 1;
        } else {
            item->trapped = 0;
        }
        break;
    case PARASITE:
        item->kinds = item_kind_bit(id);
        switch (id & 0xff) {
        case 5:
            item->hp_more = bonus;
            break;
        case 6:
            item->vt_more = bonus;
            break;
        case 7:
            item->attack_more = bonus;
            break;
        case 8:
            item->defence_more = bonus;
            break;
        case 9:
            item->critical_more = bonus;
            break;
        case 23:
            item_make(item, random_range(2, 17) | PARASITE);
            item->real_id = item->id;
            item->id = 0xd17;
            break;
        }
        break;
    }
}

void health_tell(Actor *actor) {
    sound_play(0xaa0e, 0, 0);
    message_show(g_say_hp_left, actor_info(actor)->hp, 0);
}

/* Gives somebody health back. -0x7fff = as much as was missing; -0x8000 = takes half of it. */
void heal(Actor *actor, s16 amount) {
    ActorInfo *info;
    EnemyStats *stats;
    u16 to;
    if (actor == g_actors) {
        switch ((u16)amount) {
        case 0x8000:
            g_hp >>= 1;
            if (g_hp == 0) {
                g_hp = 1;
            }
            break;
        case 0x8001:
            player_values_update();
            to = g_hp_max - g_hp;
            if (to == 0) {
                to = 1;
            }
            if (!(g_game_flags & 0x20)) {
                if (g_hp < to) {
                    message_show(g_say_hp_up, to - g_hp, 0);
                } else if (g_hp > to) {
                    message_show(g_say_hp_down, g_hp - to, 0);
                } else {
                    to++;
                    message_show(g_say_hp_up, 1, 0);
                }
            }
            g_hp = to;
            break;
        default:
            g_hp += amount;
            break;
        }
        player_values_update();
        if (g_hp < 34) {
            if (!(g_heard & 2)) {
                g_heard &= ~3;
                g_heard |= 2;
                sound_play(0xaa02, 0, 0);
            }
        } else if (!(g_heard & 1)) {
            g_heard &= ~3;
            g_heard |= 1;
            sound_play(0xaa00, 0, 0);
        }
    } else if (actor_kind(actor) < 50) {
        info = actor_info(actor);
        stats = actor_stats(actor);
        switch ((u16)amount) {
        case 0x8000:
            info->hp >>= 1;
            if (info->hp == 0) {
                info->hp = 1;
            }
            break;
        case 0x8001:
            to = stats->hp - info->hp;
            if (to == 0) {
                to = 1;
            }
            if (info->hp < to) {
                message_show(g_say_hp_up, to - info->hp, 0);
            } else if (info->hp > to) {
                message_show(g_say_hp_down, info->hp - to, 0);
            } else {
                to++;
                message_show(g_say_hp_up, 1, 0);
            }
            info->hp = to;
            break;
        default:
            info->hp += amount;
            break;
        }
        if (info->hp > stats->hp) {
            info->hp = stats->hp;
        } else if (info->hp < 0) {
            info->hp = 0;
        }
    }
}

/* From now on it lies on the floor. */
void item_lie(Actor *item) {
    item_set_shape(item);
    if ((actor_info(item)->item.id & 0xff00) == TRAP) {
        item->own6c = random_range(0, 1);
    }
    item->update = (void *)item_show;
    item->step = 0xc0;
}

void item_show_turned(Actor *item) {
    item_update(item, 1);
}

/* The brand that feels traps: tells of one that the player looks at. */
void trap_feel(Actor *item) {
    ActorInfo *info = actor_info(item);
    u32 flags = item->flags;
    item->flags &= ~0x1000;
    if (actor_sees_near(g_actors, item, 0xc0000, 0x1000)) {
        if (!(item->flags & 1)) {
            message_show(g_say_name_only, 0, item_name(&info->item));
            flags |= 1;
        }
    } else {
        flags &= ~1;
    }
    item->flags = flags;
}

void item_go_away(Actor *item) {
    item->update = (void *)item_fade_away;
    item->wait = 200;
    if (item->y > -0x28000) {
        item->dy = -0x1000;
    } else {
        item->dy = 0x1000;
    }
    item->scale_x = item->scale_y = 0x1000;
}

void item_draw_at(Actor *item, Vec3 *pos) {
    u16 kind;
    if (item->scale_x | item->scale_y | item->scale_z) {
        g_scale_kept[0] = item->scale_x;
        g_scale_kept[1] = item->scale_y;
        g_scale_kept[2] = item->scale_z;
    } else {
        g_scale_kept[0] = g_scale_kept[1] = g_scale_kept[2] = 0x1000;
    }
    kind = ((actor_info(item)->item.id & 0xff00) >> 8) - 1;
    thing_draw(item, 0, g_item_models[kind], &g_item_no_turn, pos, g_scale_kept, kind, (s16)(g_item_pages[kind] + 8), 0, 0);
}

/* ---- the bag ---- */

/* 0 = it is full. A second 0x704 becomes the twin of the first. */
u16 bag_add(Item *item) {
    Item *to = g_bag;
    Item *first = to;
    u16 n;
    do {
        if (to->id == 0) {
            shelf_forget(item);
            if (g_brand == 5) {
                item->flags |= 0x8000;
            }
            for (n = 0; n < sizeof(Item); n++) {
                ((u8 *)to)[n] = ((u8 *)&g_bag[20])[n] = ((u8 *)item)[n];
            }
            if (item->id == 0x704) {
                for (item = first; item < to; item++) {
                    if (item->id == 0x704) {
                        to->bonus = g_bag[20].bonus = item->bonus;
                        break;
                    }
                }
            }
            return 1;
        }
    } while (++to < &g_bag[20]);
    return 0;
}

u16 bag_add_actor(Actor *item) {
    return bag_add(&actor_info(item)->item);
}

/* Takes an item out: the one at a place, or with a number of more than a byte the first of its kind (that is worn, unless
 * "any"). Returns the place. */
u16 bag_remove(u16 which, s32 any, Item *items, s32 count, u16 *place) {
    u16 old = *place;
    u16 at;
    s32 found, worn;
    Item *item;
    if (!(which & 0xff00)) {
        at = which;
    } else {
        found = 0;
        at = 0;
        item = items;
        do {
            if (any == 0) {
                worn = 0;
                if (item->id == which && (item->flags & 1)) {
                    worn = 1;
                }
                found = (u16)worn;
            }
            if (found) {
                break;
            }
            at++;
        } while (++item < items + count);
    }
    if (at < 10) {
        *place = at;
    } else {
        *place = at % 10 | at / 10 * 0xa00;
    }
    items_remove(items, count, place);
    at = *place;
    *place = old;
    return at;
}

u16 bag_take(u16 which, s32 any) {
    return bag_remove(which, any, g_bag, 20, &g_bag_place);
}

/* A thief takes something out of the bag. */
s32 bag_steal(Actor *thief) {
    Item *item, *to;
    u16 at, n;
    s32 got;
    n = bag_count();
    if (n == 0) {
        return 0;
    }
    at = random_range(0, n - 1);
    for (n = 0; n < 20; n++) {
        item = &g_bag[at];
        if (item->id && bag_can_steal(item)) {
            to = &actor_info(thief)->item;
            for (n = 0; n < sizeof(Item); n++) {
                ((u8 *)to)[n] = ((u8 *)item)[n];
            }
            got = 1;
            if (to->flags & 1) {
                if (to->id == 0x119 || to->id == 0x30f) {
                    to->bonus = 0;
                } else if (to->id == 0x11a || to->id == 0x312 || to->id == 0x40d) {
                    sound_play(0x11c, 0, 0);
                    message_show(g_say_breaks, 0, (s32)TEXT(*item_info(to->id)->text));
                    got = 0;
                    to->id = 0;
                }
            }
            to->flags &= ~0xff;
            to->kills = 0;
            bag_take(at, 0);
            player_values_update();
            return got;
        }
        at++;
        if (at >= 20) {
            at = 0;
        }
    }
    return 0;
}

u16 bag_count(void) {
    u16 count = 0;
    Item *item = g_bag;
    do {
        if (item->id) {
            count++;
        }
    } while (++item < &g_bag[20]);
    return count;
}

s32 bag_can_steal(Item *item) {
    return g_brand == 3 ? 0 : 1;
}

/* The player dies: what has the brand that stays goes to the shelf, for the next try. */
void shelf_fill(void) {
    u16 n;
    Item *item;
    Item *to;
    for (n = 0; n < sizeof(Item) * 20; n++) {
        ((u8 *)g_state.shelf)[n] = 0;
    }
    item = g_bag;
    to = g_state.shelf;
    do {
        if (item->id == 0) {
            break;
        }
        if (item->brand == 7) {
            for (n = 0; n < sizeof(Item); n++) {
                ((u8 *)to)[n] = ((u8 *)item)[n];
            }
            to->brand = 10;
            to->flags |= 0x200;
            to->flags &= ~0xff;
            to->kills = 0;
            to++;
        }
    } while (++item < &g_bag[20]);
}

/* ---- the chests ---- */

u16 chest_count(void) {
    u16 count = 0;
    Item *item = CHEST;
    u16 n;
    do {
        if (item->id) {
            count++;
        }
    } while (++item < CHEST + g_chest_size);
    item = THINGS;
    n = 20;
    do {
        if (item->id) {
            count++;
        }
        item++;
    } while (--n);
    return count;
}

/* Puts an item into the chest; 0 = there is no space. */
s32 chest_put(Actor *actor) {
    ActorInfo *info;
    Item *to;
    u16 n;
    Item *from;
    if (chest_count() >= g_chest_size) {
        return 0;
    }
    info = actor_info(actor);
    if ((info->item.id & 0xff00) == 0xe00) {
        to = THINGS;
    } else {
        to = CHEST;
    }
    while (1) {
        if (to->id == 0) {
            break;
        }
        to++;
    }
    if (info->item.flags & 0x8000) {
        item_know(info->item.id);
    }
    from = &info->item;
    for (n = 0; n < sizeof(Item); n++) {
        ((u8 *)to)[n] = ((u8 *)from)[n];
    }
    to->flags &= ~0xff;
    to->kills = 0;
    return 1;
}

/* From now on this kind of item is known. */
void item_know(u16 id) {
    u16 bit = item_known_bit(id);
    g_items_known[(u8)(bit >> 8)] |= (u8)(bit & 0xff);
}

/* Somebody keeps things for the player. */
u16 keeper_take(Actor *actor) {
    u16 taken;
    g_archangel_heard_on |= 8;
    taken = chest_put(actor);
    if (taken) {
        g_collector_answers |= 2;
        g_collector_full++;
        if (g_collector_full >= 5) {
            g_collector_answers |= 4;
        }
    }
    return taken;
}

/* Lays out what has been on the shelf: around the place of death, or anywhere on the first floor of the same region. */
void shelf_lay_out(void) {
    Item *item;
    s32 angle;
    u16 region;
    if (g_progress.tries == 0) {
        return;
    }
    region = g_progress.death_region & 0xf00;
    if (region == 0) {
        if (g_region != 0) {
            return;
        }
    } else if (region == 0x100 || region == 0x200) {
        if (g_region != 0x100) {
            return;
        }
    }
    region = g_region & 0xf00;
    item = g_state.shelf;
    angle = 0;
    do {
        if (item->id) {
            if (region == 0) {
                if (item_lay_down(item, g_progress.death_x, g_progress.death_z, 0x8000, angle) == 0) {
                    return;
                }
            } else if (item_lay_down(item, 0, 0, -0x1000, 0) == 0) {
                return;
            }
        }
        angle += 0xc0;
    } while (++item < &g_state.shelf[20]);
}

/* ---- which items there are ---- */

/* The further down, the better. */
u16 item_level(void) {
    if ((g_region & 0xff) < 5) {
        return 0;
    }
    if ((g_region & 0xff) < 13) {
        return 1;
    }
    if ((g_region & 0xff) < 22) {
        return 2;
    }
    return 3;
}

u16 item_pick_a_kind(void) {
    u16 level = item_level();
    u16 *chances = g_kind_chances[level];
    u16 luck = random_range(0, 255);
    u16 kind = 0x100;
    while (1) {
        if (luck < *chances) {
            break;
        }
        luck -= *chances;
        chances++;
        kind += 0x100;
    }
    if (kind > 0xd00) {
        kind = 0xd00;
    }
    return kind;
}

/* The first item of this number in the bag; worn = 1: that is worn. */
Item *bag_find(u16 id, s32 worn) {
    Item *item = g_bag;
    do {
        if (item->id == id && worn == (item->flags & worn)) {
            return item;
        }
    } while (++item < &g_bag[20]);
    return 0;
}

s32 item_kind_bit(u16 id) {
    if ((id & 0xff00) == PARASITE) {
        s32 n = id & 0xff;
        s32 bit = 1;
        n--;
        bit <<= n;
        return bit;
    }
    return 0;
}

/* Can it still go bad? */
u16 item_can_rot(Item *item) {
    if ((item->flags & 0x2000) || item->id == 0x503 || item->id == 0x604) {
        return 0;
    }
    return 1;
}

u16 item_bit(u16 id) {
    s32 kind;
    u16 bit;
    if ((kind = id & 0xff00) == 0xe00) {
        return 0;
    }
    bit = 1;
    kind >>= 8;
    kind--;
    bit <<= (u16)kind;
    return bit;
}

/* The number of the parasite with the lowest of these bits. */
u16 parasite_of_bit(s32 bits) {
    u16 id = 0xd01;
    s32 bit = 1;
    while (1) {
        if (bits & bit) {
            return id;
        }
        id++;
        bit <<= 1;
    }
}

/* The numbers of the two parasites that one is made of. */
s32 item_two_ids(Item *parasite) {
    s32 bits = item_kind_bit(parasite->id);
    bits |= 0x100000;
    bits = parasite->kinds & ~bits;
    if (bits) {
        bits = parasite_of_bit(bits);
    } else {
        bits = 0;
    }
    return bits << 16 | parasite->id;
}

/* ---- what the player wears ---- */

/* how = 0xffff: not that of the sword that changes with the health. */
u16 player_weapon_power(ItemPower *out, u16 how) {
    Item *item;
    ItemInfo *info;
    out->power = 0;
    out->critical = 0;
    out->effects = 0;
    out->protects = 0;
    out->attack = 0;
    out->defence = 0;
    out->hp = 0;
    out->vt = 0;
    out->critical_more = 0;
    if (g_weapon == 0 || g_weapon == 0x201) {
        return 0;
    }
    if (how == 0xffff && g_weapon == 20) {
        return 0;
    }
    if (g_weapon == 0x1313) {
        item = g_bag;
        if (g_game_flags & 2) {
            do {
                if ((item->flags & 1) && item->id == 0x113) {
                    info = item_info(item->id);
                    out->effects |= *(u32 *)info->values >> 16;
                    out->power += info->values[2];
                    out->critical += info->values[3];
                    out->attack += item->bonus;
                    weapon_parasite_power(out, item);
                }
            } while (++item < &g_bag[20]);
            out->power >>= 1;
            *(u16 *)&out->critical >>= 1;
            out->attack >>= 1;
        } else {
            do {
                if ((item->flags & 1) && item->id == 0x113) {
                    info = item_info(item->id);
                    out->effects |= *(u32 *)info->values >> 16;
                    out->power += info->values[2];
                    out->critical += info->values[3];
                    out->attack += item->bonus;
                    weapon_parasite_power(out, item);
                }
            } while (++item < &g_bag[20]);
        }
        return 0;
    }
    item = bag_find(g_weapon | SWORD, 1);
    return weapon_power(out, item, 1);
}

void player_coat_power(ItemPower *out) {
    out->power = 0;
    out->critical = 0;
    out->effects = 0;
    out->protects = 0;
    out->attack = 0;
    out->defence = 0;
    out->hp = 0;
    out->vt = 0;
    out->critical_more = 0;
    if (g_coat) {
        coat_power(out, bag_find(g_coat | COAT, 1), 1);
    }
}

void player_wing_power(ItemPower *out) {
    Item *item;
    out->power = 0;
    out->critical = 0;
    out->effects = 0;
    out->protects = 0;
    out->attack = 0;
    out->defence = 0;
    out->hp = 0;
    out->vt = 0;
    out->critical_more = 0;
    if (g_wing) {
        item = bag_find(g_wing | WING, 1);
        out->protects |= *(u32 *)item_info(g_wing | WING)->values >> 16;
        switch (g_wing) {
        case 2:
            out->attack += item->bonus;
            break;
        case 3:
            out->defence += item->bonus;
            break;
        case 4:
            out->critical_more += item->bonus;
            break;
        case 5:
            out->hp += item->bonus;
            out->vt += item->bonus;
            out->attack += item->bonus;
            out->defence += item->bonus;
            break;
        }
    }
}

/* What the weapon in hand goes with. */
s32 weapon_kinds(void) {
    s32 kinds;
    Item *item;
    if (g_weapon == 0x1313) {
        item = g_bag;
        kinds = 0;
        do {
            if (item->id == 0x113 && (item->flags & 1)) {
                kinds |= item->kinds;
            }
        } while (++item < &g_bag[20]);
    } else {
        item = bag_find(g_weapon | SWORD, 1);
        kinds = item->kinds;
    }
    if (g_parasite_kinds & 0x10000) {
        kinds |= 0x10000;
    }
    return kinds;
}

s32 bag_has(u16 id) {
    u16 n;
    for (n = 0; n < 20; n++) {
        if (g_bag[n].id == id) {
            return 1;
        }
    }
    return 0;
}

s32 bag_has_kind(u16 id) {
    u16 n;
    id &= 0xff00;
    for (n = 0; n < 20; n++) {
        if ((g_bag[n].id & 0xff00) == id) {
            return 1;
        }
    }
    return 0;
}

/* Like heal, for the player's vitality. */
void vt_change(s16 amount) {
    u16 to;
    switch ((u16)amount) {
    case 0x8000:
        g_vt >>= 1;
        if (g_vt == 0) {
            g_vt = 1;
        }
        break;
    case 0x8001:
        player_values_update();
        to = g_vt_max - g_vt;
        if (to == 0) {
            to = 1;
        }
        if (!(g_game_flags & 0x20)) {
            if (g_vt < to) {
                message_show(g_say_vt_up, to - g_vt, 0);
            } else if (g_vt > to) {
                message_show(g_say_vt_down, g_vt - to, 0);
            } else {
                to++;
                message_show(g_say_vt_up, 1, 0);
            }
        }
        g_vt = to;
        break;
    default:
        g_vt += amount;
        break;
    }
    player_values_update();
    if (amount > 0) {
        g_vt_part = 0;
    }
}

/* The sword that gets better by being used. */
void sword_grow(u32 amount) {
    Item *item = bag_find(g_weapon | SWORD, 1);
    item->time = item->time + amount;
    if (item->time > 150) {
        message_show(g_say_evolves, 0, (s32)TEXT(0x80a));
        item->time -= 150;
        item->bonus++;
        if (item->bonus > 99) {
            item->bonus = 99;
        }
    }
}

/* Every so often: things in the bag break, double, grow, rot away, or do what is their habit. */
void bag_update(void) {
    Item *item, *to;
    ItemHabit *habit;
    u16 at, n, lasts;
    if (g_player.flags & 0x1000) {
        return;
    }
    at = 0;
    item = g_bag;
    do {
        if (item->flags & 2) {
            if (item->id == 0x11a || item->id == 0x312 || item->id == 0x40d) {
                message_show(g_say_breaks, 0, (s32)TEXT(*item_info(item->id)->text));
                bag_take(at, 0);
                player_values_update();
                sound_play(0x11c, 0, 0);
            }
        } else if (item->flags & 4) {
            item->flags &= ~4;
            to = g_bag;
            do {
                if (to->id == 0) {
                    for (n = 0; n < sizeof(Item); n++) {
                        ((u8 *)to)[n] = ((u8 *)item)[n];
                    }
                    to->brand = 0;
                    to->flags &= ~0xff;
                    to->kills = 0;
                    n = to->id & 0xff00;
                    if (n == SWORD || n == COAT) {
                        lasts = to->lasts;
                        for (n = 0; n < 8; n++) {
                            to->powers[n] = 0;
                        }
                        to->lasts = lasts;
                        to->bonus = 0;
                    }
                    message_show(g_say_splits, 0, item_name(to));
                    break;
                }
            } while (++to < &g_bag[20]);
        } else if (item->flags & 8) {
            item->flags &= ~8;
            if (item->id == 0xd01) {
                item_make(item, item->bonus);
                item->flags |= 0x8000;
                message_show(g_say_larva_becomes, 0, item_name(item));
            } else if (item->id == 0x119) {
                item->bonus++;
                if (item->bonus > 99) {
                    item->bonus = 99;
                }
                player_values_update();
                message_show(g_say_evolves, 0, (s32)TEXT(0x83a));
            } else if (item->id == 0x30f) {
                item->bonus++;
                if (item->bonus > 99) {
                    item->bonus = 99;
                }
                player_values_update();
                message_show(g_say_evolves, 0, (s32)TEXT(0xb7c));
            }
        }
        if (item->id && item->id != 0xd17 && item->id != 0xd15 && (item->kinds & 0x100000)) {
            if (item->lasts) {
                item->lasts--;
            } else {
                message_show(g_say_flies_away, 0, item_name(item));
                bag_take(at, 0);
                player_values_update();
                sound_play(0xaa16, 0, 0);
            }
        }
        at++;
    } while (++item < &g_bag[20]);
    item = g_bag;
    do {
        habit = g_item_habits;
        while (1) {
            if (habit->id == 0) {
                break;
            }
            if (item->id == habit->id) {
                habit->update(item);
                break;
            }
            habit++;
        }
    } while (++item < &g_bag[20]);
}

/* The text of an item's name for message_show; bit 0 = the address of two. */
s32 item_name(Item *item) {
    s32 name;
    if ((item->flags & 0x8000) || g_brand == 5) {
        name = (s32)item_text(item->id);
        if ((item->id & 0xff00) == PARASITE && item->id != 0xd17 && parasite_is_mixed(item)) {
            g_mixed_name[0] = name;
            g_mixed_name[1] = (s32)item_text((u16)((u32)item_two_ids(item) >> 16 & 0xffff));
            name = (s32)g_mixed_name;
            return name | 1;
        }
    } else {
        name = g_unknown_names[(u16)(((item->id & 0xff00) >> 8) - 1)];
    }
    return name;
}

/* ---- the list of known items ---- */

/* Where an item's bit is: high byte = which byte, low byte = the bit. */
u16 item_known_bit(u16 id) {
    u16 left;
    u16 count;
    u8 at;
    u8 bit;
    u16 n;
    left = (id & 0xff) - 1;
    id >>= 8;
    id--;
    at = 0;
    bit = 1;
    for (n = 0; n < id; n++) {
        for (count = g_kind_counts[n]; count; count--) {
            bit <<= 1;
            if (bit == 0) {
                bit = 1;
                at++;
            }
        }
    }
    while (left) {
        bit <<= 1;
        if (bit == 0) {
            bit = 1;
            at++;
        }
        left--;
    }
    n = at;
    n <<= 8;
    n |= bit;
    return n;
}

u8 item_is_known(u16 id) {
    u16 bit = item_known_bit(id);
    return (u8)(bit & 0xff) & g_items_known[(u8)(bit >> 8)];
}

u16 items_known_count(void) {
    u16 count = 0;
    u16 n;
    u8 bit;
    for (n = 0; n < 40; n++) {
        bit = 1;
        do {
            if (bit & g_items_known[n]) {
                count++;
            }
            bit <<= 1;
        } while (bit);
    }
    return count;
}

/* How many items there are. */
s32 items_count(void) {
    return 242;
}

/* An item that is not known yet; 0 = all are. */
u16 item_unknown_pick(void) {
    u16 number;
    u16 first;
    u16 id;
    u16 kind;
    id = random_range(0, 12);
    kind = g_kinds_to_tell[id];
    number = random_range(1, g_kind_counts[id]);
    first = id = kind | number;
    do {
        if (item_is_known(id) == 0) {
            return id;
        }
        number++;
        if (number > g_kind_counts[(kind >> 8) - 1]) {
            kind += 0x100;
            number = 1;
            if (kind >= 0xe00) {
                kind = 0x100;
            }
        }
        id = kind | number;
    } while (first != id);
    return 0;
}

/* Picks several different ones; returns how many. */
u16 items_unknown_pick(u16 count, u16 *out) {
    u8 known[40];
    u16 n, done, id;
    for (n = 0; n < 40; n++) {
        known[n] = g_items_known[n];
    }
    for (n = 0; n < count; n++) {
        out[n] = 0;
    }
    done = 0;
    while (count && (id = item_unknown_pick())) {
        *out++ = id;
        id = item_known_bit(id);
        g_items_known[(u8)(id >> 8)] |= (u8)(id & 0xff);
        done++;
        count--;
    }
    for (n = 0; n < 40; n++) {
        g_items_known[n] = known[n];
    }
    return done;
}

/* Makes all items of a kind known; returns how many are new. */
u16 kind_know(u16 kind) {
    u16 left = g_kind_counts[(kind >> 8) - 1];
    u16 count = 0;
    u16 n = 1;
    do {
        if (item_is_known(kind | n) == 0) {
            item_know(kind | n);
            count++;
        }
        n++;
    } while (--left);
    return count;
}
