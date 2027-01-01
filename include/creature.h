#ifndef CREATURE_H
#define CREATURE_H

#include "effect.h"

/* Enemies and characters. What one of them does comes from its list of scripts, one for each state (actor_run_script in
 * src/main/actor.c); the functions in src/enemy are what the scripts call.
 *
 * Every creature keeps its own notes in the last 0x28 bytes of its actor. CREATURE(name, words...) makes the type; the
 * sources say "my->..." for them. */
#define CREATURE(name, words) \
    typedef struct { u8 actor[0x58]; words } name;

extern void actor_find_files(Actor *actor, u16 kind);
extern void actor_run_script(Actor *actor, void *scripts);
extern void actor_next_state(Actor *actor);
extern void actor_set_state(Actor *actor, u16 state);
extern void actor_set_attack(Actor *actor, u16 power, u16 forces);      /* what actor_hit will do */
extern s32 actor_hit(Actor *from, Actor *to, s32 reach, s16 angle, s32 speed);
extern void actor_walk_to(Actor *actor, Actor *target, s32 speed, s16 turn);
extern void actor_flee(Actor *actor, Actor *target, s32 speed, s16 turn);
extern void actor_wander(Actor *actor, s32 speed, s16 turn);
extern Actor *nearest_target(Actor *actor, s32 reach, u16 view, s32 a3);
extern Actor *first_within(Actor *actor, Actor *first, s32 reach, s32 a3);
extern s32 actor_sees_near(Actor *a, Actor *b, s32 reach, u16 view);
extern s32 actor_sees(Actor *actor, Actor *target, s32 reach, u16 view, s32 size);
extern u16 direction_to(Actor *from, Actor *to);
extern s32 map_room_at(Actor *actor);
extern s32 sprite_animate(Actor *actor, void *frames, s32 how);
extern void actor_restart_picture(Actor *actor);
extern Actor *contact_any(Actor *actor, Actor *first, s32 how);
extern u16 contact_room_level(Actor *actor);
extern s32 contact_standing(Actor *actor);

/* Holds it: bits of Actor.flags, names not certain */
#define HELD 0x21000000
#define TURN_TO_PLAYER(self) (self)->angle = direction_to(self, g_actors) << 4

/* How hard the enemies hit, by the number of their kind; two kinds share a number in the files' names. */
extern __declspec(data) u16 g_enemy_powers[];           /* 0x80068c5e */
extern __declspec(data) s32 g_contact_distance;         /* 0x800bf4a4: how far away what contact_room found is; name not certain */

s32 player_in_way(Actor *self);

#include "before.h"

#ifndef g_chest_size
#define g_chest_size (*(u16 *)0x8010bf0c)              /* how many of its places can be used; a fixed place that all programs share */
#endif

#endif
