#include "creature.h"
#include "story.h"

/* Only in BF01: how the floor begins, and the meetings with the dead twin brother, who shows himself in a light. Nearly the
 * same scenes as in bf14.c. */

CREATURE(Thing, s32 pad58[3]; s32 path;)
#define my ((Thing *)self)

typedef union { s16 value; s8 part[2]; } Split;
#define UNITS(x) (((x) >> 12) + 1 + 0x7fff)
extern s16 g_angle_steps_too[32];
u16 way_up_or_down(Actor *from, Actor *to, s32 distance);
extern __declspec(data) u16 g_region;
extern s32 no_enemy_near_player(s32 self);
s32 angelicus_listens(s32 self);
extern __declspec(data) u8 bf01_things[];
extern __declspec(data) s32 bf01_scales[];
extern __declspec(data) u16 bf01_lines[];
extern __declspec(data) u16 bf01_item_texts[];
/* What a scene keeps while it runs. */
extern __declspec(data) struct { u8 wait, line, text, pause; s8 way, look; u8 b6, b7; u32 size; Actor *who; } g_work;
extern __declspec(data) u8 D8_800c6ab0;
extern Actor *g_bf01_player;
extern u16 g_bf01_n;
extern Actor *g_bf01_enemy;
extern u16 g_bf01_room;
extern s32 g_bf01_other;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_eliza_state;
extern __declspec(data) u16 g_brother_talks;
extern __declspec(data) u8 g_brother_met_flags;
extern __declspec(data) u8 g_brother_seen;
extern __declspec(data) u16 g_brother_texts_shown;
extern __declspec(data) u8 g_mind_reader_told_04;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u8 g_cursebringer_called;
extern __declspec(data) u8 g_clone_1_crystal;
extern __declspec(data) u8 g_choice;
extern __declspec(data) u8 g_chosen_id;
extern __declspec(data) s32 g_work_actor;
extern void layers_set_window(u16 layers, s32 a1, s32 a2, s32 a3, s16 a4);
extern void layers_nothing_c();
extern void layers_darken_on(u16 layers);
extern void layers_darken_shown(u16 layers, s32 a1);
extern void text_colors_load(s32 a0, s32 a1);
extern void tower_pictures_write(s32 a0, s32 a1);
extern Actor *archangel_1_make(void);

extern void angelicus6_loop_in(void);
extern void floor_draw_with_text(void);
extern __declspec(data) s32 g_story_flags;
extern __declspec(data) void (*g_task)(void);
extern void layers_hide(u16 layers);
extern void layers_show(u16 layers);
extern void picture_show(void *picture, u32 at, u32 size);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern void scene_set_back(s32 top, s32 bottom, s32 r, s32 g, u16 b, u16 r2, u16 g2, u16 b2);
extern u16 text_get_tile(void);
extern void text_start(u8 *text, u16 x, u16 y, u16 mode, s32 window, u16 speed, u16 a6);
extern void text_update(void);
void bf01_start(void);
void bf01_cursebringer_state_3(Actor *self, u16 more);
void bf01_cursebringer_state_1(Actor *self, u16 more);
void bf01_cursebringer_state_0(Actor *self, u16 more);
s32 bf01_meet_brother(Actor *self);
void bf01_brother_talk(void);
u16 bf01_brother_next_text(s32 self);
void bf01_walk_into_light(void);
void bf01_leave_light(void);
s32 bf01_meet_brother_first(s32 self);
void bf01_first_talk_begin(void);
void bf01_first_talk_texts(void);
void bf01_first_talk_end(void);
s32 bf01_meet_brother_again(s32 self);
void bf01_again_talk_begin(void);
void bf01_again_talk_wait(void);
void bf01_again_talk_end(void);

void bf01_start(void) {
    scene_set_floor(-0x100000);
    room_take(0, 1);
    rooms_add_things(bf01_things, 4);
    archangel_1_make();
}

void bf01_cursebringer_state_3(Actor *self, u16 unused) {
    actor_set_state(self, 3);
}

void bf01_cursebringer_state_1(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    actor_set_state(self, 1);
}

void bf01_cursebringer_state_0(Actor *self, u16 unused) {
    if (g_tries) {
        g_cursebringer_done = 1;
    }
    g_cursebringer_called = 1;
    actor_set_state(self, 0);
}

s32 angelicus_listens(s32 self) {
    if (text_get_tile()) {
        return 1;
    }
    if ((g_region & 0xff) != 2) {
        return 1;
    }
    return no_enemy_near_player(self);
}

/* The player looks up to him, hears three texts, and is drawn into the light. */
s32 bf01_meet_brother(Actor *self) {
    s32 distance;
    if (g_brother_talks) {
        return 1;
    } else if (bf01_brother_next_text(0) == 0xffff) {
        return 1;
    } else if (g_player.flags & 0x1000) {
        return 1;
    } else if (g_task == 0) {
        g_brother_talks = 0x8001;
        g_task = bf01_brother_talk;
        g_work.wait = 0x14;
        g_work.who = self;
        self->x += 0x140000;
        self->y = -0x70000;
        self->z += 0x100000;
        g_work.way = direction_to(g_actors, self);
        distance = (u16)(actor_distance(g_actors, self) >> 0xc);
        g_work.look = way_up_or_down((Actor *)self, (Actor *)g_actors, distance);
        g_work.look = 0x40 - g_work.look;
        my->path = (((distance - 0x40) << 0xc) / 3);
        actor_set_speed(my->path, (s32)(s16)(g_work.look << 4), (s16)(g_work.way << 4), g_actors);
        text_start((u8 *)0x801b6800 + (s32)bf01_brother_next_text(0), 65535, 0x15, 0x12, 0, 0, 0x190);
    }
    return 1;
}

void bf01_brother_talk(void) {
    text_update();
    g_bf01_player = g_actors;
    if (g_work.wait) {
        if (g_player.flags & 0x1000) {
            scene_set_back(0, 0xf0, 0, 0, 0, 0, 0, 0);
            g_task = 0;
            return;
        }
        g_work.wait--;
        if (g_work.wait == 0) {
            g_bf01_player->turn.y = g_work.way << 4;
            g_bf01_player->turn.x = g_work.look << 4;
            g_work.line = 3;
            g_work.text = 0xa;
            scene_set_back(0x50, 0xf0, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40);
        }
        if (room_inside(g_bf01_player)) {
            g_bf01_other = (s32)g_work.who;
            g_bf01_player->x = ((Actor *)g_bf01_other)->x - 0x140000;
            g_bf01_player->z = ((Actor *)g_bf01_other)->z - 0x180000;
            angelicus6_loop_in();
            floor_draw_with_text();
        }
    } else {
        angelicus6_loop_in();
        if (g_work.line) {
            g_work.line--;
            g_bf01_player->x += g_bf01_player->dx;
            g_bf01_player->y += g_bf01_player->dy;
            g_bf01_player->z += g_bf01_player->dz;
            if (g_work.line == 2) {
                g_bf01_room = room_inside(g_actors);
                g_bf01_enemy = &g_actors[1];
                do {
                    if ((g_bf01_enemy->model != 0) && !(g_bf01_enemy->flags & 0x1000) && (actor_kind(g_bf01_enemy) < 0x32)) {
                        if (g_bf01_room == room_inside(g_bf01_enemy)) {
                            actor_remove(g_bf01_enemy);
                        }
                    }
                } while (++g_bf01_enemy < &g_actors[15]);
                g_bf01_n = 0;
                while (g_bf01_n < 0x10) {
                    ((u16 *)0x801a3c00)[g_bf01_n] |= 0x8000;
                    g_bf01_n++;
                }
                text_colors_load(0x801a3c00, 0x10);
                tower_pictures_write(0x801a1800, 0x2400);
                picture_show((void *)0x801a3c20, 786432, 0x200020);
                layers_show(4);
                layers_nothing_c(0, 0, 0);
                layers_darken_shown(4, 0xc);
                layers_darken_on(4);
            }
            if (g_work.line == 1) {
                sound_play(0x12a, 0, 0);
            }
            layers_set_window(4, bf01_scales[g_work.line], bf01_scales[g_work.line], 0xb0, 0x70);
            if (g_work.line == 0) {
                text_start((u8 *)0x801b6800 + (s32)bf01_brother_next_text(1), 65535, 0x17, 0x13, 0, 0, 0x190);
            }
        } else if (g_work.text) {
            g_work.text--;
            if (g_work.text == 0) {
                g_bf01_player->dx = -g_bf01_player->dx;
                g_bf01_player->dy = -g_bf01_player->dy;
                g_bf01_player->dz = -g_bf01_player->dz;
                g_work.line = 0;
                g_work.wait = 0;
                g_task = bf01_walk_into_light;
            }
        }
        floor_draw_with_text();
    }
}

/* line: 0 to 2. The next one that has not been shown and whose time in the story has come; 0xffff = none left. */
u16 bf01_brother_next_text(s32 line) {
    u16 text;
    if (!(g_brother_texts_shown & 1)) {
        text = 0;
    } else if (!(g_brother_texts_shown & 2)) {
        text = 6;
    } else if (!(g_brother_texts_shown & 4)) {
        text = 0xc;
    } else if (!(g_brother_texts_shown & 8) && (g_clone_1_crystal & 1)) {
        text = 0x12;
    } else if (!(g_brother_texts_shown & 0x10) && (g_story_flags & (STORY_END_2 | STORY_END_2_SHOT))) {
        text = 0x18;
    } else if (!(g_brother_texts_shown & 0x20) && (g_story_flags & (STORY_END_2 | STORY_END_2_SHOT))) {
        text = 0x1e;
    } else if (!(g_brother_texts_shown & 0x40) && (g_story_flags & (STORY_END_2 | STORY_END_2_SHOT))) {
        text = 0x24;
    } else if (!(g_brother_texts_shown & 0x80) && (((g_story_flags & (STORY_END_2 | STORY_END_2_SHOT)) | (g_brother_texts_shown & 0x400)) != 0)) {
        text = 0x2a;
    } else if (!(g_brother_texts_shown & 0x100) && (g_story_flags & (STORY_END_2 | STORY_END_2_SHOT))) {
        text = 0x30;
    } else if (!(g_brother_texts_shown & 0x200) && (g_mind_reader_told_04 & 1)) {
        text = 0x36;
    } else if (!(g_brother_texts_shown & 0x400) && (g_brother_texts_shown & 0x800)) {
        text = 0x3c;
    } else if (!(g_brother_texts_shown & 0x800)) {
        text = 0x42;
    } else if (!(g_brother_texts_shown & 0x1000)) {
        text = 0x48;
    } else {
        text = 0xffff;
    }
    if (text == 0xffff) {
        return 65535;
    }
    if (line == 2) {
        g_brother_texts_shown |= (u16)(1 << (text / 6));
    }
    if (g_story_flags & STORY_END_2_ODD) {
        text += 3;
    }
    return bf01_lines[text + line];
}

/* The angle to something above or below, 256 to a turn. */
u16 way_up_or_down(Actor *from, Actor *to, s32 distance) {
    Split across, up;
    u16 way, n;
    way = 0x40;
    across.value = distance;
    up.value = UNITS(from->y) - UNITS(to->y);
    if (up.value < 0) {
        up.value = -up.value;
        way ^= 0x40;
    }
    if (!(way & 0x40)) {
        n = across.value;
        across.value = up.value;
        up.value = n;
    }
    if (up.value >= across.value) {
        way |= 0x20;
        if (across.value == up.value) {
            return way;
        }
        n = across.value;
        across.value = up.value;
        up.value = n;
    }
    while (across.part[1] | up.part[1]) {
        across.value >>= 1;
        up.value >>= 1;
    }
    across.value = (up.value << 8) / across.value;
    n = 0;
    while (across.value >= g_angle_steps_too[(u32)n]) {
        n++;
        if (n >= 32) {
            if ((long)way & 0x20) {
                return way;
            }
            way = ((long)way + n) & 0xff;
            return way;
        }
    }
    if (way & 0x20) {
        n = (n ^ 0x1f) + 1;
    }
    way = (way + n) & 0xff;
    return way;
}

void bf01_walk_into_light(void) {
    s32 scale;
    angelicus6_loop_in();
    if (D8_800c6ab0 == 0) {
        g_player.x += g_player.dx;
        g_player.y += g_player.dy;
        g_player.z += g_player.dz;
        D8_800c6ab0 = 8;
        g_choice++;
        scale = bf01_scales[g_choice];
        layers_set_window(4, scale, scale, 0xb0, 0x70);
    } else {
        D8_800c6ab0--;
        if ((D8_800c6ab0 == 0) && (g_choice == 3)) {
            text_start((u8 *)0x801b6800 + bf01_brother_next_text(2), 65535, 0x19, 0x23, 0, 0, 110);
            g_chosen_id = 0xc;
            D8_800c6ab0 = 1;
            g_choice = 0;
            g_task = bf01_leave_light;
        }
    }
    floor_draw_with_text();
}

void bf01_leave_light(void) {
    Actor *player;
    angelicus6_loop_in();
    if (g_work.line == 0) {
        text_update();
        if (text_get_tile() == 0) {
            g_work.wait--;
            if (g_work.wait == 0) {
                sound_play(0xaa20, 0, 0);
                g_work.line++;
            }
        }
    }
    if (g_work.line == 1) {
        g_work.text++;
        if (g_work.text == 0x20) {
            layers_hide(4);
            g_work.line++;
            scene_set_back(0, 0xf0, 0, 0, 0, 0, 0, 0);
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
                layers_darken_off(4);
                g_task = 0;
            }
        } else {
            player->turn.x = g_work.look << 4;
        }
    }
    floor_draw_with_text();
}

/* The first time, after Eliza and the player have become one. */
s32 bf01_meet_brother_first(s32 self) {
    if (g_brother_talks) {
        return 1;
    } else if (!(g_eliza_state & 0x80)) {
        return 1;
    } else if (g_player.flags & 0x1000) {
        return 1;
    } else if (g_task == 0) {
        g_brother_met_flags |= 0x80;
        g_brother_texts_shown |= 1;
        g_brother_seen |= 1;
        g_brother_talks = 0x8001;
        g_task = bf01_first_talk_begin;
        D8_800c6ab0 = 1;
        g_choice = 0x1e;
        g_work_actor = self;
    }
    return 1;
}

void bf01_first_talk_begin(void) {
    Actor *player, *who;
    Actor *other;
    u16 room;
    u16 n;
    text_update();
    if (g_work.wait) {
        if (g_player.flags & 0x1000) {
            g_task = 0;
            return;
        }
        g_work.wait--;
        if (g_work.wait == 0) {
            room = room_inside(g_actors);
            other = &g_actors[1];
            do {
                if ((other->model != 0) && !(other->flags & 0x1000) && (actor_kind(other) < 0x32) && (room == room_inside(other))) {
                    actor_remove(other);
                }
            } while (++other < &g_actors[15]);
            sound_play(0x129, 0, 0);
            for (n = 0; n < 0x10; n++) {
                ((u16 *)0x801a3c00)[n] |= 0x8000;
            }
            text_colors_load(0x801a3c00, 0x10);
            tower_pictures_write(0x801a1800, 0x2400);
            picture_show((void *)0x801a3c20, 786432, 0x200020);
            layers_show(4);
            layers_nothing_c(0, 0, 0);
            layers_darken_shown(4, 0xc);
            layers_darken_on(4);
            layers_set_window(4, 0x1000, 0x1000, 0xb0, 0x70);
            g_work.size = 0x1000;
        }
        player = g_actors;
        if (room_inside(player)) {
            who = g_work.who;
            player->x = who->x;
            player->z = who->z;
            angelicus6_loop_in();
            floor_draw_with_text();
        }
    } else {
        if (g_work.line) {
            g_work.line--;
            return;
        }
        layers_show(4);
        g_work.size += 128;
        layers_set_window(4, g_work.size, g_work.size, 0xb0, 0x70);
        if (g_work.size >= 0x2000) {
            g_work.wait = 0x28;
            g_task = bf01_first_talk_texts;
        }
    }
}

void bf01_first_talk_texts(void) {
    text_update();
    if (text_get_tile() == 0) {
        if (D8_800c6ab0) {
            D8_800c6ab0--;
            if (D8_800c6ab0 == 0) {
                g_choice = 0;
                if (g_story_flags & STORY_END_2_ODD) {
                    g_chosen_id = 4;
                    return;
                }
                g_chosen_id = 0;
            }
        } else {
            if (g_choice == 4) {
                D8_800c6ab0 = 0x28;
                g_chosen_id = 0xc;
                g_task = bf01_first_talk_end;
                return;
            }
            text_start((void *)(bf01_item_texts[g_chosen_id] + 0x801b6800), 65535, 0x17, 2, 0, 1, 90);
            g_chosen_id++;
            g_choice++;
        }
    }
}

void bf01_first_talk_end(void) {
    if (g_work.wait) {
        g_work.wait--;
        if (g_work.wait == 0) {
            sound_play(0xaa20, 0, 0);
        }
    } else {
        g_work.text++;
        if (g_work.text == 0x20) {
            layers_darken_off(4);
            layers_hide(4);
            g_task = 0;
            return;
        }
        g_work.size -= 0x180;
        layers_darken_shown(4, (s32)g_work.text);
        layers_darken_on(4);
        layers_set_window(4, g_work.size, g_work.size, 0xb0, 0x70);
    }
}

s32 bf01_meet_brother_again(s32 self) {
    if (g_brother_talks) {
        return 1;
    } else if (g_player.flags & 0x1000) {
        return 1;
    } else if (g_task == 0) {
        g_brother_talks = 0x8001;
        g_task = bf01_again_talk_begin;
        D8_800c6ab0 = 1;
        g_choice = 0x1e;
        g_work_actor = self;
        text_start((u8 *)0x801ba386, 65535, 0x18, 0x22, 0, 1, 140);
    }
    return 1;
}

void bf01_again_talk_begin(void) {
    Actor *player, *who;
    Actor *other;
    u16 room;
    u16 n;
    text_update();
    if (g_work.wait) {
        if (g_player.flags & 0x1000) {
            g_task = 0;
            return;
        }
        g_work.wait--;
        if (g_work.wait == 0) {
            room = room_inside(g_actors);
            other = &g_actors[1];
            do {
                if ((other->model != 0) && !(other->flags & 0x1000) && (actor_kind(other) < 0x32) && (room == room_inside(other))) {
                    actor_remove(other);
                }
            } while (++other < &g_actors[15]);
            sound_play(0xaa20, 0, 0);
            for (n = 0; n < 0x10; n++) {
                ((u16 *)0x801a3c00)[n] |= 0x8000;
            }
            text_colors_load(0x801a3c00, 0x10);
            tower_pictures_write(0x801a1800, 0x2400);
            picture_show((void *)0x801a3c20, 786432, 0x200020);
            layers_nothing_c(0, 0, 0);
            layers_darken_shown(4, 0x1f);
            layers_darken_on(4);
            layers_set_window(4, 0x1720, 0x1720, 0xb0, 0x70);
            layers_hide(4);
            g_work.size = 0x1720;
            g_work.b7 = 0x1f;
        }
        player = g_actors;
        if (room_inside(player)) {
            who = g_work.who;
            player->x = who->x;
            player->z = who->z;
            angelicus6_loop_in();
            floor_draw_with_text();
        }
    } else {
        if (g_work.line) {
            g_work.line--;
            return;
        }
        layers_show(4);
        g_work.size -= 0x60;
        g_work.b7--;
        layers_darken_shown(4, g_work.b7);
        layers_darken_on(4);
        layers_set_window(4, g_work.size, g_work.size, 0xb0, 0x70);
        if (g_work.size < 0x1001) {
            g_work.wait = 0x28;
            g_task = bf01_again_talk_wait;
        }
    }
}

void bf01_again_talk_wait(void) {
    text_update();
    if (D8_800c6ab0) {
        D8_800c6ab0--;
        if (D8_800c6ab0 == 0) {
            g_choice = 0;
        }
    } else {
        if (g_choice == 1) {
            D8_800c6ab0 = 0x28;
            g_chosen_id = 0xc;
            g_task = bf01_again_talk_end;
            return;
        }
        g_choice++;
    }
}

void bf01_again_talk_end(void) {
    text_update();
    if (g_work.wait) {
        g_work.wait--;
        return;
    }
    g_work.text++;
    if (g_work.text == 0x20) {
        layers_darken_off(4);
        layers_hide(4);
        g_task = 0;
        return;
    }
    g_work.size -= 0xc0;
    layers_darken_shown(4, (s32)g_work.text);
    layers_darken_on(4);
    layers_set_window(4, g_work.size, g_work.size, 0xb0, 0x70);
}

