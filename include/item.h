#ifndef ITEM_H
#define ITEM_H

#include "actor.h"

/* The kinds of items: the high byte of an item's number. What the game calls them: sword, Angelic Rifle, coat, false wing,
 * heart, flesh, box, injection, brand, instrument of torture, pattern (they work like traps), bone, parasite, crystal. */
#define ITEM_KIND(id) ((id) & 0xff00)
enum {
    SWORD = 0x100, RIFLE = 0x200, COAT = 0x300, WING = 0x400, HEART = 0x500, FLESH = 0x600, BOX = 0x700, FLUID = 0x800,
    BRAND = 0x900, TORTURER = 0xa00, TRAP = 0xb00, BONE = 0xc00, PARASITE = 0xd00, CRYSTAL = 0xe00
};

typedef struct { s16 bonus; u16 chance; } ItemBonus;
/* What is the same for all items of a number. */
typedef struct {
    u16 *text;                  /* 0x00: its name and what is said about it, both from 0x801c1000 on */
    u16 *chances;               /* 0x04: to be picked, and to be known at once, each by how deep it is */
    u16 throw_power;            /* 0x08: name not certain */
    ItemBonus *bonuses;         /* 0x0c */
    u16 *values;                /* 0x10: depends on the kind */
} ItemInfo;
extern ItemInfo *item_info(u16 id);             /* 0x800e57b4 */
#define TEXT(at) ((u8 *)((at) + 0x801c1000))

inline u8 *item_text(u16 id) {
    ItemInfo *info = item_info(id);
    return TEXT(*info->text);
}

/* What an item adds to the player's values. */
typedef struct {
    u16 power;                  /* 0x00: of the weapon or coat itself */
    u16 critical;
    u16 effects;                /* 0x04: what its hits do */
    u16 protects;               /* 0x06: bits 0-2 against losing force, 8-14 against states */
    s16 attack, defence;        /* 0x08 */
    u16 hp, vt;                 /* 0x0c */
    u16 critical_more;          /* 0x10 */
} ItemPower;
extern Item *bag_find(u16 id, s32 worn);           /* 0x800e80a0 */
extern u16 bag_count(void);
extern s32 bag_can_steal(Item *item);
extern u16 item_known_bit(u16 id);
extern void item_know(u16 id);
extern s32 item_kind_bit(u16 id);
extern u16 player_weapon_power(ItemPower *out, u16 how);
extern void player_coat_power(ItemPower *out);
extern void player_wing_power(ItemPower *out);
extern void health_tell(Actor *actor);
extern u16 weapon_power(ItemPower *out, Item *item, s32 all);     /* 0x800e5808 */
extern void coat_power(ItemPower *out, Item *item, s32 all);       /* 0x800e6564 */

#endif
