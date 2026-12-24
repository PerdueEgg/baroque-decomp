#include "creature.h"

/* The Tower, number 16. */

CREATURE(Tower, u8 dust_wait; u8 unused_59; u8 unused_5a; u8 flash_turn; union { struct { u8 left; u8 flash_wait; }; s8 left_signed; }; u16 unused_5e; union { u32 wait; struct { u8 turns; u8 rest; }; }; s32 back;)
#define my ((Tower *)self)

extern __declspec(data) u8 g_tower_picture[];
extern __declspec(data) Model g_tower_model;
extern __declspec(data) s32 *g_tower_scripts[];
extern __declspec(data) u8 g_face_flash_models[][0x1c];
extern __declspec(data) u8 g_face_flash_models_b[][0x1c];
extern __declspec(data) u16 g_face_flash_turns[];
extern __declspec(data) u8 g_dust_model[];
extern s32 actor_animate(Actor *actor, s32 list);
extern s32 map_object_at(Actor *actor);
Actor *tower_make(void);
void tower(Actor *self);
void tower_set_angle(Actor *self);
void tower_attack_begin(Actor *self);
void tower_wait_begin(Actor *self);
void tower_flip_begin(Actor *self);
void tower_faces_end(Actor *self);
void tower_rest(Actor *self);
void tower_show(Actor *self);
void tower_dust();
void tower_choose(Actor *self);
void tower_wait(Actor *self);
void tower_flip(Actor *self);
void tower_attack(Actor *self);
void tower_lightning();

/* The three numbers of a step: how many models, the first of them, and its picture. */
extern __declspec(data) struct { u16 count[1], model[1], picture[1]; } g_face_flash_steps;

EFFECT(Dust, s32 side; s32 fallen;)
EFFECT(FaceLightning, s32 step; s32 rounds; s32 other;)

/* TowerInit */
Actor *tower_make(void) {
    Actor *self = actor_add(tower, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x10);
    actor_reset_info(self);
    self->model = &g_tower_model;
    tower_set_angle(self);
    self->done[1] = 0;
    return self;
}

/* Tower */
void tower(Actor *self) {
    actor_run_script(self, g_tower_scripts);
}

/* Faces the player, but only along the corridor. SetAngle */
void tower_set_angle(Actor *self) {
    if ((map_object_at(self) & 0xff) == 0xec) {
        if (g_actors[0].z > self->z) {
            self->angle = 0;
        } else {
            self->angle = 0x800;
        }
    } else if (g_actors[0].x < self->x) {
        self->angle = 0xc00;
    } else {
        self->angle = 0x400;
    }
}

/* AT_initTower */
void tower_attack_begin(Actor *self) {
    self->turn.y = 0;
    self->wait = 10;
    my->left = (random_bits() & 3) + 3;
    my->flash_wait = 6;
    my->wait = 1;
    my->flash_turn = random_bits() & 7;
    sound_play(0xaa8c, 0, (s32)self);
}

/* Tw_init */
void tower_wait_begin(Actor *self) {
    my->back = 0;
}

/* Tw_init1 */
void tower_flip_begin(Actor *self) {
    my->turns = 8;
    my->rest = 0x14;
}

/* AT_end */
void tower_faces_end(Actor *self) {
    TURN_TO_PLAYER(self);
    self->turn.y = self->angle ^ my->back;
}

/* wait */
void tower_rest(Actor *self) {

    tower_show(self);
    if (--my->wait == 0) {
        actor_next_state(self);
    }
}

/* Tower_put */
void tower_show(Actor *self) {
    self->turn.y = self->angle ^ my->back;
    actor_animate(self, (s32)g_tower_picture);
}

/* Dust and stones that come down from it, and bounce once. hokori */
void tower_dust(Dust *self) {
    Vec3 at;
    Actor *owner = self->owner;
    s32 angle;
    if (owner->flags & 0x1000) {
        big_effect_clear(self);
        return;
    }
    if (!(self->state & STARTED)) {
        self->side = random_range(0, 0x64000) - 0x32000;
        self->at.y = -0x78000;
        self->turn.x = random_bits() & 0xff0;
        self->turn.y = random_bits() & 0xff0;
        self->turn.z = random_bits() & 0xff0;
        self->size.x = self->size.y = self->size.z = (random_bits() & 0xc00) + 0x1800;
        self->speed.y = (random_bits() & 0xe00) * 2 + 0x2800;
        self->state |= STARTED | MAY_END;
    }
    if (self->fallen == 0) {
        vector_turn(&at, self->side, 0, 0x6000, 0, 0, owner->angle);
        self->at.x = owner->x + at.x;
        self->at.z = owner->z + at.z;
        self->at.y += self->speed.y;
    } else {
        self->at.x += self->speed.x;
        self->at.z += self->speed.z;
        self->at.y += self->speed.y;
    }
    if (self->at.y > 0) {
        if (self->fallen == 0) {
            self->at.y = 0;
            self->speed.y = -0x3000;
            angle = owner->angle + ((random_bits() & 0x7f0) - 0x400);
            vector_turn(&at, (random_bits() & 0x3000) + 0x2000, 0, 0, 0, 0, angle);
            self->speed.x = at.x;
            self->speed.z = at.z;
            self->fallen++;
        } else {
            big_effect_clear(self);
            return;
        }
    } else {
        self->speed.y += 0x999;
    }
    thing_draw(self, 0, g_dust_model, &self->turn, &self->at, &self->size, 0, 0, 0, 0);
}

/* The player comes near: attack. Until then it shakes, and dust comes down. atc_checkTower */
void tower_choose(Actor *self) {
    if (!(self->flags & HELD) && actor_sees_near(self, g_actors, 0x82000, 0)) {
        actor_next_state(self);
        my->unused_59 = 0;
        return;
    }
    if (room_inside(self) == 0xffff) {
        if (--my->dust_wait == 0) {
            my->dust_wait = (random_bits() & 7) + 4;
            effect_add(self, tower_dust);
        }
    }
    if (self->y) {
        self->y = 0;
    } else if ((random_bits() & 3) == 0) {
        self->y = random_next() & 0x1c00;
    }
}

/* Tower_wait */
void tower_wait(Actor *self) {
    tower_set_angle(self);
    if ((actor_sees_near(self, g_actors, 0x82000, 0x1800) != 0) || (self->flags & 0x2700)) {
        actor_next_state(self);
    } else if (room_inside(self) != 0xffff) {
        actor_set_state(self, 3);
        my->back = 0x800;
    }
    tower_show(self);
}

/* Tower_flip */
void tower_flip(Actor *self) {
    Actor *target;
    s32 angle;
    if (my->turns) {
        self->turn.y = (self->turn.y + 0x100) & 0xff0;
        if (--my->turns == 0) {
            sound_play(0x1f00, 0, (s32)self);
        }
        if (my->turns == 4) {
            target = nearest_target(self, 0x82000, 0x1000, 0);
            if (target) {
                actor_set_attack(self, g_enemy_powers[22], 0);
                angle = direction_to(self, target) << 4;
                actor_hit(self, target, 0x10000, angle, 0x14000);
            }
        }
    } else {
        if (--my->rest == 0) {
            actor_next_state(self);
            my->back = 0x800;
            my->dust_wait = 2;
        }
    }
    actor_animate(self, (s32)g_tower_picture);
}

/* The flashes are given the address of "self" instead of the Tower itself: a slip in the original that does no harm, as
 * their owner and place are set right after. Tower_Attackm */
void tower_attack(Actor *self) {
    Actor *target;
    FaceLightning *flash;
    if (--self->wait == 0) {
        target = nearest_target(self, 0x82000, 0x7f00, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[21], 4);
            actor_hit(self, target, 0x82000, -0x1000, 0);
            self->wait = 20;
            my->left_signed -= 2;
            if (my->left_signed <= 0) {
                actor_next_state(self);
                self->wait = 0xffff;
            }
        } else {
            self->wait = 15;
            if (--my->left == 0) {
                actor_next_state(self);
                self->wait = 0xffff;
            }
        }
    } else if (--my->flash_wait == 0) {
        my->flash_wait = (random_bits() & 3) + 1;
        flash = (FaceLightning *)big_effect_add((Actor *)&self, tower_lightning);
        if (flash) {
            flash->at.x = self->x;
            flash->at.z = self->z;
            flash->step = self->angle;
            flash->owner = self;
            flash->rounds = my->flash_turn;
            my->flash_turn = (my->flash_turn + 1) & 7;
        }
    }
}

/* Lightning before one of its faces. Face_Thunder */
void tower_lightning(FaceLightning *self) {
    u16 model, count, picture, n;
    if (!(self->state & STARTED)) {
        self->at.x += fixed_mul_cos_sin(0x5000, 0, self->step);
        self->at.z += fixed_mul_cos_cos(0x5000, 0, self->step);
        self->size.x = self->size.y = self->size.z = 0x14cc;
        self->turn.z = g_face_flash_turns[self->rounds] << 4;
        self->at.y = -0x3c000;
        self->step = 0;
        self->rounds = 2;
        self->other = random_bits() & 1;
        self->state |= STARTED;
    }
    count = g_face_flash_steps.count[self->step];
    model = g_face_flash_steps.model[self->step];
    picture = g_face_flash_steps.picture[self->step];
    for (n = 0; n < count; n++) {
        if (self->other) {
            thing_draw(self, 0, g_face_flash_models[model], &self->turn, &self->at, &self->size, picture + 0x31, 1, 0, 0);
        } else {
            thing_draw(self, 0, g_face_flash_models_b[model], &self->turn, &self->at, &self->size, picture + 0x31, 1, 0, 0);
        }
        model++;
        picture++;
    }
    if (self->step == 15) {
        if (--self->rounds == 0) {
            big_effect_clear(self);
            return;
        }
        self->other ^= 1;
        self->step = 0;
        return;
    }
    self->step += 3;
}
