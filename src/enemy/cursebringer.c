#include "creature.h"

/* Number 66: 呪葬天使, an angel of curses and burials. The item that is worked on circles around it, with one or two others. */

CREATURE(Cursebringer, u8 count; u8 step; u8 tilt; u8 end_count;)
#define my ((Cursebringer *)self)

extern __declspec(data) Model cursebringer_body;
extern __declspec(data) s16 cursebringer_kept_turn_x;
extern __declspec(data) s16 cursebringer_kept_turn_y;
extern __declspec(data) s16 cursebringer_kept_turn_z;
extern __declspec(data) s32 cursebringer_kept_scale_x;
extern __declspec(data) s32 cursebringer_kept_scale_y;
extern __declspec(data) s32 cursebringer_kept_scale_z;
extern __declspec(data) s32 cursebringer_kept_x;
extern __declspec(data) s32 cursebringer_kept_y;
extern __declspec(data) s32 cursebringer_kept_z;
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_cursebringer_says;
extern __declspec(data) u8 g_cursebringer_work_step;
extern __declspec(data) u8 g_cursebringer_work_count;
extern __declspec(data) u8 g_cursebringer_hits;
extern __declspec(data) u8 g_cursebringer_made_once;
extern __declspec(data) u8 g_cursebringer_done;
extern __declspec(data) u16 g_cursebringer_item;
extern __declspec(data) u16 g_cursebringer_turn;
extern __declspec(data) s32 g_cursebringer_distance;
extern void character_stand(Actor *self);
extern void item_draw_at(Actor *item, Vec3 *pos);
extern void item_show_turned(Actor *item);
Actor *cursebringer_make(void);
void cursebringer_topple(Actor *self);
void cursebringer_things_draw(Actor *self);

Actor *cursebringer_make(void) {
    Actor *self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x42);
    actor_reset_info(self);
    self->model = &cursebringer_body;
    self->flags |= 0x20;
    g_cursebringer_says = 0;
    g_cursebringer_hits = 0;
    if ((g_tries != 0) && (g_cursebringer_made_once == 0)) {
        g_cursebringer_work_count = 0;
        g_cursebringer_work_step = 0;
        g_cursebringer_item = 0;
        g_cursebringer_made_once = 1;
    }
    g_cursebringer_distance = 0x14000;
    return self;
}

/* Sways three times (tilt: 100 = upright), falls over and shrinks away. */
void cursebringer_topple(Actor *self) {
    if (my->count >= 11) {
        switch (my->step) {
        case 0:
            my->tilt += 4;
            if (my->tilt >= 161) {
                my->step = 1;
                sound_play(0xaa32, 0, (s32)self);
            }
            break;
        case 1:
            my->tilt -= 3;
            if (my->tilt < 0x98) {
                my->step = 2;
            }
            break;
        case 2:
            my->tilt += 4;
            if (my->tilt >= 161) {
                my->step = 3;
                my->end_count = 0;
                sound_play(0xaa32, 0, (s32)self);
            }
            break;
        case 3:
            my->end_count++;
            if (my->end_count >= 11) {
                my->step = 4;
            }
            break;
        case 4:
            my->end_count++;
            self->scale_x -= 0xcc;
            self->scale_y -= 0xcc;
            if ((self->scale_x <= 0) || (self->scale_y <= 0)) {
                my->step = 5;
                actor_remove(self);
                return;
            }
            break;
        }
        self->turn.z = (0x64 - my->tilt) * 0x10;
    } else {
        my->count++;
    }
    cursebringer_things_draw(self);
}

/* The things go around it, nearer and nearer. They are drawn with its own actor, which is put back afterwards. */
void cursebringer_things_draw(Actor *self) {
    ActorInfo *info;
    u16 id;
    if (my->count >= 4) {
        g_cursebringer_distance -= 0x800;
        if (g_cursebringer_distance < 0x1000) {
            g_cursebringer_distance = 0x1000;
        }
    }
    info = actor_info(self);
    id = info->item.id;
    cursebringer_kept_x = self->x;
    cursebringer_kept_y = self->y;
    cursebringer_kept_z = self->z;
    cursebringer_kept_scale_x = self->scale_x;
    cursebringer_kept_scale_y = self->scale_y;
    cursebringer_kept_scale_z = self->scale_z;
    cursebringer_kept_turn_x = self->turn.x;
    cursebringer_kept_turn_y = self->turn.y;
    cursebringer_kept_turn_z = self->turn.z;
    self->scale_x = self->scale_y = g_cursebringer_distance / 4 / 10;
    self->y = -(g_cursebringer_distance * 2);
    g_cursebringer_turn -= 8;
    self->model = 0;
    if (g_cursebringer_item) {
        if ((g_cursebringer_item & 0xff00) == 0xa00) {
            self->turn.z = -0x140;
        } else if ((g_cursebringer_item & 0xff00) == 0x200) {
            self->turn.z = 0x140;
        } else {
            self->turn.z = 0;
        }
        info->item.id = g_cursebringer_item;
        self->x += fixed_mul_cos_sin(g_cursebringer_distance, 0, (s16)(g_cursebringer_turn * 0x10));
        self->z += fixed_mul_cos_cos(g_cursebringer_distance, 0, (s16)(g_cursebringer_turn * 0x10));
        item_draw_at((void *)(self), (void *)(&self->x));
    }
    if (g_cursebringer_work_step) {
        self->x = cursebringer_kept_x;
        self->z = cursebringer_kept_z;
        self->turn.z = 0;
        info->item.id = 0xc14;
        self->x += fixed_mul_cos_sin(g_cursebringer_distance, 0, (s16)((g_cursebringer_turn + 0x55) * 0x10));
        self->z += fixed_mul_cos_cos(g_cursebringer_distance, 0, (s16)((g_cursebringer_turn + 0x55) * 0x10));
        item_show_turned(self);
        if ((u8)g_cursebringer_work_step >= 2) {
            self->x = cursebringer_kept_x;
            self->z = cursebringer_kept_z;
            self->x += fixed_mul_cos_sin(g_cursebringer_distance, 0, (s16)((g_cursebringer_turn + 0xaa) * 0x10));
            self->z += fixed_mul_cos_cos(g_cursebringer_distance, 0, (s16)((g_cursebringer_turn + 0xaa) * 0x10));
            item_show_turned(self);
        }
    }
    info->item.id = id;
    self->model = &cursebringer_body;
    self->turn.z = 0;
    self->x = cursebringer_kept_x;
    self->y = cursebringer_kept_y;
    self->z = cursebringer_kept_z;
    self->scale_x = cursebringer_kept_scale_x;
    self->scale_y = cursebringer_kept_scale_y;
    self->scale_z = cursebringer_kept_scale_z;
    self->turn.x = cursebringer_kept_turn_x;
    self->turn.y = cursebringer_kept_turn_y;
    self->turn.z = cursebringer_kept_turn_z;
    if ((actor_sees_near(g_actors, self, 0x96000, 0x1800) != 0) && (g_tries != 0)) {
        g_cursebringer_done = 1;
    }
}

