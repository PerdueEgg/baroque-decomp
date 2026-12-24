#ifndef GLOBALS_H
#define GLOBALS_H

#include "actor.h"

/* Shared between the main program's own files. A name with an address in it (contact_standing, g_message_wait) has not
 * been worked out yet. */

/* text.c */
#define TILE_MAP ((u8 *)0x801d9800)
#define GLYPHS ((u8 *)0x801db800)
#define MESSAGE_MAP ((u16 *)0x801d7c00)
extern s32 vram_copy(s32 to, void *from, s32 size);     /* 0x8001fb20: takes Saturn VDP2 addresses */
extern u16 g_text_unk_dec;
extern void message_scroll(void);
extern void message_update(void);
/* 0x800165fc: shows a line in the message window; number and name fill in the blanks */
extern void message_show(void *text, s32 number, s32 name);

/* Where a loaded picture is in video memory. */
typedef struct ImagePlace {
    u16 mode;                   /* 0x00: bits 3-5: 0, 1 = 16 colors; 4, 5 = 256; else = no table */
    u16 width, height;
    u16 x, y;                   /* 0x06: the texture page */
    u16 u, v;                   /* 0x0a: the place in the page */
    u16 u2, v2;                 /* 0x0e */
    u16 used_x, used_y;         /* 0x12: how much of it is taken by small pictures that come and go */
    u16 row_width;              /* 0x16 */
    u16 room_x, room_y;         /* 0x18 */
    u8 count;                   /* 0x1c: small pictures in it */
    u8 number;                  /* 0x1d */
    u8 unused_1e[2];
    struct ImagePlace *room;    /* 0x20: the picture that this one has its place in */
    struct ImagePlace *pages;   /* 0x24: the first of a group */
} ImagePlace;

/* layer.c: the four picture layers that stand in for the Saturn's scroll planes */
typedef struct {
    u32 maps_at[4];     /* 0x00: where its four maps and its pictures were in the Saturn's memory; -1 = nowhere */
    u32 maps_size;      /* 0x10: of each */
    u32 pictures_at;    /* 0x14 */
    u32 pictures_size;  /* 0x18 */
    u32 page_size;      /* 0x1c: how much of the pictures one texture page takes */
    u16 shown;          /* 0x20 */
    u16 mode;           /* 0x22: the same as in ImagePlace */
    u16 tile_size;      /* 0x24: 8 or 16 */
    u16 two_words;      /* 0x26: how long an entry of the map is */
    u16 long_numbers, clut_bank;
    u16 priority;       /* 0x2c: name not certain */
    u16 tile_count;     /* 0x2e */
    u8 unused_30[2];
    u16 columns, rows;  /* 0x32 */
    u16 pages[12];      /* 0x36: one for each picture the layer is made of */
    u16 see_through;
    u16 blend;          /* 0x50 */
    u16 unused_52;
    s32 x, y;           /* 0x54 */
    s32 x_max, y_max;   /* 0x5c: names not certain */
    s32 scale_x, scale_y;       /* 0x64: 0x1000 = 1; names not certain */
    s32 scale_x_before, scale_y_before;
    s32 center_x, center_y;
    u32 order[2];       /* 0x7c: its own ordering table */
    DR_ENV env_before;  /* 0x84 */
    DR_ENV env_after;   /* 0xc4 */
    DR_MODE *modes;     /* 0x104: one for each sprite */
    POLY_FT4 *quads;    /* 0x108: tiles that can be turned */
    SPRT *sprites;      /* 0x10c: tiles that cannot */
    u16 *map;           /* 0x110: which tile is where, or 0 */
} Layer;                /* 0x114 bytes */
extern __declspec(data) Layer g_layers[4];
extern void layer_setup_s32(s32 layer, void *setup);
extern void SetDispMask(s32 on);
extern s16 g_display_change;
/* How a layer is to be set up. 0xb4 bytes. */
typedef struct {
    s32 maps_at[16];            /* 0x00: Saturn addresses */
    POLY_FT4 *quads;            /* 0x40 */
    SPRT *sprites;
    DR_MODE *modes;
    s32 unused_4c[16];
    u16 shown;                  /* 0x8c */
    u16 colors;                 /* 0x8e: 0 = 16, 1 = 256, else = 256 with the other tables */
    u16 unused_90;
    u16 big_tiles;              /* 0x92: 16 x 16 instead of 8 x 8 */
    u16 one_word;               /* 0x94: the length of a map entry; 0 = two */
    u16 long_numbers, pictures;  /* 0x96: tile numbers of 12 bits, not 10; where the pictures begin, among other things */
    u16 unused_9a, unused_9c, unused_9e;
    u16 columns, rows;          /* 0xa0: in small tiles */
    u16 unused_a4, unused_a6, unused_a8;
    u16 tile_count;             /* 0xaa: bit 15 = ? */
    u16 blend;                  /* 0xac */
    u16 *map;                   /* 0xb0 */
} LayerSetup;
extern void layer_setup_clear(LayerSetup *setup);

typedef struct SpawnEntry {
    u16 kind;                   /* 0x00: from 50 on = people and things that come once */
    u16 unused_02;
    s32 *files;
    Actor *(*create)(void);     /* 0x08 */
    u16 flags;                  /* 0x0c: 1 = there from the start */
    u16 unused_0e;
} SpawnEntry;

typedef struct {
    u16 level;
    u32 experience;             /* 0x04: what the list of scores goes by */
    u32 next_level;
    s16 hp;
} PlayerValues;                 /* the first of them; the rest is in the g_ names of the main program */

/* Everything that belongs to the game in progress. */
typedef struct {
    u16 buttons[5];
    u8 unused_0a[6];
    u16 region;                 /* 0x010: the same as g_region: 0x1xx, 0x2xx = floor xx */
    u8 unused_12[6];
    s32 flags;                  /* 0x018: 0x200000 = the bag opens where it was left */
    u16 tries;                  /* 0x01c */
    u8 unused_1e[0x12];
    s32 story_flags;            /* 0x030: the same as g_progress.flags */
    u8 unused_34[0x794];
    s32 last_region;
    u8 unused_7cc[0x20];
    PlayerValues result;        /* 0x7ec */
    u8 unused_7fc[0x20];
    Item bag[20];               /* 0x81c */
    u8 unused_b8c[0x2c];
    Item shelf[20];             /* 0xbb8: name not certain */
    u8 unused_f28[0x58];
    u32 time;                   /* 0xf80: played so far, in 1/60 s */
} GameState;                    /* 0xf84 bytes */
extern __declspec(data) GameState g_state;
#define g_bag g_state.bag

/* What is remembered of a try; the names are guesses. From 0x08 on it is the same place as g_state. */
typedef struct {
    s32 events;                 /* 0x00: 2 = has killed something */
    u8 unused_04[0x10];
    s32 stick_rest;
    u16 region;                 /* 0x18: the same as g_region */
    s32 seed;                   /* 0x1c: of the random numbers, when the floor began */
    s32 game_flags;             /* 0x20 */
    u16 tries;                  /* 0x24: how often the player has died */
    u16 death_region;           /* 0x26: where the player died */
    s32 death_x, death_z;       /* 0x28 */
    u16 deepest, highest;       /* 0x30: the furthest floor reached in regions 0x100 and 0x200 */
    u16 visit, unused_36;
    s32 flags;                  /* 0x38 */
    u16 unused_3c, tries_then;
} Progress;
extern __declspec(data) Progress g_progress;            /* 0x800bf680 */

/* rooms */
typedef struct Doorway { u16 flags; u8 x, y; } Doorway;     /* flags: 0x2000 = in use, 0x300 = which side of the room */
typedef struct { u8 x, y, w, h; u8 squares[4]; } RoomShape;     /* squares: w * h of them */
typedef struct {
    u16 flags;                  /* 0x00 */
    u16 unused_02;
    RoomShape *shape;           /* 0x04 */
    u8 *looks;                  /* 0x08: two bits for each square */
    struct Doorway *doors;      /* 0x0c */
    u16 door_count;             /* 0x10 */
    u16 unused_12;
    u8 *place;                  /* 0x14: bits 0-2 = x, 3-7 = y, in pieces of eight squares */
    u16 place_count;            /* 0x18 */
    struct RoomThing *things;   /* 0x1c: what is put into it: models, enemies, items, ... */
    u16 thing_count;            /* 0x20 */
} Room;                         /* 0x24 bytes */
extern Room *room_get(u32 n);                   /* 0x800cf600 */
extern u16 room_inside(Actor *actor);           /* 0x80039578: 0xffff = in no room */
extern s32 same_room(Actor *a, Actor *b);
extern s32 distance_within(Actor *a, Actor *b, s32 reach);
extern s32 actor_sees_near(Actor *a, Actor *b, s32 reach, u16 view);

typedef struct { s16 unused_00, unused_02; SVec3 angle; Vec3 pos; } Camera;
extern Camera *g_camera;                        /* 0x80068e68 */
typedef struct FloorImage { s32 at; u8 width, height; u8 pad[2]; } FloorImage;
typedef struct {
    s32 cluts;                  /* 0x00: where its color tables are in the loaded file */
    u16 clut_count;
    struct FloorImage *images;  /* 0x08 */
    u16 image_count;
    struct FloorModels *models_a, *models_b;    /* 0x10: lists of models whose pictures have to be found; 0 ends them */
    s32 **objects;
    s32 **shapes;
    struct RoomSet *rooms;      /* 0x20 */
    void (*start)(void);        /* 0x24 */
    u16 *plans;                 /* 0x28: how many rooms the floor gets, each number with its chance */
    SmallEffect *(**effects)(void);     /* 0x2c: what makes the small effects that belong to rooms */
    SpawnEntry *spawns;         /* 0x30 */
    u16 spawn_count;            /* 0x34 */
    u16 *enemy_shares;          /* 0x38 */
    struct SpawnCount *enemy_counts;    /* 0x3c */
    u16 *spawn_times;           /* 0x40 */
    struct SpawnCount *item_counts;     /* 0x44 */
} FloorData;
extern FloorData *g_floor;                      /* 0x80068e8c */

/* status effects and items */
extern s32 status_add(Actor *actor, u32 flags);         /* 0x8003ca60 */
extern void status_remove(Actor *actor, u32 flags);      /* 0x8003ce60 */
extern void heal(Actor *actor, s16 amount);              /* 0x800e6f48: 999 = all of it */
typedef void (*ItemAction)(Actor *item, Actor *user);

#endif
