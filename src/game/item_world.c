#include "globals.h"
#include "item.h"

/* Items that lie on the floor or fly, and items in the bag that do something by themselves. */

extern __declspec(data) Actor g_actors[];
extern __declspec(data) ImagePlace g_image_places[];
extern __declspec(data) s16 g_hp, g_hp_max;
extern __declspec(data) s16 g_shake_angle;
extern __declspec(data) u8 g_brand, g_parasite;
extern __declspec(data) s32 g_parasite_kinds;
extern __declspec(data) u16 g_parasite_hp, g_parasite_vt;
extern __declspec(data) u8 g_parasite_attack, g_parasite_defence, g_parasite_critical;
extern __declspec(data) s32 g_contact_distance;
extern __declspec(data) SVec3 g_marker_model;
extern __declspec(data) u8 g_item_models[][0x1c];       /* 0x800f7cfc */
extern __declspec(data) s32 g_item_pages[];
extern __declspec(data) void (*g_item_throws[])(Actor *item);       /* 0x800f6688 */
extern __declspec(data) u16 g_item_falls[];             /* 0x800f66c0 */
extern __declspec(data) u16 g_item_sounds[];            /* 0x800f66dc */
extern __declspec(data) void (*g_item_hits[])(Actor *item, Actor *hit);     /* 0x800f66f8 */
extern __declspec(data) u16 g_say_legs_numb[], g_say_coat_off[], g_say_box_eats[], g_say_box_spreads[];     /* texts */

extern void sound_play(s32 id, s32 a1, s32 a2);
extern u32 random_next(void);
extern void item_find_player_touching(Actor *item);
extern void trap_feel(Actor *item);
extern void item_draw_at(Actor *item, Vec3 *pos);
extern void trap_update(Actor *item);
extern u16 actor_kind(Actor *actor);
extern u16 actor_index(Actor *actor);
extern void sprite_load_standin(Actor *actor, s32 hidden);
extern s32 thing_draw(Actor *actor, s32 a1, void *model, void *turn, Vec3 *pos, void *scale, s16 a6, s16 a7, s32 a8, u16 a9);
extern void item_make(void *item, u16 id);
extern void item_set_shape(Actor *item);                  /* 0x800e2f54 */
extern s32 actor_send_to_room(Actor *actor, u16 room);
extern void actor_set_speed(s32 speed, s32 up, s32 angle, Actor *actor);
extern u16 bag_count(void);                             /* 0x800e79b4 */
extern u16 bag_take(u16 id, s32 a1);
extern s32 item_name(Item *item);                       /* 0x800e8e6c */
extern u16 player_values_update(void);
extern void enemies_wake(u16 which);
extern Item *bag_item(u16 place);
extern Actor *contact_with_actors(Actor *actor, Actor *first, s32 a2);
extern void bone_hit(Actor *item, Actor *hit);
extern void shield_start(Actor *actor);
extern void light_cross(Actor *item);
extern void actor_move(Actor *actor);
extern u16 contact_room_level(Actor *actor);
extern u16 contact_standing(Actor *actor);
extern void bone_tell(Actor *item, ActorInfo *info);
extern void bone_home_begin(Actor *item);
extern void hp_take(u16 amount);
void item_show(Actor *item);
void item_update(Actor *item, s32 turned);
void item_shadow_clear(Actor *item);

typedef struct { s32 x, y, z; } Scale;

/* Draws an item that lies about; hearts grow and shrink as if they beat. Who hallucinates sees enemies in place
 * of items. turned = with its own angle. */
void item_update(Actor *item, s32 turned) {
    SVec3 turn;
    Scale scale;
    ActorInfo *info = actor_info(item);
    Actor *actor, *near;
    u16 kind = ((info->item.id & 0xff00) >> 8) - 1;
    u16 which, seen;
    if ((info->item.id & 0xff00) == TRAP) {
        if (item->flags & 0x200) {
            if (!(item->flags & 0x100)) {
                item_find_player_touching(item);
            }
        } else {
            if (g_brand == 17) {
                trap_feel(item);
            }
            if (item->own6c) {
                if ((which = info->item.id & 0xff) == 2 || which == 3 || which == 4 || which == 4 || which == 5 || which == 6
                    || which == 7 || which == 14 || which == 19) {
                    if (!(item->flags & 0x100)) {
                        item_find_player_touching(item);
                    }
                } else {
                    trap_update(item);
                    if (item->update == 0) {
                        return;
                    }
                }
            } else {
                trap_update(item);
                if (item->update == 0) {
                    return;
                }
            }
        }
        if (item->own6c) {
            kind = 14;
        }
    } else if (!(item->flags & 0x100)) {
        item_find_player_touching(item);
    }
    if (g_player.flags & IN_LUST) {
        if (actor_is_near_camera(item)) {
            actor = &g_actors[1];
            near = 0;
            seen = 0;
            do {
                info = actor_info(actor);
                if (actor != item && actor->update && !(actor->flags & 0x1000) && info->id
                    && (actor_kind(actor) < 50 || actor->y == 0x7fff000)) {
                    near = actor;
                    if (actor_is_near_camera(actor) || actor->y == 0x7fff000) {
                        seen = 1;
                        break;
                    }
                }
            } while (++actor < &g_actors[15]);
            if (near == 0) {
                actor = actor_add(item_shadow_clear, 1, 0);
                if (actor == 0) {
                    return;
                }
                actor->y = 0x7fff000;
                info = actor_info(actor);
                kind = actor_index(actor) - 1;
                info->id = kind * 18 + 119;
                info->rooms = &g_image_places[kind + 0x26f];
                sprite_load_standin(actor, 1);
            } else if (seen == 0) {
                sprite_load_standin(near, 1);
                info = actor_info(near);
            } else if (actor->y == 0x7fff000) {
                sprite_load_standin(actor, 1);
            }
            seen = info->id & 0x3ff;
            scale.x = scale.y = scale.z = 0x1000;
            thing_draw(item, 0, &g_marker_model, 0, (Vec3 *)&item->x, &scale, seen, (s16)(u16)((seen - 119) / 18 * 8 + 21), 0, 0);
        }
    } else {
        scale.x = scale.y = scale.z = 0x1000;
        if (turned) {
            turn.x = item->turn.x;
            turn.y = item->turn.y;
            turn.z = item->turn.z;
            if (item->scale_x | item->scale_y | item->scale_z) {
                scale.x = item->scale_x;
                scale.y = item->scale_y;
                scale.z = item->scale_z;
            }
        } else {
            turn.x = turn.y = turn.z = 0;
            switch (info->item.id & 0xff00) {
            case HEART:
                if (!(info->item.flags & 0x1000)) {
                    if (item->scale_y == 0) {
                        item->scale_x -= 0x40;
                        scale.x = scale.y = scale.z = scale.z + item->scale_x;
                        if (item->scale_x == -0x100) {
                            item->scale_y++;
                        }
                    } else {
                        item->scale_x += 0x10;
                        scale.x = scale.y = scale.z = scale.z + item->scale_x;
                        if (scale.x > 0x1000) {
                            scale.x = scale.y = scale.z = 0x1000;
                        }
                        if (item->scale_x > 0x1c0) {
                            item->scale_x = item->scale_y = 0;
                        }
                    }
                }
                break;
            case PARASITE:
                if ((info->item.id & 0xff) != 23 && (random_next() & 15) < 3) {
                    scale.x += random_next() & 0x1c0;
                }
                break;
            default:
                if (item->scale_x | item->scale_y | item->scale_z) {
                    scale.x = item->scale_x;
                    scale.y = item->scale_y;
                    scale.z = item->scale_z;
                }
                break;
            }
        }
        thing_draw(item, 0, g_item_models[kind], &turn, (Vec3 *)&item->x, &scale, kind, (s16)(g_item_pages[kind] + 8), 0, 0);
    }
}

/* The place in memory for an enemy's picture, while the player hallucinates. */
void item_shadow_clear(Actor *item) {
    if (!(g_player.flags & IN_LUST)) {
        actor_remove(item);
    }
}

/* Something that hovers and then shrinks away. */
void item_fade_away(Actor *item) {
    if (item->wait) {
        item->wait--;
        if (item->wait < 8) {
            item->scale_x -= 0x200;
            item->scale_y -= 0x200;
            if (item->scale_x <= 0) {
                item->scale_x = item->scale_y = 1;
            }
        }
        if (item->y > -0x28000) {
            item->dy -= 0x199;
            if (item->dy < -0x1000) {
                item->dy = -0x1000;
            }
        } else {
            item->dy += 0x199;
            if (item->dy > 0x1000) {
                item->dy = 0x1000;
            }
        }
        item->y += item->dy;
        item_find_player_touching(item);
        item_draw_at(item, (Vec3 *)&item->x);
        return;
    }
    actor_remove(item);
}

/* The item has come from the shelf: takes it off there. */
void shelf_forget(Item *item) {
    u16 n;
    Item *shelf;
    if (item->flags & 0x200) {
        shelf = g_state.shelf;
        do {
            for (n = 0; n < sizeof(Item); n++) {
                if (((u8 *)item)[n] != ((u8 *)shelf)[n]) {
                    break;
                }
            }
            if (n == sizeof(Item)) {
                shelf->id = 0;
                return;
            }
        } while (++shelf < &g_state.shelf[20]);
    }
}

/* Puts a copy of an item on the floor; speed -0x1000 = anywhere, otherwise it is as far away as it would fly. */
Actor *item_lay_down(Item *item, s32 x, s32 z, s32 speed, s32 angle) {
    Actor *actor = actor_add(item_show, 15, 0);
    u16 n;
    Item *to;
    if (actor) {
        to = &actor_info(actor)->item;
        for (n = 0; n < sizeof(Item); n++) {
            ((u8 *)to)[n] = ((u8 *)item)[n];
        }
        item_set_shape(actor);
        if (speed == -0x1000) {
            if (actor_send_to_room(actor, 0x40ff) == 0) {
                actor_remove(actor);
                return 0;
            }
        } else {
            actor_set_speed(speed, 0, angle, actor);
            actor->x = x + actor->dx;
            actor->z = z + actor->dz;
            actor->dx = actor->dy = actor->dz = 0;
        }
    }
    return actor;
}

/* What the parasite that lives on the player adds. */
void player_parasite_power(ItemPower *out) {
    out->power = 0;
    out->critical = 0;
    out->effects = 0;
    out->protects = 0;
    out->attack = 0;
    out->defence = 0;
    out->hp = 0;
    out->vt = 0;
    out->critical_more = 0;
    if (g_parasite) {
        if (g_parasite_kinds & 2) {
            out->effects |= 1;
        }
        if (g_parasite_kinds & 4) {
            out->effects |= 2;
        }
        if (g_parasite_kinds & 8) {
            out->effects |= 4;
        }
        if (g_parasite_kinds & 0x10) {
            out->hp += g_parasite_hp;
        }
        if (g_parasite_kinds & 0x20) {
            out->vt += g_parasite_vt;
        }
        if (g_parasite_kinds & 0x40) {
            out->attack += g_parasite_attack;
        }
        if (g_parasite_kinds & 0x80) {
            out->defence += g_parasite_defence;
        }
        if (g_parasite_kinds & 0x100) {
            out->critical_more += g_parasite_critical;
        }
        if (g_parasite_kinds & 0x200) {
            out->protects |= 0x100;
        }
        if (g_parasite_kinds & 0x400) {
            out->protects |= 0x200;
        }
        if (g_parasite_kinds & 0x800) {
            out->protects |= 0x400;
        }
        if (g_parasite_kinds & 0x1000) {
            out->protects |= 0x800;
        }
        if (g_parasite_kinds & 0x2000) {
            out->protects |= 0x1000;
        }
        if (g_parasite_kinds & 0x4000) {
            out->protects |= 0x2000;
        }
        if (g_parasite_kinds & 0x8000) {
            out->protects |= 0x4000;
        }
    }
}

/* What a parasite on a weapon adds, and on a coat. */
void weapon_parasite_power(ItemPower *out, Item *item) {
    if (item->parasite) {
        if (item->kinds & 2) {
            out->effects |= 1;
        }
        if (item->kinds & 4) {
            out->effects |= 2;
        }
        if (item->kinds & 8) {
            out->effects |= 4;
        }
    }
}

void coat_parasite_power(ItemPower *out, Item *item) {
    if (item->parasite) {
        if (item->kinds & 0x200) {
            out->protects |= 0x100;
        }
        if (item->kinds & 0x400) {
            out->protects |= 0x200;
        }
        if (item->kinds & 0x800) {
            out->protects |= 0x400;
        }
        if (item->kinds & 0x1000) {
            out->protects |= 0x800;
        }
        if (item->kinds & 0x2000) {
            out->protects |= 0x1000;
        }
        if (item->kinds & 0x4000) {
            out->protects |= 0x2000;
        }
        if (item->kinds & 0x8000) {
            out->protects |= 0x4000;
        }
    }
}

/* ---- items that do something in the bag ---- */

/* 0x717 turns other items into things like itself. */
void box_spread(Item *item) {
    Item *other;
    u16 at, n;
    s32 name;
    if (item->time) {
        item->time--;
        return;
    }
    item->time = random_range(60, 600);
    at = bag_count();
    if (at) {
        at = random_range(0, at - 1);
        for (n = 0; n < 20; n++) {
            other = &g_bag[at];
            if (other != item && other->id && other->id != 0x717) {
                name = item_name(other);
                item_make(other, 0x717);
                player_values_update();
                message_show(g_say_box_spreads, 0, name);
                break;
            }
            at++;
            if (at >= 20) {
                at = 0;
            }
        }
    }
}

void box_laugh(Item *item) {
    if (item->time) {
        item->time--;
        return;
    }
    item->time = random_range(60, 600);
    sound_play(0x131, 0, 0);
    enemies_wake(1);
}

/* 0x715 swallows another item. */
void box_swallow(Item *item) {
    Item *other;
    u16 at, n;
    s32 name;
    if (item->bonus == 0) {
        if (item->time) {
            item->time--;
            return;
        }
        at = bag_count();
        if (at) {
            at = random_range(0, at - 1);
            for (n = 0; n < 20; n++) {
                other = &g_bag[at];
                if (other != item && other->id && other->id != 0x715) {
                    item->kept_flags = other->flags;
                    item->kept_id = other->id;
                    item->kept_bonus = other->bonus;
                    item->kept_brand = other->brand;
                    item->kept_parasite = other->parasite;
                    item->kinds = other->kinds;
                    item->hp_more = other->hp_more;
                    item->vt_more = other->vt_more;
                    item->attack_more = other->attack_more;
                    item->defence_more = other->defence_more;
                    item->critical_more = other->critical_more;
                    item->real_id = other->real_id;
                    item->lasts = other->lasts;
                    item->bonus = other->id;
                    name = item_name(other);
                    bag_take(at, 0);
                    player_values_update();
                    sound_play(0x111, 0, 0);
                    message_show(g_say_box_eats, 0, name);
                    break;
                }
                at++;
                if (at >= 20) {
                    at = 0;
                }
            }
        }
        item->time = random_range(60, 600);
    }
}

/* A coat that lets go when an enemy is near. */
void coat_slip_off(Item *item) {
    Actor *actor;
    if ((item->flags & 1) && item->brand != 11) {
        actor = &g_actors[1];
        do {
            if (actor_kind(actor) < 50 && distance_within(g_actors, actor, 0x80000)) {
                item->flags &= ~1;
                player_values_update();
                sound_play(0xaa0a, 0, 0);
                message_show(g_say_coat_off, 0, 0);
                return;
            }
        } while (++actor < &g_actors[15]);
    }
}

/* A sword that makes its owner ill from time to time. */
void sword_curse(Item *item) {
    if ((item->flags & 1) && !(g_player.flags & PARALYSED)) {
        if (item->time) {
            item->time--;
            return;
        }
        item->time = random_range(60, 900);
        if (status_add(g_actors, PARALYSED) & 0x1000000) {
            message_show(g_say_legs_numb, 0, 0);
        }
    }
}

/* ---- throwing ---- */

/* An actor for the item that is at this place of the bag. */
Actor *item_put_down(void *update, u16 place) {
    Actor *actor = actor_add(update, 15, 0);
    u16 n;
    ActorInfo *info;
    Item *item, *to;
    if (actor) {
        info = actor_info(actor);
        item = bag_item(place);
        to = &info->item;
        for (n = 0; n < sizeof(Item); n++) {
            ((u8 *)to)[n] = ((u8 *)item)[n];
        }
        to->flags &= ~0xff;
        to->kills = 0;
        item_set_shape(actor);
    }
    return actor;
}

/* What a thrown parasite does to who is hit. */
void parasite_throw(Actor *item) {
    ActorInfo *info;
    if (item->push == 0) {
        info = actor_info(item);
        if (info->item.kinds & 2) {
            item->forces |= 1;
        }
        if (info->item.kinds & 4) {
            item->forces |= 2;
        }
        if (info->item.kinds & 8) {
            item->forces |= 4;
        }
        if (info->item.kinds & 0x200) {
            item->forces |= 0x100;
        }
        if (info->item.kinds & 0x400) {
            item->forces |= 0x200;
        }
        if (info->item.kinds & 0x800) {
            item->forces |= 0x400;
        }
        if (info->item.kinds & 0x1000) {
            item->forces |= 0x800;
        }
        if (info->item.kinds & 0x2000) {
            item->forces |= 0x1000;
        }
        if (info->item.kinds & 0x4000) {
            item->forces |= 0x2000;
        }
        if (info->item.kinds & 0x8000) {
            item->forces |= 0x4000;
        }
    }
}

void bone_throw(Actor *item) {
    if (item->push == 0 && actor_info(item)->item.id == 0xc03) {
        bone_home_begin(item);
    }
}

void trap_throw(Actor *item) {
    if (item->push == 0) {
        item->own6c = random_range(0, 1);
    } else {
        item->own6c = 1;
    }
}

/* Food that has gone bad. */
void food_throw(Actor *item) {
    if (item->push == 0 && (actor_info(item)->item.flags & 0x1000)) {
        item->power = 60;
        item->forces = 0x1000;
    }
}

void wing_throw(Actor *item) {
    ActorInfo *info = actor_info(item);
    item_info(info->item.id);
    switch (info->item.id) {
    case 0x402:
        item->power += info->item.bonus;
        break;
    case 0x407:
        item->forces = 0x100;
        break;
    case 0x408:
        if (random_range(0, 1)) {
            item->forces = 0x200;
        } else {
            item->forces = 0x2000;
        }
        break;
    case 0x409:
        if (random_range(0, 1)) {
            item->forces = 0x100;
        } else {
            item->forces = 0x400;
        }
        break;
    case 0x40a:
        if (random_range(0, 1)) {
            item->forces = 0x800;
        } else {
            item->forces = 0x2000;
        }
        break;
    case 0x40b:
        switch (random_range(0, 5)) {
        case 0:
            item->forces = 0x100;
            break;
        case 1:
            item->forces = 0x200;
            break;
        case 2:
            item->forces = 0x400;
            break;
        case 3:
            item->forces = 0x800;
            break;
        case 4:
            item->forces = 0x2000;
            break;
        default:
            item->forces = 0x4000;
            break;
        }
        break;
    }
}

void coat_throw(Actor *item) {
    ItemPower power;
    ActorInfo *info = actor_info(item);
    item_info(info->item.id);
    power.protects = 0;
    coat_power(&power, &info->item, 1);
    item->forces = power.protects;
    switch (info->item.id) {
    case 9:
        item->power += info->item.bonus;
        break;
    case 0x30f:
        info->item.bonus = 0;
        break;
    }
}

void sword_throw(Actor *item) {
    ItemPower power;
    ActorInfo *info = actor_info(item);
    u16 third;
    item_info(info->item.id);
    item->power += info->item.bonus;
    power.effects = 0;
    weapon_power(&power, &info->item, 1);
    item->forces = power.effects;
    switch (info->item.id) {
    case 0x10e:
    case 0x110:
        if (item->push == 0) {
            item->dx *= 2;
            item->dz *= 2;
        }
        break;
    case 0x114:
        player_values_update();
        third = g_hp_max / 3;
        if (g_hp < third) {
            item->power += item->power >> 1;
        } else if (g_hp < third * 2) {
            item->power += item->power / 10 * 2;
        }
        break;
    case 0x117:
        if (g_hp > 1) {
            hp_take(1);
        }
        break;
    case 0x119:
        info->item.bonus = 0;
        break;
    }
}

/* An item in the air. */
void item_fly(Actor *item, Actor *unused) {
    ActorInfo *info, *other;
    Actor *hit;
    u16 contact = 0;
    s32 back = 0;
    s32 down;
    s32 x, y, z, dx, dy, dz;
    info = actor_info(item);
    if ((item->flags & 0x100) && item->push == 0) {
        hit = contact_with_actors(item, &g_actors[1], 1);
        if (hit) {
            bone_hit(item, hit);
            if (item->update == 0) {
                return;
            }
            hit->flags |= 0x2000;
            other = actor_info(hit);
            if ((info->item.id & 0xff00) == TRAP || other->shield_time) {
                back = g_contact_distance;
                contact = 2;
                if (other->shield_time) {
                    shield_start(hit);
                }
            } else {
                light_cross(item);
                g_item_hits[(u16)(((info->item.id & 0xff00) >> 8) - 1)](item, hit);
                if (item->update == 0) {
                    return;
                }
            }
        } else if (info->item.id == 0x10f) {
            x = item->x;
            y = item->y;
            z = item->z;
            dx = item->dx;
            dy = item->dy;
            dz = item->dz;
            actor_set_speed(0x10000, item->look, item->angle ^ 0x800, item);
            actor_move(item);
            item_show(item);
            item->x = x;
            item->y = y;
            item->z = z;
            item->dx = dx;
            item->dy = dy;
            item->dz = dz;
        }
    }
    if (contact_room_level(item)) {
        contact |= 2;
        if (back == 0 || g_contact_distance < back) {
            back = g_contact_distance;
        }
    }
    contact |= contact_standing(item);
    down = g_contact_distance;
    if (contact) {
        if ((info->item.id & 0xff00) == BONE && item->push == 0 && (item->dx || item->dz)) {
            bone_tell(item, info);
            return;
        }
        if (info->item.id == 0x110 && item->own68) {
            actor_remove(item);
            return;
        }
        item->flags &= ~0x100;
        if (contact & 2) {
            actor_set_speed(back, 0, item->angle, item);
            if (contact_room_level(item) == 0) {
                actor_move(item);
            }
            item->angle ^= 0x800;
            item->dx = item->dy = item->dz = 0;
            item->step = 0xc0;
            if (item->flags & 0x10000) {
                item->flags &= ~0x10000;
                switch (info->item.id & 0xff00) {
                case HEART:
                    item_make(item, 0x503);
                    info->item.flags &= ~0x1000;
                    info->item.flags |= 0x8000;
                    break;
                case FLESH:
                    item_make(item, 0x604);
                    info->item.flags &= ~0x1000;
                    info->item.flags |= 0x8000;
                    break;
                }
            }
        }
        if (contact & 1) {
            actor_set_speed(down, 0xc00, 0, item);
            if (contact_standing(item) == 0) {
                actor_move(item);
            }
            item->flags &= ~0x200;
            item->update = (void *)item_show;
        }
        if ((info->item.id & 0xff00) == TRAP && item->update == (void *)item_show) {
            sound_play(0x123, 0, (s32)item);
        } else {
            sound_play(g_item_sounds[(u16)(((info->item.id & 0xff00) >> 8) - 1)], 0, (s32)item);
        }
    } else {
        actor_move(item);
        if (item->y > 0x40000) {
            actor_remove(item);
            return;
        }
        item->dy += item->step * 16;
    }
    item_show(item);
}

/* The player lets go of an item: unused_54 0 = throws it, 1 = puts it down, 2 = throws it anywhere. */
void item_fly_start(Actor *item, Actor *unused) {
    ActorInfo *info;
    void (*throw)(Actor *item);
    u16 kind;
    if (item->wait) {
        item->wait--;
        return;
    }
    info = actor_info(item);
    item->flags |= 0x320;
    item->x = g_player.x;
    item->y = g_player.y;
    item->z = g_player.z;
    item->look = 0;
    if (item->push == 2) {
        item->angle = random_next() & 0xff0;
        item->push = 0;
    } else {
        item->angle = g_shake_angle;
    }
    if (item->push == 0) {
        sound_play(0x102, 0, 0);
        kind = ((info->item.id & 0xff00) >> 8) - 1;
        actor_set_speed(0x10000, item->look, item->angle, item);
        item->step = g_item_falls[kind];
    } else {
        sound_play(0x104, 0, 0);
        item->y += 0x19800;
        actor_set_speed(0xc000, item->look, item->angle, item);
        item->step = 0xc0;
    }
    item->power = item_info(info->item.id)->throw_power;
    item->forces = 0;
    if (item->push == 0 && g_brand == 8) {
        item->power += 10;
        item->dx *= 2;
        item->dz *= 2;
    }
    item->update = item_fly;
    throw = g_item_throws[((info->item.id & 0xff00) >> 8) - 1];
    if (throw) {
        throw(item);
    }
}
