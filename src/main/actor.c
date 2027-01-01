#include "globals.h"
#include "main_tables.h"

/* The pools of actors and effects, and the game's random numbers. */

typedef struct { u16 time; u16 unused_02; void *model; } ModelFrame;

extern __declspec(data) s32 g_breathing[];
extern void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor);
extern Actor *contact_any(Actor *actor, Actor *first, s32 how);
extern s32 direction_to(Actor *from, Actor *to);
extern s32 thing_draw(Actor *actor, s32 a1, void *model, void *turn, Vec3 *pos, s32 a5, s16 a6, s16 a7, s32 a8, u16 a9);

typedef struct SpawnCount { u16 count; u16 chance; } SpawnCount;   /* the chances add up to 16 */

extern __declspec(data) u16 g_region;
extern __declspec(data) s16 g_hp;
extern __declspec(data) u16 g_base_hp;
extern u16 g_spawn_time_next, g_spawn_wait;
extern s32 actor_send_to_room_s32(Actor *actor, s32 a1);
extern s32 actor_put_anywhere(Actor *actor, u16 room);
extern void town_place_actor(Actor *actor);
extern u16 item_pick(void);             /* 0x8003ca38 */
extern void item_make(void *place, u16 id);
extern void item_lie(Actor *item);

Actor *enemy_create(void);
u8 *actor_copy(Actor *actor);
void spawn_next_time(void);

/* Drawing enemies and characters: flat pictures that are put together from parts, and loaded anew for every picture
 * shown. The one on the screen and the one being loaded take turns (flag 0x80). */

typedef struct { u16 time; u16 unused_02; PicturePart *parts; s32 image; } AnimFrame;       /* time: 0xffff = the end */
typedef struct { s32 pictures, cluts; u16 kind; } EnemyFiles;

/* A picture made of several models that hang together. */
typedef struct {
    void *model;
    SVec3 turn;                 /* 0x04 */
    Vec3 pos;                   /* 0x0c */
    Vec3 scale;                 /* 0x18 */
    u16 flags;                  /* 0x24 */
    u16 unused_26;
} FigurePart;                   /* 0x28 bytes */
typedef struct { void *model; FigurePart *parts; u16 count; } Figure;

#define FIRST_ENEMY_PICTURE 0x77
#define PICTURES_EACH 18
#define ENEMY_CLUTS(picture) (((picture) - FIRST_ENEMY_PICTURE) / PICTURES_EACH * 8 + 0x15)
#define DISC_FILE_PICTURES 0x801b4800

extern __declspec(data) ImagePlace g_image_places[];
extern __declspec(data) EnemyFiles g_enemy_files[];     /* 0x800c060c */
extern __declspec(data) u16 g_region;
extern __declspec(data) struct { s16 x, y, z, pad; } g_shadow_turn;        /* how a shadow lies */
extern __declspec(data) s32 g_picture_cluts;
extern PicturePart g_picture_missing[];                        /* what is shown while the right pictures are not there */
extern __declspec(data) s32 g_marker_sizes[][2];            /* how large that is for each kind of enemy */
extern u8 g_marker_model[];
extern __declspec(data) Vec3 g_shadow_at, g_shadow_scale;
extern __declspec(data) Vec3 g_picture_scale, g_part_at;
extern __declspec(data) Vec3 g_marker_scale;
extern void clut_load(s32 index, void *src, u16 count);
extern void picture_room_clear(ImagePlace *picture);
extern s32 picture_find(ImagePlace *picture, s32 what);
extern s32 image_part_load(ImagePlace *image, u32 base, s32 at, u16 width, u16 height, u16 fixed);
extern s32 model_draw_on(s32 on, void *model, void *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 clut, s32 a7, u16 flags);
extern void model_show(s32 a0, u32 model, void *turn, Vec3 *pos, Vec3 *scale, s16 picture, s32 clut, s32 a7, s32 a8);
extern s32 fixed_mul(s32 a, s32 b);

extern __declspec(data) struct { u16 seen; u8 unused_02[0x42]; } g_eliza_talks[];   /* what is known of each character */

/* Gives an actor the pictures of its kind. Some kinds can use those of another. */
void actor_find_files(Actor *actor, u16 kind) {
    u16 n;
    u16 other = 0;
    EnemyFiles *files;
    ActorInfo *info;
    if (kind == 24) {
        other = 3;
    } else if (kind == 25) {
        other = 9;
    } else if (kind == 26) {
        other = 18;
    } else if (kind > 26 && kind < 50) {
        other = kind - 26;
    }
    if (other) {
        for (n = 0; n < 8; n++) {
            if (kind == g_enemy_files[n].kind) {
                break;
            }
        }
        if (n == 8) {
            for (n = 0; n < 8; n++) {
                if (other == g_enemy_files[n].kind) {
                    other = n;
                    for (; n < 8; n++) {
                        if (g_enemy_files[n].pictures == 0) {
                            g_enemy_files[n].pictures = g_enemy_files[other].pictures;
                            g_enemy_files[n].cluts = g_enemy_files[other].cluts;
                            g_enemy_files[n].kind = kind;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    files = g_enemy_files;
    other = 8;
    while (other && files->kind != kind) {
        other--;
        files++;
    }
    if (other) {
        info = actor_info(actor);
        n = actor_index(actor) - 1;
        info->id = n * PICTURES_EACH + FIRST_ENEMY_PICTURE;
        info->id |= (u16)((u16)(8 - other) << 10);
        info->rooms = &g_image_places[n + 0x26f];
        info->state = 0;
    }
    if (kind >= 50) {
        g_eliza_talks[kind - 50].seen = 0;
    }
}

s32 actor_is_alive(Actor *actor) {
    ActorInfo *info = actor_info(actor);
    if (info == 0) {
        if (actor != &g_player) {
            return 0;
        }
        if (actor->flags & 0x1000) {
            return 0;
        }
        if (actor->model == 0) {
            return 0;
        }
    } else {
        if (info->id == 0 && info->item.id == 0) {
            return 0;
        }
        if (actor->flags & 0x1000) {
            return 0;
        }
        if (info->id != 0) {
            if (actor_kind(actor) < 50 && actor->model == 0) {
                return 0;
            }
        } else if (actor->model == 0) {
            return 0;
        }
    }
    return 1;
}

HitEffect *hit_effect_add(Actor *at) {
    HitEffect *effect = g_next_hit_effect;
    g_next_hit_effect = effect + 1;
    if (g_next_hit_effect >= &g_hit_effects[16]) {
        g_next_hit_effect = g_hit_effects;
    }
    effect->update = blood_puddle;
    effect->x = at->x;
    effect->y = 0;
    effect->z = at->z;
    effect->kind = actor_kind(at);
    effect->unused_18[7] = 0;
    effect->unused_18[6] = 0;
    effect->unused_18[5] = 0;
    effect->unused_18[4] = 0;
    effect->unused_18[3] = 0;
    effect->unused_18[2] = 0;
    effect->unused_18[1] = 0;
    effect->unused_18[0] = 0;
    effect->turn_z = 0;
    effect->turn_y = 0;
    effect->turn_x = 0;
    effect->unused_38 = 0;
    return effect;
}

u16 actor_index(Actor *actor) {
    u16 offset = (u32)actor - (u32)g_actors;
    if (offset) {
        offset >>= 7;
    }
    return offset;
}

ActorInfo *actor_info(Actor *actor) {
    if (actor < &g_actors[1] || actor >= &g_actors[1 + ENEMY_COUNT]) {
        return 0;
    }
    return &g_actor_infos[actor_index(actor) - 1];
}

/* Health in percent. */
u16 actor_health_percent(Actor *actor) {
    u16 full;
    s32 now;
    EnemyStats *stats;
    ActorInfo *info;
    if (actor != g_actors) {
        stats = actor_stats(actor);
        info = actor_info(actor);
        full = stats->hp;
        now = info->hp;
    } else {
        full = g_base_hp;
        now = g_hp;
    }
    now *= 100;
    return (u32)now / full;
}

static inline void clear_bytes(u8 *p, u16 n) {
    for (; n; n--) {
        *p = 0;
        p++;
    }
}

void hit_effect_clear(HitEffect *effect) {
    clear_bytes((u8 *)effect, 0x3c);
}

void actor_reset_info(Actor *actor) {
    ActorInfo *info = actor_info(actor);
    EnemyStats *stats;
    if (actor_kind(actor) < 50) {
        stats = actor_stats(actor);
        info->hp = stats->hp;
        info->unused_22 = stats->unused_04;
    } else {
        info->hp = 999;
    }
    actor->y = 0;
    actor->scale_x = actor->scale_y = actor->scale_z = 0x1000;
}

u16 actor_kind(Actor *actor) {
    ActorInfo *info;
    if (actor == &g_player) {
        return 0;
    }
    info = actor_info(actor);
    if (info == 0) {
        return 0;
    }
    return g_population[(u16)(info->id >> 10)].kind;
}

EnemyStats *actor_stats(Actor *actor) {
    if (actor < &g_actors[1] || actor >= &g_actors[1 + ENEMY_COUNT]) {
        return 0;
    }
    return &g_enemy_stats[actor_kind(actor) - 1];
}

void actor_update_box(Actor *actor) {
    s32 radius = actor->model->box[0] << 12;
    actor->x_min = actor->x - radius;
    actor->x_max = actor->x + radius;
    actor->z_max = actor->z + radius;
    actor->z_min = actor->z - radius;
    radius = actor->model->box[1] << 12;
    actor->y_bottom = actor->y + radius;
    radius = actor->model->box[2] << 12;
    actor->y_top = actor->y + radius;
}

Actor *actor_find_free(s32 first, s32 end) {
    Actor *actor = &g_actors[first];
    do {
        if (!actor->update) {
            return actor;
        }
    } while (++actor < &g_actors[end]);
    return 0;
}

s32 actor_distance(Actor *a, Actor *b) {
    VECTOR va, vb;
    vb.vy = 0;
    va.vy = 0;
    va.vx = a->x;
    va.vz = a->z;
    vb.vx = b->x;
    vb.vz = b->z;
    return vector_distance(&va, &vb);
}

void actor_remove(Actor *actor) {
    u16 n;
    if (actor->serial & 0x8000) {
        n = 1;
    } else {
        n = 0;
    }
    do {
        actor_clear(actor);
        actor++;
    } while (n--);
}

BigEffect *big_effect_find_free(s32 first) {
    BigEffect *effect = &g_big_effects[first];
    do {
        if (!effect->update) {
            return effect;
        }
    } while (++effect < &g_big_effects[32]);
    return 0;
}

BigEffect *big_effect_add(Actor *owner, void *update) {
    BigEffect *effect = big_effect_find_free(0);
    if (effect == 0) {
        return 0;
    }
    effect->update = update;
    effect->x = owner->x;
    effect->y = owner->y;
    effect->z = owner->z;
    effect->owner = owner;
    effect->serial = g_effect_serial;
    g_effect_serial++;
    if (g_effect_serial >= 0x100) {
        g_effect_serial = 1;
    }
    return effect;
}

SmallEffect *small_effect_find_free(s32 first) {
    SmallEffect *effect = &g_small_effects[first];
    do {
        if (!effect->update) {
            return effect;
        }
    } while (++effect < &g_small_effects[30]);
    return 0;
}

SmallEffect *small_effect_add(void *update) {
    SmallEffect *effect = small_effect_find_free(0);
    if (effect) {
        effect->update = update;
    }
    return effect;
}

void actors_clear(void) {
    Actor *actor = g_actors;
    do {
        actor_clear(actor);
    } while (++actor < &g_actors[ACTOR_COUNT]);
}

void big_effect_clear(BigEffect *effect) {
    clear_bytes((u8 *)effect, 0x80);
}

void big_effects_clear(void) {
    BigEffect *effect = g_big_effects;
    do {
        big_effect_clear(effect);
    } while (++effect < &g_big_effects[32]);
}

void hit_effects_clear(void) {
    HitEffect *effect;
    g_next_hit_effect = g_hit_effects;
    effect = g_hit_effects;
    do {
        hit_effect_clear(effect);
    } while (++effect < &g_hit_effects[16]);
}

void small_effect_clear(SmallEffect *effect) {
    clear_bytes((u8 *)effect, 0x34);
}

void small_effects_clear(void) {
    SmallEffect *effect = g_small_effects;
    do {
        small_effect_clear(effect);
    } while (++effect < &g_small_effects[30]);
}

void actor_move(Actor *actor) {
    if (!(actor->flags & 8)) {
        actor->x += actor->dx;
        actor->y += actor->dy;
        actor->z += actor->dz;
    }
}

void random_seed(u32 seed) {
    g_random_seed = seed;
}

u32 random_get_seed(void) {
    return g_random_seed;
}

u32 random_next(void) {
    g_random_seed = g_random_seed * 0x19660d + 0x3c6ef35f;
    return g_random_seed;
}

/* A random number from low to high, both included. */
u32 random_range(u32 low, u32 high) {
    u32 range, n, mask;
    if (low == high) {
        return low;
    }
    if (high < low) {
range = low; low = high; high = range;
    }
    n = random_next(); range = high - low;
    if (range < 0x10000) {
        n = (u16)(n >> 16); n = (u16)((n * (range + 1)) >> 16); return n + low;
    } else {
        if (range < 0x100000) { n >>= 12; mask = 0xfffff; }
        else if (range < 0x1000000) { n >>= 8; mask = 0xffffff; }
        else if (range < 0x10000000) { n >>= 4; mask = 0xfffffff; }
        else { mask = 0xffffffff; }
        while (n > range) { n -= range; n &= mask; }
    }
    return n + low;
}

s32 actor_is_near_camera(Actor *actor) {
    VECTOR d;
    d.vx = actor->x - g_camera_x;
    d.vy = 0;
    d.vz = actor->z - g_camera_z;
    if (vector_normalize(&d, &d) < 0x280000 && vector_dot(&d, &g_camera_direction) >= 0xd1c) {
        return 1;
    }
    return 0;
}

s32 position_is_near_camera(Vec3 *pos) {
    VECTOR d;
    d.vx = pos->x - g_camera_x;
    d.vy = 0;
    d.vz = pos->z - g_camera_z;
    if (vector_normalize(&d, &d) < 0x280000 && vector_dot(&d, &g_camera_direction) >= 0xd1c) {
        return 1;
    }
    return 0;
}

/* Changes the size but keeps the actor mirrored if it was. */
void actor_set_scale(Actor *actor, s32 x, s32 y) {
    if (actor->scale_x < 0) {
        actor->scale_x = -x;
    } else {
        actor->scale_x = x;
    }
    if (actor->scale_y < 0) {
        actor->scale_y = -y;
    } else {
        actor->scale_y = y;
    }
    actor->scale_z = 0x1000;
}

void actor_clear(Actor *actor) {
    u8 *p; u16 n;
    if (actor >= &g_actors[1] && actor < &g_actors[1 + ENEMY_COUNT]) {
        p = (u8 *)actor_info(actor); for (n = 0x68; n; n--) { *p = 0; p++; }
    }
    for (n = 0x80; n; n--) { *((u8 *)actor) = 0; actor = (Actor *)((u8 *)actor + 1); }
}

/* Adds an actor to one of the groups, given by the number of its first slot. When the group of ordinary enemies and
 * items (15 to 64) is full, the one farthest from the player makes room. */
Actor *actor_add(void *update, s32 first, u16 extra) {
    Actor *actor;
    Actor *a;
    s32 end;
    s32 farthest;
    s32 distance;
    switch (first) {
    case 0:
        end = 1;
        break;
    case 1:
        end = 15;
        break;
    case 65:
        end = 73;
        break;
    case 73:
        end = 93;
        break;
    case 15:
        end = 65;
        break;
    default:
        return 0;
    }
    actor = actor_find_free(first, end);
    if (actor == 0 && first == 15) {
        a = &g_actors[15];
        farthest = 0;
        do {
            if (a->update) {
                distance = actor_distance(a, &g_player);
                if (farthest < distance) {
                    farthest = distance;
                    actor = a;
                }
            }
        } while (++a < &g_actors[65]);
        if (actor) {
            actor_remove(actor);
        }
    }
    if (actor) {
        if (extra == 0x8000) {
            a = actor + 1;
            if (a < &g_actors[end] && a->update == 0) {
                a->update = (void (*)(Actor *, Actor *))0x8000;
                a->flags |= 0x1000;
            } else {
                return 0;
            }
        }
        actor->update = (void (*)(Actor *, Actor *))update;
        actor->serial = g_effect_serial;
        actor->serial |= extra;
        g_effect_serial++;
        if (g_effect_serial >= 0x100) {
            g_effect_serial = 1;
        }
    }
    return actor;
}

/* ---- where the enemies come from ---- */

void actor_next_state(Actor *actor) {
    actor->flags &= ~1;
    actor_info(actor)->state++;
}

void actor_set_attack(Actor *actor, u16 power, u16 a2) {
    if (actor >= &g_actors[1] && actor < &g_actors[15]) {
        power += actor_info(actor)->attack;
        if ((s16)power <= 0) {
            power = 1;
        }
    }
    actor->power = power;
    actor->forces = a2;
}

void actor_set_state(Actor *actor, u16 a1) {
    actor->flags &= ~1;
    actor_info(actor)->state = a1;
}

/* Wakes the sleeping enemies; with 1, not those in the player's room. */
void enemies_wake(u16 which) {
    Actor *actor = &g_actors[1];
    s32 skip;
    do {
        if (actor->update && actor->update != (void (*)(Actor *, Actor *))0x8000 && !(actor->flags & 0x700)
            && actor_kind(actor) < 50 && actor_info(actor)->state == 0) {
            skip = 0;
            switch (which) {
            case 1:
                if (same_room(g_actors, actor) == 0xffff) {
                    skip = 1;
                }
                break;
            }
            if (skip == 0) {
                actor_next_state(actor);
            }
        }
    } while (++actor < &g_actors[15]);
}

static inline void copy_bytes(u8 *to, u8 *from, u16 n) {
    for (; n; n--) {
        *to = *from;
        to++;
        from++;
    }
}

/* Keeps a copy of the whole actor, until actor_restore brings it back (all but its place, turn and flags). */
void actor_save(Actor *actor) {
    u8 *to;
    u16 n;
    u8 *from;
    if (!(actor->flags & 0x10)) {
        actor->flags |= 0x10;
        to = actor_copy(actor);
        from = (u8 *)actor;
        for (n = 0x80; n; n--) {
            *to = *from;
            from++;
            to++;
        }
    }
}

void actor_restore(Actor *actor) {
    u8 *from;
    u16 n;
    u8 *to;
    u32 flags;
    s32 x, y, z;
    s16 turn_x, turn_y, turn_z;
    if (actor->flags & 0x10) {
        actor->flags ^= 0x10;
        flags = actor->flags;
        x = actor->x;
        y = actor->y;
        z = actor->z;
        turn_x = ((s16 *)actor)[2];
        turn_y = ((s16 *)actor)[3];
        turn_z = ((s16 *)actor)[4];
        from = actor_copy(actor);
        to = (u8 *)actor;
        for (n = 0x80; n; n--) {
            *to = *from;
            to++;
            from++;
        }
        actor->flags = flags;
        actor->x = x;
        actor->y = y;
        actor->z = z;
        ((s16 *)actor)[2] = turn_x;
        ((s16 *)actor)[3] = turn_y;
        ((s16 *)actor)[4] = turn_z;
    }
}

u8 *actor_copy(Actor *actor) {
    return (u8 *)0x801e4800 + ((u32)actor - (u32)g_actors);
}

/* Those that are there from the start. */
void spawn_first(void) {
    SpawnEntry *entry = g_floor->spawns;
    u16 n = g_floor->spawn_count;
    Actor *actor;
    do {
        if (entry->flags & 1) {
            actor = entry->create();
            if (actor && actor_send_to_room_s32(actor, 0xff) == 0) {
                actor_remove(actor);
            }
        }
        entry++;
    } while (--n);
}

/* A random number of enemies, all over the floor. */
void spawn_enemies(void) {
    u16 *entry = (u16 *)g_floor->enemy_counts;
    Actor *actor;
    u16 chance;
    u16 count;
    if (entry == 0) {
        return;
    }
    chance = random_range(0, 15);
    for (;;) {
        count = *entry++;
        if (chance >= *entry) {
            chance -= *entry;
            entry++;
        } else {
            break;
        }
    }
    switch (g_region & 0xff00) {
    case 0:
        while (count) {
            actor = enemy_create();
            if (actor) {
                town_place_actor(actor);
            }
            count--;
        }
        break;
    default:
        while (count) {
            actor = enemy_create();
            if (actor && actor_put_anywhere(actor, 0xff) == 0) {
                actor_remove(actor);
            }
            count--;
        }
        break;
    }
}

/* One of the floor's enemies: each kind has its share of 255. */
Actor *enemy_create(void) {
    u16 *share = g_floor->enemy_shares;
    SpawnEntry *entry;
    Actor *actor;
    u16 left = random_range(0, 255);
    u16 n = 0;
    SpawnEntry *all;

    for (;;) {
        all = g_floor->spawns;
        entry = &all[n];
        if (entry->kind < 50 && left < *share) {
            actor = entry->create();
            if (actor) {
                return actor;
            }
            left = 255;
            share = g_floor->enemy_shares;
            n = 0;
            for (;;) {
                all = g_floor->spawns;
        entry = &all[n];
                if (entry->kind < 50) {
                    actor = entry->create();
                    if (actor) {
                        return actor;
                    }
                }
                left -= *share;
                if ((s16)left <= 0) {
                    return 0;
                }
                share++;
                n++;
            }
        }
        left -= *share;
        if ((s16)left <= 0) {
            return 0;
        }
        share++;
        n++;
    }
}

/* How long until the next enemy comes; the last time in the list repeats. */
void spawn_next_time(void) {
    g_spawn_wait = g_floor->spawn_times[g_spawn_time_next];
    if (g_spawn_wait != 0) {
        g_spawn_time_next++;
    } else {
        g_spawn_wait = g_floor->spawn_times[g_spawn_time_next - 1];
    }
}

/* A random number of items, all over the floor. */
void spawn_items(void) {
    u16 *entry = (u16 *)g_floor->item_counts;
    Actor *actor;
    u16 chance;
    u16 count;
    if (entry == 0) {
        return;
    }
    chance = random_range(0, 15);
    for (;;) {
        count = *entry++;
        if (chance >= *entry) {
            chance -= *entry;
            entry++;
        } else {
            break;
        }
    }
    while (count) {
        actor = actor_add(item_lie, 15, 0);
        if (actor) {
            item_make(actor, item_pick());
            item_lie(actor);
            if (actor_put_anywhere(actor, 0xff) == 0) {
                actor_remove(actor);
            }
        }
        count--;
    }
}

/* ---- moving and animating ---- */

/* Turns towards an angle by a step; returns the new angle (4096 = a full turn). */
s32 angle_turn(Actor *actor, s32 to, s16 step) {
    s32 difference = actor->angle;
    s32 angle = difference;
    difference = (difference - to) & 0xfff;
    if (difference < 0x800) {
        angle -= step;
        if (difference < step) {
            angle = to;
        }
    } else {
        angle += step;
        if (difference + (s16)step >= 0x1000) {
            angle = to;
        }
    }
    return angle & 0xfff;
}

/* Walks away from the player. */
void actor_walk_away(Actor *actor, s32 speed, s32 turn) {
    s32 dx = actor->dx;
    s32 dy = actor->dy;
    s32 dz = actor->dz;
    ActorInfo *info = actor_info(actor);
    s32 to;
    if (info->turn_goal == 0) {
        info->turn_goal = (direction_to(actor, g_actors) ^ 0x80) | 0x8000;
    }
    to = (info->turn_goal & 0xff) * 16;
    if (turn == 0) {
        actor->angle = to;
    } else {
        actor->angle = angle_turn(actor, to, turn & 0xfff);
    }
    if (actor->angle == to) {
        info->turn_goal = 0;
    }
    if (!(turn & 0x8000)) {
        actor_set_speed(speed, 0, actor->angle, actor);
        if (contact_any(actor, g_actors, 0) == 0) {
            actor_move(actor);
        }
    }
    actor->dx = dx;
    actor->dy = dy;
    actor->dz = dz;
}

/* Walks somewhere: picks a direction, turns towards it and goes. turn: how fast it turns (0 = at once);
 * 0x8000 = only turn. */
u16 actor_wander(Actor *actor, s32 speed, s32 turn) {
    ActorInfo *info;
    s32 dx, dy, dz;
    s32 to;
    if (actor->flags & PARALYSED) {
        return 0;
    }
    if (actor->flags & EXHAUSTED) {
        speed >>= 2;
    }
    if (actor->flags & IN_DARKNESS) {
        actor_walk_away(actor, speed, turn);
        return 0;
    }
    dx = actor->dx;
    dy = actor->dy;
    dz = actor->dz;
    info = actor_info(actor);
    if (info->turn_goal == 0) {
        info->turn_goal = random_range(0, 255) | 0x8000;
    }
    to = (info->turn_goal & 0xff) * 16;
    if (turn == 0) {
        actor->angle = to;
    } else {
        actor->angle = angle_turn(actor, to, turn & 0xfff);
    }
    if (actor->angle == to) {
        info->turn_goal = 0;
    }
    if (!(turn & 0x8000)) {
        actor_set_speed(speed, 0, actor->angle, actor);
        if (contact_any(actor, g_actors, 0) == 0) {
            actor_move(actor);
        }
    }
    actor->dx = dx;
    actor->dy = dy;
    actor->dz = dz;
    return info->turn_goal;
}

/* Changes the height step by step: a list of pairs (frames, height), with their number first. */
void actor_animate_height(Actor *actor, s32 *list) {
    ActorInfo *info = actor_info(actor);
    info->height_left--;
    if (info->height_left == 0) {
        if (list == 0) {
            list = g_breathing;
        }
        info->height_left = list[info->height_step + 1];
        actor->scale_y = list[info->height_step + 2];
        info->height_step += 2;
        if (info->height_step >> 1 == (list[0] & 0xffff)) {
            info->height_step = 0;
        }
    }
}

/* Draws an actor, and its shadow (flag 0x2000). Returns what the parts that hang on it need. */
s32 sprite_draw_model(Actor *actor, s32 on, void *model, SVec3 *turn, Vec3 *pos, Vec3 *scale, s16 picture, s16 clut, s32 a8, u16 flags) {
    s32 drawn;
    if (actor->flags & 2) {
        return 0;
    }
    drawn = model_draw_on(on, model, turn, pos, scale, picture, clut | 0x80000000, a8, flags);
    if (flags & 0x2000) {
        flags &= ~0x2000;
        g_shadow_turn.y = turn->y;
        g_shadow_turn.z = turn->z;
        g_shadow_at.y = 0;
        if (on) {
            g_shadow_at.x = actor->x + pos->x;
            g_shadow_at.z = actor->z + pos->z;
        } else {
            g_shadow_at.x = pos->x;
            g_shadow_at.z = pos->z;
        }
        if (scale) {
            g_shadow_scale.x = scale->x;
            g_shadow_scale.y = -(scale->y >> 2);
            g_shadow_scale.z = scale->z;
        } else {
            g_shadow_scale.x = g_shadow_scale.z = 0x1000;
            g_shadow_scale.y = -0x400;
        }
        if (actor_kind(actor) == 1) {
            g_shadow_scale.y >>= 1;
        }
        model_draw_on(0, model, &g_shadow_turn, &g_shadow_at, &g_shadow_scale, picture, 0, 0, flags | 0x100);
    }
    return drawn;
}

/* The flat stand-in for an enemy. */
void sprite_load_standin(Actor *actor, s32 hidden) {
    ActorInfo *info;
    ImagePlace *image;
    ImagePlace *room;
    PicturePart *part;
    s32 which;
    u16 clut;
    u8 *cluts;
    u16 first;
    s32 number;
    part = g_picture_missing;
    info = actor_info(actor);
    first = info->id & 0x3ff;
    clut = number = ENEMY_CLUTS(first);
    cluts = (u8 *)(g_picture_cluts + DISC_FILE_PICTURES);
    if (actor->flags & 0x80) {
        room = info->rooms;
    } else {
        room = info->rooms + 14;
    }
    actor->flags ^= 0x80;
    image = &g_image_places[first];
    *image = *room;
    image->room = &g_image_places[first];
    picture_room_clear(room);
    do {
        image->mode = 8;
        which = part->clut & 0x7f;
        clut_load((u16)(clut + picture_find(image, which)), cluts + (which << 5), 1);
        image_part_load(image, DISC_FILE_PICTURES, part->at, part->width, part->height, part->clut & 0x80);
        image++;
        *image = *room;
        image->room = &g_image_places[first];
        part++;
    } while (part->width);
    if (hidden == 0) {
        u16 kind = actor_kind(actor);
        if (kind < 50) {
            kind = (kind - 1) * 2;
            g_marker_scale.x = ((s32 *)g_marker_sizes)[kind];
            g_marker_scale.y = ((s32 *)g_marker_sizes)[kind + 1];
            g_marker_scale.z = 0x1000;
        } else {
            g_marker_scale.x = g_marker_scale.y = g_marker_scale.z = 0x1000;
        }
        sprite_draw_model(actor, 0, g_marker_model, 0, (Vec3 *)&actor->x, &g_marker_scale, first, (u16)number + 0x80000000, 0, 0);
    }
}

/* Loads the parts of the picture that an actor shows next. */
void sprite_load_frame(Actor *actor, AnimFrame *frame) {
    PicturePart *part = frame->parts;
    ActorInfo *info = actor_info(actor);
    u16 first = info->id & 0x3ff;
    u16 clut = ENEMY_CLUTS(first);
    u16 kind = info->id >> 10;
    u8 *cluts = (u8 *)g_enemy_files[kind].cluts;
    ImagePlace *room;
    ImagePlace *image;
    s32 which;
    if (actor->flags & 0x80) {
        room = info->rooms;
    } else {
        room = info->rooms + 14;
    }
    actor->flags ^= 0x80;
    image = &g_image_places[first];
    *image = *room;
    image->room = &g_image_places[first];
    picture_room_clear(room);
    do {
        image->mode = 8;
        which = part->clut & 0x7f;
        clut_load((u16)(clut + picture_find(image, which)), cluts + (which << 5), 1);
        image_part_load(image, g_enemy_files[kind].pictures, part->at, part->width, part->height, part->clut & 0x80);
        image++;
        *image = *room;
        image->room = &g_image_places[first];
        part++;
    } while (part->width);
}

/* The same for a list of parts without a frame. */
void sprite_load_parts(Actor *actor, PicturePart *part) {
    ActorInfo *info = actor_info(actor);
    u16 first = info->id & 0x3ff;
    u16 clut = ENEMY_CLUTS(first);
    u16 kind = info->id >> 10;
    u8 *cluts = (u8 *)g_enemy_files[kind].cluts;
    ImagePlace *room;
    ImagePlace *image;
    s32 which;
    if (actor->flags & 0x80) {
        room = info->rooms;
    } else {
        room = info->rooms + 14;
    }
    actor->flags ^= 0x80;
    image = &g_image_places[first];
    *image = *room;
    image->room = &g_image_places[first];
    picture_room_clear(room);
    do {
        image->mode = 8;
        which = part->clut & 0x7f;
        clut_load((u16)(clut + picture_find(image, which)), cluts + (which << 5), 1);
        image_part_load(image, g_enemy_files[kind].pictures, part->at, part->width, part->height, part->clut & 0x80);
        image++;
        *image = *room;
        image->room = &g_image_places[first];
        part++;
    } while (part->width);
}

void sprite_draw(Actor *actor) {
    ActorInfo *info = actor_info(actor);
    u16 kind = actor_kind(actor);
    s32 shown = 1;
    s16 picture, clut;
    FigurePart *part;
    s32 drawn;
    u16 count;
    if ((kind == 0x10 || kind == 0x13) && *(u32 *)info->image > 0x80000000) {
        shown = 0;
    }
    if ((shown == 0 && !(g_player.flags & IN_LUST)) || actor_is_near_camera(actor)) {
        if (kind < 50 && (g_player.flags & IN_LUST)) {
            sprite_load_standin(actor, 0);
            return;
        }
        if (info->frame_shown) {
            sprite_load_frame(actor, (AnimFrame *)info->frame_shown);
        }
        picture = info->id & 0x3ff;
        clut = ENEMY_CLUTS(picture);
        if (actor->flags & 4) {
            g_picture_scale.x = -actor->scale_x;
        } else {
            g_picture_scale.x = actor->scale_x;
        }
        g_picture_scale.y = actor->scale_y;
        g_picture_scale.z = actor->scale_z;
        if (info->image & 1) {
            Figure *figure = (Figure *)(info->image & ~1);
            part = figure->parts;
            count = figure->count;
            drawn = sprite_draw_model(actor, 0, figure->model, (SVec3 *)&actor->turn_a, (Vec3 *)&actor->x, &g_picture_scale, picture, clut + 0x80000000, 0, 0x2000);
            if (drawn == 0) {
                return;
            }
            do {
                if (actor->flags & 4) {
                    g_picture_scale.x = fixed_mul(-part->scale.x, actor->scale_x);
                    g_part_at.x = -part->pos.x;
                } else {
                    g_picture_scale.x = fixed_mul(part->scale.x, actor->scale_x);
                    g_part_at.x = part->pos.x;
                }
                g_picture_scale.y = fixed_mul(part->scale.y, actor->scale_y);
                g_picture_scale.z = fixed_mul(part->scale.z, actor->scale_z);
                g_part_at.y = part->pos.y;
                g_part_at.z = part->pos.z;
                sprite_draw_model(actor, drawn, part->model, &part->turn, &g_part_at, &g_picture_scale, picture, clut + 0x80000000, 0, part->flags);
                part++;
            } while (--count);
        } else if (*(u32 *)info->image > 0x80000000) {
            model_show(0, (u32)*(void **)info->image, &actor->turn_a, (Vec3 *)&actor->x, (Vec3 *)&actor->scale_x, picture, clut + 0x80000000, 0, 0);
            if (kind == 0x10) {
                model_show(0, ((u32 *)info->image)[1], &actor->turn_a, (Vec3 *)&actor->x, (Vec3 *)&actor->scale_x, 0, 0, 0, 0);
            }
        } else {
            u16 flags;
            switch (kind) {
            case 0x33:
                if (g_region == 0x116) {
                    flags = 0x2000;
                    break;
                }
            case 0x34:
            case 0x4d:
            case 0x43:
                flags = 0;
                break;
            default:
                flags = 0x2000;
                break;
            }
            if (sprite_draw_model(actor, 0, (void *)info->image, (SVec3 *)&actor->turn_a, (Vec3 *)&actor->x, &g_picture_scale, picture, clut + 0x80000000, 0, flags) == 0) {
                return;
            }
        }
        if (info->frame_shown) {
            info->frame_shown = 0;
        }
    }
}

/* Goes on with an animation that has pictures for 4 or 8 directions (or one). how: low 4 bits = how many,
 * 0x8000 = stay on this picture, 0x4000 = the pictures are figures. Returns 0xffff at the end. */
s32 sprite_animate(Actor *actor, AnimFrame **frames, u16 how) {
    ActorInfo *info;
    AnimFrame *frame;
    u16 way;
    u16 end = 0;
    u32 ways;
    s32 kind;
    u32 time;
    u16 what;
    u32 flags;
    info = actor_info(actor);
    way = actor->angle >> 4;
    way = way - (u32)direction_to(actor, g_actors);
    way ^= 0x80;
    flags = how;
    kind = how & 15;
    ways = kind;
    what = kind;
    switch (what) {
    case 4:
        way += 0x20;
        way &= 0xff;
        way >>= 6;
        break;
    case 8:
        way += 0x10;
        way &= 0xff;
        way >>= 5;
        break;
    }
    if (flags & 0x8000) {
        info->frame_left++;
        if (info->frame == 0) {
            info->frame++;
        }
    }
    info->frame_left--;
    if (info->frame_left) {
        frame = frames[way] + info->frame - 1;
    } else {
        frame = frames[way] + info->frame;
        what = frame->time;
        time = what;
        if (what == 0xffff) {
            info->frame_left = 1;
            end = 0xffff;
            frame--;
            if (g_player.flags & IN_LUST) {
                info->facing |= 0x8000;
            }
        } else {
            if ((u16)((u16)time & 0xff00) == 0xff00) {
                info->frame = time & 0xff;
                frame = frames[way] + info->frame;
            }
            info->frame_left = frame->time;
            info->frame++;
            info->facing |= 0x8000;
        }
    }
    if (info->facing != way) {
        info->facing = way;
        info->frame_shown = frame;
        info->image = frame->image;
        if (flags & 0x4000) {
            info->image |= 1;
        }
    }
    actor->flags &= ~4;
    switch ((u16)ways) {
    case 4:
        if (info->facing == 1) {
            actor->flags |= 4;
        }
        break;
    case 8:
        if (info->facing && info->facing < 4 && frames[info->facing] == frames[8 - info->facing]) {
            actor->flags |= 4;
        }
        break;
    }
    sprite_draw(actor);
    return end;
}

/* Lets go of what an actor carries, by way of the function given. */
void carried_leave(Actor *actor, void (*leave)(Actor *carried)) {
    actor->flags &= ~0x40;
    leave((Actor *)actor->own68);
}

/* Goes through a list of pictures. Returns 0xffff at the end. Bit 0 of the address: mirrored. */
s32 actor_animate(Actor *actor, s32 list) {
    ActorInfo *info;
    AnimFrame *frame;
    s32 result = 0;
    u16 t;
    u16 u;
    s32 mirrored;
    if (list & 1) {
        list &= ~1;
        mirrored = 0x4000;
    } else {
        mirrored = 0;
    }
    info = actor_info(actor);
    info->frame_left--;
    if (info->frame_left == 0) {
        frame = &((AnimFrame *)list)[info->frame];
        if (frame->time == 0xffff) {
            info->frame_left = 1;
            result = t = 0xffff;
            if (g_player.flags & IN_LUST) {
                info->frame_shown = frame - 1;
            }
        } else {
            if ((u = (t = frame->time) & 0xff00) == 0xff00) {
                info->frame = frame->time & 0xff;
                frame = &((AnimFrame *)list)[info->frame];
            }
            info->frame_left = frame->time;
            info->frame++;
            info->frame_shown = frame;
            info->image = frame->image;
            if (mirrored & 0x4000) {
                info->image |= 1;
            }
        }
    }
    sprite_draw(actor);
    return result;
}

/* The same with models. */
s32 actor_animate_model(Actor *actor, ModelFrame *list) {
    ModelFrame *frame;
    s32 result = 0;
    u16 t;
    u16 u;
    if (actor->wait != 0) {
        actor->wait--;
    }
    if (actor->wait == 0) {
        frame = &list[actor->step];
        if (frame->time == 0xffff) {
            actor->wait = 1;
            result = t = 0xffff;
            frame--;
        } else {
            if ((u = (t = frame->time) & 0xff00) == 0xff00) {
                actor->step = frame->time & 0xff;
                frame = &list[actor->step];
            }
            actor->wait = frame->time;
            actor->step++;
        }
    } else {
        frame = &list[actor->step - 1];
    }
    thing_draw(actor, 0, frame->model, &actor->turn_a, (Vec3 *)&actor->x, 0, actor->own6c & 0x3ff, actor->own6c >> 10, 0, 0);
    return result;
}

/* Whether the other one stands within a certain angle. view: low byte = the middle of it, high byte = half its width.
 * Returns the direction, or 0xffff. */
extern u16 direction_seen(Actor *from, Actor *to);

s32 direction_within(Actor *from, Actor *to, u16 view) {
    u16 middle;
    u16 way;
    middle = view & 0xff;
    view = (u32)view >> 8;
    view = view & 0xff;
    way = direction_seen(from, to);
    middle = (u16)way - middle;
    middle += view;
    middle &= 0xff;
    view *= 2;
    if (view < middle) {
        return 0xffff;
    }
    return way;
}

/* As direction_within, but an enemy that is confused? does not notice the player. */
s32 direction_noticed(Actor *from, Actor *to, u16 view) {
    u16 middle;
    u16 way;
    if (!actor_is_alive(to)) {
        return 0xffff;
    }
    if (from != g_actors && to == g_actors && actor_kind(from) < 50 && (from->flags & IN_DARKNESS)) {
        return 0xffff;
    }
    middle = view & 0xff;
    view = (u32)view >> 8;
    view = view & 0xff;
    way = (u16)direction_seen(from, to);
    middle = (u16)way - middle;
    middle += view;
    middle &= 0xff;
    view *= 2;
    if (view < middle) {
        return 0xffff;
    }
    return way;
}

/* Rooms, distances and who can reach whom. */

extern __declspec(data) s32 g_contact_distance;
extern __declspec(data) s32 g_map_objects[];
extern u16 g_room_last;
extern Actor *g_way_out_light;
extern FloorData *g_floor;
extern s32 map_room_at(Actor *actor);
extern u16 room_number(Room *room);
extern u16 room_count(void);
extern s32 square_is_free(Actor *actor, u16 square, void *map);
extern Actor *contact_with_actors(Actor *actor, Actor *other, s32 how);
extern s32 square_is_crowded(Actor *actor, u16 special);
extern u16 contact_room(Actor *actor);
extern s32 direction_noticed_s32(Actor *a, Actor *b, s32 view);
s32 room_is_allowed(Actor *actor, u16 room, Room *candidate);
s32 actor_put_in_room(Actor *actor, u16 room);

/* The middle of a map square: 64 by 32 squares of 0x80000. */
void actor_put_on_square(Actor *actor, u16 square) {
    actor->x = (((u16)(square & 0x3f) - 32) << 19) + 0x40000;
    actor->z = ((31 - (u16)((square & 0xffc0) >> 6)) << 19) + 0x40000;
}

/* Is the actor's square free: nothing solid on it and nobody else there? */
s32 square_is_free(Actor *actor, u16 square, void *map) {
    Actor *a;
    SmallEffect *small;
    s32 *object;
    s32 x, z;
    u8 what;
    if (map == g_map_objects) {
        what = ((s32 *)map)[square];
    } else {
        what = ((u8 *)map)[square];
    }
    if (what == 0xff) {
        return 0;
    }
    if (what < 0xec) {
        object = g_floor->objects[what];
        if (object && *object) {
            return 0;
        }
    }
    x = actor->x & 0xfff80000;
    z = actor->z & 0xfff80000;
    a = g_actors;
    do {
        if (a != actor && a->update && a->update != (void (*)(Actor *, Actor *))0x8000 && (a->x & 0xfff80000) == x
            && (a->z & 0xfff80000) == z) {
            return 0;
        }
    } while (++a < &g_actors[ACTOR_COUNT]);
    small = g_small_effects;
    do {
        if (small->update && (small->x & 0xfff80000) == x && (small->z & 0xfff80000) == z) {
            return 0;
        }
    } while (++small < &g_small_effects[30]);
    if (contact_with_actors(actor, g_actors, 3)) {
        return 0;
    }
    if (actor != g_actors && (actor_kind(actor) >= 50 || actor == g_way_out_light)) {
        if (what >= 0xec) {
            return 0;
        }
        if (square_is_crowded(actor, actor == g_way_out_light)) {
            return 0;
        }
        return 1;
    }
    return 1;
}

u32 room_find_other(Actor *actor, u16 room);

/* Finds another room that something can be sent to; 0xffff if there is none. Bit 0x4000: the next one in order,
 * otherwise any. */
u32 room_find_other(Actor *actor, u16 room) {
    u16 left = g_region & 0xff00;
    u32 count;
    u32 n;
    Room *candidate;
    if (left == 0 || left == 0x300) {
        return 0xffff;
    }
    {
        n = room;
        left = room_count();
        count = left;
        if (n & 0x4000) {
            n = (u16)(g_room_last + 1);
        } else {
            n = (u16)random_range(0, left - 1);
        }
        do {
            if (n >= count) {
                n = 0;
                g_room_last = 0;
            }
            candidate = room_get(n);
            if ((candidate->flags & 0x2000) && room_is_allowed(actor, room, candidate)) {
                g_room_last = n;
                return n;
            }
            n = (u16)(n + 1);
        } while (--left);
    }
    return 0xffff;
}

s32 room_is_allowed(Actor *actor, u16 room, Room *candidate) {
    u16 id = room_number(candidate);
    if ((room & 0xff) == id) {
        return 0;
    }
    if ((room & 0x8000) && (candidate->flags & 0x4000)) {
        return 0;
    }
    if (actor == g_actors && (candidate->flags & 0x10)) {
        return 0;
    }
    if (actor >= &g_actors[1] && actor < &g_actors[15] && (candidate->flags & 0x20)) {
        return 0;
    }
    if (actor >= &g_actors[15] && actor < &g_actors[65] && (candidate->flags & 0x40)) {
        return 0;
    }
    return 1;
}

/* The room if both are inside the same one, otherwise 0xffff. */
s32 same_room(Actor *a, Actor *b) {
    u16 room = room_inside(a);
    if (room == 0xffff) {
        return 0xffff;
    }
    if (room == room_inside(b)) {
        return room;
    }
    return 0xffff;
}

/* The distance if b is alive and within reach, otherwise 0. */
s32 distance_within(Actor *a, Actor *b, s32 reach) {
    s32 distance;
    if (actor_is_alive(b) == 0) {
        return 0;
    }
    if (a != g_actors && b == g_actors && actor_kind(a) < 50 && (a->flags & IN_DARKNESS)) {
        return 0;
    }
    if (b->x > a->x + reach || b->x < a->x - reach || b->z > a->z + reach || b->z < a->z - reach) {
        return 0;
    }
    distance = actor_distance(a, b);
    if (reach < distance) {
        return 0;
    }
    return distance;
}

/* The nearest of the player and the 14 actors after him that is within reach and in view. */
Actor *nearest_target(Actor *actor, s32 reach, u16 view) {
    Model *model;
    s32 dx, dy, dz;
    s32 shape[5];
    Actor *found;
    Actor *a;
    s32 nearest;
    s32 distance;
    dx = actor->dx;
    dy = actor->dy;
    dz = actor->dz;
    model = actor->model;
    shape[0] = 0;
    actor->model = (Model *)shape;
    found = 0;
    nearest = reach;
    a = g_actors;
    do {
        if (a != actor && actor_is_alive(a)) {
            distance = actor_sees_near(actor, a, reach, view);
            if (distance != 0 && distance < nearest) {
                nearest = distance;
                found = a;
            }
        }
    } while (++a < &g_actors[15]);
    actor->dx = dx;
    actor->dy = dy;
    actor->dz = dz;
    actor->model = model;
    return found;
}

Actor *first_within(Actor *actor, Actor *a, s32 reach) {
    Actor *found = 0;
    do {
        if (a != actor && actor_is_alive(a) && actor_distance(actor, a) < reach) {
            found = a;
            break;
        }
    } while (++a < &g_actors[15]);
    return found;
}

void actor_way_lock(Actor *actor) {
    ActorInfo *info = actor_info(actor);
    info->turn_goal = 0xffff;
}

/* The distance if b is within reach and (with view) in front of a; otherwise 0. */
s32 actor_sees_near(Actor *a, Actor *b, s32 reach, u16 view) {
    if (direction_noticed_s32(a, b, view) == 0xffff) {
        return 0;
    }
    return distance_within(a, b, reach);
}

/* The same, but only if nothing and nobody is in the way. */
s32 actor_sees(Actor *actor, Actor *target, s32 reach, u16 view, s32 size) {
    s32 distance;
    s32 other;
    u16 hit;
    s32 dx, dy, dz;
    Model *model;
    s32 shape[5];
    Actor *a;
    if (actor_is_alive(target) == 0) {
        return 0;
    }
    distance = actor_sees_near(actor, target, reach, view);
    if (distance == 0) {
        return 0;
    }
    dx = actor->dx;
    dy = actor->dy;
    dz = actor->dz;
    model = actor->model;
    shape[0] = size;
    actor->model = (Model *)shape;
    actor_set_speed(distance, 0, direction_to(actor, target) * 16, actor);
    hit = contact_room(actor);
    actor->dx = dx;
    actor->dy = dy;
    actor->dz = dz;
    actor->model = model;
    if (hit && g_contact_distance + size < distance) {
        return 0;
    }
    a = g_actors;
    do {
        if (a != target && actor_is_alive(a)) {
            other = actor_sees_near(actor, a, distance, view);
            if (other != 0 && other < distance) {
                return 0;
            }
        }
    } while (++a < &g_actors[15]);
    return distance;
}

u16 room_inside(Actor *actor) {
    u16 room = map_room_at(actor);
    Room *data;
    RoomShape *shape;
    u16 x, y;
    u8 *place;
    if (room == 0xff) {
        return 0xffff;
    }
    data = room_get(room);
    shape = data->shape;
    place = data->place;
    x = (s16)(actor->x >> 19) + 32;
    x -= shape->x;
    x -= (*place & 7) * 8;
    if (x >= shape->w) {
        return 0xffff;
    }
    y = 31 - (s16)(actor->z >> 19);
    y -= shape->y;
    y -= *place & 0xf8;
    if (y >= shape->h) {
        return 0xffff;
    }
    x += y * shape->w;
    if (((u8 *)shape)[x + 4] == 0xff) {
        return 0xffff;
    }
    return room;
}

/* Puts something on a free square of a room, looking any way. */
s32 actor_put_in_room(Actor *actor, u16 room) {
    u16 w;
    u8 *place;
    s32 old_x, old_y, old_z;
    u16 left_edge, top_edge, h;
    Room *there;
    u16 skip;
    u16 tries;
    u16 column;
    u16 line;
    u16 x;
    u8 *shape;
    u16 y;
    u16 at;
    s32 angle;
    old_x = actor->x;
    old_y = actor->y;
    old_z = actor->z;
    there = room_get(room);
    shape = (u8 *)there->shape;
    place = there->place;
    left_edge = shape[0];
    top_edge = shape[1];
    w = shape[2];
    h = shape[3];
    shape += 4;
    tries = w * h;
    x = random_range(0, w - 1);
    y = random_range(0, h - 1);
    skip = random_range(4, 16);
    tries *= 2;
    angle = random_next() & 0xc00;
    if (actor == g_actors) {
        actor->turn.y = angle;
    } else {
        actor->angle = angle;
    }
    do {
        at = *place;
        column = (at & 7) * 8;
        column += (u16)(x + left_edge);
        line = at & 0xf8;
        line += (u16)(y + (long)top_edge);
        actor_put_on_square(actor, (line << 6) + column);
        at = x + y * w;
        if (square_is_free(actor, at, shape)) {
            if (skip) {
                skip--;
            } else {
                return 1;
            }
        }
        x++;
        if (x >= w) {
            x = 0;
            y++;
            if (y >= h) {
                y = 0;
            }
        }
    } while (--tries);
    actor->x = old_x;
    actor->y = old_y;
    actor->z = old_z;
    return 0;
}

/* Sends something into another room; tries ten of them. */
s32 actor_send_to_room(Actor *actor, u16 room) {
    u16 tries = 10;
    u16 other;
    do {
        other = room_find_other(actor, room);
        if (other == 0xffff) {
            return 0;
        }
        if (actor_put_in_room(actor, other)) {
            return 1;
        }
        room |= 0x4000;
    } while (--tries);
    return 0;
}

void actor_restart_picture(Actor *actor) {
    ActorInfo *info = actor_info(actor);
    info->frame = 0;
    info->frame_left = 1;
    info->facing = 0xf000;
}

void actor_way_forget(Actor *actor) {
    actor_info(actor)->turn_goal = 0;
}

void actor_fall_begin(Actor *actor) {
    ActorInfo *info = actor_info(actor);
    info->height_step = 0;
    info->height_left = 1;
}

/* ---- what enemies and characters do ---- */

/* While a text is being chosen: what is value about it so far. */
enum {
    TALK_NOT = 1,               /* a condition is not met: try the next text */
    TALK_OVER = 2,              /* it was being shown, and now a condition is not met any more: take it away */
    TALK_SHOWN = 4,             /* it is the one being shown */
    TALK_DONE = 8,              /* one has been chosen */
    TALK_ALWAYS = 0x10,         /* look at them all, even when one has been chosen */
    TALK_AGAIN = 0x20,          /* what comes with it is done again even while it is shown */
    TALK_ONCE = 0x40, TALK_MARK = 0x80
};
#define TEXTS 0x801b6800
#define CHANGES 15              /* the 16th is kept apart */

extern u16 g_picture_kept;                                  /* 1 = somebody else decides how it looks */
extern s32 g_text_shown;                                /* 0x80068ed4 */
extern u16 g_change_new_count;                          /* 0x80068ed8 */
extern u16 g_change_count;
extern s32 g_change_value;
extern s32 g_change_at;
extern Actor *g_change_actor;                           /* 0x80068ee4 */
extern s32 g_change_call;                               /* 0x80068ee8 */
extern u16 g_change_flags;
extern u16 g_talk;
extern __declspec(data) struct { u16 flags, part; u8 now[32], before[32]; } g_talks[];
extern __declspec(data) Progress g_progress;
typedef struct { u16 what; u32 value; s32 at; } Change;
extern __declspec(data) Change g_changes_new[16];       /* 0x800c692c */
extern __declspec(data) Change g_changes[16];
extern void actor_animate_height_s32(Actor *actor, s32 a1);
extern s32 character_met(Actor *actor, u16 state);
extern void actor_walk_to(Actor *actor, Actor *target, s32 speed, s16 turn);
extern void actor_flee(Actor *actor, Actor *target, s32 speed, s16 turn);
extern s32 text_mark_heard(u32 number);
extern void text_erase(u16 x0, u16 y0, u16 x1, u16 y1);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);

/* Carries out the script of an enemy or a character. scripts: one for each state it can be in; info->state says which.
 * A word of a script: low byte = what to do, 0xff = the end for this frame, 0xfe = the end, and on to the next script
 * when this one has had its time. The other bits say how, and values follow. */
void actor_run_script(Actor *actor, s32 **scripts) {
    s32 measured;
    u16 n;
    u16 state = 0;
    s32 *talk;
    u32 word;
    s32 value;
    s32 *at;
    s32 text;
    s32 picture;
    u16 speed, pause;
    s32 list, seen, power;
    u16 width, side, there;
    ActorInfo *info;
    void (*call)(Actor *actor);
    g_picture_kept = 0;
    picture = 0;
    info = actor_info(actor);
    at = scripts[info->state];
    if (!((s32)at & ~0xff)) {
        info->state = (s32)at;
        at = scripts[info->state];
    }
    for (;;) {
        word = *at;
        if (word == 0xff) {
            return;
        }
        if (word == 0xfe) {
            if (actor->flags & 1) {
                actor_next_state(actor);
            }
            return;
        }
        at++;
        switch (word & 0xff) {
        case 0:
        case 19: /* once, when the script begins */
            if (word & 0x20000000) {
                call = (void (*)(Actor *)) * at++;
            } else {
                call = 0;
            }
            n = 0;
            switch (word & 0xff) {
            case 0:
                if (!(actor->flags & 1)) {
                    actor->flags |= 1;
                    n = 1;
                }
                break;
            case 19:
                if (!(actor->flags & 0x8000)) {
                    actor->flags |= 0x8000;
                    n = 1;
                }
                break;
            }
            if (n) {
                if (word & 0x100) {
                    actor_restart_picture(actor);
                }
                if (word & 0x200) {
                    actor_way_lock(actor);
                }
                if (word & 0x400) {
                    actor_way_forget(actor);
                }
                if (word & 0x800) {
                    actor_fall_begin(actor);
                }
                if (call) {
                    call(actor);
                }
            }
            break;
        case 1: /* an animation with eight directions */
            list = *at++;
            if (g_picture_kept == 0) {
                sprite_animate(actor, (AnimFrame **)list, 8);
            }
            break;
        case 2: /* the same; something happens at its end */
            list = *at++;
            if (g_picture_kept == 0) {
                n = sprite_animate(actor, (AnimFrame **)list, 8);
            }
            if (word & 0x800) {
                call = (void (*)(Actor *)) * at++;
            } else {
                call = 0;
            }
            if (n == 0xffff) {
                if (call) {
                    call(actor);
                }
                if (word & 0x2000) {
                    actor_next_state(actor);
                }
            }
            break;
        case 3: /* one direction */
            list = *at++;
            if (g_picture_kept == 0) {
                actor_animate(actor, list);
            }
            break;
        case 4:
            list = *at++;
            if (g_picture_kept == 0) {
                n = actor_animate(actor, list);
            }
            if (word & 0x800) {
                call = (void (*)(Actor *)) * at++;
            } else {
                call = 0;
            }
            if (n == 0xffff) {
                if (call) {
                    call(actor);
                }
                if (word & 0x2000) {
                    actor_next_state(actor);
                }
            }
            break;
        case 5: /* wait until the player comes near, into view, into the room */
            if (actor->flags & 0x2700) {
                actor->flags |= 0x4000;
            }
            n = 0;
            if (word & 0x10f0) {
                width = (word & 0xff0) >> 4;
                side = (u16)((width + direction_seen(actor, g_actors)) & 0xff);
                width *= 2;
                if (side > width) {
                    n = 1;
                }
            }
            if (word & 0x200) {
                if (!distance_within(actor, g_actors, word & 0xffff0000)) {
                    n = 1;
                }
            }
            if (word & 0x400) {
                if (same_room(actor, g_actors) == 0xffff) {
                    n = 1;
                }
            }
            if (word & 0x800) {
                call = (void (*)(Actor *)) * at++;
            } else {
                call = 0;
            }
            if (!(actor->flags & 0x4000) && n) {
                break;
            }
            actor->flags |= 0x4000;
            if (call) {
                call(actor);
            }
            if (word & 0x2000) {
                actor_next_state(actor);
            }
            break;
        case 6:
            actor_walk_to(actor, g_actors, at[0], at[1]);
            at += 2;
            break;
        case 7:
            actor_flee(actor, g_actors, at[0], at[1]);
            at += 2;
            break;
        case 8:
            actor_wander(actor, at[0], (s16)at[1]);
            at += 2;
            break;
        case 9: /* does it notice the player? */
            if (word & 0x4000) {
                seen = actor_sees_near(actor, g_actors, at[0], at[1]);
            } else {
                seen = actor_sees(actor, g_actors, at[0], at[1], actor->model->size);
            }
            at += 2;
            if (word & 0x800) {
                call = (void (*)(Actor *)) * at++;
            } else {
                call = 0;
            }
            if (seen) {
                if (call) {
                    call(actor);
                }
                if (word & 0x2000) {
                    actor_next_state(actor);
                }
            }
            break;
        case 10: /* turn towards the player */
            actor->angle = direction_to(actor, g_actors) << 4;
            break;
        case 11:
            power = *at;
            actor_set_attack(actor, (u16)(power & 0xffff), (u16)((u32)power >> 16 & 0xffff));
            at++;
            break;
        case 12:
            actor->flags &= ~2;
            break;
        case 13:
            actor->flags |= 2;
            break;
        case 14:
            call = (void (*)(Actor *)) * at++;
            call(actor);
            break;
        case 15: /* a text, if its conditions are met */
            talk = (s32 *)*at;
            at++;
            if ((state & TALK_DONE) && !(state & TALK_ALWAYS)) {
                break;
            }
            text = talk[0] + TEXTS;
            state &= TALK_DONE | TALK_ALWAYS;
            if (text == g_text_shown) {
                state |= TALK_SHOWN;
            }
            speed = 1;
            talk++;
            pause = 200;
            g_change_new_count = 0;
            g_changes_new[CHANGES].what = 0;
            while (1) {
                if ((state & TALK_NOT) && !(state & TALK_SHOWN)) {
                    break;
                }
                if (state & TALK_OVER) {
                    text_erase(0, 0, 63, 63);
                    g_text_shown = 0;
                    state &= TALK_ALWAYS;
                    picture = 0;
                    actor->flags &= ~0x8000;
                    break;
                }
                word = *talk;
                talk++;
                if (word == 0xffffffff) {
                    if ((state & TALK_AGAIN) && !(state & TALK_NOT)) {
                        state &= ~TALK_SHOWN;
                    }
                    for (;;) {
                        word = *talk;
                        talk++;
                        if ((word & 0xffff0000) == 0xffff0000) {
                            if (!(state & TALK_SHOWN)) {
                                s16 k;
                                g_change_flags = word;
                                g_talk = actor_kind(actor) - 50;
                                if (g_change_flags & 4) {
                                    g_change_call = *talk++;
                                    g_change_actor = actor;
                                }
                                switch (g_change_flags & 0xff00) {
                                case 0:
                                    break;
                                case 0x200:
                                    g_change_value = *talk;
                                    break;
                                case 0x300:
                                case 0x400:
                                case 0x500:
                                    g_change_at = *talk;
                                    break;
                                default:
                                    g_change_at = *talk++;
                                    g_change_value = *talk;
                                    break;
                                }
                                actor->flags &= ~0x8000;
                                if (state & TALK_MARK) {
                                    n = actor_kind(actor) - 50;
                                    g_talks[n].part |= 0x8000;
                                }
                                for (k = 0; k < g_change_new_count; k++) {
                                    g_changes[k] = g_changes_new[k];
                                }
                                g_change_count = g_change_new_count;
                                g_changes[CHANGES] = g_changes_new[CHANGES];
                            }
                            state |= TALK_DONE;
                            goto next;
                        }
                        switch (word & 0xffff) {
                        case 12:
                            if (!(state & TALK_SHOWN)) {
                                speed = (u32)word >> 16 & 0xffff;
                            }
                            break;
                        case 13:
                            if (!(state & TALK_SHOWN)) {
                                pause = (u32)word >> 16 & 0xffff;
                            }
                            break;
                        case 14:
                            if (!(state & TALK_SHOWN)) {
                                g_text_shown = text;
                                n = (u32)word >> 16 & 0xffff;
                                text_start((u8 *)text, (u32)*talk >> 16, *talk & 0xffff, n, 0, speed, pause);
                            }
                            talk++;
                            break;
                        case 15:
                            if (!(state & TALK_SHOWN) && g_picture_kept == 0) {
                                actor_restart_picture(actor);
                            }
                            picture = *talk;
                            talk++;
                            break;
                        case 16:
                            if (!(state & TALK_SHOWN)) {
                                actor_restart_picture(actor);
                            }
                            picture = ((s32(*)(Actor *)) * talk)(actor);
                            talk++;
                            break;
                        case 10:
                            ((void (*)(Actor *, u16)) * talk)(actor, state);
                            talk++;
                            break;
                        case 18:
                            if (!(state & TALK_SHOWN)) {
                                g_changes_new[g_change_new_count].what = 0xc00;
                                g_changes_new[g_change_new_count].value = word >> 16;
                                g_changes_new[g_change_new_count].at = *talk;
                                g_change_new_count++;
                            }
                            talk++;
                            break;
                        case 21:
                            if (!(state & TALK_SHOWN)) {
                                g_changes_new[CHANGES].what = 0x200;
                                g_changes_new[CHANGES].value = word >> 16;
                            }
                            break;
                        case 19:
                            if (!(state & TALK_SHOWN)) {
                                g_changes_new[g_change_new_count].what = 0x700;
                                g_changes_new[g_change_new_count].value = 0;
                                g_changes_new[g_change_new_count].at = *talk;
                                g_change_new_count++;
                            }
                            talk++;
                            break;
                        case 20:
                            if (!(state & TALK_SHOWN)) {
                                g_changes_new[g_change_new_count].what = 0x400;
                                g_changes_new[g_change_new_count].at = *talk;
                                g_change_new_count++;
                            }
                            talk++;
                            break;
                        case 17:
                            if (!(state & TALK_SHOWN)) {
                                n = (u32)word >> 16 & 0xffff;
                                g_text_shown = text;
                                text_mark_heard(n);
                            }
                            break;
                        }
                    }
                    continue;
                }
                switch ((word & 0xff0000) >> 16) {
                case 0:
                    state |= TALK_AGAIN;
                    break;
                case 1: /* how far away the player is */
                    value = word << 16;
                    value >>= 4;
                    {
                        measured = actor_distance(actor, g_actors);
                        if (state & TALK_SHOWN) {
                            if (word & 0x80000000) {
                                break;
                            }
                            switch (word & 0x7f000000) {
                            case 0:
                            case 0x7000000:
                                if (value + 0x40000 < measured) {
                                    state |= TALK_OVER;
                                }
                                break;
                            case 0x1000000:
                            case 0x6000000:
                                if (measured < value - 0x40000) {
                                    state |= TALK_OVER;
                                }
                                break;
                            }
                        } else {
                            switch (word & 0x7f000000) {
                            case 0:
                            case 0x7000000:
                                if (value < measured) {
                                    state |= TALK_NOT;
                                }
                                break;
                            case 0x1000000:
                            case 0x6000000:
                                if (measured < value) {
                                    state |= TALK_NOT;
                                }
                                break;
                            }
                            state = state | character_met(actor, state);
                        }
                    }
                    break;
                case 2: /* whether the player looks at it */
                    if (state & TALK_SHOWN) {
                        if (word & 0x80000000) {
                            break;
                        }
                        switch (word & 0x7f000000) {
                        case 0:
                            value = (word & 0xff00) + 0x2000;
                            if (value > 0xff00) {
                                value = 0xff00;
                            }
                            value |= word & 0xff;
                            n = direction_within(g_actors, actor, value);
                            if (n == 0xffff) {
                                state |= TALK_OVER;
                            }
                            break;
                        case 0x1000000:
                            value = (word & 0xff00) - 0x2000;
                            if (value < 0x100) {
                                value = 0;
                            }
                            value |= word & 0xff;
                            n = direction_within(g_actors, actor, value);
                            if (n != 0xffff) {
                                state |= TALK_OVER;
                            }
                            break;
                        }
                    } else {
                        n = direction_within(g_actors, actor, word & 0xffff);
                        switch (word & 0x7f000000) {
                        case 0:
                            if (n == 0xffff) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x1000000:
                            if (n != 0xffff) {
                                state |= TALK_NOT;
                            }
                            break;
                        }
                        state = state | character_met(actor, state);
                    }
                    break;
                case 3: /* its own flags */
                    value = *talk;
                    talk++;
                    if ((state & TALK_SHOWN) && !(state & TALK_AGAIN)) {
                        break;
                    }
                    switch (word & 0x7f000000) {
                    case 0x2000000:
                        if (!(actor->flags & value)) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x3000000:
                        if (actor->flags & value) {
                            state |= TALK_NOT;
                        }
                        break;
                    }
                    break;
                case 11:
                    n = actor_kind(actor) - 50;
                    g_talks[n].flags &= 0x7fff;
                    break;
                case 4: /* how often one has talked with it */
                    if (state & TALK_SHOWN) {
                        break;
                    }
                    state |= TALK_ONCE;
                    n = actor_kind(actor) - 50;
                    there = g_talks[n].flags & 0x7fff;
                    n = word & 0xffff;
                    switch (word & 0x7f000000) {
                    case 0x4000000:
                        if (n != there) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x5000000:
                        if (n == there) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x6000000:
                        if (there < n) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x7000000:
                        if (n < there) {
                            state |= TALK_NOT;
                        }
                        break;
                    }
                    break;
                case 5: /* how far the conversation has got */
                    if ((state & TALK_SHOWN) && !(state & TALK_AGAIN)) {
                        break;
                    }
                    state |= TALK_MARK;
                    n = actor_kind(actor) - 50;
                    there = g_talks[n].part;
                    n = word & 0xffff;
                    switch (word & 0x7f000000) {
                    case 0x4000000:
                        if (n != there) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x5000000:
                        if (n == there) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x6000000:
                        if (there < n) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x7000000:
                        if (n < there) {
                            state |= TALK_NOT;
                        }
                        break;
                    }
                    break;
                case 6: /* how many times the player has tried */
                    if (state & TALK_SHOWN) {
                        break;
                    }
                    n = word & 0xffff;
                    switch (word & 0x7f000000) {
                    case 0x4000000:
                        if (n != g_progress.tries) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x5000000:
                        if (n == g_progress.tries) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x6000000:
                        if (g_progress.tries < n) {
                            state |= TALK_NOT;
                        }
                        break;
                    case 0x7000000:
                        if (n < g_progress.tries) {
                            state |= TALK_NOT;
                        }
                        break;
                    }
                    break;
                case 7: /* any byte */
                    if (!(state & TALK_SHOWN) || (state & TALK_AGAIN)) {
                        n = word & 0xff;
                        list = *talk;
                        there = *(u8 *)list;
                        switch (word & 0x7f000000) {
                        case 0x4000000:
                            if (n != there) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x5000000:
                            if (n == there) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x6000000:
                            if (there < n) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x7000000:
                            if (n < there) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x2000000:
                            if (!(n & there)) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x3000000:
                            if (n & there) {
                                state |= TALK_NOT;
                            }
                            break;
                        }
                    }
                    talk++;
                    break;
                case 8: /* any half word */
                    if (!(state & TALK_SHOWN) || (state & TALK_AGAIN)) {
                        n = word & 0xffff;
                        list = *talk;
                        there = *(u16 *)list & 0xffff;
                        switch (word & 0x7f000000) {
                        case 0x4000000:
                            if (n != there) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x5000000:
                            if (n == there) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x6000000:
                            if (there < n) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x7000000:
                            if (n < there) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x2000000:
                            if (!(n & there)) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x3000000:
                            if (n & there) {
                                state |= TALK_NOT;
                            }
                            break;
                        }
                    }
                    talk++;
                    break;
                case 9: /* any word */
                    if (!(state & TALK_SHOWN) || (state & TALK_AGAIN)) {
                        value = *talk;
                        talk++;
                        list = *talk;
                        measured = *(s32 *)list;
                        talk++;
                        switch (word & 0x7f000000) {
                        case 0x4000000:
                            if (value != measured) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x5000000:
                            if (value == measured) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x6000000:
                            if (measured < value) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x7000000:
                            if (value < measured) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x2000000:
                            if (!(value & measured)) {
                                state |= TALK_NOT;
                            }
                            break;
                        case 0x3000000:
                            if (value & measured) {
                                state |= TALK_NOT;
                            }
                            break;
                        }
                    } else {
                        talk += 2;
                    }
                    break;
                case 10:
                    if (!(state & TALK_SHOWN) || (state & TALK_AGAIN)) {
                        state |= ((u16(*)(Actor *)) * talk)(actor);
                    }
                    talk++;
                    break;
                }
            }
        next:
            break;
        case 16:
            state |= TALK_ALWAYS;
            break;
        case 17:
            state &= ~TALK_ALWAYS;
            break;
        case 18: /* the picture that goes with the text */
            if (picture) {
                if (g_picture_kept == 0) {
                    actor_animate(actor, picture);
                }
                return;
            }
            break;
        case 20:
            actor_animate_height_s32(actor, 0);
            break;
        case 21:
            list = *at++;
            actor_animate_height_s32(actor, list);
            break;
        }
    }
}
