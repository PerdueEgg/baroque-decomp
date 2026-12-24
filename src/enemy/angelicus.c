#include "creature.h"

/* Number 54: 天導天使, "Tendo" in the original source: an angel that guides. */

CREATURE(Tendo, u8 frames; u8 pad59; u16 pad5a; u8 moved; u8 gap;)
#define my ((Tendo *)self)

extern __declspec(data) Model angelicus_body_1;
extern __declspec(data) s32 *angelicus_1_scripts[];
extern __declspec(data) u8 angelicus_2_anim_1[];
extern __declspec(data) u8 angelicus_2_anim_2[];
extern __declspec(data) u8 angelicus_2_anim_5[];
extern __declspec(data) Model angelicus_body_2;
extern __declspec(data) s32 *angelicus_2_scripts[];
extern __declspec(data) u16 g_tries;
extern __declspec(data) u8 g_angelicus_gifts_left;
extern __declspec(data) u8 g_angelicus_end_step;
extern __declspec(data) u8 g_angelicus_offer;
extern __declspec(data) u8 g_angelicus_changed_shown;
extern __declspec(data) s32 g_angelicus_actor;
extern __declspec(data) u8 g_angelicus_end_step_before;
extern s32 actor_animate(Actor *actor, s32 list);
extern void character_greet(Actor *actor);
Actor *angelicus_1_make(void);
void angelicus_1(Actor *self);
void angelicus_1_vanish(Actor *self);
void angelicus_float(Actor *self);
Actor *angelicus_2_make(void);
void angelicus_2(Actor *self);
void angelicus_2_vanish(Actor *self);
void angelicus_2_look_at_items(Actor *self);
void angelicus_2_event(Actor *self);

Actor *angelicus_1_make(void) {
    Actor *self = actor_add(angelicus_1, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x36);
    actor_reset_info(self);
    self->model = &angelicus_body_1;
    self->flags |= 0x1000;
    self->flags |= 0x20;
    g_angelicus_offer = 0;
    self->y = -0xa000;
    return self;
}

void angelicus_1(Actor *self) {
    if (g_tries) {
        actor_remove(self);
        return;
    }
    character_greet(self);
    actor_run_script(self, angelicus_1_scripts);
}

void angelicus_1_vanish(Actor *self) {

    self->scale_x -= 0x333;
    self->scale_y += 0x800;
    if (self->scale_y >= 0xc000) {
        self->scale_y = 0xc000;
    }
    my->frames++;
    if (my->frames & 1) {
        self->turn.x = 0x1e0;
    } else {
        self->turn.x = -0x1e0;
    }
    if (self->scale_x < 0) {
        actor_remove(self);
    }
}

/* Float */
/* Float */
void angelicus_float(Actor *self) {

    if (self->y >= -0x7fff) {
        self->dy -= 0xa3;
    } else {
        self->dy += 0xa3;
    }
    self->y += self->dy;
}

/* Tendo6Init */
Actor *angelicus_2_make(void) {
    Actor *self = actor_add(angelicus_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x36);
    actor_reset_info(self);
    self->model = &angelicus_body_2;
    self->flags |= 0x20;
    g_angelicus_offer = 0;
    g_angelicus_gifts_left = 0;
    g_angelicus_changed_shown = 0;
    if (g_angelicus_end_step_before == 0) {
        g_angelicus_changed_shown = 1;
    }
    return self;
}

/* Tendo6 */
void angelicus_2(Actor *self) {
    g_angelicus_actor = (s32)self;
    if ((g_angelicus_end_step != 0) && (g_angelicus_changed_shown == 0)) {
        self->z = self->z + 0xa000;
        self->x += -0x60000;
        self->x += 0xc0000;
        self->z += 0x30000;
        g_angelicus_changed_shown = 1;
    }
    character_greet(self);
    actor_run_script(self, angelicus_2_scripts);
}

/* Disapear */
/* Disapear */
void angelicus_2_vanish(Actor *self) {
    self->scale_x -= 0x4cc;
    self->scale_y += 0x333;
    self->y -= 0x5000;
    if (self->scale_x < 0) {
        actor_remove(self);
    }
}

/* Toritori */
/* Toritori. Measures the distance to every item, and does nothing with it. */
void angelicus_2_look_at_items(Actor *self) {
    Actor *next;
    Actor *item;
    ActorInfo *info;
    item = &g_actors[15];
    do {
        info = actor_info(item);
        if ((info->item.id != 0) && !(item->flags & 0x200) && !(info->item.flags & 0x80)) {
            actor_distance(self, item);
        }
        next = item + 1;
        item = next;
    } while ((u32)next < (u32)&g_actors[65]);
}

/* TendoEvent */
/* TendoEvent. While it goes away it is drawn as a row of nine pictures, from small to large, with a gap that runs along it.
 * */
void angelicus_2_event(Actor *self) {
    u16 n, gap;
    s32 x, y, z;
    u32 size;
    x = self->x;
    y = self->y;
    z = self->z;
    if (g_angelicus_end_step < 2) {
        if (g_angelicus_end_step == 0) {
            actor_animate(self, (s32)angelicus_2_anim_1);
            return;
        }
        self->model = 0;
        self->flags |= 0x1000;
        if (my->moved == 0) {
            self->z += 0xa000;
            self->x -= 0x60000;
            self->y = -0x20000;
            my->moved = 1;
            x = self->x;
            y = self->y;
            z = self->z;
        }
        n = 0;
        my->gap++;
        if (my->gap >= 9) {
            my->gap = 0;
        }
        gap = my->gap;
        for (size = 0; size < 0xe66; size += 0x199) {
            self->scale_x = self->scale_y = size;
            self->x += size * 4;
            self->z += 0x1800;
            self->y = y - (0x14000 - size * 30);
            if (gap == n || gap + 2 == n) {
                if (n == 9) {
                    actor_animate(self, (s32)angelicus_2_anim_5);
                }
            } else {
                actor_animate(self, (s32)angelicus_2_anim_5);
            }
            n++;
        }
    } else {
        if (g_angelicus_end_step == 2) {
            g_angelicus_end_step = 3;
            self->model = &angelicus_body_2;
            self->flags &= ~0x1000;
            self->x += 0xc0000;
            self->y = -0xa000;
            self->z += 0x30000;
            self->dy = 0;
            x = self->x;
            y = self->y;
            z = self->z;
        } else {
            actor_set_state(self, 3);
        }
        actor_animate(self, (s32)angelicus_2_anim_2);
    }
    self->x = x;
    self->y = y;
    self->z = z;
}

