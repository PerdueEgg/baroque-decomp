#include "creature.h"
#include "story.h"

/* Only in TURO, a corridor where the Little one flies past the player, and what it says then. Which text comes depends on how
 * far the story is. */

CREATURE(Thing, u8 stage; u8 lean_step; u8 lean_count; u8 has_passed; u8 any_way; u8 which; u8 distance; u8 frames; union { struct { u8 way; u8 end61; u16 end62; }; s32 speed_x; }; s32 speed_z;)
#define my ((Thing *)self)

extern Actor *archangel_1_make(void);
extern __declspec(data) u8 turo_things_1[];
extern __declspec(data) u8 turo_things_2[];
extern __declspec(data) u8 turo_things_3[];
extern __declspec(data) s32 *turo_hermit_b_1_scripts[];
extern __declspec(data) s32 *turo_hopper_scripts[];
extern __declspec(data) u8 turo_scene_b_anim_1[];
extern __declspec(data) u8 turo_scene_a_anim_1[];
extern __declspec(data) void *turo_scene_a_anims_1[];
extern __declspec(data) u16 turo_texts_a[];
extern __declspec(data) u16 turo_texts_b[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_worker_2_told_04;
extern __declspec(data) u8 g_clone_1_crystal;
extern __declspec(data) u8 g_little_scenes;
extern __declspec(data) u8 g_little_text;
extern __declspec(data) u8 g_little_picture;
extern __declspec(data) u8 g_little_scene_try;
extern __declspec(data) u8 g_little_scenes_before;
extern __declspec(data) u8 g_little_told_09_before;
extern s32 actor_animate(Actor *actor, s32 list);
extern __declspec(data) s32 g_story_flags;
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
void turo_start(void);
void turo_choose_scene(void);
void turo_hermit_b_1(Actor *self);
void turo_hermit_b_1_fuse_begin(Actor *self, s32 more);
void turo_hopper(Actor *self);
void turo_character_update(Actor *self);
void turo_scene_a();
void turo_scene_b();
void turo_scene_c();
void turo_speech();

EFFECT(Turo500Eb0, s32 frames;)

void turo_start(void) {
    turo_choose_scene();
    switch (g_little_picture) {                           /* irregular */
    case 1:
        rooms_add_things(turo_things_1, 1);
        break;
    case 2:
        rooms_add_things(turo_things_2, 1);
        break;
    case 3:
        rooms_add_things(turo_things_3, 1);
        break;
    default:
        rooms_add_things(turo_things_1, 1);
        break;
    }
    archangel_1_make();
}

/* g_little_text: high digit = which text, low digit = 1 when he has fired the gun in this try; g_little_picture = which of three
 * ways it comes. */
void turo_choose_scene(void) {
    g_little_text = 0;
    g_little_picture = 0;
    if (g_tries) {
        if (!(g_little_scenes_before & 3)) {
            if (!(g_game_flags & GUN_FIRED)) {
                g_little_text = 0x10;
            } else {
                g_little_text = 0x11;
            }
            (*(u8 *)((u8 *)&g_little_scenes + 0x0)) |= 3;
            g_little_picture = 1;
            return;
        }
        if ((g_little_scenes_before & 3) && !(g_little_told_09_before & 3) && ((g_little_scene_try + 1) < g_tries)) {
            if (!(g_game_flags & GUN_FIRED)) {
                g_little_text = 0x50;
            } else {
                g_little_text = 0x51;
            }
            (*(u8 *)((u8 *)&g_little_scenes + 0x1)) |= 3;
            g_little_picture = 2;
            return;
        }
        if ((g_little_told_09_before & 3) && !(g_little_told_09_before & 4) && ((g_little_scene_try + 1) < g_tries)) {
            g_little_text = 0x60;
            (*(u8 *)((u8 *)&g_little_scenes + 0x1)) |= 4;
            g_little_picture = 2;
            return;
        }
        if ((g_story_flags & (STORY_END_2 | STORY_END_2_SHOT)) && !(g_little_told_09_before & 8)) {
            if (g_story_flags & STORY_END_2) {
                g_little_text = 0x70;
            } else {
                g_little_text = 0x71;
            }
            (*(u8 *)((u8 *)&g_little_scenes + 0x1)) |= 8;
            g_little_picture = 3;
            return;
        }
        if ((g_story_flags & (STORY_END_3 | STORY_END_3_SHOT)) && !(g_little_told_09_before & 0x10)) {
            if (g_story_flags & STORY_END_3) {
                g_little_text = 0x80;
            } else {
                g_little_text = 0x81;
            }
            (*(u8 *)((u8 *)&g_little_scenes + 0x1)) |= 0x10;
            g_little_picture = 1;
            return;
        }
        if ((g_clone_1_crystal & 1) && !(g_little_scenes_before & 0x30)) {
            if (!(g_game_flags & GUN_FIRED)) {
                g_little_text = 0x30;
            } else {
                g_little_text = 0x31;
            }
            (*(u8 *)((u8 *)&g_little_scenes + 0x0)) |= 0x30;
            g_little_picture = 1;
            return;
        }
        if ((g_worker_2_told_04 & 1) && !(g_little_scenes_before & 0xc)) {
            if (!(g_game_flags & GUN_FIRED)) {
                g_little_text = 0x20;
            } else {
                g_little_text = 0x21;
            }
            (*(u8 *)((u8 *)&g_little_scenes + 0x0)) |= 0xc;
            g_little_picture = 3;
            return;
        }
        if ((g_story_flags & (STORY_END_2 | STORY_END_2_SHOT)) && !(g_little_scenes_before & 0xc0)) {
            if (!(g_game_flags & GUN_FIRED)) {
                g_little_text = 0x40;
            } else {
                g_little_text = 0x41;
            }
            (*(u8 *)((u8 *)&g_little_scenes + 0x0)) |= 0xc0;
            g_little_picture = 3;
        }
    }
}

void turo_hermit_b_1(Actor *self) {
    actor_run_script(self, turo_hermit_b_1_scripts);
}

void turo_hermit_b_1_fuse_begin(Actor *self, s32 unused) {
    my->way = 0;
    my->stage = 3;
    my->lean_step = 0;
    self->dy = 0;
    sound_play(0xaa6f, 0x200, (s32)self);
}

void turo_hopper(Actor *self) {
    actor_run_script(self, turo_hopper_scripts);
}

void turo_character_update(Actor *self) {
    switch (g_little_picture) {                           /* irregular */
    case 1:
        turo_scene_a(LEFT_OUT(self));
        return;
    case 2:
        turo_scene_b(LEFT_OUT(self));
        return;
    case 3:
        turo_scene_c(LEFT_OUT(self));
        return;
    default:
        turo_scene_a(LEFT_OUT(self));
        return;
    }
}

/* One, straight past the player, leaning to one side and the other. */
void turo_scene_a(Actor *self) {
    if ((actor_distance(self, g_actors) < 0x20000) || (my->frames != 0)) {
        if (my->frames == 0) {
            big_effect_add(g_actors, turo_speech);
        }
        if (my->frames < 60) {
            my->frames++;
        }
    }
    if (my->frames == 0x10) {
        my->stage = 1;
    }
    if (my->stage) {
        self->flags &= ~2;
    }
    if (my->stage == 1) {
        g_little_scene_try = (u8)g_tries;
        if (my->any_way == 0) {
            self->x = g_player.x - 0x100000;
        } else {
            self->x = g_player.x + fixed_mul_cos_sin(0x100000, 0, g_shake_angle);
            self->z = g_player.z + fixed_mul_cos_cos(0x100000, 0, g_shake_angle);
        }
        my->stage = 2;
    }
    if (my->stage == 2) {
        if (my->any_way == 0) {
            self->x += 0x14000;
        } else if (my->has_passed == 0) {
            self->x -= fixed_mul_cos_sin(0x14000, 0, g_shake_angle);
            self->z -= fixed_mul_cos_cos(0x14000, 0, g_shake_angle);
            my->speed_x = fixed_mul_cos_sin(0x14000, 0, (s16)(g_shake_angle + 0x80));
            my->speed_z = fixed_mul_cos_cos(0x14000, 0, (s16)(g_shake_angle + 0x80));
        } else {
            self->x -= my->speed_x;
            self->z -= my->speed_z;
        }
        if (actor_distance(self, g_actors) >= 0x280001) {
            actor_remove(self);
            return;
        }
        switch (my->lean_step) {                        /* irregular */
        case 0:
            my->lean_count++;
            if (my->lean_count == 2) {
                my->lean_step = 1;
            }
            self->z += 0x1000;
            self->turn.z -= 0xa0;
            break;
        case 1:
            my->lean_count++;
            if (my->lean_count == 6) {
                my->lean_step = 2;
            }
            self->z -= 0x1000;
            self->turn.z += 0xa0;
            break;
        case 2:
            my->lean_count++;
            if (my->lean_count == 8) {
                my->lean_step = 0;
                my->lean_count = 0;
            }
            self->z += 0x1000;
            self->turn.z -= 0xa0;
            break;
        }
        if ((actor_distance(self, g_actors) < 0xa000) && (my->stage >= 2)) {
            self->flags |= 2;
            if (my->has_passed == 0) {
                sound_play(0x129, 0, 0);
                my->has_passed = 1;
            }
        } else if ((my->has_passed == 0) && (self->x > g_player.x) && (my->stage >= 2)) {
            sound_play(0x129, 0, 0);
            my->has_passed = 1;
        }
    }
    sprite_animate(self, turo_scene_a_anims_1, 8);
}

/* Two, in a curve from the front up over the player. */
void turo_scene_b(Actor *self) {
    if ((actor_distance(self, g_actors) < 0x20000) || (my->frames != 0)) {
        if ((my->frames == 0) && (my->which == 0)) {
            big_effect_add(g_actors, turo_speech);
        }
        if (my->frames < 60) {
            my->frames++;
        }
    }
    if (my->frames == ((my->which * 5) + 0x10)) {
        my->stage = 1;
        self->dy = 0x8000;
        my->distance = 0x80;
        if (my->which) {
            my->way = 0xa;
        } else {
            my->way = 4;
        }
        sound_play(0x129, 0, 0);
    }
    if (my->stage) {
        self->flags &= ~2;
    }
    if (my->stage == 1) {
        g_little_scene_try = (u8)g_tries;
        if (my->which) {
            self->x = g_player.x + fixed_mul_cos_sin(my->distance << 0xc, 0, (s16)(g_shake_angle + (my->way << 4)));
            self->z = g_player.z + fixed_mul_cos_cos(my->distance << 0xc, 0, (s16)(g_shake_angle + (my->way << 4)));
        } else {
            self->x = g_player.x + fixed_mul_cos_sin(my->distance << 0xc, 0, (s16)(g_shake_angle + -(my->way << 4)));
            self->z = g_player.z + fixed_mul_cos_cos(my->distance << 0xc, 0, (s16)(g_shake_angle + -(my->way << 4)));
        }
        my->distance -= 8;
        if (my->distance < 0x20) {
            my->distance = 0x20;
        }
        self->y -= self->dy;
        self->dy -= 0xccc;
        if (self->dy < -0x4000) {
            my->stage = 2;
        }
    }
    if (my->stage == 2) {
        my->stage = 3;
    }
    if (my->stage == 3) {
        if (my->which) {
            self->x = g_player.x + fixed_mul_cos_sin(my->distance << 0xc, 0, (s16)(g_shake_angle + (my->way << 4)));
            self->z = g_player.z + fixed_mul_cos_cos(my->distance << 0xc, 0, (s16)(g_shake_angle + (my->way << 4)));
        } else {
            self->x = g_player.x + fixed_mul_cos_sin(my->distance << 0xc, 0, (s16)(g_shake_angle + -(my->way << 4)));
            self->z = g_player.z + fixed_mul_cos_cos(my->distance << 0xc, 0, (s16)(g_shake_angle + -(my->way << 4)));
        }
        my->way++;
        my->distance -= 8;
        if (my->distance < 0x20) {
            my->distance = 0x20;
        }
        if (my->which) {
            self->turn.z += 0x20;
        } else {
            self->turn.z -= 0x20;
        }
        self->y -= self->dy;
        self->dy += 0x1000;
        if (self->dy > 0) {
            my->lean_step = 1;
        }
    }
    if (self->dy < 0) {
        actor_animate(self, (s32)turo_scene_a_anim_1);
    } else {
        actor_animate(self, (s32)turo_scene_b_anim_1);
    }
    if (self->y < -0xc8000) {
        actor_remove(self);
    }
}

/* Three, one behind the other, on three heights. */
void turo_scene_c(Actor *self) {
    if ((actor_distance(self, g_actors) < 0x20000) || (my->frames != 0)) {
        if ((my->frames == 0) && (my->which == 0)) {
            big_effect_add(g_actors, turo_speech);
        }
        if (my->frames < 60) {
            my->frames++;
        }
    }
    if (my->frames == ((my->which * 5) + 0x10)) {
        my->stage = 1;
        g_little_scene_try = (u8)g_tries;
        self->x = g_player.x - ((my->which * 0x28000) + 0x100000);
        if (my->which == 0) {
            self->turn.z = 0;
            self->dy = 0x4000;
            self->dz = 0;
        } else if (my->which == 1) {
            self->turn.z = -0x200;
            self->dy = -0x2000;
            self->dz = 0x4000;
        } else {
            self->turn.z = 0x200;
            self->dy = -0x2000;
            self->dz = -0x4000;
        }
    }
    if (my->stage) {
        self->flags &= ~2;
    }
    if (my->stage == 1) {
        self->x += 0x14000;
    }
    sprite_animate(self, turo_scene_a_anims_1, 8);
    if (my->which == 0) {
        if (self->y > -0x3e000) {
            self->dy -= 0x800;
        } else {
            self->dy += 0x800;
        }
    } else if (my->which == 1) {
        if (self->y > -0x32000) {
            self->dy -= 0x800;
        } else {
            self->dy += 0x800;
        }
    } else {
        if (self->y > -0x2e000) {
            self->dy -= 0x800;
        } else {
            self->dy += 0x800;
        }
    }
    self->y += self->dy;
    self->z += self->dz;
    if ((my->has_passed == 0) && (self->x > g_player.x) && (my->stage != 0)) {
        sound_play(0x129, 0, 0);
        my->has_passed = 1;
    }
    if (self->x > g_player.x + 0x280000) {
        actor_remove(self);
    }
}

/* Three lines, one after the other. */
void turo_speech(Turo500Eb0 *self) {
    s32 text;
    text = (((s32)(g_little_text & 0xf0) >> 4) * 3) & 0xffff;
    self->frames++;
    switch (self->frames) {                              /* irregular */
    case 1:
        if (text_get_tile() == 0) {
            sound_play(0xaa5c, 0, 0);
            if (!(g_little_text & 1)) {
                text_start((void *)(turo_texts_a[text] + 0x801b6800), 65535, 10, 2, 0, 0, 7);
                return;
            }
            text_start((void *)(turo_texts_b[text] + 0x801b6800), 65535, 10, 2, 0, 0, 7);
            return;
        }
        self->frames--;
        return;
    case 8:
        if (text_get_tile() == 0) {
            if (!(g_little_text & 1)) {
                text_start((void *)(turo_texts_a[text + 1] + 0x801b6800), 65535, 12, 2, 0, 0, 7);
                return;
            }
            text_start((void *)(turo_texts_b[text + 1] + 0x801b6800), 65535, 12, 2, 0, 0, 7);
            return;
        }
        self->frames--;
        return;
    case 16:
        if (text_get_tile() == 0) {
            if (!(g_little_text & 1)) {
                text_start((void *)(turo_texts_a[text + 2] + 0x801b6800), 65535, 14, 2, 0, 0, 7);
                return;
            }
            text_start((void *)(turo_texts_b[text + 2] + 0x801b6800), 65535, 14, 2, 0, 0, 7);
            return;
        }
        self->frames--;
        return;
    case 20:
        big_effect_clear(self);
        return;
    }
}

