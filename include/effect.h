#ifndef EFFECT_H
#define EFFECT_H

#include "globals.h"
#include "item.h"

/* What flies, burns and bursts: effects live in the pool of big effects (BigEffect), and each uses the words from 0x5c on in
 * its own way. EFFECT(name, words...) makes the type for one of them. */

#define EFFECT_HEAD \
    void (*update)(struct BigEffect *self); \
    SVec3 turn; \
    Vec3 at;                    /* 0x0c */ \
    Vec3 speed;                 /* 0x18 */ \
    s32 unused_24; \
    Vec3 size;                  /* 0x28 */ \
    u16 serial; \
    u8 unused_36[0x22]; \
    Actor *owner                /* 0x58 */
#define EFFECT(name, words) \
    typedef struct { EFFECT_HEAD; union { struct { words }; s32 word[8]; }; u16 wait, state; } name;
EFFECT(Effect, s32 unused_5c;)
/* The swing of a weapon; an actor. */
EFFECT(Swing, u8 strength; u8 unused_5d; union { u16 grows; u8 length[2]; }; u16 from; u16 to; s32 unused_64; s32 unused_68; u16 look; u16 unused_6e; s32 unused_70; s32 scale_x; s32 scale_y; s32 scale_z;)

/* Four small numbers in a word. */
typedef union { s32 all; u16 two[2]; u8 one[4]; } Four;

/* state */
#define STARTED 1
#define MAY_END 0x8000          /* its slot may be taken for a new one */

extern __declspec(data) Actor g_actors[];
extern __declspec(data) s16 g_shake_angle;              /* the way the camera looks */
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) u16 g_weapon;
extern __declspec(data) s16 g_hp, g_hp_max;

/* Draws a model for an actor or effect, unless it is out of sight. picture = which of the pictures (and page), or 0. */
extern s32 thing_draw(void *actor, s32 a1, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s16 page, s32 colors, u16 mode);
extern s32 fixed_mul_cos_sin(s32 length, s32 a, s16 angle);
extern s32 fixed_mul_cos_cos(s32 length, s32 a, s16 angle);
extern void actor_set_speed(s32 speed, s32 up, s16 angle, Actor *actor);
extern SmallEffect *wall_hit(Actor *actor);             /* 0x8002bd4c: the thing that it flew into, or 0 */
extern u16 contact_room(Actor *actor);                 /* does it hit something? */
extern void big_effect_clear(void *effect);

void splinters();
void sparks();
u32 random_bits(void);
void vector_turn(Vec3 *out, s32 x, s32 y, s32 z, s16 turn_z, s16 turn_x, s16 turn_y);
s32 actor_middle(Actor *actor);
void *effect_add(void *owner, void *update);

#endif
