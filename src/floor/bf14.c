#include "creature.h"
#include "model.h"
#include "story.h"

/* Only in BF14: how the floor begins, a press as wide as a room (the same as in bf17.c), two working angels, and the two
 * meetings with the Little one, who shows itself in a light. */

CREATURE(Thing, u8 hits; u8 hit_often; u16 pad5a; s32 pad5c[2]; s32 path;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 is_set; u8 press_step; u8 press_wait; u8 swing; };
    struct { u8 padh00[0x32]; u16 side; };
    struct { u8 padw00[0x24]; s32 height; s32 width; s32 what; u8 padw30[0x28]; s32 w58; u8 padw5c[0x4]; s32 w60; };
} Own;
#define own ((Own *)self)

extern __declspec(data) s32 bf14_falls[];
extern __declspec(data) s32 bf14_kept_x;
extern __declspec(data) s32 bf14_kept_z;
extern s32 g_bf14_back;
extern s32 g_bf14_player_front;
extern s32 g_bf14_front;
extern s32 g_bf14_player_back;
extern s32 g_bf14_left;
extern s32 g_bf14_player_right;
extern s32 g_bf14_right;
extern s32 g_bf14_player_left;
extern void enemy_flatten(Actor *self);
void bf14_wide_press_update();
void bf14_wide_press_begin(SmallEffect *self);
extern s32 g_bf14_far_z;
extern s32 g_bf14_far_x;
extern void square_draw_scaled(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors, s32 x, s32 y, s32 z);
void bf14_square_draw_near(Actor *self);
extern void worker_gift_update_twin();
extern void worker_gift_update(Actor *self);
extern void item_hand_over(Actor *self, Actor *other);
extern void worker_gift_update(Actor *self);
extern void item_collect(Actor *self, s16 squares);
extern void floor_draw_with_text(void);
extern u16 way_up_or_down(Actor *from, Actor *to, s32 distance);
extern __declspec(data) u8 bf14_things[];
extern __declspec(data) s32 bf14_scales[];
extern __declspec(data) u16 bf14_texts[];
extern __declspec(data) u16 bf14_lines[];
/* What a scene keeps while it runs. */
extern __declspec(data) struct { u8 wait, line, text, pause; s8 pad4, look; u16 mode; u8 pad8[4]; Actor *who; } g_work;
extern __declspec(data) u8 D8_800c6ab0;
extern Actor *g_bf14_scene_player;
extern s32 g_bf14_scene_other;
extern u16 g_bf14_n;
extern Actor *g_bf14_player;
extern u16 g_bf14_m;
extern Actor *g_bf14_enemy;
extern u16 g_bf14_room;
extern s32 g_bf14_other;
extern Actor *g_bf14_mover;
extern __declspec(data) u8 g_eliza_state;
extern __declspec(data) u8 g_worker_4_has_given_back;
extern __declspec(data) u8 g_worker_4_offer;
extern __declspec(data) u8 g_worker_5_offer;
extern __declspec(data) u8 g_worker_5_has_given_back;
extern __declspec(data) u16 g_little_talks;
extern __declspec(data) u8 g_little_talk;
extern __declspec(data) u8 g_choice;
extern __declspec(data) u8 g_chosen_id;
extern __declspec(data) s8 g_list_place;
extern __declspec(data) s8 g_list_look;
extern __declspec(data) s32 g_work_actor;
extern s32 DrawSync(s32 mode);
extern void layers_set_window(u16 layers, s32 a1, s32 a2, s32 a3, s16 a4);
extern void layers_nothing_c();
extern void layers_darken_on(u16 layers);
extern void layers_darken_shown(u16 layers, s32 a1);
extern void text_colors_load(s32 a0, s32 a1);
extern void tower_pictures_write(s32 a0, s32 a1);
extern __declspec(data) s16 g_shake_x;
extern __declspec(data) s16 g_shake_y;
extern __declspec(data) void (*g_task)(void);
extern void item_make(void *item, u16 id);
extern void layers_hide(u16 layers);
extern void layers_show(u16 layers);
extern void picture_show(void *picture, u32 at, u32 size);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
extern void text_update(void);
void bf14_start(void);
void bf14_worker_4_offer_forget(void);
void bf14_worker_4_gift_forget(void);
s32 bf14_worker_give_back(Actor *self);
void bf14_worker_take_item(Actor *self);
void bf14_worker_5_offer_forget(void);
void bf14_worker_hits_forget(Actor *self);
s32 bf14_worker_hit_often(Actor *self);
void bf14_worker_5_take_item(Actor *self);
void bf14_collect_within_32(Actor *self);
void bf14_worker_5_give_back(Actor *self);
void bf14_remove(Actor *self);
s32 bf14_meet_little(s32 self);
void bf14_talk_begin(void);
void bf14_talk_texts(void);
void bf14_view_setup(void);
void bf14_talk_end(void);
s32 bf14_meet_again(Actor *self);
void bf14_again_talk(void);
u16 bf14_next_text(s32 self);
void bf14_walk_into_light(void);
void bf14_leave_light(void);

void bf14_start(void) {
    room_take(2, 1);
    room_take(5, 1);
    rooms_add_things(bf14_things, 5);
}

void bf14_square_draw_near(Actor *self) {
    s32 what;
    g_bf14_far_x = (u32)(self->x & -0x800000) - (g_player.x & -0x800000);
    g_bf14_far_z = (u32)(self->z & -0x800000) - (g_player.z & -0x800000);
    if (((g_bf14_far_x >= -0x80000) && (g_bf14_far_x < 0x80001) && (g_bf14_far_z >= -0x80000) && (g_bf14_far_z < 0x80001)) || (actor_is_near_camera(self) != 0)) {
        what = *(s32 *)&self->pushed_way;
        square_draw_scaled((void *)&g_floor->models_b[what & 0xff], &self->turn, (Vec3 *)&self->x, what & 0xc000, 0, self->dz, (s32)self->flags, *(s32 *)&self->look);
    }
}

void bf14_wide_press_begin(SmallEffect *self) {
    self->shape = g_floor->shapes[self->flags & 0xff];
    self->update = (void *)bf14_wide_press_update;
    self->pushed[0][2] = 7;
    bf14_wide_press_update(self);
}

void bf14_wide_press_update(Actor *self) {
    Actor *other;
    bf14_kept_x = self->x;
    bf14_kept_z = self->z;
    self->x += 0x40000;
    g_bf14_back = self->z + 0x20000;
    g_bf14_front = self->z - 0x20000;
    g_bf14_left = self->x - 0x80000;
    g_bf14_right = self->x + 0x80000;
    g_bf14_player_back = g_player.z + 0x20000;
    g_bf14_player_front = g_player.z - 0x20000;
    g_bf14_player_left = g_player.x;
    g_bf14_player_right = g_player.x;
    if (own->is_set == 0) {
        own->width = own->height = 0x1000;
        own->is_set = 1;
    }
    if ((own->press_step == 0) && (g_bf14_player_left < g_bf14_right) && (g_bf14_player_right > g_bf14_left) && (g_bf14_player_back > g_bf14_front) && (g_bf14_player_front < g_bf14_back)) {
        own->press_step = 1;
    }
    if (own->press_step == 1) {
        if (own->press_wait >= 7) {
            sound_play(0xaa43, 0, (s32)self);
            own->press_wait = 0;
        } else {
            own->press_wait++;
        }
        if (own->height >= 0x333) {
            own->height -= 0x7a;
            self->y -= 0x1000;
        } else {
            own->press_step = 2;
            own->press_wait = 0;
            self->dx = 0;
        }
    }
    if (own->press_step == 2) {
        if (own->press_wait >= 60) {
            if (!((g_bf14_player_back > g_bf14_front) && (g_bf14_player_front < g_bf14_back))) {
                self->dx = (s32)g_floor->shapes[own->what & 0xff];
                own->press_step = 3;
                own->press_wait = 0;
                sound_play(0xaaad, 0, (s32)self);
            }
        } else {
            own->press_wait++;
        }
    }
    if (own->press_step == 3) {
        if (own->height <= 0x1800) {
            own->height += 0x199;
            self->y += 0x4000;
            if (own->height >= 0xccc) {
                other = &g_actors[1];
                do {
                    g_bf14_player_back = other->z + 0x10000;
                    g_bf14_player_front = other->z - 0x10000;
                    g_bf14_player_left = other->x;
                    g_bf14_player_right = other->x;
                    if ((g_bf14_player_left < g_bf14_right) && (g_bf14_player_right > g_bf14_left) && (g_bf14_player_back > g_bf14_front) && (g_bf14_player_front < g_bf14_back)) {
                        if (!(other->flags & 0x1000)) {
                            other->flags |= 0x1000;
                            ((Own *)other)->w58 = ((Own *)other)->w60 = 0x1000;
                            other->update = (void *)enemy_flatten;
                        }
                    }
                } while (++other < &g_actors[15]);
            }
        } else {
            own->press_step = 4;
            sound_play(0xaa91, 0, (s32)self);
        }
    }
    if (own->press_step == 4) {
        if (own->height >= 0x17ae) {
            own->height -= 0x66;
            self->y -= 0xe66;
        } else {
            own->press_step = 5;
        }
    }
    if (own->press_step == 5) {
        if (own->height < 0x199a) {
            own->height += 0x66;
            self->y += 0xe66;
        } else {
            own->press_step = 6;
        }
    }
    if (own->what & 0x100) {
        if (own->press_step == 6) {
            own->press_step = 7;
        }
        sound_play(0xaa41, 0, 0);
        own->swing = 3;
    }
    if (own->swing) {
        if (own->swing & 1) {
            self->z -= bf14_falls[own->swing] << 0xc;
            self->turn.x -= (s16)(bf14_falls[own->swing] << 4);
        } else {
            self->z += bf14_falls[own->swing] << 0x10;
            self->turn.x += (s16)(bf14_falls[own->swing] << 4);
        }
        own->swing--;
    }
    switch (own->side) {
    case 0:
        self->dz = 0xf85;
        self->x -= 0x42000;
        break;
    case 1:
        self->dz = 0xb85;
        self->x -= 0x32000;
        break;
    case 2:
        self->dz = 0xf85;
        self->x -= 0x3a000;
        break;
    case 3:
        self->dz = 0xf85;
        self->x -= 0x3a000;
        break;
    }
    bf14_square_draw_near(self);
    switch (own->side) {
    case 0:
        self->dz = 0xf85;
        self->x += 0x7c000;
        break;
    case 1:
        self->dz = 0xf85;
        self->x += 0x6c000;
        break;
    case 2:
        self->dz = 0xf85;
        self->x += 0x7c000;
        break;
    case 3:
        self->dz = 0xb85;
        self->x += 0x6c000;
        break;
    }
    bf14_square_draw_near(self);
    self->x = bf14_kept_x;
    self->z = bf14_kept_z;
    self->turn.x = 0;
}

void bf14_worker_4_offer_forget(void) {
    g_worker_4_offer = 0;
}

void bf14_worker_4_gift_forget(void) {
    g_worker_4_has_given_back = 0;
}

/* ItemChk */
s32 bf14_worker_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_worker_4_has_given_back) {
        return 1;
    }
    info = actor_info(self);
    g_worker_4_has_given_back = 1;
    made = actor_add(worker_gift_update, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        actor_info(made);
        item_hand_over(self, made);
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
    return 0;
}

void bf14_worker_take_item(Actor *self) {
    g_worker_4_has_given_back = 0;
    if (text_get_tile() == 0) {
        g_worker_4_offer = 0;
    }
    if (self->flags & 0x400) {
        bf14_worker_give_back(self);
        g_worker_4_offer = 1;
    }
}

void bf14_worker_5_offer_forget(void) {
    g_worker_5_offer = 0;
}

void bf14_worker_hits_forget(Actor *self) {
    my->hit_often = 0;
    my->hits = 0;
}

/* 0 = has been hit in more than five frames on end. */
s32 bf14_worker_hit_often(Actor *self) {
    u32 hits;
    if (self->flags & 0x2000) {
        hits = my->hits;
        if (hits >= 5) {
            my->hit_often = 1;
        } else {
            my->hits = hits + 1;
        }
    } else {
        my->hits = 0;
    }
    if (my->hit_often) {
        return 0;
    }
    return 1;
}

void bf14_worker_5_take_item(Actor *self) {
    g_worker_5_has_given_back = 0;
    if (text_get_tile() == 0) {
        g_worker_5_offer = 0;
    }
    if (self->flags & 0x400) {
        bf14_worker_5_give_back(self);
        g_worker_5_offer = 1;
    }
}

void bf14_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

void bf14_worker_5_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    info = actor_info(self);
    made = actor_add(worker_gift_update_twin, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        actor_info(made);
        item_hand_over(self, made);
        made->x = self->x;
        made->y = -0x1e000;
        made->z = self->z;
        made->flags |= 0x220;
    }
}

void bf14_remove(Actor *self) {
    actor_remove(self);
}

/* The first meeting: the enemies of the room go, and it speaks. */
s32 bf14_meet_little(s32 self) {
    Actor *other;
    u16 room;
    if (g_little_talks) {
        return 1;
    }
    if (g_player.flags & 0x1000) {
        return 1;
    }
    if (g_task == 0) {
        g_little_talks = 0x8001;
        g_task = bf14_talk_begin;
        g_work.wait = 0xf;
        g_work.line = 0x1e;
        g_work.who = (Actor *)self;
        room = room_inside(g_actors);
        other = &g_actors[1];
        do {
            if ((other->model != 0) && !(other->flags & 0x1000) && (actor_kind(other) < 0x32) && (room == room_inside(other))) {
                actor_remove(other);
            }
        } while (++other < &g_actors[15]);
        if (g_game_flags & GUN_FIRED) {
            g_work.text = 0;
        } else {
            g_work.text = 3;
        }
        text_start((void *)(bf14_texts[g_work.text] + 0x801b6800), 65535, 0x13, 0x12, 0, 0, 90);
    }
    return 1;
}

/* Its picture comes out of the dark; bf14_talk_texts and bf14_talk_end go on. */
void bf14_talk_begin(void) {
    text_update();
    if (g_work.wait) {
        if (g_player.flags & 0x1000) {
            g_task = 0;
            return;
        }
        g_work.wait--;
        if (g_work.wait == 0) {
            sound_play(0xaa20, 0, 0);
            g_bf14_n = 0;
            while (g_bf14_n < 0x10) {
                ((u16 *)0x801a2a00)[g_bf14_n] |= 0x8000;
                g_bf14_n++;
            }
            text_colors_load(0x801a2a00, 0x10);
            tower_pictures_write(0x801a1800, 0x1200);
            picture_show((void *)0x801a2a20, 0x160009, 1376268);
            layers_show(4);
            layers_nothing_c(0, 0, 0);
            layers_darken_shown(4, 0x1f);
            layers_darken_on(4);
            layers_set_window(4, 0x1000, 0x1000, 0xb0, 0x70);
            g_work.line = 0x20;
        }
        g_bf14_scene_player = g_actors;
        if (room_inside(g_bf14_scene_player) != 5) {
            g_bf14_scene_other = (s32)g_work.who;
            g_bf14_scene_player->x = ((Actor *)g_bf14_scene_other)->x;
            g_bf14_scene_player->z = ((Actor *)g_bf14_scene_other)->z;
            bf14_view_setup();
            floor_draw_with_text();
        }
    } else {
        g_work.line--;
        layers_darken_shown(4, (s32)g_work.line);
        layers_darken_on(4);
        if (g_work.line == 0xc) {
            g_work.wait = 0xf;
            g_work.line = 1;
            g_work.mode = 0x12;
            g_task = bf14_talk_texts;
        }
    }
}

void bf14_talk_texts(void) {
    if (g_work.wait) {
        g_work.wait--;
        return;
    }
    text_update();
    if (g_work.pause) {
        g_work.pause--;
        return;
    }
    if (g_work.line == 3) {
        g_work.wait = 0x1e;
        g_work.text = 0xc;
        g_task = bf14_talk_end;
        return;
    }
    g_work.pause = 0x1e;
    if (g_work.line == 1) {
        g_work.mode = 0x13;
    } else if (g_work.line == 2) {
        g_work.mode = 0x23;
        g_work.pause = 0x50;
    }
    text_start((void *)(bf14_texts[g_work.text] + 0x801b6800), 65535, g_work.line * 2 + 0x13, g_work.mode, 0, 0, 0x50);
    g_work.text++;
    g_work.line++;
}

void bf14_view_setup(void) {
    camera_look_at(g_player.x, g_player.y, g_player.z);
    camera_turn(g_shake_x, g_shake_angle, g_shake_y);
    view_move(0, (void *)&g_shake_x, (void *)&g_player.x);
    scene_begin();
    DrawSync(0);
}

void bf14_talk_end(void) {
    g_chosen_id++;
    if (g_chosen_id == 0x20) {
        layers_darken_off(4);
        layers_hide(4);
        g_little_talk |= 2;
        g_task = 0;
        return;
    }
    layers_darken_shown(4, (s32)g_chosen_id);
    layers_darken_on(4);
}

/* The later meeting: the player looks up to it, and is drawn into the light. */
s32 bf14_meet_again(Actor *self) {
    s32 distance;
    if (g_little_talks) {
        return 1;
    } else if (bf14_next_text(0) == 0xffff) {
        return 1;
    } else if (g_player.flags & 0x1000) {
        return 1;
    } else if (g_task == 0) {
        g_little_talks = 0x8001;
        g_task = bf14_again_talk;
        D8_800c6ab0 = 0x14;
        g_work_actor = (s32)self;
        self->x += 0x140000;
        self->y = -0x70000;
        self->z += 0x100000;
        g_list_place = direction_to(g_actors, self);
        distance = (actor_distance(g_actors, self) >> 0xc) & 0xffff;
        g_list_look = way_up_or_down(self, g_actors, distance);
        g_list_look = 0x40 - (s8) g_list_look;
        my->path = (((distance - 0x40) << 0xc) / 3);
        actor_set_speed(my->path, (s32)(s16)((s8) g_list_look * 0x10), (s16)(g_list_place * 0x10), g_actors);
        text_start((void *)(bf14_next_text(0) + 0x801b6800), 65535, 0x13, 0x12, 0, 0, 0x190);
    }
    return 1;
}

void bf14_again_talk(void) {
    text_update();
    g_bf14_player = g_actors;
    if (g_work.wait) {
        if (g_player.flags & 0x1000) {
            g_task = 0;
            return;
        }
        g_work.wait--;
        if (g_work.wait == 0) {
            g_bf14_player->turn.y = g_work.pad4 << 4;
            g_bf14_player->turn.x = g_work.look << 4;
            g_work.line = 4;
            g_work.text = 0xa;
        }
        if (room_inside(g_bf14_player) != 5) {
            g_bf14_other = (s32)g_work.who;
            g_bf14_player->x = ((Actor *)g_bf14_other)->x - 0x140000;
            g_bf14_player->z = ((Actor *)g_bf14_other)->z - 0x180000;
            bf14_view_setup();
            floor_draw_with_text();
        }
    } else {
        bf14_view_setup();
        if (g_work.line) {
            g_work.line--;
            if (g_work.line) {
                g_bf14_player->x += g_bf14_player->dx;
                g_bf14_player->y += g_bf14_player->dy;
                g_bf14_player->z += g_bf14_player->dz;
            }
            switch (g_work.line) {                   /* irregular */
            case 3:
                g_bf14_room = room_inside(g_actors);
                g_bf14_enemy = &g_actors[1];
                do {
                    if ((g_bf14_enemy->model != 0) && !(g_bf14_enemy->flags & 0x1000) && (actor_kind(g_bf14_enemy) < 0x32)) {
                        if (g_bf14_room == room_inside(g_bf14_enemy)) {
                            actor_remove(g_bf14_enemy);
                        }
                    }
                } while (++g_bf14_enemy < &g_actors[15]);
                layers_show(4);
                g_bf14_m = 0;
                while (g_bf14_m < 0x10) {
                    ((u16 *)0x801a2a00)[g_bf14_m] |= 0x8000;
                    g_bf14_m++;
                }
                text_colors_load(0x801a2a00, 0x10);
                tower_pictures_write(0x801a1800, 0x1200);
                picture_show((void *)0x801a2a20, 0x160009, 1376268);
                layers_nothing_c(0, 0, 0);
                layers_darken_shown(4, 0xc);
                layers_darken_on(4);
                break;
            case 2:
                sound_play(0x12a, 0, 0);
                break;
            case 1:
                text_start((u8 *)0x801b6800 + (s32)bf14_next_text(1), 65535, 0x15, 0x13, 0, 0, 0x190);
                break;
            }
            if (g_work.line) {
                layers_set_window(4, bf14_scales[g_work.line - 1], bf14_scales[g_work.line - 1], 0xb0, 0x70);
            }
        } else if (g_work.text) {
            g_work.text--;
            if (g_work.text == 0) {
                g_bf14_player->dx = -g_bf14_player->dx;
                g_bf14_player->dy = -g_bf14_player->dy;
                g_bf14_player->dz = -g_bf14_player->dz;
                g_work.line = 0;
                g_work.wait = 0;
                g_task = bf14_walk_into_light;
            }
        }
        floor_draw_with_text();
    }
}

/* line: 0 to 2. Which three lines depends on whether the gun was fired in this try, and on Eliza; 0xffff = none left. */
u16 bf14_next_text(s32 line) {
    s32 met;
    u16 which;
    if (((met = g_little_talk & 1) == 0) && (g_game_flags & GUN_FIRED)) {
        which = 0;
    } else if ((met == 0) && !(g_game_flags & GUN_FIRED)) {
        which = 3;
    } else if ((g_eliza_state & 0x80) && !(g_game_flags & GUN_FIRED)) {
        which = 6;
    } else {
        which = 0xffff & 0xffff;
    }
    if (which == 0xffff) {
        return 65535;
    }
    if (line == 2) {
        if (which < 4) {
            g_little_talk |= 1;
        } else {
            g_little_talk |= 4;
        }
    }
    return bf14_lines[which + line];
}

/* Towards it in three steps, while the picture gets larger. */
void bf14_walk_into_light(void) {
    s32 scale;
    bf14_view_setup();
    if (D8_800c6ab0 == 0) {
        g_bf14_mover = g_actors;
        g_bf14_mover->x += g_bf14_mover->dx;
        g_bf14_mover->y += g_bf14_mover->dy;
        g_bf14_mover->z += g_bf14_mover->dz;
        D8_800c6ab0 = 8;
        g_choice++;
        scale = bf14_scales[g_choice];
        layers_set_window(4, scale, scale, 0xb0, 0x70);
    } else {
        D8_800c6ab0--;
        if ((D8_800c6ab0 == 0) && (g_choice == 3)) {
            text_start((u8 *)0x801b6800 + bf14_next_text(2), 65535, 0x17, 0x23, 0, 0, 90);
            g_chosen_id = 0xc;
            D8_800c6ab0 = 1;
            g_choice = 0;
            g_task = bf14_leave_light;
        }
    }
    floor_draw_with_text();
}

void bf14_leave_light(void) {
    Actor *player;
    bf14_view_setup();
    if ((g_work.line == 0) && (text_get_tile() == 0)) {
        g_work.wait--;
        if (g_work.wait == 0) {
            sound_play(0xaa20, 0, 0);
            g_work.line++;
        }
    }
    if (g_work.line == 1) {
        g_work.text++;
        if (g_work.text == 0x20) {
            layers_darken_off(4);
            layers_hide(4);
            g_work.line++;
        } else {
            layers_darken_shown(4, g_work.text);
            layers_darken_on(4);
        }
    }
    if (g_work.line == 2) {
        player = g_actors;
        g_work.look--;
        if (g_work.look < 0) {
            if (g_work.look < -2) {
                g_task = 0;
            }
        } else {
            player->turn.x = g_work.look << 4;
        }
    }
    floor_draw_with_text();
}

