#include "creature.h"
#include "model.h"
#include "palette.h"

/* Small things that many floors share: what the player carries, water, the belt that takes items to the Collector, corners
 * of gates, and Alice's light. */

CREATURE(Thing, u8 wait;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 phase_x; u8 phase_y; u8 phase_z; u8 phase_speed; };
    struct { u8 padh00[0x1c]; u16 reach; };
    struct { u8 padt00[0x1c]; u16 time; u8 turn_speed; };
    struct { u8 pads00[0x22]; s16 unused_22; };
    struct { u8 padw00[0x24]; s32 off_y; s32 off_z; s32 what; };
} Own;
#define own ((Own *)self)

extern void item_follow(Actor *self);
extern __declspec(data) s16 g_sines[];
extern void square_draw_parts(FloorModels *model, SVec3 *turn, Vec3 *pos, s32 way, s32 *colors);
extern void square_draw_near();
extern void item_draw_in(s32 self);
extern __declspec(data) s32 *common_star_scripts[];
extern __declspec(data) s32 *common_empress_scripts[];
extern __declspec(data) s32 *common_empress_too_scripts[];
extern __declspec(data) s32 *common_justice_scripts[];
extern __declspec(data) u8 common_1_model[];
extern __declspec(data) u8 common_1_things[];
extern __declspec(data) u8 common_1_colors_to[];
extern __declspec(data) u8 g_say_belt_takes;
extern __declspec(data) u8 g_say_belt_no;
extern __declspec(data) u8 g_say_belt_refuses;
extern __declspec(data) u8 g_alice_refusal;
extern __declspec(data) u8 g_alice_has_given_back;
extern s32 bag_has(u16 id);
extern s32 bag_has_kind(u16 id);
extern void wheel_begin(Actor *self);
extern void water_wave_strong(Actor *self);
extern void bf10_belt_make_item(Actor *self);
extern void fan_update(Actor *self);
extern void square_draw_near_scaled(Actor *self);
extern void square_sway(Actor *self);
extern s32 bf12_alice_give_back(Actor *self);
extern __declspec(data) u16 g_region;
extern __declspec(data) s16 g_shake_x;
extern __declspec(data) s16 g_shake_y;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern s32 item_name(Item *item);
extern void item_show_turned(Actor *item);
extern u16 keeper_take(Actor *actor);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
void angelicus6_loop_in(void);
void valve_wheel_make(void);
s32 common_bag_lacks_crystal(void);
s32 is_crystal_eliza_or_none(Actor *self);
void common_collect_within_32(Actor *self);
s32 common_bag_lacks_crystal_longneck(void);
void angelicus_item_act(Actor *self);
SmallEffect *water_wave_strong_make(void);
void common_star(Actor *self);
s32 text_running(void);
void belt_take_near_make(void);
void belt_take_near(Actor *self);
void belt_item_update(Actor *self);
Actor *belt_find_item(Actor *self);
void belt_item_let_go(Actor *self);
void common_empress(Actor *self);
s32 gate_corners_a(s32 self);
void common_empress_too(Actor *self);
s32 item_chk_gun(void);
s32 item_chk_gunr(void);
s32 gate_corners_b(s32 self);
void common_justice(Actor *self);
void bf10_belt_make_item_make(void);
SmallEffect *fan_make(void);
void belt_item_let_go_b(Actor *self);
void square_draw_four_ways(Actor *self);
SmallEffect *square_pendulum_make(void);
SmallEffect *square_sway_make(void);
void square_pendulum(Actor *self);
void gift_fly_after(Actor *self);
void bf12_alice_take_item(Actor *self);
void alice_light_side_b();
s32 gate_corners_c(s32 self);
void square_draw_near_plain(Actor *self);
void common_start(void);
void item_draw_in_make(void);

EFFECT(Common5B5Aa8, s32 unused_5c; s32 pad60; s32 frames; s32 right;)

/* Tendo6LoopIn */
void angelicus6_loop_in(void) {
    camera_look_at(g_player.x, g_player.y, g_player.z);
    camera_turn(g_shake_x, g_shake_angle, g_shake_y);
    view_move(0, (void *)&g_shake_x, (void *)&g_player.x);
    scene_begin();
}

void valve_wheel_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(wheel_begin);
    do {

    } while (effect == 0);
}

s32 common_bag_lacks_crystal(void) {
    if (bag_has_kind(3584)) {
        return 0;
    }
    return 1;
}

s32 is_crystal_eliza_or_none(Actor *self) {
    u16 id;
    if ((id = actor_info(self)->item.id) == 0xe02) {
        return 1;
    }
    if ((id & 0xff00) == 0xe00) {
        return 0;
    }
    return 1;
}

extern void item_collect(Actor *self, s16 squares);

void common_collect_within_32(Actor *self) {
    item_collect(self, 0x20);
}

s32 common_bag_lacks_crystal_longneck(void) {
    if (bag_has(3585)) {
        return 0;
    }
    return 1;
}

/* TendoItemAct */
void angelicus_item_act(Actor *self) {
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, (s16)0, g_shake_angle);
    self->z += fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    if (self->step == 0) {
        self->scale_x = 0;
        self->scale_y = 0;
        self->step++;
    }
    self->scale_x += 0x199;
    self->scale_y += 0x199;
    if (self->scale_x > 4096) {
        self->scale_x = 0x1000;
        self->scale_y = 0x1000;
    }
    if (self->scale_x == 0x1000) {
        TURN_TO_PLAYER(self);
        actor_set_speed(0xa000, 0x70, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

SmallEffect *water_wave_strong_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(water_wave_strong);
    do {

    } while (effect == 0);
    effect->pushed[0][0] = (u8)(random_next() >> 0x10);
    effect->pushed[0][1] = (u8)(random_next() >> 0x10);
    effect->pushed[0][2] = (u8)(random_next() >> 0x10);
    effect->pushed[0][3] = ((random_next() >> 0x10) & 3) + 2;
    return effect;
}

void water_wave_strong(Actor *self) {
    s32 what;
    s32 z;
    s32 x;
    s32 y;
    if (actor_is_near_camera(self)) {
        x = self->x;
        y = self->y;
        z = self->z;
        self->dz = g_sines[own->phase_x] << 6;
        self->flags = g_sines[*((u8 *)self + 0x1d)] << 8;
        own->off_z = (g_sines[*((u8 *)self + 0x1e)] << 6);
        own->phase_x += 8;
        own->phase_y += own->phase_speed;
        own->phase_z += 0x10;
        self->x += self->dz;
        self->y += own->off_y;
        self->z += own->off_z;
        what = own->what;
        square_draw_parts((void *)&g_floor->models_b[what & 0xff], &self->turn, (Vec3 *)&self->x, what & 0xc000, 0);
        self->x = x;
        self->y = y;
        self->z = z;
    }
}

void common_star(Actor *self) {
    actor_run_script(self, common_star_scripts);
}

s32 text_running(void) {
    if (text_get_tile() == 0) {
        return 0;
    }
    return 1;
}

void belt_take_near_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(belt_take_near);
    do {

    } while (effect == 0);
    *(u16 *)&((Actor *)effect)->dz = 0x28;
    ((Own *)effect)->unused_22 = 0x28;
}

/* An item within reach goes on its way to the Collector. */
void belt_take_near(Actor *self) {
    Actor *item;
    s32 room;
    item = belt_find_item(self);
    room = map_room_at(self) & 0xffff;
    switch (room) {
    case 6:
        own->reach = 0x46;
        break;
    case 7:
        own->reach = 0xeb;
        break;
    default:
        own->reach = 0x64;
        break;
    }
    if (item) {
        (actor_info(item))->item.flags |= 0x80;
        sound_play(0xaaa9, 0, (s32)item);
        item->update = (void *)belt_item_update;
        item->scale_y = 0x1000;
        item->scale_z = (s32)self;
    }
}

/* The same as item_follow in bf06.c. */
void belt_item_update(Actor *self) {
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
                message_show(&g_say_belt_no, 0, 0);
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)belt_item_let_go;
            } else if (((u8 *)to)[0x24]) {
                message_show(&g_say_belt_no, 0, 0);
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)belt_item_let_go;
            } else if (keeper_take(self)) {
                message_show((void *)(&g_say_belt_takes), 0, item_name(&actor_info(self)->item));
                sound_play(0xaaa6, 0x200, (s32)self);
                actor_remove(self);
                ((u8 *)to)[0x24]++;
            } else {
                message_show(&g_say_belt_refuses, 0, 0);
                sound_play(0xaa1e, 0, (s32)self);
                self->update = (void *)belt_item_let_go;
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

Actor *belt_find_item(Actor *self) {
    Actor *next;
    Actor *item;
    s32 reach;
    item = &g_actors[15];
    reach = own->reach << 0xc;
loop_1:
    if ((item->update != 0) && (actor_distance(self, item) < reach) && ((item->x | item->z) != 0) && !(actor_info(item)->item.flags & 0x80)) {
        return item;
    }
    next = item + 1;
    item = next;
    if ((u32)next >= (u32)&g_actors[65]) {
        return 0;
    }
    goto loop_1;
}

void belt_item_let_go(Actor *self) {
    self->scale_x = 0x1000;
    self->scale_y = 0x1000;
    self->scale_z = 0x1000;
    (actor_info(self))->item.flags |= 0x80;
    actor_set_speed(0x7000, 0, (s16)((direction_to(self, g_actors) & 0xff) * 0x10), self);
    self->dy = 0;
    if (map_room_at(self) != 7) {
        if (self->y >= -0x7ffff) {
            self->dy = (self->y + 0x80000) / 16;
            self->dy = -self->dy;
        }
    } else {
        self->dy = -0x9000;
    }
    self->push = 0;
    item_lie(self);
    self->update = (void *)item_fly;
    self->flags &= ~0x100;
}

void common_empress(Actor *self) {
    actor_run_script(self, common_empress_scripts);
}

/* Where the corners of a gate's model are, by its kind: the gate moves them when it melts. */
s32 gate_corners_a(s32 self) {
    if (self == 1) {
        return 0x801ea800;
    }
    if (self == 3) {
        return 0x801ea8d8;
    }
    return 0;
}

void item_draw_in(s32 self) {
    Actor *item;
    item = (void *)(belt_find_item((Actor *)self));
    if (item) {
        (actor_info(item))->item.flags |= 0x80;
        sound_play(0xaaa9, 0, (s32)item);
        item->update = (void *)item_follow;
        item->scale_y = 0x1000;
        item->scale_z = self;
    }
}

void common_empress_too(Actor *self) {
    actor_run_script(self, common_empress_too_scripts);
}

/* ItemChk_GUN */
/* ItemChk_GUN. 1 = has no gun. */
s32 item_chk_gun(void) {
    if (bag_has_kind(0x201)) {
        return 0;
    }
    return 1;
}

/* ItemChk_GUNr */
s32 item_chk_gunr(void) {
    if (bag_has_kind(0x201)) {
        return 1;
    }
    return 0;
}

s32 gate_corners_b(s32 self) {
    if (self == 0) {
        return 0x801ea800;
    }
    if (self == 1) {
        return 0x801ea8d8;
    }
    return 0;
}

void common_justice(Actor *self) {
    actor_run_script(self, common_justice_scripts);
}

void bf10_belt_make_item_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(bf10_belt_make_item);
    do {

    } while (effect == 0);
    *(u16 *)&((Actor *)effect)->dy = 0x3c;
    *(u16 *)&((Actor *)effect)->dz = 0x28;
    ((Own *)effect)->unused_22 = 0x28;
}

SmallEffect *fan_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(fan_update);
    if (effect == 0) {
        return 0;
    }
    return effect;
}

void belt_item_let_go_b(Actor *self) {
    self->scale_x = 0x1000;
    self->scale_y = 0x1000;
    self->scale_z = 0x1000;
    (actor_info(self))->item.flags |= 0x80;
    actor_set_speed(0x7000, 0, (s16)((direction_to(self, g_actors) & 0xff) * 0x10), self);
    self->dy = 0;
    if (self->y >= -0x7ffff) {
        self->dy = (self->y + 0x80000) / 16;
        self->dy = -self->dy;
    }
    self->push = 0;
    item_lie(self);
    self->update = (void *)item_fly;
    self->flags &= ~0x100;
}

void square_draw_four_ways(Actor *self) {
    self->turn.z = 0;
    square_draw_near(LEFT_OUT(self));
    self->turn.z = 0x400;
    square_draw_near(self);
    self->turn.z = 0x800;
    square_draw_near(self);
    self->turn.z = 0xc00;
    square_draw_near(self);
}

SmallEffect *square_pendulum_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(square_pendulum);
    if (effect == 0) {
        return 0;
    }
    effect->pushed[0][2] = 0x46;
    return effect;
}

SmallEffect *square_sway_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(square_sway);
    if (effect == 0) {
        return 0;
    }
    effect->pushed[1][0] = 0xa;
    return effect;
}

/* Turns faster and slower to and fro. */
void square_pendulum(Actor *self) {
    s32 speed;
    own->time++;
    if (own->time < 0x32) {
        if (own->turn_speed < 90) {
            own->turn_speed++;
        }
        self->turn.z += (s16)((own->turn_speed - 0x46) * 0x10);
    }
    if (own->time >= 0x32) {
        if (own->turn_speed >= 0x33) {
            own->turn_speed--;
        }
    }
    speed = own->turn_speed - 0x46;
    self->turn.z += (s16)((speed / 2) * 0x10);
    if (own->time >= 0x51) {
        own->time = 0;
    }
    square_draw_near_scaled((Actor *)self);
}

void gift_fly_after(Actor *self) {
    my->wait--;
    if (my->wait == 0) {
        actor_set_speed(0x7000, 0, (s16)(((direction_to(self, g_actors) + 0x50) & 0xff) * 0x10), self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
}

void bf12_alice_take_item(Actor *self) {
    ActorInfo *info;
    u16 id;
    g_alice_has_given_back = 0;
    if (text_get_tile() == 0) {
        g_alice_refusal = 0;
    }
    info = actor_info(self);
    if (self->flags & 0x400) {
        if ((id = info->item.id) == 0xe05) {
            actor_set_state(self, 3);
            return;
        }
        if ((id & 0xff00) == 0xd00) {
            bf12_alice_give_back(self);
            g_alice_refusal = 4;
        } else if (id == 0x907) {
            bf12_alice_give_back(self);
            g_alice_refusal = 3;
        } else if (info->item.flags & 0x1000) {
            bf12_alice_give_back(self);
            g_alice_refusal = 2;
        } else if (id == 0xe02) {
            bf12_alice_give_back(self);
            g_alice_refusal = 5;
        } else {
            bf12_alice_give_back(self);
            g_alice_refusal = 1;
        }
    }
}

void alice_light_side_b(Common5B5Aa8 *self) {
    s32 x;
    s32 z;
    x = self->at.x;
    z = self->at.z;
    if (self->right) {
        self->at.x += fixed_mul_cos_sin(-0x4000, 0, (s16)(g_shake_angle + 0x40));
        self->at.z = self->at.z + fixed_mul_cos_cos(-0x4000, 0, (s16)(g_shake_angle + 0x40));
    } else {
        self->at.x += fixed_mul_cos_sin(-0x4000, 0, (s16)(g_shake_angle - 0x40));
        self->at.z = self->at.z + fixed_mul_cos_cos(-0x4000, 0, (s16)(g_shake_angle - 0x40));
    }
    if (!(self->state & STARTED)) {
        self->at.y = -0x30000;
        self->speed.y = 0x800;
        self->size.x = 0xccc;
        self->size.y = 0xccc;
        self->unused_5c = 2;
        self->state |= STARTED;
    }
    self->turn.z += 0x200;
    self->frames++;
    if (!(self->frames & 1) || (self->at.y < -0x1dfff)) {
        thing_draw(self, 0, common_1_model, &self->turn, &self->at, &self->size, 0, 0, 0, 0);
    }
    self->at.y += self->speed.y;
    self->speed.y += 0x199;
    if (self->at.y >= -0x9fff) {
        big_effect_clear(self);
        return;
    }
    self->at.x = x;
    self->at.z = z;
}

s32 gate_corners_c(s32 self) {
    if (self == 1) {
        return 0x801ea800;
    }
    if (self == 2) {
        return 0x801ea8d8;
    }
    if (self == 12) {
        return 0x801ea9b0;
    }
    if (self == 0x10) {
        return 0x801eaaac;
    }
    return 0;
}

void square_draw_near_plain(Actor *self) {
    square_draw_near(LEFT_OUT(self));
}

void common_start(void) {
    ClutFade fade;
    room_take(3, 1);
    room_take(0, 0);
    room_take(1, 0);
    room_take(2, 0);
    room_take(4, 0);
    room_take(5, 0);
    room_take(6, 0);
    room_take(7, 0);
    rooms_add_things(common_1_things, 7);
    fade.first = 0x87;
    fade.to.list = (void *)(common_1_colors_to);
    fade.speed = 3;
    clut_fade_start_list(&fade);
}

void item_draw_in_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(&item_draw_in);
    do {

    } while (effect == 0);
    *(u16 *)&((Actor *)effect)->dy = 0x78;
    *(u16 *)&((Actor *)effect)->dz = 0x28;
    ((Own *)effect)->unused_22 = 0x28;
}

