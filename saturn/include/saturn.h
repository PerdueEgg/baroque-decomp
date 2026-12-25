#ifndef SATURN_H
#define SATURN_H
/* What the Saturn version's functions share. Same names as in the PlayStation version (../include), where the same thing exists.
 * Two things are different all over: lengths have 16 binary places instead of 12, and an angle is a 32-bit number, 0x1000000 = once round. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

#define PARALYSED 0x1000000
#define POISONED 0x4000000
#define IN_DARKNESS 0x8000000
#define IN_LUST 0x20000000
#define EXHAUSTED 0x40000000
#define HELD (PARALYSED | IN_LUST)
#define CAUSES(status) ((status) >> 16)

typedef struct { s32 x, y, z; } Vec3;

/* Everything that lives in the world. 0xa0 bytes each, 15 of them can be the player and enemies. */
#define ACTOR_HEAD(Self)                                                                                        \
    void (*update)(struct Self *self);                                                                          \
    Vec3 turn;                  /* 0x04 */                                                                      \
    s32 x, y, z;                /* 0x10 */                                                                      \
    s32 dx, dy, dz;             /* 0x1c: added to the position every frame */                                   \
    u32 flags;                  /* 0x28 */                                                                      \
    s32 look;                   /* 0x2c: up and down */                                                         \
    s32 angle;                  /* 0x30: round about */                                                         \
    s32 pushed_way;             /* 0x34 */                                                                      \
    void *model;                /* 0x38 */                                                                      \
    s32 y_bottom, y_top;                                                                                        \
    s32 x_min, x_max;                                                                                           \
    s32 z_max, z_min;                                                                                           \
    u16 serial, step, wait, unused_5a;     /* 0x54 */                                                           \
    s32 push;                   /* 0x5c */
typedef struct Actor {
    ACTOR_HEAD(Actor)
    s32 own[6];                 /* 0x60: the notes of each kind of actor */
    s32 unused_78;
    s32 scale_x, scale_y;       /* 0x7c */
    s32 rest[7];                /* 0x84 */
} Actor;

/* Smoke, light and the like. */
#define EFFECT_HEAD(Self)                                                                                       \
    void (*update)(struct Self *self);                                                                          \
    Vec3 turn;                  /* 0x04 */                                                                      \
    Vec3 at;                    /* 0x10 */                                                                      \
    Vec3 speed;                 /* 0x1c */                                                                      \
    s32 unused_28;                                                                                              \
    Vec3 size;                  /* 0x2c */

typedef struct Model Model;
typedef s32 Script[];

extern Actor g_actors[];
#define g_player (g_actors[0])
extern u16 g_turn_count, g_frame_count;

extern Actor *actor_add(void *update, s32 first, s32 extra);
extern void actor_find_files(void *actor, s32 kind);
extern void actor_reset_info(void *actor);
extern void actor_run_script(void *actor, void *scripts);
extern void actor_next_state(void *actor);
extern void actor_set_state(void *actor, s32 state);
extern u16 actor_health_percent(void *actor);
extern void actor_set_attack(void *actor, u16 power, s32 forces);
extern s32 actor_hit(void *actor, Actor *target, s32 reach, s32 angle, s32 speed);
extern s32 actor_sees_near(void *actor, Actor *other, s32 distance, u16 view);
extern Actor *nearest_target(void *actor, s32 distance, u16 view, s32 how);
extern void actor_walk_to(void *actor, Actor *other, s32 speed, s32 turn);
extern u16 direction_to(void *actor, Actor *other);
extern s32 actor_is_near_camera(void *actor);
extern u16 random_bits(void);
extern s32 random_next(void);
extern s32 fixed_mul_cos_sin(s32 a, s32 up, s32 around);
extern s32 fixed_mul_cos_cos(s32 a, s32 up, s32 around);
extern void sound_play(u16 sound, u16 how, void *from);
extern void *big_effect_add(void *owner, void *update);
extern void big_effect_clear(void *effect);
extern s32 thing_draw(void *effect, s32 a1, void *model, Vec3 *turn, Vec3 *at, Vec3 *size, s32 picture, s32 page, void *colors, s32 mode);
#define TURN_TO_PLAYER(self) ((self)->angle = direction_to(self, g_actors) << 16)

#endif
