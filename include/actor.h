#ifndef ACTOR_H
#define ACTOR_H

#include "main.h"
#include "math3d.h"

/* Everything that lives in the world: the player, enemies, items, effects. 0x80 bytes each. */
/* Other bits: 0x100 = has just been hit, 0x200 = by the angel gun, 0x400 = has been given an item, 0x800 = killed by the player, 0x1000 = dead
 * or not there for others. */
/* What can be wrong with somebody: bits of an actor's flags. Known from the items that cause them. */
#define PARALYSED 0x1000000
#define CONFUSED 0x2000000
#define POISONED 0x4000000
#define IN_DARKNESS 0x8000000
#define STOMACH_ACHE 0x10000000
#define IN_LUST 0x20000000
#define EXHAUSTED 0x40000000
/* What an attack can do to somebody (Actor.forces) is written with the same bits, in 16 bits. Its low bits are the three
 * kinds of force: 1, 2, 4. */
#define CAUSES(status) ((status) >> 16)

typedef struct { s32 size; s16 *box; } Model;     /* box: radius, bottom, top */

typedef struct Actor {
    void (*update)(struct Actor *self, struct Actor *other);  /* 0x00: 0 = the slot is free */
    union { struct { void *turn_a, *turn_b; }; SVec3 turn; };     /* 0x04 */
    s32 x, y, z;                /* 0x0c */
    s32 dx, dy, dz;             /* 0x18: added to the position every frame */
    u32 flags;                  /* 0x24 */
    s16 look;                   /* 0x28: up and down, as angle is round about */
    s16 angle;                  /* 0x2a */
    s16 pushed_way, unused_2e;      /* 0x2c: the angle in which it is being pushed; some keep other things here */
    Model *model;               /* 0x30 */
    s32 y_bottom, y_top;        /* 0x34 */
    s32 x_min, x_max;           /* 0x3c */
    s32 z_max, z_min;           /* 0x44 */
    u16 serial;                 /* 0x4c: a new number for each one made, so that others notice when the slot has changed
                                   hands; 0x8000 = uses two slots */
    u16 step, wait, unused_52;      /* 0x4e: what most use them for: how far along; frames left */
    s32 push;                   /* 0x54: how fast it is being pushed. Items: how they fly: 0 = thrown, 2 = out of a trap */
    union { s32 own58; u8 hits_left; u8 done[3]; };  /* done: which of three directions have hit something */
    union {
        void (*next_update)(struct Actor *self, struct Actor *other);  /* 0x5c */
        s32 own5c;
        struct { s16 start_x, start_z; };
        struct { u16 foot, bumped; };       /* the player: which foot is next; has just walked into something */
    };
    s32 own60, own64, own68;    /* the notes of each kind of actor, from own58 to own6c; own68 is often who made it */
    u16 own6c;
    s16 power;                  /* 0x6e: how hard it hits */
    u16 forces;                 /* 0x70: what else its hits do */
    s16 unused_72;
    s32 scale_x, scale_y;       /* 0x74 */
    union { s32 scale_z; u16 timer; };  /* 0x7c: frames left, while next_update is waiting */
} Actor;

/* An item, as it lies about or sits in the player's bag. 0x2c bytes. */
typedef struct {
    s32 flags;                  /* 0x00: 1 = worn or in use? 0x1000 = not identified? 0x8000 = changed */
    u16 id;                     /* 0x04: 0 = none; the high byte is the kind, 0x0b = a trap */
    s16 bonus;                  /* 0x06 */
    union {
        s32 powers[8];          /* 0x08 to 0x27: what parasites copy from one item to another */
        struct {
            u16 time;           /* 0x08: until it does something by itself */
            u8 unused_0a;
            u8 trapped;         /* 0x0b: opening or drinking it does something bad: which, + 1 */
            s32 kept_flags;     /* 0x0c: the item that it has swallowed */
            u16 kept_id;
            u16 kept_bonus;
            u8 brand;           /* 0x14: which of the brands is burnt into it; 0 = none */
            u8 parasite;        /* 0x15: the one that lives on it */
            u8 kept_brand, kept_parasite;
            s32 kinds;          /* 0x18: what it goes with; name not certain */
            u8 lasts;           /* 0x1c: until one that rots is gone */
            u8 unused_1d[3];
            u16 hp_more, vt_more;
            u8 attack_more, defence_more, critical_more, real_id;
        };
    };
    u16 kills, unused_2a;
} Item;

/* What an enemy or character has besides its actor. 0x68 bytes. */
typedef struct {
    u16 id;                     /* 0x00: low 10 bits: the first of its pictures; the rest: which enemy files */
    u16 unused_02;
    struct ImagePlace *rooms;   /* 0x04: two pictures of 14 parts, used in turns */
    u16 frame, frame_left;
    u16 facing;
    u16 unused_0e;
    void *frame_shown;                /* the picture being shown (AnimFrame) */
    s32 image;                  /* 0x14: bit 0 = mirrored */
    u16 turn_goal, height_step, height_left;
    u16 state;                  /* 0x1e: which of its scripts is being carried out */
    s16 hp;
    u16 unused_22;                  /* the same as EnemyStats.unused_04, 2 to 12; nothing ever reads it */
    s16 attack, defence_more;   /* 0x24: added to what its kind has; items raise and lower them */
    s16 critical_more;
    u16 status_time[7];         /* 0x2a: one for each status effect */
    u16 protected_time, shield_time;
    Item item;                  /* 0x3c: for things lying about and traps */
} ActorInfo;

/* What all enemies of one kind have in common. 0x28 bytes. */
typedef struct {
    u16 hp;
    u16 defence;                /* 0x02 */
    u16 unused_04;
    u16 critical;               /* 0x06: chance in 256 */
    u16 experience;             /* 0x08 */
    u16 drops[3];               /* 0x0a */
    u16 drop_flags[3];          /* 0x10 */
    u16 drop_chances[4];        /* 0x16 */
    u8 force_protection[3];     /* 0x1e */
    u8 protection[7];           /* 0x21 */
} EnemyStats;

/* The other pools */
typedef struct SmallEffect {
    void (*update)(struct SmallEffect *self);
    void *turn_a, *turn_b;
    s32 x, y, z;                /* 0x0c */
    void *shape;                /* 0x18: what others can walk into; 0 = nothing */
    u8 pushed[4][4];            /* 0x1c: who leans on it: number of the actor, bits 6-7 = from which side; 0xff = nobody */
    s32 flags;                  /* 0x2c */
    u16 what;                   /* 0x30 */
    u16 power;                  /* 0x32: how hard it hits */
} SmallEffect;                                                       /* 0x34 bytes, 30 of them */
typedef struct HitEffect {
    void (*update)(struct HitEffect *self);
    s16 turn_x, turn_y, turn_z, unused_0a;
    s32 x, y, z;                /* 0x0c */
    s32 unused_18[8];               /* 0x18 */
    s16 unused_38, kind;
} HitEffect;                                                         /* 0x3c bytes, 16 of them */
typedef struct BigEffect {
    void (*update)(struct BigEffect *self);
    void *turn_a, *turn_b;
    s32 x, y, z;                /* 0x0c */
    s32 dx, dy, dz;             /* 0x18 */
    s32 unused_24;
    s32 size_x, size_y, size_z; /* 0x28 */
    u16 serial;                 /* 0x4c: a new number for each one made, so that others notice when the slot has changed
                                   hands; 0x8000 = uses two slots */
    u8 unused_36[0x22];
    Actor *owner;               /* 0x58 */
    s32 count;
    u8 unused_60[0x1c];
    u16 wait;                   /* 0x7c: frames before it starts */
    u16 flags;
} BigEffect;                                                         /* 0x80 bytes, 32 of them */

#define ACTOR_COUNT 93
#define ENEMY_COUNT 64          /* actors 1 to 64 */

typedef struct { u16 unused_00; u16 kind; u8 unused_04[8]; } PopulationEntry;

extern Actor g_actors[ACTOR_COUNT];
#define g_player g_actors[0]
extern SmallEffect g_small_effects[30];
extern HitEffect g_hit_effects[16];
extern BigEffect g_big_effects[32];
extern ActorInfo g_actor_infos[ENEMY_COUNT];
extern EnemyStats g_enemy_stats[];
extern HitEffect *g_next_hit_effect;
extern u16 g_effect_serial;

extern Actor *actor_find_free(s32 first, s32 end);
extern Actor *actor_add(void *update, s32 first, u16 extra);
extern void actor_remove(Actor *actor);
extern void actor_clear(Actor *actor);          /* 0x800350c0 */
extern ActorInfo *actor_info(Actor *actor);
extern u16 actor_index(Actor *actor);
extern u16 actor_kind(Actor *actor);
extern EnemyStats *actor_stats(Actor *actor);
extern void actor_reset_info(Actor *actor);
extern s32 actor_is_alive(Actor *actor);
extern s32 actor_distance(Actor *a, Actor *b);
extern void actors_clear(void);
extern void actor_move(Actor *actor);
extern void actor_set_scale(Actor *actor, s32 x, s32 y);
extern void actor_update_box(Actor *actor);
extern BigEffect *big_effect_find_free(s32 first);
extern BigEffect *big_effect_add(Actor *owner, void *update);
extern SmallEffect *small_effect_find_free(s32 first);
extern SmallEffect *small_effect_add(void *update);
extern HitEffect *hit_effect_add(Actor *at);
extern void hit_effect_clear(HitEffect *effect);    /* 0x80035148 */
extern void big_effects_clear(void);
extern void hit_effects_clear(void);
extern void small_effects_clear(void);
extern s32 position_is_near_camera(Vec3 *pos);
extern s32 actor_is_near_camera(Actor *actor);

extern PopulationEntry g_population[];
extern void blood_puddle(HitEffect *self);
extern s32 g_camera_x, g_camera_z;
extern VECTOR g_camera_direction;
extern s32 vector_normalize(VECTOR *in, VECTOR *out);     /* returns the length; 0x80016f74 */

extern u32 g_random_seed;
extern void random_seed(u32 seed);
extern u32 random_get_seed(void);
extern u32 random_next(void);
extern u32 random_range(u32 low, u32 high);

#endif
