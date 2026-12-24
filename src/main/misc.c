#include "globals.h"
#include "main_tables.h"

/* Functions that do not belong to a finished file yet, in the order they have in the program. */

extern s32 g_play_time, g_play_time_start;      /* 0x80068d98, da0: in 1/60 s */
extern __declspec(data) s32 g_game_flags;
extern __declspec(data) Pad g_pad;
extern __declspec(data) u16 g_region;
extern u16 g_sound_wanted;
extern __declspec(data) u8 g_pad_buffer_2[], g_pad_buffer[];
extern s16 g_motor_time, g_images_y, g_images_x;
extern __declspec(data) u8 g_clut_fades[];
extern u8 *g_frame;
extern __declspec(data) u8 g_layer_sprites[], g_layer_modes[];
extern u8 *g_layer_sprites_next, *g_layer_modes_next;
extern s16 g_copy_count;
extern __declspec(data) PictureSet g_pictures_common, g_pictures_common_b;
typedef void (*Task)(void);
extern __declspec(data) Task g_task;            /* 0x800c6aac; what draws the big messages */
extern __declspec(data) u16 g_work, g_chosen_id;
extern __declspec(data) u16 g_contact;
extern u8 g_say_no_damage[], g_say_vt_low[], g_say_vt_gone[];
extern u16 g_gauge_time, g_gauge_state, g_spawn_time_next;
extern __declspec(data) s16 g_vt;
extern __declspec(data) s32 g_events;
extern __declspec(data) s16 g_item_touched, g_item_hit;
extern void enemy_vanishing(Actor *self, Actor *other);
extern void vanish_step(Actor *self, Actor *other);
extern void PadInitDirect(void *a0, void *a1);
extern void PadStartCom(void);
extern void wind_update(u16 region);
extern void samples_update(void);
extern void images_load(void *list, u32 buffer, s32 a2, s32 a3);
extern void images_reserve(void);
extern void leave_ask(void);
extern void player_update(Actor *self, Actor *other);
extern void actor_set_speed(s32 speed, s16 up, s16 angle, Actor *actor);
extern Actor *contact_any(Actor *actor, Actor *first, s32 how);
extern s32 contact_with_walls(Actor *actor);
extern void door_push(Actor *actor);
extern SmallEffect *contact_with_doors(Actor *actor);
extern void item_hit(Actor *self, Actor *other);
extern void tiles_copy(u32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern s32 actor_draw(Actor *actor, s32 a1, s32 a2, s32 a3, Vec3 *a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
extern void spawn_next_time(void);
extern u16 item_pick_a_kind(void);
extern u16 item_pick_kind(s32 a0);

extern __declspec(data) struct { u16 a, b; } D_8010b80c;
extern u32 g_glyph;
extern u16 g_text_color;
extern void glyphs_unpack(u32 a0, s32 a1, u16 a2, s32 a3);
extern void *bzero(void *to, s32 size);
extern void pictures_write(u32 to, s32 a1, s32 a2);
extern void actor_become_item(Actor *user, u16 a1, s32 a2);
extern void fade_out_update(void);
extern void health_tell(Actor *actor);
extern __declspec(data) u16 g_button_map;
extern s16 g_map_kind;
extern s32 item_strike_room(Actor *item, Actor *user);
extern __declspec(data) u8 *g_floor_files[];
extern u8 g_floor_no_data[];
extern s32 floor_choose_town(void);
extern s32 floor_choose_tower(void);
extern s32 floor_choose_below(void);
extern __declspec(data) struct { s32 a, b; } g_shakes[];
extern __declspec(data) u8 *g_bytes_to_clear[48];
void glyph_draw(s32 a0);
void overlay_area_clear(void);

void pad_words_clear(void) {
    ((u16 *)0x8010b80c)[1] = 0;
    ((u16 *)0x8010b80c)[0] = 0;
}

void play_time_update(void) {
    g_play_time = VSync(-1) - g_play_time_start;
}

void glyph_draw(s32 a0) {
    glyphs_unpack(g_glyph, (a0 << 6) + 0x801c6800, g_text_color, 4);
    g_glyph += 4;
}

/* Waits, then lets another function take over the actor. */
void actor_wait(Actor *self, Actor *other) {
    self->timer--;
    if (self->timer == 0) {
        self->update = self->next_update;
    }
}

void vanish_start(Actor *self, Actor *other) {
    self->update = vanish_step;
    self->wait = 0;
    self->step = 0;
    self->own60 = self->scale_x;
    self->own64 = self->scale_y;
}

void vanish_step(Actor *self, Actor *other) {
    if (self != &g_player) {
        enemy_vanishing(self, other);
    }
}

/* The experience needed for a level; 99 is the last. */
s32 experience_for_level(u16 level) {
    u32 total;
    u16 n;
    if (level == 99) {
        return 99999999;
    }
    total = 0;
    n = 2;
    do {
        total += n * (n + (n + n));
        n++;
    } while (--level);
    return total;
}

s32 fixed_mul_cos_sin(s32 length, s32 a, s32 b) {
    return fixed_mul(length, fixed_mul(rcos(a), rsin(b)));
}

s32 fixed_mul_cos_cos(s32 length, s32 a, s32 b) {
    return fixed_mul(length, fixed_mul(rcos(a), rcos(b)));
}

s32 pad_start(void) {
    PadInitDirect(g_pad_buffer, g_pad_buffer_2);
    PadStartCom();
    g_motor_time = -1;
    return 0;
}

u8 *clut_fade_get(s32 index) {
    return g_clut_fades + index * 20;
}

void draw_nothing(void) {
}

void image_set_place(s16 a0, s16 a1) {
    g_images_x = a0;
    g_images_y = a1;
}

void frame_add_primitive(s32 a0, s32 index) {
    AddPrim((void *)(g_frame + index * 4 + 0x78), (void *)a0);
}

s32 primitives_left(void) {
    return *(u32 *)(g_frame + 0xbc) < 0x3fc;
}

void copies_clear(void) {
    g_layer_sprites_next = g_layer_sprites;
    g_copy_count = 0;
    g_layer_modes_next = g_layer_modes;
}

void copies_nothing(void) {
}

void random_start(void) {
    srand(VSync(-1));
    random_seed(rand());
}

#define RESET_BUTTONS (g_pad.held & 0x100) && (g_pad.held & 4) && (g_pad.held & 8) && (g_pad.pressed & 0x800)

/* The end of a frame; pressing the reset buttons blanks the screen and leaves the game. */
void frame_end(void) {
    if (g_sound_wanted != 0) {
        wind_update(g_region);
    }
    samples_update();
    sequences_follow(g_region);
    frame_wait();
    if (RESET_BUTTONS) {
        g_game_flags |= 0x8000;
        display_off();
        frame_wait();
    }
}

void frame_end_2(void) {
    samples_update();
    sequences_follow(g_region);
    frame_wait();
    if (RESET_BUTTONS) {
        g_game_flags |= 0x8000;
        display_off();
        frame_wait();
    }
}

void fade_out_begin(void) {
    g_task = fade_out_update;
    g_work = 0;
    fade_set_color(0, 0, 0);
    fade_set_layers(0x4f, 0);
}

void images_load_common(void) {
    images_load(&g_pictures_common, 0x80141800, 0, 8);
    images_load(&g_pictures_common_b, 0x80151800, 15, 12);
    images_reserve();
}

void menu_wait_release(void) {
    if (!((u32)g_pad.held & g_button_map)) {
        g_map_kind = 0;
        g_task = 0;
    }
}

void player_pushed_back(Actor *self, Actor *other) {
    s32 distance = self->push;
    if (distance > 0) {
        actor_set_speed(distance, 0, self->angle ^ 0x800, self);
        if (contact_any(self, &g_actors[1], 0) == 0) {
            actor_move(self);
        }
        self->push -= 0x1000;
    } else {
        self->update = player_update;
    }
}

void leave_ask_begin(void) {
    text_erase(0, 0, 63, 63);
    g_task = leave_ask;
}

void leave_ask_after(s32 a0) {
    g_task = leave_ask_begin;
    g_work = 0;
    g_chosen_id = a0 * 3;
}

void text_window_close(void) {
    text_erase(0, 0, 63, 63);
    g_task = 0;
}

void overlay_area_clear(void) {
    bzero((void *)0x8010e000, 0x33800);
}

s32 floor_choose(void) {
    s32 found;
    g_floor = 0;
    switch (g_region & 0xff00) {
    case 0:
        found = floor_choose_town();
        break;
    case 0x100:
        found = floor_choose_tower();
        break;
    case 0x200:
        found = floor_choose_below();
        break;
    default:
        g_floor = (FloorData *)g_floor_no_data;
        found = (s32)g_floor_files[(g_region & 0xff) + 0x40];
        break;
    }
    if (found) {
        overlay_area_clear();
    }
    return found;
}

void wall_hit(Actor *actor) {
    g_contact = 0;
    contact_with_doors(actor);
}

u16 contact_room(Actor *actor) {
    contact_with_walls(actor);
    door_push(actor);
    contact_with_doors(actor);
    return g_contact;
}

/* The same without the actor's vertical speed. */
u16 contact_room_level(Actor *actor) {
    s32 dy = actor->dy;
    u16 result;
    actor->dy = 0;
    result = contact_room(actor);
    actor->dy = dy;
    return result;
}

void sword_heaven_earth_hit(Actor *self, Actor *other) {
    if (random_range(0, 15) < 9) {
        message_show(g_say_no_damage, 0, 0);
        actor_remove(self);
    } else {
        item_hit(self, other);
    }
}

void fluid_insect_hit(Actor *item, Actor *user) {
    actor_become_item(user, actor_info(item)->item.bonus, 0);
    sound_play(0x10d, 0, (s32)user);
}

void fluid_identifying_hit(Actor *item, Actor *user) {
    health_tell(user);
}

void fluid_liveliness_hit(Actor *item, Actor *user) {
    status_add(user, EXHAUSTED);
}

/* Something that keeps hurting whoever it hit, a few times. */
void torturer_storms_go_on(Actor *self, Actor *other) {
    if (item_strike_room(self, (Actor *)self->own68) == 0) {
        actor_remove(self);
    } else {
        if (--self->hits_left == 0) {
            actor_remove(self);
        }
    }
}

void bag_tiles_copy(s32 a0, s32 a1, s32 a2, s32 a3, u16 a4) {
    tiles_copy(0x801d7800, a0, 0x1400, a1, a2, a3, a4);
}

void bars_draw_picture(void) {
    vram_copy(0x25e48000, (void *)0x801d7800, 0x2000);
}

void bars_draw_hp(void) {
    vram_copy(0x25e0b400, (void *)0x801acc00, 0x400);
}

void bars_draw_vt(void) {
    vram_copy(0x25e0b800, (void *)0x801ad000, 0x400);
}

void gauge_show_a_while(void) {
    g_gauge_state |= 0x1080;
    g_gauge_time = 60;
}

void vt_tell(void) {
    if (g_vt == 0) {
        message_show(g_say_vt_gone, 0, 0);
    } else if (g_vt < 34) {
        if (!(g_game_flags & 0x10000)) {
            g_game_flags |= 0x10000;
            message_show(g_say_vt_low, 0, 0);
        }
    } else {
        g_game_flags &= ~0x10000;
    }
}

void quake_stop(void) {
    g_events = 0;
    g_item_touched = 0;
    g_item_hit = 0;
}

s32 thing_draw(Actor *actor, s32 a1, s32 a2, s32 a3, Vec3 *pos, s32 a5, s16 a6, s16 a7, s32 a8, u16 a9) {
    if (actor->flags & 2) {
        return 0;
    }
    if (!position_is_near_camera(pos)) {
        return 0;
    }
    return actor_draw(actor, a1, a2, a3, pos, a5, a6, a7, a8, a9);
}

s32 actor_draw_if_near(Actor *actor, s32 a1, s32 a2, s32 a3, Vec3 *pos, s32 a5, s16 a6, s16 a7, s32 a8, u16 a9) {
    if (actor->flags & 2) {
        return 0;
    }
    if (!actor_is_near_camera(actor)) {
        return 0;
    }
    return actor_draw(actor, a1, a2, a3, pos, a5, a6, a7, a8, a9);
}

void actor_animation_start(Actor *actor) {
    actor->wait = 1;
    actor->step = 0;
}

void spawn_start(void) {
    g_spawn_time_next = 0;
    spawn_next_time();
}

u16 item_pick(void) {
    return item_pick_kind(item_pick_a_kind());
}

void text_colors_load(s32 a0, s32 a1) {
    colors_load(0x80, (void *)a0, a1, 4);
}

void tower_pictures_write(s32 a0, s32 a1) {
    pictures_write(0x25e20000, a0, a1);
}

/* Clears the 48 bytes in g_bytes_to_clear, and two numbers in each of 29 records of the game. */
void records_clear(GameState *game) {
    u16 i;
    struct Unk44 { s16 a, b; u8 rest[0x40]; } *record;
    for (i = 0; i < 48; i++) {
        *g_bytes_to_clear[i] = 0;
    }
    record = (struct Unk44 *)((u8 *)game + 0x38);
    for (i = 0; i < 29; i++) {
        record->a = 0;
        record->b = 0;
        record++;
    }
}
