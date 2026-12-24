#include "creature.h"
#include "story.h"

/* Only in BF04C: how the floor begins, the ball of light of its plate, and its own copies of creature functions. */

CREATURE(Thing, union { struct { u8 unused_58; u8 end59; u16 end5a; }; s32 burst_way; }; u8 wait; u8 heard;)
#define my ((Thing *)self)

extern void sparks_scatter(Actor *self, s32 way);
extern __declspec(data) u8 bf04c_things[];
extern __declspec(data) s32 *bf04c_wheel_scripts[];
extern __declspec(data) s32 *bf04c_hopper_scripts[];
extern __declspec(data) s32 *bf04c_empress_scripts[];
extern __declspec(data) s32 *bf04c_empress_b_1_scripts[];
extern __declspec(data) s32 *bf04c_worker_update_scripts[];
extern __declspec(data) s32 *bf04c_worker_update_scripts_2[];
extern __declspec(data) u8 g_eliza_state;
extern __declspec(data) u16 g_worker_part;
extern __declspec(data) u8 g_worker_has_given_back;
extern __declspec(data) u8 g_worker_offer;
extern __declspec(data) u8 g_worker_told_04_before;
extern void character_greet(Actor *actor);
extern void colors_set(s32 changed);
extern u8 g_light_model[];
extern __declspec(data) s32 g_story_flags;
extern u8 item_fly[];
extern void item_lie(Actor *item);
extern void item_make(void *item, u16 id);
extern void item_show_turned(Actor *item);
extern void room_take(u16 n, s32 take);
extern void rooms_add_things(void *more, u16 count);
extern u16 text_get_tile(void);
void bf04c_start(void);
void bf04c_plate_ball(Actor *self);
void bf04c_wheel(Actor *self);
void bf04c_hopper(Actor *self);
void bf04c_empress(Actor *self);
void bf04c_empress_strike_end(Actor *self, u16 more);
void bf04c_empress_b_1(Actor *self);
void bf04c_worker_update(Actor *self);
void bf04c_worker_has_given_back_forget(void);
void bf04c_worker_gift_update(Actor *self);
s32 bf04c_worker_give_back(Actor *self);
void bf04c_worker_sway(Actor *self);
void bf04c_worker_take_item(Actor *self);
void bf04c_player_beyond_ea(Actor *self);

void bf04c_start(void) {
    s32 on;
    room_take(2, 0);
    room_take(0, 0);
    room_take(1, 1);
    rooms_add_things(bf04c_things, 5);
    if (g_game_flags & 0x400000) {
        on = 1;
    } else {
        on = 0;
    }
    colors_set(on);
}

void bf04c_plate_ball(Actor *self) {
    Vec3 at;
    Vec3 size;
    Actor *hit;
    s32 smaller;
    u16 place;
    u16 n;
    if (self->wait) {
        self->wait--;
        if (self->wait == 0) {
            sound_play(0xaa39, 0, (s32)self);
        }
        goto block_15;
    }
    if (self->flags & 0x1000) {
        sparks_scatter(self, my->burst_way);
        my->wait--;
        if (my->wait == 0) {
            sound_play(0x114, 0x100, 0);
            actor_remove(self);
            return;
        }
        goto block_14;
    }
    hit = contact_any(self, g_actors, 1);
    if (hit) {
        sound_play(0x126, 0x200, (s32)self);
        actor_set_speed(g_contact_distance, 0, 0xc00, self);
        if (hit != (Actor *)1) {
            actor_set_attack(self, 0x46, 1);
            actor_hit(self, hit, 0, 0xc00, 0xa000);
            my->burst_way = 0xc00;
        } else {
            my->burst_way = 0x400;
        }
        self->flags |= 0x1000;
        my->wait = 5;
    } else if ((my->heard == 0) && (distance_within(self, g_actors, 0x100000) != 0)) {
        my->heard++;
        sound_play(0x114, 0, (s32)self);
    }
block_14:
    actor_move(self);
block_15:
    self->step++;
    self->step &= 7;
    if (actor_is_near_camera(self)) {
        for (n = 0; n < 8; n++) {
            place = (self->step + n) & 7 & 0xffff;
            at.x = self->x + (place << 0x10);
            at.y = self->y;
            at.z = self->z;
            smaller = (8 - n) << 0xc;
            size.z = smaller;
            size.y = smaller;
            size.x = smaller;
            self->turn.z = random_next() & 0xff0;
            model_draw(0, g_light_model, &self->turn, &at, &size, (place + 0x17), 2, 0, 0);
        }
    }
}

void bf04c_wheel(Actor *self) {
    actor_run_script(self, bf04c_wheel_scripts);
}

void bf04c_hopper(Actor *self) {
    actor_run_script(self, bf04c_hopper_scripts);
}

void bf04c_empress(Actor *self) {
    actor_run_script(self, bf04c_empress_scripts);
}

void bf04c_empress_strike_end(Actor *self, u16 unused) {
    actor_set_state(self, 1);
}

void bf04c_empress_b_1(Actor *self) {
    actor_run_script(self, bf04c_empress_b_1_scripts);
}

void bf04c_worker_update(Actor *self) {
    character_greet(self);
    if (g_worker_told_04_before & 4) {
        if ((g_story_flags & STORY_END_2) || (g_eliza_state & 1)) {
            actor_run_script(self, bf04c_worker_update_scripts_2);
            return;
        }
        actor_run_script(self, bf04c_worker_update_scripts);
        return;
    }
    actor_run_script(self, bf04c_worker_update_scripts);
}

void bf04c_worker_has_given_back_forget(void) {
    g_worker_has_given_back = 0;
}

void bf04c_worker_gift_update(Actor *self) {
    u32 x = self->x;
    s32 z;
    z = self->z;
    self->x += fixed_mul_cos_sin(-0xc000, 0, g_shake_angle);
    self->z = self->z + fixed_mul_cos_cos(-0xc000, 0, g_shake_angle);
    self->step++;
    if (self->step == 2) {
        self->angle = 0x800;
        actor_set_speed(0xc000, 0x140, self->angle, self);
        item_lie(self);
        self->update = (void *)item_fly;
    }
    item_show_turned(self);
    self->x = x;
    self->z = z;
}

s32 bf04c_worker_give_back(Actor *self) {
    Actor *made;
    ActorInfo *info;
    ActorInfo *info_b;
    if (g_worker_has_given_back) {
        return 1;
    }
    info = actor_info(self);
    g_worker_has_given_back = 1;
    made = actor_add(bf04c_worker_gift_update, 0xf, 0);
    if (made) {
        item_make(made, info->item.id);
        info_b = actor_info(made);
        info_b->item.bonus = info->item.bonus;
        info_b->item.flags = info->item.flags;
        made->x = self->x;
        made->y = -0x32000;
        made->z = self->z;
        made->flags |= 0x220;
    }
    return 0;
}

void bf04c_worker_sway(Actor *self) {

    my->unused_58++;
    if ((my->unused_58 != 0) && (my->unused_58 < 10)) {
        self->turn.z += 8;
    }
    if ((my->unused_58 >= 0x15) && (my->unused_58 < 30)) {
        self->turn.z -= 8;
    }
    if ((my->unused_58 >= 0x29) && (my->unused_58 < 0x32)) {
        self->turn.z -= 8;
    }
    if ((my->unused_58 >= 61) && (my->unused_58 < 0x46)) {
        self->turn.z += 8;
    }
    if (my->unused_58 >= 0x79) {
        my->unused_58 = 0;
    }
}

void bf04c_worker_take_item(Actor *self) {
    g_worker_has_given_back = 0;
    if (text_get_tile() == 0) {
        g_worker_offer = 0;
    }
    if (self->flags & 0x400) {
        bf04c_worker_give_back(self);
        g_worker_offer = 1;
    }
}

void bf04c_player_beyond_ea(Actor *self) {
    if (actor_distance(self, g_actors) >= 0xea001) {
        g_worker_part = 0;
    }
}

