#include "creature.h"
#include "story.h"
#include "model.h"

/* What the towns (GROUND) share, first part: the sky, the sun and the gate, what the talks ask (0 = this text now, 1 = not
 * this one), and the Coffin Man's lessons. */

CREATURE(Thing, s32 pad58; u8 done;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padw00[0x1c]; s32 off_x; u8 padw20[0xc]; s32 what; };
} Own;
#define own ((Own *)self)

extern __declspec(data) POLY_FT4 ground_1_quads[];
extern void layers_set_window(u16 layers, s32 a1, s32 a2, s32 a3, s16 a4);
extern void colors_load();
extern void map_fill(u32 to, u16 *from, u16 column, u16 row, u16 columns, u16 rows, u16 layer, u16 swapped, u32 add);
extern void pictures_write(u32 to, u8 *from, u32 size);
extern u16 items_unknown_pick(u16 count, u16 *out);
extern u16 kind_know(u16 kind);
void coffin_man_give_unknown(Actor *self);
extern __declspec(data) u8 g_sentry_state;
void ground_door_right(Actor *self);
extern void square_draw_parts(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors);
void ground_door_left(Actor *self);
extern void item_draw_in(s32 self);
extern void belt_item_let_go_b(Actor *self);
extern __declspec(data) u8 ground_1_things[];
extern __declspec(data) u16 g_pad_stick_held;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_death_region;
extern __declspec(data) u8 g_eliza_met_in_try;
extern __declspec(data) u16 g_archangel_talks;
extern __declspec(data) u8 g_archangel_goes;
extern __declspec(data) u8 g_koriel_talked;
extern __declspec(data) u16 g_coffin_man_talks;
extern __declspec(data) u8 g_coffin_man_told_08;
extern __declspec(data) u8 g_coffin_man_told_09;
extern __declspec(data) u8 g_coffin_man_told_0a;
extern __declspec(data) u8 g_coffin_man_lesson;
extern __declspec(data) u8 g_coffin_man_gift;
extern __declspec(data) u8 g_coffin_man_wait_a;
extern __declspec(data) u8 g_coffin_man_wait_b;
extern __declspec(data) u8 g_longneck_told_04;
extern __declspec(data) u8 g_longneck_told_04_before;
extern __declspec(data) u8 g_worker_3_told_04;
extern void ground_sky_setup(void);
extern __declspec(data) Pad g_pad;
extern __declspec(data) u16 g_region;
extern __declspec(data) s32 g_story_flags;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
extern s32 items_count(void);
extern u16 items_known_count(void);
extern u16 keeper_take(Actor *actor);
extern void layers_hide(u16 layers);
extern void layers_set_x(u16 layers, s32 x);
extern void layers_show(u16 layers);
extern s32 rcos(s32 angle);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
void ground_start(void);
void ground_item_maker_add(void);
void ground_sun_visible(void);
void halves_swap_bytes(u16 *self, s32 more);
void ground_background_turn(void);
void ground_sun_turn(void);
void ground_item_follow(Actor *self);
void archangel_leave(void);
s32 archangel_send_down(void);
s32 died_in_the_tower(void);
s32 died_below(void);
s32 knows_not_all_items(void);
s32 knows_all_items(void);
s32 eliza_met_last_time(void);
s32 ground_is_not_crystal_horned_girl(Actor *self);
s32 ground_is_not_crystal_boxbearer(Actor *self);
s32 ground_is_not_crystal_longneck(Actor *self);
s32 ground_is_not_crystal_oneself(Actor *self);
s32 ground_is_not_crystal_koriel(Actor *self);
s32 ground_is_not_crystal_bagged_one(Actor *self);
s32 ground_is_not_crystal_little(Actor *self);
void coffin_man_begin_lesson(void);
void coffin_man_second_lesson(void);
s32 coffin_man_player_passes(Actor *self);
s32 coffin_man_reset(void);
s32 coffin_man_wait_b(Actor *self);
s32 coffin_man_wait_a(void);
void coffin_man_next(void);
s32 coffin_man_player_moves(void);
s32 coffin_man_has_told_nothing(void);
s32 story_may_begin_below(void);
s32 longneck_told_nothing_2(void);
s32 coffin_man_give_back(Actor *self);
void coffin_man_gift_after_text(Actor *self);
void coffin_man_gift_update(Actor *self);
s32 ground_is_no_coat(Actor *self);
s32 ground_is_no_box(Actor *self);
s32 ground_is_no_sword(Actor *self);
s32 longneck_stop_once(Actor *self);
s32 koriel_not_heard_of_b(void);

void ground_start(void) {
    SmallEffect *effect;
    SmallEffect *sun;
    rooms_add_things(ground_1_things, 1);
    scene_nothing(1);
    ground_sky_setup();
    effect = small_effect_add(ground_background_turn);
    *(u16 *)&((Actor *)effect)->dy = 0;
    *(u16 *)&((Actor *)effect)->dz = 0;
    effect->power = 0x14;
    sun = small_effect_add(ground_sun_turn);
    *(u16 *)&((Actor *)sun)->dy = 0;
    *(u16 *)&((Actor *)sun)->dz = 0;
    sun->power = 0x1c;
    actor_add(ground_sun_visible, 0x49, 0);
}

void ground_item_maker_add(void) {
    SmallEffect *effect;
    effect = small_effect_add(&item_draw_in);
    do {

    } while (effect == 0);
    *(u16 *)&((Actor *)effect)->dy = 0x64;
}

/* The sun is hidden while the player stands behind one certain wall. */
void ground_sun_visible(void) {
    Actor *player = &g_player;
    if (g_actors->update) {
        if ((player->x > 0xff880000) && (player->x < 0xff980000) && (player->z < 0x200000) && (player->turn.y > 0x600) && (player->turn.y < 0xa00)) {
            layers_hide(4);
            return;
        }
        layers_show(4);
    }
}

void halves_swap_bytes(u16 *self, s32 count) {
    s32 n;
    u16 v;
    for (n = 0; n < count; n++) {
        v = *self;
        v = (v >> 8) | (v << 8);
        *self = v;
        self++;
    }
}

/* The sky and the sun are the picture layers 4 and 8. */
void ground_sky_setup(void) {
    LayerSetup setup;
    s32 i;
    layer_setup_clear(&setup);
    setup.shown = 1;
    setup.one_word = 1;
    setup.long_numbers = 0;
    setup.colors = 1;
    setup.pictures = 4;
    setup.columns = 64;
    setup.rows = 8;
    setup.quads = (POLY_FT4 *)0x801a3800;
    setup.tile_count = 0x200;
    for (i = 0; i < 4; i++) {
        setup.maps_at[i] = 0x25e60000;
    }
    layers_setup(4, &setup);
    setup.columns = 10;
    setup.rows = 16;
    setup.quads = ground_1_quads;
    for (i = 0; i < 4; i++) {
        setup.maps_at[i] = 0x25e62000;
    }
    layers_setup(8, &setup);
    pictures_write(0x25e20000, (u8 *)0x80191800, 0x8000);
    halves_swap_bytes((u16 *)0x8019a800, 0x100);
    colors_load(0x100, (void *)0x8019a800, 0x100, 0);
    map_fill(0x25e60000, (u16 *)0x80199800, 0, 0, 64, 32, 0, 1, 0x1000);
    halves_swap_bytes((u16 *)0x8019ab40, 0x100);
    colors_load(0x200, (void *)0x8019ab40, 0x100, 0);
    map_fill(0x25e62000, (u16 *)0x8019aa00, 0, 0, 10, 16, 0, 1, 0x2000);
    layers_set_priority(4, 0);
    layers_set_priority(8, 1);
    layers_set_position(4, 0, 0);
    layers_set_position(8, 0, 0xfff6);
    layers_set_window(4, 0x1000, 0x1000, 0, 0);
    layers_set_window(8, 0x1000, 0x1000, 0, 0);
}

void ground_background_turn(void) {
    u16 way = g_shake_angle >> 4;
    way *= 2;
    layers_set_x(4, way);
}

/* Where the sun is on the screen goes by the way from the player to one far point. */
void ground_sun_turn(void) {
    s16 way, turn;
    u16 x;
    way = fixed_atan(-0x700000 - g_player.x, 0x04000000 - g_player.z);
    way = way - g_shake_angle;
    way = way & 0xfff;
    if ((way <= 0x400) || (way >= 0xc00)) {
        if (way <= 0x400) {
            turn = 0x400 - way;
        } else {
            turn = 0x1400 - way;
        }
        turn = -turn;
        x = (-rcos(turn) << 8) >> 0xc;
        x -= 0x78u;
    } else {
        x = 0x80;
    }
    layers_set_x(8, (u16)(x - 0x10));
}

/* The gate opens when the sentry lets the player through (g_sentry_state). */
void ground_door_left(Actor *self) {
    Vec3 at;
    s32 what;
    if (g_sentry_state) {
        if (own->off_x < 0x30000) {
            self->dy += 0x4000;
        }
    } else {
        if (own->off_x) {
            self->dy -= 0x4000;
        }
    }
    at.x = self->x + self->dy;
    at.y = 0;
    at.z = self->z;
    what = own->what;
    square_draw_parts((void *)&g_floor->models_b[what & 0xff], &self->turn, &at, what & 0xc000, 0);
}

void ground_door_right(Actor *self) {
    Vec3 at;
    s32 what;
    if (g_sentry_state) {
        if (own->off_x >= -0x2ffff) {
            self->dy -= 0x4000;
        }
    } else {
        if (own->off_x) {
            self->dy += 0x4000;
        }
    }
    at.x = self->x + self->dy;
    at.y = 0;
    at.z = self->z;
    what = own->what;
    square_draw_parts((void *)&g_floor->models_b[what & 0xff], &self->turn, &at, what & 0xc000, 0);
}

void ground_item_follow(Actor *self) {
    Actor *to = (Actor *)self->scale_z;
    s32 x, z;
    if (actor_distance(to, self) > 0x1e000) {
        if ((self->x > to->x + 0x3000) || (self->x < to->x - 0x3000)) {
            if (to->x < self->x) {
                self->x -= 0x3000;
            } else {
                self->x += 0x3000;
            }
        }
        if ((self->z > to->z + 0x3000) || (self->z < to->z - 0x3000)) {
            if (to->z < self->z) {
                self->z -= 0x3000;
            } else {
                self->z += 0x3000;
            }
        }
    }
    if ((self->y > to->y + 0x5000) || (self->y < to->y - 0x5000)) {
        if (to->y < self->y) {
            self->y -= 0x3000;
        } else {
            self->y += 0x3000;
        }
    }
    if (self->scale_y) {
        self->scale_y -= 0x100;
        if (self->scale_y == 0) {
            self->y = to->y;
            if (g_region == 0) {
                if (self->z < 0xa00000) {
                    self->x = -0x600000;
                    self->z = 0xb00000;
                } else {
                    self->x = -0x700000;
                    self->z = 0x880000;
                }
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)belt_item_let_go_b;
            } else if (keeper_take(self)) {
                sound_play(0xaaa6, 0x200, (s32)self);
                actor_remove(self);
            } else {
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)belt_item_let_go_b;
            }
            return;
        }
    }
    self->turn.z += 0x200;
    x = self->scale_x;
    z = self->scale_z;
    self->scale_x = self->scale_y;
    self->scale_z = self->scale_y;
    item_show_turned(self);
    self->scale_x = x;
    self->scale_z = z;
}

void archangel_leave(void) {
    g_archangel_goes = 2;
}

s32 archangel_send_down(void) {
    g_archangel_goes = 1;
    g_archangel_talks = 0x8000;
    return 0;
}

s32 died_in_the_tower(void) {
    if ((g_death_region & 0xff00) == 0x200) {
        return 0;
    }
    return 1;
}

s32 died_below(void) {
    if ((g_death_region & 0xff00) != 0x200) {
        return 0;
    }
    return 1;
}

s32 knows_not_all_items(void) {
    s32 count;
    count = items_count();
    if (count == items_known_count()) {
        return 0;
    }
    return 1;
}

s32 knows_all_items(void) {
    s32 count;
    count = items_count();
    if (count != items_known_count()) {
        return 0;
    }
    return 1;
}

s32 eliza_met_last_time(void) {
    if (g_eliza_met_in_try == 0) {
        return 1;
    }
    if (((g_eliza_met_in_try + 1) & 0xffff) == g_tries) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_horned_girl(Actor *self) {
    if (actor_info(self)->item.id == 0xe06) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_boxbearer(Actor *self) {
    if (actor_info(self)->item.id == 0xe07) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_longneck(Actor *self) {
    if (actor_info(self)->item.id == 0xe01) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_oneself(Actor *self) {
    if (actor_info(self)->item.id == 0xe02) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_koriel(Actor *self) {
    if (actor_info(self)->item.id == 0xe03) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_bagged_one(Actor *self) {
    if (actor_info(self)->item.id == 0xe04) {
        return 0;
    }
    return 1;
}

s32 ground_is_not_crystal_little(Actor *self) {
    if (actor_info(self)->item.id == 0xe05) {
        return 0;
    }
    return 1;
}

/* Up to three items that the player does not know yet. */
void coffin_man_give_unknown(Actor *self) {
    u16 n;
    u16 kinds[4];
    Actor *made;
    ActorInfo *info;
    s32 up;
    u16 count;
    kind_know(3584);
    actor_info(self);
    count = items_unknown_pick(3, kinds);
    up = -0x2b000;
    for (n = 0; n < count; n++) {
        made = actor_add(coffin_man_gift_update, 0xf, 0);
        if (made) {
            item_make(made, kinds[n]);
            made->flags |= 0x220;
            made->x = self->x;
            made->y = self->y + up;
            made->z = self->z;
            info = actor_info(made);
            info->item.flags |= 0x8000;
            up += 0x4000;
        }
    }
}

void coffin_man_begin_lesson(void) {
    g_coffin_man_talks++;
    g_coffin_man_wait_a = 0x94;
    g_coffin_man_gift = 1;
}

void coffin_man_second_lesson(void) {
    g_coffin_man_talks = 2;
    g_coffin_man_lesson = 1;
}

s32 coffin_man_player_passes(Actor *self) {
    u32 done = my->done;
    if (done) {
        return 1;
    }
    if (g_player.x >= -0xbffff) {
        return 1;
    }
    if (g_player.x < -0x140000) {
        return 1;
    }
    if (g_player.z < 0xb00000) {
        return 1;
    }
    my->done = (1 + done);
    return 0;
}

s32 coffin_man_reset(void) {
    g_coffin_man_talks = 0;
    g_coffin_man_lesson = 0;
    return 0;
}

s32 coffin_man_wait_b(Actor *self) {
    if (my->done) {
        return 1;
    }
    if (g_coffin_man_wait_b & 0x80) {
        if (text_get_tile()) {
            return 1;
        }
        if ((g_pad.held & 0xf000) || (g_pad_stick_held & 0xf000)) {
            g_coffin_man_wait_b = 0;
            return 1;
        }
        g_coffin_man_wait_b--;
        if (!(g_coffin_man_wait_b & 0x7f)) {
            g_coffin_man_wait_b = 0;
            return 0;
        }
    }
    return 1;
}

s32 coffin_man_wait_a(void) {
    if (g_coffin_man_wait_a & 0x80) {
        if (text_get_tile()) {
            return 1;
        }
        if ((g_pad.held & 0xf000) || (g_pad_stick_held & 0xf000)) {
            g_coffin_man_wait_a = 0;
            return 1;
        }
        g_coffin_man_wait_a--;
        if (!(g_coffin_man_wait_a & 0x7f)) {
            g_coffin_man_wait_a = 0;
            return 0;
        }
    }
    return 1;
}

void coffin_man_next(void) {
    g_coffin_man_talks++;
}

s32 coffin_man_player_moves(void) {
    if (!(g_pad.held & 0xf000) && !(g_pad_stick_held & 0xf000)) {
        return 1;
    }
    g_coffin_man_wait_a = 0;
    g_coffin_man_wait_b = 0x99;
    return 0;
}

s32 coffin_man_has_told_nothing(void) {
    if ((g_coffin_man_told_0a & 2) || (g_coffin_man_told_0a & 4) || (g_coffin_man_told_0a & 8) || (g_coffin_man_told_08 & 0x80) || (g_coffin_man_told_09 & 1) || (g_coffin_man_told_09 & 2)) {
        return 0;
    }
    return 1;
}

s32 story_may_begin_below(void) {
    if (!(g_story_flags & STORY_DIED)) {
        return 0;
    }
    if (g_death_region) {
        return 0;
    }
    return 1;
}

s32 longneck_told_nothing_2(void) {
    if ((g_longneck_told_04 & 2) || (g_longneck_told_04_before & 4) || (g_longneck_told_04_before & 8) || (g_longneck_told_04_before & 0x10) || (g_longneck_told_04_before & 0x20) || (g_longneck_told_04_before & 0x40)) {
        return 0;
    }
    return 1;
}

s32 coffin_man_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    u16 n;
    ActorInfo *info;
    info_own = actor_info(self);
    made = actor_add(coffin_man_gift_after_text, 0xf, 0);
    if (made) {
        item_make(made, info_own->item.id);
        made->flags |= 0x220;
        made->x = self->x;
        made->y = self->y - 0x23000;
        made->z = self->z;
        info = actor_info(made);
        for (n = 0; n < 44; n++) {
            ((u8 *)&info->item)[n] = ((u8 *)&info_own->item)[n];
        }
    }
    return 1;
}

void coffin_man_gift_after_text(Actor *self) {
    if (text_get_tile() == 0) {
        if (g_coffin_man_gift) {
            actor_set_speed(0x7000, 0, 0x400, self);
        } else {
            actor_set_speed(0x7000, 0, 0x800, self);
        }
        item_lie(self);
        self->update = (void *)item_fly;
    }
}

void coffin_man_gift_update(Actor *self) {
    if (g_coffin_man_gift) {
        actor_set_speed(0xa000, 0x280, 0x400, self);
    } else {
        actor_set_speed(0xa000, 0x280, 0x800, self);
    }
    item_lie(self);
    self->flags &= ~0x100;
    self->update = (void *)item_fly;
}

s32 ground_is_no_coat(Actor *self) {
    if ((actor_info(self)->item.id & 0xff00) == 0x300) {
        return 0;
    }
    return 1;
}

s32 ground_is_no_box(Actor *self) {
    if ((actor_info(self)->item.id & 0xff00) == 0x700) {
        return 0;
    }
    return 1;
}

s32 ground_is_no_sword(Actor *self) {
    if ((actor_info(self)->item.id & 0xff00) == 0x100) {
        return 0;
    }
    return 1;
}

s32 longneck_stop_once(Actor *self) {
    s32 done;
    done = my->done;
    if (done & 0x80) {
        return 1;
    }
    my->done = (u8)(done | 0x80);
    self->dy = 0;
    return 0;
}

s32 koriel_not_heard_of_b(void) {
    if ((g_worker_3_told_04 & 1) || (g_koriel_talked & 1)) {
        return 0;
    }
    return 1;
}

