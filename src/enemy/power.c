#include "creature.h"

/* Strength, number 8 ("Power" in the original source). It walks up to the player and lets lightning strike in front of it,
 * and sends a row of hearts through the room. */

CREATURE(Power, u8 wait; u8 next; u8 count; u8 hearts; u8 beat; u8 pause; u8 beats;)
#define my ((Power *)self)

extern __declspec(data) Model g_power_model;
extern __declspec(data) s32 *g_power_scripts[];
extern __declspec(data) void *g_power_body[];
/* Three numbers for each step, and the steps go up by three. */
extern __declspec(data) struct { u16 count[1], model[1], picture[1]; } g_lightning_steps;
extern __declspec(data) u8 g_heart_model[];
extern __declspec(data) u16 g_heart_heights[];
extern __declspec(data) s16 g_heart_places[];
extern __declspec(data) u8 g_howl_models[][0x1c];
extern u16 g_frame_count, g_turn_count;
void power(Actor *self);
void power_lightning();
void power_heart();

/* PowerInit */
Actor *power_make(void) {
    Actor *self = actor_add(power, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 8);
    actor_reset_info(self);
    self->model = &g_power_model;
    return self;
}

/* Power */
void power(Actor *self) {
    actor_run_script(self, g_power_scripts);
}

/* One of the two flashes of lightning, left and right of it. Baku_Thunder */
EFFECT(Lightning, s32 step; s32 rounds; s32 side; s32 rise;)
void power_lightning(Lightning *self) {
    Vec3 way;
    Actor *owner;
    u16 model, picture, count, n;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x1800;
        self->step = 0;
        if (self->rise > 0) {
            self->rounds = 3;
            self->at.y = -0x19000 - (random_next() & 0x7000);
            if (self->side == 0) {
                self->turn.z = -0x200;
                self->speed.x = 0x4000;
                self->speed.y = -0x6800;
            } else {
                self->turn.z = -0x600;
                self->speed.x = -0x4000;
                self->speed.y = 0x6800;
            }
        } else {
            self->rounds = 2;
            self->at.y = -0x32000 - (random_next() & 0x7000);
            if (self->side == 0) {
                self->turn.z = 0x400;
                self->speed.x = -0x8000;
                self->speed.y = -0x4cc;
            } else {
                self->turn.z = 0x400;
                self->speed.x = 0x8000;
                self->speed.y = 0x4cc;
            }
        }
        self->state |= STARTED | MAY_END;
    }
    owner = self->owner;
    vector_turn(&way, self->speed.x, 0, 0, 0, 0, g_shake_angle);
    self->at.x = owner->x + way.x;
    self->at.z = owner->z + way.z;
    count = g_lightning_steps.count[self->step];
    model = g_lightning_steps.model[self->step];
    picture = g_lightning_steps.picture[self->step];
    for (n = 0; n < count; n++) {
        thing_draw(self, 0, g_howl_models[model], &self->turn, &self->at, &self->size, picture + 0x31, 1, 0, 0);
        model++;
        picture++;
    }
    if (self->step == 15) {
        if (--self->rounds == 0) {
            big_effect_clear(self);
            return;
        }
        self->at.y += self->rise;
        self->speed.x += self->speed.y;
        self->step = 0;
        return;
    }
    self->step += 3;
}

/* Two flashes come down before it strikes. AT_initPower */
void power_charge(Actor *self) {
    Lightning *flash;
    my->wait = 12;
    flash = (Lightning *)big_effect_add(self, power_lightning);
    if (flash) {
        flash->side = 0;
        flash->rise = -0xa000;
    }
    flash = (Lightning *)big_effect_add(self, power_lightning);
    if (flash) {
        flash->side = 1;
        flash->rise = -0xa000;
    }
}

/* AT_init1Power */
void power_beam_begin(Actor *self) {
    my->wait = 17;
    my->next = 1;
    my->count = 0;
    my->hearts = 20;
    my->beat = 1;
    my->pause = 15;
    my->beats = 10;
}

/* Put_Body */
void power_show(Actor *self) {
    sprite_animate(self, g_power_body, 0x4008);
}

/* What next: the hearts, now and then, or the lightning, when the player is near. HandanPower */
void power_choose(Actor *self) {
    if (self->flags & HELD) {
        return;
    }
    if (my->wait) {
        my->wait--;
    } else {
        if ((u16)(random_bits() & 15) == 7 && player_in_way(self) == 0) {
            actor_set_state(self, 4);
        } else if (actor_sees_near(self, g_actors, 0x78000, 0x2800)) {
            if (player_in_way(self) == 0) {
                actor_next_state(self);
            } else {
                my->wait = 30;
            }
        }
    }
}

/* Is the player there? findPower */
void power_find(Actor *self) {
    s32 room;
    if (self->flags & 0x2100) {
        actor_next_state(self);
        return;
    }
    if ((g_frame_count & 1) != (g_turn_count & 1)) {
        room = map_room_at(self) & 0xffff;
        if (room == map_room_at(g_actors) || actor_distance(self, g_actors) < 0x180000) {
            actor_next_state(self);
        }
    }
}

/* Chece_Init */
void power_walk_begin(Actor *self) {
    my->wait = 0;
}

/* The lightning strikes. AttackmPower */
void power_strike(Actor *self) {
    Actor *target;
    Lightning *flash;
    TURN_TO_PLAYER(self);
    if (--my->wait == 0) {
        target = nearest_target(self, 0x78000, 0x3000, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[8], 4);
            actor_hit(self, target, 0x78000, -0x1000, 0);
        }
        flash = (Lightning *)big_effect_add(self, power_lightning);
        if (flash) {
            flash->side = 0;
            flash->rise = 0xa000;
        }
        flash = (Lightning *)big_effect_add(self, power_lightning);
        if (flash) {
            flash->side = 1;
            flash->rise = 0xa000;
        }
    } else if (my->wait == 2) {
        sound_play(0xaa6a, 0, (s32)self);
    }
    if (my->wait < 4) {
        actor_walk_to(self, g_actors, 0x6000, 0x18);
    }
}

/* The heart beats, faster and faster, and the hearts fly. Heart_Beam */
void power_beam(Actor *self) {
    BigEffect *heart;
    Actor *target;
    if (my->beats) {
        if (--my->beat == 0) {
            my->beats--;
            sound_play(0x1700, 0, (s32)self);
            my->beat = my->pause;
            if (my->pause != 5) {
                my->pause -= 2;
            }
        }
    }
    if (my->hearts) {
        if (my->wait == 0) {
            if (--my->next == 0) {
                my->next = 2;
                my->hearts--;
                TURN_TO_PLAYER(self);
                heart = big_effect_add(self, power_heart);
                if (heart) {
                    heart->x = self->x;
                    heart->z = self->z;
                    ((Effect *)heart)->turn.y = self->angle;
                    heart->count = my->count;
                    my->count = (my->count + 1) & 7;
                }
                if (my->hearts == 8) {
                    target = g_actors;
                    do {
                        target = first_within(self, target, 0xc8000, 0);
                        if (target == 0 || target->flags & IN_LUST) {
                            break;
                        }
                        actor_set_attack(self, g_enemy_powers[8], CAUSES(IN_LUST));
                        actor_hit(self, target, 0xc8000, -0x1000, 0);
                    } while (++target != &g_actors[15]);
                }
            }
        } else {
            my->wait--;
        }
    }
}

/* Two drops that fly in an arc from it. left = where they start. Heart */
EFFECT(Heart, s32 left; s32 left2; Vec3 speed2; Vec3 at2;)
void power_heart(Heart *self) {
    Vec3 pos;
    s32 speed;
    s32 angle;
    u16 shown;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0xb33;
        self->at2.y = self->at.y = (g_heart_heights[self->left] << 8) - 0x38000;
        self->at2.x = self->at.x = self->at.x + fixed_mul_cos_sin(g_heart_places[self->left] << 8, 0, self->turn.y);
        self->at2.z = self->at.z = self->at.z + fixed_mul_cos_cos(g_heart_places[self->left] << 8, 0, self->turn.y);
        angle = (random_next() & 0x1f0) - 0x100;
        angle = (self->turn.y + angle) & 0xff0;
        speed = (random_next() & 0x3c00) + 0x6000;
        self->speed.x = fixed_mul_cos_sin(speed, 0, angle);
        self->speed.z = fixed_mul_cos_cos(speed, 0, angle);
        self->speed.y = -(random_next() & 0x1800) - 0x2333;
        angle = (random_next() & 0x1f0) - 0x100;
        angle = (self->turn.y + angle) & 0xff0;
        speed = (random_next() & 0x1700) + 0x3800;
        self->speed2.x = fixed_mul_cos_sin(speed, 0, angle);
        self->speed2.z = fixed_mul_cos_cos(speed, 0, angle);
        self->speed2.y = -(random_next() & 0x1800) - 0x2333;
        self->left = (random_bits() & 3) + 1;
        self->left2 = (random_bits() & 3) + 1;
        self->turn.y = 0;
        self->state |= STARTED | MAY_END;
    }
    shown = 0;
    if (self->left) {
        shown++;
        self->at.x += self->speed.x;
        self->at.y += self->speed.y;
        self->at.z += self->speed.z;
        self->speed.y += 0x4cc;
        if (self->state & 2) {
            thing_draw(self, 0, g_heart_model, &self->turn, &self->at, &self->size, 0, 0, 0, 0);
        }
        if (self->at.y > -0x38000) {
            self->left--;
        }
    }
    if (self->left2) {
        shown++;
        pos.x = self->at2.x += self->speed2.x;
        pos.y = self->at2.y += self->speed2.y;
        pos.z = self->at2.z += self->speed2.z;
        self->speed2.y += 0x4cc;
        if (!(self->state & 2)) {
            thing_draw(self, 0, g_heart_model, &self->turn, &pos, &self->size, 0, 0, 0, 0);
        }
        if (self->at2.y > -0x30000) {
            self->left2--;
        }
    }
    self->state ^= 2;
    if (shown == 0) {
        big_effect_clear(self);
    }
}
