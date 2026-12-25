#include "creature.h"
#include "model.h"

/* Only in BF12: how the floor begins, the calls of Eliza's conversations here (0 = this text now, 1 = not this one), and the
 * scene in which she and the player become one. */

CREATURE(Thing, u8 pad58; u8 leg; u8 last_leg; u8 walks; u8 talked; u8 has_arrived; u8 pad5e; u8 talk_turn; s32 pad60; union { s32 way; struct { u8 pad64; u8 fades; u8 pad66; u8 scene_begun; }; };)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 turn_step; u8 padb1d[0x3]; u8 full_size; u8 padb21[0x7]; u8 stays; };
    struct { u8 pads00[0x22]; s16 unused_22; };
    struct { u8 padw00[0x2c]; s32 what; };
} Own;
#define own ((Own *)self)

extern __declspec(data) u8 g_work_pause;
extern __declspec(data) void (*g_task)(void);
extern __declspec(data) struct { u16 flags, part; u8 now[32], before[32]; } g_talks[];
void bf12_talk_flags_clear(Actor *self);
extern __declspec(data) u8 g_eliza_state;
extern __declspec(data) s16 g_eliza_end_x;
extern __declspec(data) s16 g_eliza_end_z;
extern void square_draw_scaled(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors, s32 x, s32 y, s32 z);
extern void square_draw_near();
extern void belt_item_update(Actor *self);
extern s32 belt_find_item();
extern void floor_draw_with_text(void);
extern __declspec(data) u8 bf12_1_things[];
extern __declspec(data) s32 *bf12_hanged_man_scripts[];
extern __declspec(data) u8 bf12_animate_anim_1[];
extern __declspec(data) s32 *bf12_tower_scripts[];
extern __declspec(data) u8 eliza_2_anim_1[];
extern __declspec(data) u8 bf12_eliza_animate_anim_1[];
typedef struct Page { u16 text, x, y, mode, speed, clear_x, clear_y, clear_w, clear_h; } Page;
extern Page bf12_1_pages[];
/* What a scene keeps while it runs. */
extern __declspec(data) union {
    s16 fade;
    struct { u8 count, line, text, wait, step, pad5[7]; Actor *who; };
} g_work;
extern __declspec(data) s32 D32_800c6ab0;
extern __declspec(data) u8 D8_800c6ab0;
extern u16 g_picture_kept;
extern __declspec(data) u16 g_pad_pressed;
extern __declspec(data) u8 g_eliza_told_04;
extern __declspec(data) u8 g_researcher_freed;
extern __declspec(data) u8 g_chosen_id;
extern __declspec(data) s32 g_work_actor;
extern s32 DrawSync(s32 mode);
extern s32 actor_animate(Actor *actor, s32 list);
extern s32 bag_has_kind(u16 id);
extern void fade_clear_layers(u16 layers);
extern u16 text_waiting(void);
extern void bf12_eliza_core(Actor *self);
extern void square_draw_near_scaled(Actor *self);
extern void scene_setup(void);
extern void bf12_eliza_end_flash_out(void);
extern void gift_fly_after(Actor *self);
extern void alice_2_light_add(Actor *self);
extern __declspec(data) u16 g_scene_fade;
extern __declspec(data) s16 g_shake_x;
extern void item_make(void *item, u16 id);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
extern void text_update(void);
void bf12_start(void);
SmallEffect *bf12_belt_watch_make(void);
SmallEffect *bf12_eliza_core_make(void);
void square_tremble(Actor *self);
void square_spin(Actor *self);
void square_sway(Actor *self);
void bf12_belt_watch(s32 self);
void bf12_hanged_man(Actor *self);
void bf12_tower(Actor *self);
void bf12_tower_put(Actor *self);
u8 bf12_talk_begin_a(Actor *self);
s32 bf12_eliza_not_arrived(Actor *self);
s32 bf12_no_blade(void);
s32 bf12_has_weapon(void);
s32 bf12_not_shot(Actor *self);
void bf12_talk_flip(Actor *self);
s32 bf12_talk_not_flipped(Actor *self);
s32 bf12_given_crystal(Actor *self);
void bf12_freed_eliza(Actor *self);
s32 bf12_bag_has_crystal(void);
void bf12_freed_a(Actor *self);
void bf12_freed_b(Actor *self);
void bf12_freed(Actor *self);
void bf12_mark_talked(Actor *self);
s32 bf12_researcher_note_freed(void);
s32 bf12_may_talk(Actor *self);
void bf12_turn_to_speaker(void);
s32 bf12_begin_talk(Actor *self);
void bf12_walk_to_speaker(void);
void bf12_after_text(void);
void bf12_eliza_end_flash_in(void);
void bf12_eliza_end_talk(void);
void bf12_eliza_end_wait(void);
void bf12_eliza_end_together(void);
void bf12_eliza_end_darken(void);
void bf12_eliza_end_texts(void);
void bf12_eliza_end_lighten(void);
s32 bf12_give_back(Actor *self);
void bf12_eliza_animate(Actor *self);
void bf12_alice_vanish(Actor *self);

void bf12_start(void) {
    scene_set_floor(0x20000);
    room_take(0, 1);
    room_take(1, 1);
    rooms_add_things(bf12_1_things, 6);
}

SmallEffect *bf12_belt_watch_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(bf12_belt_watch);
    if (effect == 0) {
        return 0;
    }
    *(u16 *)&((Actor *)effect)->dy = 0x3c;
    *(u16 *)&((Actor *)effect)->dz = 0x28;
    ((Own *)effect)->unused_22 = 0x28;
    return effect;
}

SmallEffect *bf12_eliza_core_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(bf12_eliza_core);
    if (effect == 0) {
        return 0;
    }
    if (g_eliza_state & 0x80) {
        effect->pushed[3][0] = 0x80;
        effect->pushed[1][0]++;
        ((Actor *)effect)->flags = 0x10000;
    }
    return effect;
}

/* What is left where the two became one: it grows and turns about. */
void bf12_eliza_core(Actor *self) {
    u32 size;
    if (g_eliza_state & 0x40) {
        if (own->stays == 0) {
            self->x = g_eliza_end_x << 0xc;
            self->y = 0x32000;
            self->z = g_eliza_end_z << 0xc;
        }
        if (actor_is_near_camera(self)) {
            if (own->full_size == 0) {
                self->flags += 0x800;
                if (self->flags == 0x10000) {
                    own->full_size++;
                }
            }
            self->turn.x += 0x30;
            self->turn.y += 0x20;
            self->turn.z += 0x40;
            size = (u32)self->flags >> 4;
            square_draw_scaled((void *)&g_floor->models_b[own->what & 0xff], &self->turn, (Vec3 *)&self->x, own->what & 0xc000, 0, (s32)size, (s32)size, (s32)size);
        }
    }
}

void square_draw_near_scaled(Actor *self) {
    s32 what;
    s32 far_x;
    s32 far_z;
    far_x = (u32)(self->x & ~0x7fff) - (g_player.x & ~0x7fff);
    far_z = (u32)(self->z & ~0x7fff) - (g_player.z & ~0x7fff);
    if (((far_x >= -0x80000) && (far_x < 0x80001) && (far_z >= -0x80000) && (far_z < 0x80001)) || (actor_is_near_camera(self) != 0)) {
        what = own->what;
        square_draw_scaled((void *)&g_floor->models_b[what & 0xff], &self->turn, (Vec3 *)&self->x, what & 0xc000, 0, 0x1000, 0x1000, 0x1000);
    }
}

void square_tremble(Actor *self) {
    u8 step;
    step = own->turn_step;
    switch (step) {                              /* irregular */
    case 0:
        self->turn.x += 4;
        self->turn.y += 8;
        self->turn.z += 4;
        break;
    case 1:
        self->turn.x -= 8;
        self->turn.y -= 0x10;
        self->turn.z -= 8;
        break;
    case 2:
        self->turn.x += 8;
        self->turn.y += 0x10;
        self->turn.z += 8;
        own->turn_step = 0;
        break;
    }
    own->turn_step++;
    square_draw_near(LEFT_OUT(self));
}

void square_spin(Actor *self) {
    self->turn.z += 0xa0;
    square_draw_near(self);
}

void square_sway(Actor *self) {
    u8 step;
    step = own->turn_step;
    switch (step) {                              /* irregular */
    case 1:
        self->turn.y += 0x10;
        break;
    case 2:
        self->turn.y -= 0x10;
        break;
    case 3:
        self->turn.y -= 0x10;
        break;
    case 4:
        self->turn.y += 0x10;
        own->turn_step = 0;
        break;
    }
    own->turn_step++;
    square_draw_near_scaled(self);
}

/* After the scene the item on the belt goes to this place. */
void bf12_belt_watch(s32 self) {
    Actor *item;
    if (g_eliza_state & 0x80) {
        item = (void *)(belt_find_item(LEFT_OUT((Actor *)self)));
        if (item) {
            (actor_info(item))->item.flags |= 0x80;
            sound_play(0xaaa9, 0, (s32)item);
            item->update = (void *)belt_item_update;
            item->scale_y = 0x1000;
            item->scale_z = self;
        }
    }
}

void bf12_hanged_man(Actor *self) {
    actor_run_script(self, bf12_hanged_man_scripts);
}

void bf12_tower(Actor *self) {
    actor_run_script(self, bf12_tower_scripts);
}

/* Tower_put */
void bf12_tower_put(Actor *self) {
    self->turn.y = self->angle ^ my->way;
    actor_animate(self, (s32)bf12_animate_anim_1);
}

u8 bf12_talk_begin_a(Actor *self) {
    if (my->scene_begun) {
        return 1;
    }
    if (g_player.flags & 0x1000) {
        return 1;
    }
    if (g_task == 0) {
        my->scene_begun = 1;
        g_task = bf12_turn_to_speaker;
        D32_800c6ab0 = 0;
        g_work_actor = (s32)self;
        text_start((u8 *)0x801bc684, 65535, 0x15, 2, 0, 1, 90);
        return 0;
    }
    return 1;
}

s32 bf12_eliza_not_arrived(Actor *self) {
    if (my->fades) {
        return 1;
    }
    if (my->has_arrived) {
        return 0;
    }
    return 1;
}

s32 bf12_no_blade(void) {
    if (g_weapon) {
        if ((g_weapon & 0xff00) == 0x200) {
            return 1;
        }
        return 0;
    }
    return 1;
}

s32 bf12_has_weapon(void) {
    if (g_weapon == 0) {
        return 0;
    }
    return 1;
}

s32 bf12_not_shot(Actor *self) {
    if (my->fades & 1) {
        return 1;
    }
    if ((g_game_flags & 2) && !(g_pad_pressed & g_state.buttons[0]) && ((g_weapon & 0xff00) == 0x200) && (same_room(self, g_actors) != 0xffff)) {
        self->flags |= 0x1000;
        my->fades |= 1;
        return 0;
    }
    return 1;
}

void bf12_talk_flags_clear(Actor *self) {
    g_talks->flags = 0;
    my->talk_turn |= 1;
}

void bf12_talk_flip(Actor *self) {
    my->talk_turn = (u8)(my->talk_turn ^ 1);
}

s32 bf12_talk_not_flipped(Actor *self) {
    if (my->talk_turn & 1) {
        return 0;
    }
    return 1;
}

s32 bf12_given_crystal(Actor *self) {
    if (my->scene_begun) {
        return 1;
    }
    if (g_player.flags & 0x1000) {
        return 1;
    }
    if (actor_info(self)->item.id == 0xe02) {
        my->scene_begun = 1;
        g_eliza_state |= 1;
        g_eliza_told_04 |= 1;
        g_task = bf12_turn_to_speaker;
        D32_800c6ab0 = 0;
        g_work_actor = (s32)self;
        text_start((u8 *)0x801bcb72, 65535, 0x15, 2, 0, 1, 90);
        return 0;
    }
    return 1;
}

void bf12_freed_eliza(Actor *self) {
    g_eliza_told_04 |= 1;
    g_researcher_freed |= 8;
    self->flags = (s32)(self->flags | 0x1000);
    my->fades |= 1;
}

s32 bf12_bag_has_crystal(void) {
    if (bag_has_kind(3584)) {
        return 1;
    }
    return 0;
}

void bf12_freed_a(Actor *self) {
    g_researcher_freed |= 0x10;
    self->flags = (s32)(self->flags | 0x1000);
    my->fades |= 1;
}

void bf12_freed_b(Actor *self) {
    g_researcher_freed |= 0x20;
    self->flags = (s32)(self->flags | 0x1000);
    my->fades |= 1;
}

void bf12_freed(Actor *self) {
    self->flags = (s32)(self->flags | 0x1000);
    my->fades |= 1;
}

void bf12_mark_talked(Actor *self) {
    my->talked |= 2;
}

s32 bf12_researcher_note_freed(void) {
    g_researcher_freed |= 1;
    return 0;
}

s32 bf12_may_talk(Actor *self) {
    u8 unused;
    if (g_researcher_freed & 1) {
        return 1;
    }
    if ((my->talked) == 0) {
        return 1;
    }
    if ((my->talked) & 2) {
        return 1;
    }
    return 0;
}

/* The scene: the player turns to her, walks up, hears the text; a flash; then darkness, the pages, and light again. Each of
 * these functions is one step and names the next one as g_task. */
void bf12_turn_to_speaker(void) {
    u16 look, way;
    Actor *player = g_actors;
    Actor *who;
    look = g_shake_angle >> 4;
    way = direction_to(player, g_work.who);
    scene_setup();
    who = g_work.who;
    (*(void (**)(Actor *))who)(who);
    if ((way & 0xfe) != (look & 0xfe)) {
        if (((way - look) & 0xff) > 0x80) {
            player->turn.y -= 0x10;
        } else {
            player->turn.y += 0x10;
        }
    } else {
        g_task = bf12_walk_to_speaker;
    }
    if (room_inside(g_actors) != 1) {
        player->x = who->x;
        player->z = who->z - 0x60000;
        player->turn.y = 0x80;
    }
    floor_draw_with_text();
}

s32 bf12_begin_talk(Actor *self) {
    if (my->last_leg) {
        return 1;
    }
    if (my->walks) {
        return 1;
    }
    my->walks = 1;
    my->leg = 0;
    my->last_leg = 1;
    my->talked = 1;
    return 1;
}

void bf12_walk_to_speaker(void) {
    if (D8_800c6ab0 == 0) {
        text_update();
        if (text_get_tile() == 0) {
            D8_800c6ab0++;
            actor_set_speed(0x2000, 0, (s16)((direction_to((Actor *)g_work_actor, g_actors) & 0xffff) * 0x10), g_actors);
        }
    } else {
        if (actor_distance((Actor *)g_work_actor, g_actors) < 0x14000) {
            scene_setup();
            g_player.x += g_player.dx;
            g_player.z += g_player.dz;
            actor_animate((Actor *)g_work_actor, (s32)eliza_2_anim_1);
            floor_draw_with_text();
            return;
        }
        g_task = bf12_after_text;
    }
}

void bf12_after_text(void) {
    text_update();
    if (text_get_tile() == 0) {
        g_scene_fade = 0;
        g_chosen_id = 0x28;
        fade_set_color(0, 0, 0);
        fade_set_layers(0x8047, 0);
        g_task = bf12_eliza_end_flash_in;
    }
}

void bf12_eliza_end_flash_in(void) {
    Actor *other;
    SmallEffect *effect;
    u32 who;
    s32 room;
    s32 quarter;
    void (*update)(SmallEffect *);

    if (g_chosen_id) {
        g_chosen_id--;
        if (g_chosen_id == 0) {
            sound_play(0xaa20, 0, 0);
        }
    } else {
        g_scene_fade += 0x10;
        if ((u16)g_scene_fade < 225) {
            quarter = g_scene_fade / 4;
            fade_set_color((s16)(quarter * 3), (s16)(quarter * 3), (s16)g_scene_fade);
            return;
        }
        g_task = bf12_eliza_end_flash_out;
        room = room_inside(g_actors) & 0xffff;
        other = &g_actors[1];
        do {
            if ((other->model != 0) && !(other->flags & 0x1000) && (actor_kind(other) < 0x32) && (room == room_inside(other))) {
                actor_remove(other);
            }
        } while (++other < &g_actors[15]);
        who = g_work_actor;
        actor_set_speed(0x1a000, 0, (s16)((direction_to((Actor *)who, g_actors) & 0xffff) * 0x10), (Actor *)who);
        g_eliza_end_x = (s16)((s32)(((Actor *)who)->x + ((Actor *)who)->dx) >> 0xc);
        g_eliza_end_z = (s16)((s32)(((Actor *)who)->z + ((Actor *)who)->dz) >> 0xc);
        DrawSync(0);
        g_eliza_state |= 0x40;
        scene_setup();
        (*(void (**)())((u8 *)who + 0))(who);
        effect = g_small_effects;
        do {
            if ((update = effect->update)) {
                update(effect);
            }
        } while (++effect < &g_small_effects[30]);
        floor_draw_with_text();
    }
}

void bf12_eliza_end_flash_out(void) {
    SmallEffect *effect;
    s32 quarter;
    Actor *who;
    void (*update)(SmallEffect *);

    if (g_work_pause == 0) {
        g_scene_fade -= 0x10;
        if (g_scene_fade) {
            quarter = g_scene_fade / 4;
            fade_set_color((s16)(quarter * 3), (s16)(quarter * 3), (s16)g_scene_fade);
        } else {
            g_work_pause = 0x3c;
        }
    } else {
        g_work_pause--;
        if (g_work_pause) {
            g_task = bf12_eliza_end_talk;
            fade_clear_layers(0x8047);
            sound_play(0xaa0e, 0, 0);
        }
    }
    who = (Actor *)g_work_actor;
    scene_setup();
    ((void (*)(Actor *))who->update)(who);
    effect = g_small_effects;
    do {
        if ((update = effect->update)) {
            update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

void bf12_eliza_end_talk(void) {
    Actor *who = g_work.who;
    SmallEffect *effect;
    u16 way;
    if (g_work.count == 0) {
        text_start((u8 *)0x801bcc2c, 65535, 0x13, 2, 0, 1, 250);
        g_work.count++;
    }
    if (text_get_tile() == 0) {
        ((u8 *)who)[0x60] |= 1;
        ((u8 *)who)[0x61] |= 0x3c;
        g_work.count = 0x1e;
        way = direction_to(g_work.who, g_actors);
        way = (way + 0x40) & 0xff;
        actor_set_speed(0x1000, 0, (s16)(way << 4), g_work.who);
        g_task = bf12_eliza_end_wait;
    }
    scene_setup();
    (*(void (**)(Actor *))who)(who);
    effect = g_small_effects;
    do {
        if (effect->update) {
            effect->update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

void bf12_eliza_end_wait(void) {
    Actor *who = g_work.who;
    SmallEffect *effect;
    scene_setup();
    (*(void (**)(Actor *))who)(who);
    effect = g_small_effects;
    do {
        if (effect->update) {
            effect->update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
    if (((u8 *)who)[0x60] & 0x80) {
        if (g_work.count) {
            g_work.count--;
        } else {
            text_start((u8 *)0x801bcc7e, 65535, 0x17, 2, 0, 1, 90);
            g_player.dx = ~g_player.dx;
            g_player.dz = ~g_player.dz;
            g_player.dy = 0;
            g_work.step = 0;
            g_task = bf12_eliza_end_together;
        }
    }
}

void bf12_eliza_end_together(void) {
    Actor *player;
    SmallEffect *effect;
    scene_setup();
    if (text_get_tile() == 0) {
        if (actor_distance(g_work.who, g_actors) > 0x50000) {
            g_player.x += g_player.dx;
            g_player.z += g_player.dz;
            actor_animate(g_work.who, (s32)eliza_2_anim_1);
        } else if (actor_distance(g_work.who, g_actors) > 0x28000) {
            player = g_actors;
            g_shake_x -= 3;
            g_player.y += g_player.dy;
            if (g_player.dy < 0x1000) {
                player->dy += 0x333;
            }
            player->x += player->dx;
            player->z += player->dz;
            actor_animate(g_work.who, (s32)eliza_2_anim_1);
        } else {
            fade_set_color(0, 0, 0);
            fade_set_layers(0x8046, 0);
            g_work.fade = 0;
            g_work.wait = 0x28;
            g_task = bf12_eliza_end_darken;
        }
    }
    effect = g_small_effects;
    do {
        if (effect->update) {
            effect->update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

void bf12_eliza_end_darken(void) {
    SmallEffect *effect;
    u16 n;
    Actor *player;
    g_work.fade -= 2;
    if (g_work.fade > -0x100) {
        fade_set_color((s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade);
        if (g_work.fade == -0xc0) {
            sound_play(0xaa10, 0, 0);
        }
    } else {
        g_work.wait--;
        if (g_work.wait == 0) {
            player = g_actors;
            g_work.count = 0;
            g_work.wait = 0x28;
            g_task = bf12_eliza_end_texts;
            g_player.dx = ~g_player.dx;
            g_player.dz = ~g_player.dz;
            for (n = 0; n < 0x14; n++) {
                player->x += player->dx;
                player->z += player->dz;
            }
            player->turn.x = 0;
            player->y = -0x33000;
        }
    }
    scene_setup();
    effect = g_small_effects;
    do {
        if (effect->update) {
            effect->update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

void bf12_eliza_end_texts(void) {
    u8 step = *(u8 *)&g_scene_fade;
    text_update();
    if ((text_waiting() == 0) || (step == 0)) {
        if (step == 22) {
            if (g_work_pause-- == 0) {
                *(s16 *)&g_scene_fade = -0x100;
                fade_set_color((s16)g_scene_fade, (s16)g_scene_fade, (s16)g_scene_fade);
                g_task = bf12_eliza_end_lighten;
                g_eliza_end_x = ((Actor *)g_work_actor)->x >> 12;
                g_eliza_end_z = ((Actor *)g_work_actor)->z >> 12;
            }
        } else {
            if (bf12_1_pages[step].clear_x != 0xffff) {
                text_clear(bf12_1_pages[step].clear_x, bf12_1_pages[step].clear_y, bf12_1_pages[step].clear_w, bf12_1_pages[step].clear_h);
            }
            text_start((u8 *)0x801b6800 + bf12_1_pages[step].text, bf12_1_pages[step].x, bf12_1_pages[step].y, bf12_1_pages[step].mode, 0, 0, bf12_1_pages[step].speed);
            (*(u8 *)&g_scene_fade)++;
        }
    }
}

void bf12_eliza_end_lighten(void) {
    SmallEffect *effect;
    if (g_work.fade == -0x100) {
        DrawSync(0);
    }
    if (g_work.fade < 0) {
        g_work.fade += 2;
        fade_set_color((s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade);
    } else {
        fade_clear_layers(0x8047);
        g_eliza_state |= 0x80;
        sound_play(0xaa12, 0, 0);
        g_task = 0;
    }
    scene_setup();
    effect = g_small_effects;
    do {
        if (effect->update) {
            effect->update(effect);
        }
    } while (++effect < &g_small_effects[30]);
    floor_draw_with_text();
}

/* Everything but crystals. */
s32 bf12_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info_own;
    ActorInfo *info;
    u16 n;
    info_own = actor_info(self);
    if ((info_own->item.id & 0xff00) == 0xe00) {
        return 1;
    } else {
        made = actor_add(gift_fly_after, 0xf, 0);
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
            made->done[0] = 0xf;
        }
    }
    return 1;
}

void bf12_eliza_animate(Actor *self) {
    if (g_picture_kept == 0) {
        if (g_eliza_state & 0x40) {
            actor_animate(self, (s32)bf12_eliza_animate_anim_1);
            return;
        }
        actor_animate(self, (s32)eliza_2_anim_1);
    }
}

void bf12_alice_vanish(Actor *self) {
    self->flags |= 0x1000;
    my->fades = 1;
    if (!(g_game_flags & 0x400000)) {
        sound_play(0xaaa9, 0, (s32)self);
        alice_2_light_add(self);
        my->leg = 0;
        actor_set_state(self, 2);
        return;
    }
    actor_set_state(self, 1);
}

