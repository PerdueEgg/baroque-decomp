#include "creature.h"
#include "palette.h"
#include "story.h"

/* Only in BF15, the floor with the core and the many Little ones: the press before it, the core itself, what the voice says,
 * and how the Little ones hover around it. */

CREATURE(Thing, u8 pause; u8 smoke_count; u8 count; u8 pad5b; union { struct { u16 pad5c; u8 stretched; s8 sways_s8; }; struct { u16 pad5c_2; u8 pad5e; u8 sways; }; }; union { struct { u8 swell_step; u8 sway_wait; s16 shake; }; struct { u16 pad60; u8 which; u8 pad63; }; }; union { struct { s16 size; s16 growth; }; struct { u16 pad64; u8 n; u8 pad67; }; };)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 near_frames; u8 near_step; u8 hit_frames; u8 hit_said; u8 padb20[0x4]; u8 done; };
    struct { u8 padc00[0x5d]; s8 c5d; };
    struct { u8 padh00[0x32]; u16 open; };
    struct { u8 padw00[0x2c]; s32 what; };
} Own;
#define own ((Own *)self)

extern __declspec(data) u16 bf15_piece_values[];
extern __declspec(data) u8 g_worker_4_core_broken;
extern __declspec(data) u8 g_worker_4_core_broken_before;
extern __declspec(data) u8 g_little_crystal_taken;
extern __declspec(data) u16 g_wanted_item;
extern void item_make(void *item, u16 id);
extern void square_draw_near(Actor *self);
extern __declspec(data) u8 g_angelicus_end_step;
extern __declspec(data) u8 g_worker_4_core_stage;
extern __declspec(data) u8 g_worker_4_no_shooting;
extern __declspec(data) u8 g_worker_4_way_opened;
extern __declspec(data) u8 g_little_core_near;
extern __declspec(data) u8 g_little_speech;
extern s32 abs(s32 value);
extern void bf15_feathers_add(Actor *self);
void bf15_core_press(Actor *self);
void bf15_core_update();
void bf15_core_begin(SmallEffect *self);
extern __declspec(data) u8 bf15_things_1[];
extern __declspec(data) u8 bf15_things_2[];
extern __declspec(data) u8 bf15_colors_first[];
extern __declspec(data) u8 bf15_colors_to[];
extern __declspec(data) u16 bf15_pictures[];
extern __declspec(data) u8 bf15_colors[];
extern __declspec(data) u8 bf15_model[];
extern __declspec(data) Model bf15_body;
extern __declspec(data) s32 *bf15_hermit_scripts[];
extern __declspec(data) s32 *bf15_lovers_scripts[];
extern __declspec(data) s32 *bf15_sun_scripts[];
extern __declspec(data) u8 bf15_carried[];
extern __declspec(data) u8 bf15_animate_anim_1[];
extern __declspec(data) u8 bf15_animate_anim_2[];
extern __declspec(data) u8 bf15_animate_anim_3[];
extern __declspec(data) u8 bf15_animate_anim_4[];
extern __declspec(data) u8 bf15_animate_anim_5[];
extern __declspec(data) s32 little_swarm_around_x[];
extern __declspec(data) s32 little_swarm_around_z[];
extern u16 g_little_swarm_picture;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_worker_4_unused_08;
extern __declspec(data) u8 g_worker_4_pushed_back;
extern __declspec(data) u16 g_worker_4_speech_try;
extern s32 actor_animate(Actor *actor, s32 list);
extern Actor *carried_add(Actor *owner, void *part, void *update);
extern void little_swarm_bubble(Actor *self);
extern __declspec(data) s16 g_shake_x;
extern void item_show_turned(Actor *item);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
void bf15_start(void);
void bf15_speech_a();
void bf15_speech_b();
void bf15_speech_c();
void bf15_speech_d();
void bf15_quake();
void bf15_feather();
void bf15_core_crystal(Actor *self);
void bf15_hermit(Actor *self);
void bf15_hermit_swell_begin(Actor *self, s32 more);
void bf15_lovers(Actor *self);
void bf15_sun(Actor *self);
void little_swarm_hover(Actor *self);
void little_swarm_animate(Actor *self);
void bf15_remove(Actor *self);

EFFECT(Bf1578E5C0, s32 frames;)
EFFECT(Bf1578Eeb4, s32 frames;)
EFFECT(Bf1578Efc4, s32 frames;)
EFFECT(Bf1578F2A4, s32 frames;)
EFFECT(Bf1578F4C4, s32 frames;)
EFFECT(Bf1578F5B4, s32 picture; s32 way; s32 pad64; s32 colors; s32 frames; s32 second_frame;)

/* Two ways the floor can be: still with the core, or after the end. */
void bf15_start(void) {
    ClutFade fade;
    s32 core_there;
    g_worker_4_unused_08 = 0;
    g_worker_4_way_opened = 0;
    core_there = 1;
    if ((g_little_speech == 0) && !(g_game_flags & GUN_FIRED) && (g_angelicus_end_step == 0) && (g_worker_4_core_broken_before == 0)) {
        big_effect_add(g_actors, bf15_speech_a);
    }
    if (g_little_speech & 8) {
        core_there = 1;
    }
    if (g_angelicus_end_step) {
        core_there = 0;
    }
    g_worker_4_core_stage = 0;
    if (core_there == 0) {
        room_take(0, 1);
        room_take(1, 0);
        fade.first = 0x8b;
        fade.to.list = (void *)(bf15_colors_to);
        fade.speed = 1;
        clut_fade_start_list(&fade);
        rooms_add_things(bf15_things_1, 1);
        return;
    }
    room_take(0, 0);
    room_take(1, 1);
    clut_load(0x8b, bf15_colors_first, 1);
    g_worker_4_core_stage = 1;
    rooms_add_things(bf15_things_2, 1);
}

/* What the voice says when the player comes for the first time; three times three lines. */
void bf15_speech_a(Bf1578E5C0 *self) {

    self->frames++;
    switch (self->frames) {                              /* irregular */
    case 0x5:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa16, 65535, 10, 2, 0, 0, 5);
            g_little_speech |= 1;
            g_worker_4_speech_try = g_tries;
            return;
        }
        self->frames--;
        return;
    case 0xc:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa1e, 65535, 12, 2, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 0x13:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa28, 65535, 14, 2, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 0xc8:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa30, 65535, 10, 2, 0, 0, 5);
            g_little_speech |= 2;
            return;
        }
        self->frames--;
        return;
    case 0xcf:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa40, 65535, 12, 2, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 0xd6:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa50, 65535, 14, 2, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 0x190:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa60, 65535, 10, 2, 0, 0, 5);
            g_little_speech |= 4;
            return;
        }
        self->frames--;
        return;
    case 0x197:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa6e, 65535, 12, 3, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 0x19e:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfa7c, 65535, 14, 2, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 0x19f:
        big_effect_clear(self);
        return;
    }
}

/* The press in front of the core. It throws back a player who has fired the gun in this try; else it opens
 * when the voice has spoken. */
void bf15_core_press(Actor *self) {
    s32 front, back, left, right;
    front = self->z + 0x20000;
    back = self->z - 0x20000;
    left = self->x - 0x20000;
    right = self->x + 0x20000;
    if (g_worker_4_core_broken_before) {
        self->y = -0x80000;
        square_draw_near(self);
        return;
    }
    if (!(g_game_flags & GUN_FIRED) || (g_worker_4_way_opened != 0)) {
        if (g_angelicus_end_step) {
            Actor *player = g_actors;
            if ((player->update != 0) && !(player->flags & 0x20)) {
                s32 z_front = player->z;
                s32 z_back = player->z;
                s32 p_right = player->x + 0x20000;
                s32 p_left = player->x - 0x20000;
                if ((p_left < right) && (left < p_right) && (back < z_front) && (z_back < front)) {
                    own->open = 1;
                    if (own->near_frames == 0) {
                        own->near_frames = 1;
                        sound_play(0xaa3d, 0, 0);
                        if (big_effect_add(g_actors, bf15_speech_d)) {
                            g_worker_4_no_shooting |= 1;
                        }
                    }
                }
            }
            if (own->open) {
                g_worker_4_way_opened = 1;
                if (self->y > -0x80000) {
                    self->y -= 0x14cc;
                }
            }
        } else if ((g_little_speech & 7) && !(g_little_speech & 8)) {
            if (g_little_speech & 0x10) {
                if (!(own->done & 2)) {
                    own->done |= 2;
                    sound_play(0xaa3d, 0, 0);
                    g_worker_4_way_opened = 1;
                }
                if (self->y > -0x80000) {
                    self->y -= 0x14cc;
                }
                if (self->y < -0x40000) {
                    g_worker_4_core_stage = 3;
                }
            }
            g_little_core_near |= 1;
            if ((actor_distance(self, g_actors) < 0x20000) && (own->done == 0) && big_effect_add(g_actors, bf15_speech_c)) {
                own->done |= 1;
            }
        }
    } else if ((g_worker_4_way_opened == 0) && (actor_distance(self, g_actors) < 0x20000) && (abs(self->dz - g_player.z) > 0x8000)) {
        big_effect_add((Actor *)&self, bf15_speech_b);
        bf15_feathers_add(self);
        actor_hit(self, g_actors, 0, -0x3800, 0x14000);
        self->dz = g_player.z;
    }
    square_draw_near(self);
}

void bf15_speech_b(Bf1578Eeb4 *self) {

    self->frames++;
    switch (self->frames) {                              /* irregular */
    case 1:
        text_start((u8 *)0x801bfad4, 65535, 10, 2, 0, 0, 6);
        return;
    case 4:
        text_start((u8 *)0x801bfadc, 65535, 12, 2, 0, 0, 6);
        return;
    case 7:
        text_start((u8 *)0x801bfae6, 65535, 14, 2, 0, 0, 6);
        return;
    case 8:
        big_effect_clear(self);
        g_worker_4_pushed_back |= 1;
        return;
    }
}

/* The voice, and the core that begins to break: blows, and the picture shakes. */
void bf15_speech_c(Bf1578Efc4 *self) {

    self->frames++;
    switch (self->frames) {                              /* irregular */
    case 0x5:
        text_start((u8 *)0x801bf9fe, 65535, 10, 2, 0, 0, 5);
        return;
    case 0xa:
        sound_play(0x11c, 0, 0);
        return;
    case 0x32:
        text_start((u8 *)0x801bfa06, 65535, 12, 2, 0, 0, 5);
        return;
    case 0x37:
        sound_play(0xaa5c, 0, 0);
        return;
    case 0x64:
        text_start((u8 *)0x801bfa0e, 65535, 14, 2, 0, 0, 5);
        g_worker_4_core_stage = 2;
        return;
    case 0x69:
        sound_play(0xaa5c, 0, 0);
        return;
    case 0x9b:
        sound_play(0x12e, 0, 0);
        big_effect_add(g_actors, bf15_quake);
        return;
    case 0xa3:
        sound_play(0x12e, 0, 0);
        big_effect_add(g_actors, bf15_quake);
        return;
    case 0xa7:
        sound_play(0x12e, 0, 0);
        big_effect_add(g_actors, bf15_quake);
        return;
    case 0xad:
        sound_play(0x12e, 0, 0);
        big_effect_add(g_actors, bf15_quake);
        return;
    case 0xaf:
        sound_play(0x12e, 0, 0);
        big_effect_add(g_actors, bf15_quake);
        return;
    case 0xb1:
        sound_play(0x12e, 0, 0);
        big_effect_add(g_actors, bf15_quake);
        return;
    case 0xb5:
        sound_play(0x12e, 0, 0);
        big_effect_add(g_actors, bf15_quake);
        g_little_speech |= 0x10;
        return;
    case 0xb6:
        big_effect_clear(self);
        return;
    }
}

void bf15_speech_d(Bf1578F2A4 *self) {

    self->frames++;
    switch (self->frames) {                              /* irregular */
    case 1:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfabc, 65535, 10, 2, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 11:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfac4, 65535, 12, 2, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 21:
        if (text_get_tile() == 0) {
            text_start((u8 *)0x801bfacc, 65535, 14, 2, 0, 0, 5);
            return;
        }
        self->frames--;
        return;
    case 30:
        big_effect_clear(self);
        return;
    }
}

void bf15_feathers_add(Actor *self) {
    BigEffect *made[20];
    my->n = 0;
    while (my->n < 20) {
        made[my->n] = big_effect_add((Actor *)&self, bf15_feather);
        if (made[my->n]) {
            ((s32 *)made[my->n])[24] = bf15_piece_values[my->n];
        }
        my->n++;
    }
}

/* The picture jumps for four frames. */
void bf15_quake(Bf1578F4C4 *self) {
    s32 n;
    self->frames++;
    if ((n = self->frames) == 1) {
        g_shake_x = 0x1000;
        self->frames++;
    } else if (n == 2) {
        g_shake_x = 0x2000;
        self->frames++;
    } else if (n == 3) {
        g_shake_x = 0x3000;
        self->frames++;
    } else if (n == 4) {
        g_shake_x = 0x4000;
        self->frames++;
    } else {
        g_shake_x = 0;
        big_effect_clear(self);
    }
}

void bf15_feather(Bf1578F5B4 *self) {
    Vec3 speed;
    s32 way;
    s32 lift;
    if (self->second_frame == 0) {
        self->second_frame = 1;
        return;
    }
    if (!(self->state & STARTED)) {
        self->at.x = g_player.x;
        self->at.z = g_player.z + 0x28000;
        self->at.y = -0x32000;
        self->size.y = self->size.x = 0x4000;
        self->picture = 2;
        self->turn.z = self->way << 4;
        way = *(volatile s32 *)&self->way << 4;
        vector_turn(&speed, 0, -0x4000 - (u32)(random_next() & 0x6000), 0, (s16)way, 0, (g_shake_angle & 0xff0));
        self->speed.x = speed.x;
        self->speed.y = speed.y;
        self->speed.z = speed.z;
        self->turn.z += 0x800;
        self->state |= STARTED;
        sound_play(0x12a, 0, 0);
    }
    self->frames++;
    if (self->frames < 4) {
        self->colors = 0;
    } else if (self->frames < 7) {
        self->colors = 1;
    } else if (self->frames < 0xb) {
        self->colors = 2;
    } else if (self->frames >= 0xf) {
        self->colors = 3;
    }
    self->size.y -= 0x800;
    if (self->size.y < 0) {
        self->size.y = 0x28;
    }
    self->size.x -= 0x2000;
    if (self->size.x < 0) {
        self->size.x = 0x28;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    if (self->frames >= 0x11) {
        big_effect_clear(self);
        return;
    }
    thing_draw(self, 0, bf15_model, &self->turn, &self->at, &self->size, bf15_pictures[self->picture], 0, (s32)(bf15_colors + (self->colors * 4)), 0);
}

void bf15_core_begin(SmallEffect *self) {
    self->shape = g_floor->shapes[21];
    self->update = (void *)bf15_core_update;
    bf15_core_update(self);
}

/* Breaks when it is hit with anything but the gun, and speaks about it. Afterwards its crystal floats there. */
void bf15_core_update(Actor *self) {
    Actor *made;
    ActorInfo *info;
    if (g_worker_4_core_broken_before == 0) {
        if ((own->what & 0x100) && (g_worker_4_core_broken == 0) && (g_weapon != 0x201)) {
            if (g_weapon) {
                sound_play(0x112, 0, (s32)self);
            } else {
                sound_play(0xaa23, 0, (s32)self);
            }
            g_worker_4_core_broken = 1;
        }
        if ((g_worker_4_core_broken != 0) && (own->hit_said == 0)) {
            own->hit_frames++;
            switch (own->hit_frames) {
            case 1:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801bfa8a, 65535, 10, 2, 0, 0, 3);
                } else {
                    own->hit_frames--;
                }
                break;
            case 4:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801bfa92, 65535, 12, 2, 0, 0, 3);
                } else {
                    own->hit_frames--;
                }
                break;
            case 7:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801bfa9a, 65535, 14, 2, 0, 0, 3);
                } else {
                    own->hit_frames--;
                }
                break;
            case 8:
                own->hit_said = 1;
                break;
            }
        }
        if ((actor_distance(self, g_actors) > 0x18ffff) && (own->near_step == 2)) {
            own->near_frames = 0;
            own->near_step = 0;
        }
        if (((actor_distance(self, g_actors) < 0x190000) || (own->near_step != 0)) && (g_worker_4_core_broken == 0) && (own->near_step != 2)) {
            own->near_frames++;
            switch (own->near_frames) {
            case 1:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801bfaa2, 65535, 10, 2, 0, 0, 3);
                    own->near_step = 1;
                } else {
                    own->near_frames--;
                }
                break;
            case 4:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801bfaaa, 65535, 12, 2, 0, 0, 3);
                } else {
                    own->near_frames--;
                }
                break;
            case 7:
                if (text_get_tile() == 0) {
                    text_start((u8 *)0x801bfab4, 65535, 14, 2, 0, 0, 3);
                } else {
                    own->near_frames--;
                }
                break;
            case 8:
                own->near_step = 2;
                own->near_frames = 0;
                break;
            }
        }
    } else if (own->done == 0) {
        made = actor_add(bf15_core_crystal, 0xf, 0);
        if (made) {
            info = actor_info(made);
            info->item.id = 0xe05;
            item_make(made, info->item.id);
            info->item.flags |= 0x8000;
            made->x = self->x;
            made->y = -0x20000;
            made->z = self->z - 0xc0000;
            own->done = 1;
        }
    }
    if (g_wanted_item == 0xe05) {
        g_little_crystal_taken |= 1;
    }
}

/* The crystal floats, and keeps away from the player. */
void bf15_core_crystal(Actor *self) {

    if (my->smoke_count == 0) {
        self->model = &bf15_body;
        my->smoke_count = 1;
    }
    if (self->y >= -0x27fff) {
        self->dy -= 0x333;
    } else {
        self->dy += 0x333;
    }
    self->y += self->dy;
    if (actor_distance(self, g_actors) < 0x24000) {
        actor_flee(self, g_actors, 0x2000, 0x70);
    } else {
        actor_wander(self, 0x2000, 0x40);
    }
    if ((actor_distance(self, g_actors) < 0x80000) && (my->count >= 60)) {
        sound_play(0xaa5c, 0, 0);
        my->count = 0;
    }
    if (my->count < 60) {
        my->count++;
    }
    item_show_turned(self);
}

void bf15_hermit(Actor *self) {
    actor_run_script(self, bf15_hermit_scripts);
}

void bf15_hermit_swell_begin(Actor *self, s32 unused) {
    self->flags = (s32)(self->flags | 0x1000);
    my->swell_step = 0;
    my->sway_wait = 0;
    my->shake = -0x2000;
    my->size = 0x1000;
    my->growth = 0x200;
    self->wait = 4;
    self->dx = (s32)self->x;
    self->dy = (s32)self->y;
    self->dz = (s32)self->z;
    sound_play(0xaa6f, 0, (s32)self);
}

void bf15_lovers(Actor *self) {
    actor_run_script(self, bf15_lovers_scripts);
}

void bf15_sun(Actor *self) {
    actor_run_script(self, bf15_sun_scripts);
}

/* Up and down, leans to one side and the other, and lets bubbles rise. */
void little_swarm_hover(Actor *self) {
    Actor *made;
    if (my->pause == 0) {
        if (self->y > -0x4a000) {
            self->dy -= 0x51;
        } else {
            self->dy += 0x51;
        }
        self->y += self->dy;
    } else {
        my->pause -= 1;
    }
    my->smoke_count++;
    if (my->smoke_count == 0x1e) {
        if (g_little_swarm_picture == 0) {
            made = carried_add(self, bf15_carried, little_swarm_bubble);
            if (made) {
                made->y = -0x32000;
                g_little_swarm_picture = made->own6c;
                my->smoke_count = random_next() & 0x1a;
            }
        } else {
            made = actor_add(little_swarm_bubble, 0x49, 0);
            if (made) {
                my->smoke_count = random_next() & 3;
                made->x = self->x + little_swarm_around_x[my->smoke_count];
                made->y = -0x32000;
                made->z = self->z + little_swarm_around_z[my->smoke_count];
                made->own6c = g_little_swarm_picture;
                my->smoke_count = random_next() & 0x1a;
                switch (random_next() & 3) {
                case 0:
                    made->scale_y = made->scale_x = 0x1000;
                    ((Own *)made)->c5d = 1;
                    break;
                case 1:
                    made->scale_y = made->scale_x = 0xccc;
                    break;
                case 2:
                    made->scale_y = made->scale_x = 0x333;
                    break;
                case 3:
                    made->scale_y = made->scale_x = 0x999;
                    break;
                }
            }
        }
    }
    if ((my->stretched == 0) && (self->y == -0x3f000)) {
        self->scale_x = 0x2000;
        self->scale_y = 0x3000;
        my->stretched = 1;
    }
    if ((my->sways == 0) && (my->sway_wait == 0)) {
        my->sways = (random_next() & 1) + 1;
    } else {
        if (my->sway_wait) {
            my->sway_wait--;
        }
    }
    switch (my->sways) {
    case 1:
        if (self->turn.z < 0x80) {
            self->turn.z += 3;
        } else {
            my->sways = 0;
            my->sway_wait = (random_next() & 0x1e) + 7;
        }
        break;
    case 2:
        if (self->turn.z >= -0x7f) {
            self->turn.z -= 3;
        } else {
            my->sways = 0;
            my->sway_wait = (random_next() & 0x1e) + 7;
        }
        break;
    }
}

/* Which picture depends on which of them it is. */
void little_swarm_animate(Actor *self) {
    u8 which;
    which = my->which;
    switch (which) {
    case 0:
        actor_animate(self, (s32)bf15_animate_anim_1);
        return;
    case 1:
        actor_animate(self, (s32)bf15_animate_anim_2);
        return;
    case 2:
        actor_animate(self, (s32)bf15_animate_anim_3);
        return;
    case 3:
        actor_animate(self, (s32)bf15_animate_anim_4);
        return;
    case 4:
        actor_animate(self, (s32)bf15_animate_anim_1);
        return;
    case 5:
        actor_animate(self, (s32)bf15_animate_anim_2);
        return;
    case 6:
        actor_animate(self, (s32)bf15_animate_anim_3);
        return;
    case 7:
        if (my->stretched) {
            actor_animate(self, (s32)bf15_animate_anim_4);
            return;
        }
        actor_animate(self, (s32)bf15_animate_anim_5);
    default:
        return;
    }
}

void bf15_remove(Actor *self) {
    actor_remove(self);
}

