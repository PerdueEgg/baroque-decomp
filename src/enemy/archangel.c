#include "creature.h"
#include "story.h"

/* Number 52: 上級天使, the Archangel. Kinds 2 to 4 stand at an edge: whoever goes on falls down. Kinds 5 and 6 are his picture,
 * which stretches when it comes and goes. */

CREATURE(Archangel, u8 pad58; u8 wait;)
#define my ((Archangel *)self)

extern void character_stand_twin___();
extern void character_stand_twin____();
extern void character_stand(Actor *self);
extern void scene_setup(void);
extern void floor_draw_with_text(void);
extern void character_stand(Actor *self);
extern void archangel_fall(void);
extern void character_stand(Actor *self);
extern void archangel_fall(void);
extern void character_stand(Actor *self);
extern void character_stand(Actor *self);
extern __declspec(data) s32 *archangel_1_scripts[];
extern __declspec(data) u8 archangel_anim[];
extern __declspec(data) Model archangel_body;
extern __declspec(data) s32 D32_800c6ab0;
extern u16 g_archangel_1_way_out;
extern u16 g_archangel_2_way_out;
extern u16 g_archangel_3_way_out;
extern __declspec(data) u16 g_pad_stick_held;
extern __declspec(data) u16 g_archangel_talks_missed;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u16 g_archangel_talks;
extern __declspec(data) u8 g_archangel_order_given;
extern __declspec(data) u8 g_archangel_goes;
extern __declspec(data) struct { s16 fade; u8 step; u8 wait; s32 actor; } g_work;
extern __declspec(data) s32 g_list_place;
extern s32 actor_animate(Actor *actor, s32 list);
extern __declspec(data) Pad g_pad;
extern __declspec(data) s32 g_story_flags;
extern __declspec(data) void (*g_task)(void);
extern u16 text_get_tile(void);
Actor *archangel_1_make(void);
void archangel_1(Actor *self);
Actor *archangel_2_make(void);
void archangel_fall(void);
void archangel_2_way_out(Actor *self);
Actor *archangel_3_make(void);
void archangel_3_way_out(Actor *self);
Actor *archangel_4_make(void);
void archangel_4_way_out(Actor *self);
Actor *archangel_5_make(void);
Actor *archangel_6_make(void);
void archangel_5_appear(Actor *self);
void archangel_5_vanish(Actor *self);

Actor *archangel_1_make(void) {
    Actor *self;
    if (g_tries) {
        return 0;
    }
    self = actor_add(archangel_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x34);
    actor_reset_info(self);
    g_archangel_talks = 0;
    self->model = 0;
    self->done[1] = 4;
    return self;
}

void archangel_1(Actor *self) {

    if (my->wait) {
        my->wait--;
        return;
    }
    actor_run_script(self, archangel_1_scripts);
}

Actor *archangel_2_make(void) {
    Actor *self;
    g_archangel_1_way_out = 0;
    self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x34);
    actor_reset_info(self);
    g_archangel_talks = 0;
    return self;
}

/* The player turns around, falls, and it gets dark. */
void archangel_fall(void) {
    Actor *player;
    u16 done;
    done = 0;
    if (g_player.flags & 0x1000) {
        g_task = 0;
        return;
    }
    switch (g_work.step) {                           /* irregular */
    case 0:
        player = g_actors;
        if (!(g_shake_angle & 0x800)) {
            player->turn.y = (player->turn.y - 0x20) & 0xff0;
            if (player->turn.y & 0x800) {
                player->turn.y = 0;
                g_work.step++;
                g_work.wait = 0xf;
            }
        } else {
            player->turn.y = (player->turn.y + 0x20) & 0xff0;
            if (!(player->turn.y & 0x800)) {
                player->turn.y = 0;
                g_work.step++;
                g_work.wait = 0xf;
            }
        }
        break;
    case 1:
        if (--g_work.wait == 0) {
            g_player.dy = -0x1800;
            g_work.step++;
        }
        break;
    case 2:
        player = g_actors;
        g_player.z += 0x5666;
        g_player.y += g_player.dy;
        if (g_player.dy < 0x2000) {
            player->dy += 0x733;
        }
        if (player->y >= 0x1001) {
            sound_play(0xaa1f, 0, 0);
            g_work.step++;
        }
        break;
    case 3:
        g_work.fade -= 8;
        if (g_work.fade < -0xff) {
            g_work.fade = -255;
            done++;
        }
        fade_set_color((s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade, (s16)*(u16 *)&g_work.fade);
        if (done) {
            g_task = 0;
            g_game_flags |= 0x4000;
            sound_play(0, 4, 0);
        }
        break;
    }
    scene_setup();
    actor_animate((void *)(g_work.actor), (s32)archangel_anim);
    floor_draw_with_text();
}

void archangel_2_way_out(Actor *self) {
    if (!(g_player.flags & 0x1000)) {
        if (g_archangel_1_way_out == 7) {
            if ((text_get_tile() == 0) && (g_task == 0)) {
                g_task = archangel_fall;
                D32_800c6ab0 = 0;
                g_list_place = (s32)(self);
                fade_set_color(0, 0, 0);
                fade_set_layers(0x8047, 0);
            }
        } else if ((g_archangel_1_way_out != 0) && (text_get_tile() == 0)) {
            if (distance_within(self, g_actors, 0xf0000)) {
                if (((g_player.angle < 0x18000) || (g_player.angle >= 0xe8001)) && ((g_archangel_1_way_out & 2) || (g_pad.held & 0x1000) || (g_pad_stick_held & 0x1000))) {
                    g_archangel_1_way_out = 7;
                }
            } else {
                g_archangel_1_way_out |= 2;
            }
        }
    }
}

Actor *archangel_3_make(void) {
    Actor *self;
    g_archangel_2_way_out = 0;
    self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x34);
    actor_reset_info(self);
    g_archangel_talks = 0;
    return self;
}

void archangel_3_way_out(Actor *self) {
    if (!(g_player.flags & 0x1000)) {
        if (g_archangel_2_way_out == 7) {
            if ((text_get_tile() == 0) && (g_task == 0)) {
                g_task = archangel_fall;
                D32_800c6ab0 = 0;
                g_list_place = (s32)(self);
                fade_set_color(0, 0, 0);
                fade_set_layers(0x8047, 0);
            }
        } else if ((g_archangel_2_way_out != 0) && (text_get_tile() == 0)) {
            if (distance_within(self, g_actors, 0xf0000)) {
                if (((g_player.angle < 0x18000) || (g_player.angle >= 0xe8001)) && ((g_archangel_2_way_out & 2) || (g_pad.held & 0x1000) || (g_pad_stick_held & 0x1000))) {
                    g_archangel_2_way_out = 7;
                }
            } else {
                g_archangel_2_way_out |= 2;
            }
        }
    }
}

Actor *archangel_4_make(void) {
    Actor *self;
    g_archangel_3_way_out = 0;
    self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x34);
    actor_reset_info(self);
    g_archangel_talks = 0;
    return self;
}

void archangel_4_way_out(Actor *self) {
    if (!(g_player.flags & 0x1000)) {
        if (g_archangel_3_way_out == 7) {
            if ((text_get_tile() == 0) && (g_task == 0)) {
                g_task = archangel_fall;
                D32_800c6ab0 = 0;
                g_list_place = (s32)(self);
                fade_set_color(0, 0, 0);
                fade_set_layers(0x8047, 0);
            }
        } else if ((g_archangel_3_way_out != 0) && (text_get_tile() == 0)) {
            if (distance_within(self, g_actors, 0xf0000)) {
                if (((g_player.angle < 0x18000) || (g_player.angle >= 0xe8001)) && ((g_archangel_3_way_out & 2) || (g_pad.held & 0x1000) || (g_pad_stick_held & 0x1000))) {
                    g_archangel_3_way_out = 7;
                }
            } else {
                g_archangel_3_way_out |= 2;
            }
        }
    }
}

Actor *archangel_5_make(void) {
    Actor *self;
    if ((g_archangel_goes != 0) || (g_tries != 0)) {
        return 0;
    }
    self = actor_add(character_stand_twin___, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x34);
    actor_reset_info(self);
    self->scale_x = 1;
    self->scale_y = 0x4000;
    self->model = &archangel_body;
    self->flags |= 0x1000;
    return self;
}

Actor *archangel_6_make(void) {
    Actor *self;
    if ((g_archangel_order_given != 0) && (g_story_flags & STORY_LIFT_DOWN)) {
        return 0;
    }
    self = actor_add(character_stand_twin____, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x34);
    actor_reset_info(self);
    g_archangel_talks_missed = 0;
    self->model = &archangel_body;
    self->flags |= 0x1000;
    return self;
}

void archangel_5_appear(Actor *self) {
    u8 how;
    if ((how = g_archangel_goes) == 1) {
        self->scale_x += 0x4cc;
        self->scale_y -= 0xccc;
        if (self->scale_x >= 0x1000) {
            self->scale_x = 0x1000;
        }
        if (self->scale_y < 0x1001) {
            self->scale_y = 0x1000;
        }
    } else if (how == 2) {
        sound_play(0xaa19, 0x200, (s32)self);
        actor_next_state(self);
    }
}

void archangel_5_vanish(Actor *self) {
    self->scale_x -= 0x4cc;
    self->scale_y += 0x333;
    if (self->scale_x < 0) {
        actor_remove(self);
    }
}

