#include "creature.h"

/* The Lovers, number 6 ("Lover" in the original source). They look for company, first of all the player's; then they fly at the
 * player, embrace him and drink from him. While they do, a dummy marks the place that they came from, and keeps the player from
 * looking elsewhere; afterwards they go back to it. */

CREATURE(Lovers, u8 count; u8 wait; u8 pause; u8 provoked; union { struct { u8 drop_wait; u8 drop; }; u32 speed; s32 angle; };
    u16 room; u8 keys; u8 key_changes; u8 cry; u8 let_go; u8 tired; u8 pad67; Actor *target;)
#define my ((Lovers *)self)
/* The dummy */
CREATURE(LoversDummy, s32 x; s32 z; s32 angle; u8 holds; u8 pad65; u16 player_angle; Actor *lovers;)
#define NO_TARGET ((Actor *)-0x1000)

extern __declspec(data) Model g_lovers_model;
extern __declspec(data) s32 *g_lovers_scripts[];
extern __declspec(data) s16 g_lovers_drop_places[];
extern __declspec(data) u8 g_lovers_splash_model[];
extern __declspec(data) s16 g_lovers_splash_angles[];
extern __declspec(data) u16 g_lovers_splash_heights[];
extern __declspec(data) u8 g_footprint_model[];
typedef struct { u16 n[4]; } Counts;
extern __declspec(data) Counts g_lovers_counts;
extern __declspec(data) Pad g_pad;
void lovers(Actor *self);
void lovers_attack_begin(Actor *self);
void lovers_dummy(Actor *self);
void lovers_drop();
void lovers_splash();

EFFECT(LoversSplash, s32 picture; s32 which; s32 pad64; s32 delay; s32 pad6c[2]; Actor *from; s32 angle;)

/* LoverInit */
Actor *lovers_make(void) {
    Actor *self = actor_add(lovers, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 6);
    actor_reset_info(self);
    self->model = &g_lovers_model;
    self->flags |= 0x20;
    self->own64 = 0;
    self->own68 = 0;
    return self;
}

void lovers(Actor *self) {
    actor_run_script(self, g_lovers_scripts);
}

/* Who is there? 1 = the player, 0x10 = other creatures. move_init */
void lovers_look(Actor *self) {
    s32 nearest = 1000 << 12;
    u16 who = 0;
    Actor *found = 0;
    Actor *a = g_actors;
    ActorInfo *info;
    s32 distance;
    u16 room;
    if (self->flags & 0x2100) {
        my->provoked = 1;
    }
    room = room_inside(self);
    do {
        if (self != a && a->model && !(a->flags & 0x1000) && actor_kind(a) < 50
            && (room == room_inside(a) || actor_distance(self, a) < 0x100000)) {
            if (a == g_actors) {
                who |= 1;
                found = a;
            } else {
                info = actor_info(a);
                if (info->id || info->item.id == 0) {
                    who |= 0x10;
                    distance = actor_distance(self, a);
                    if (distance < nearest) {
                        nearest = distance;
                        found = a;
                    }
                }
            }
        }
    } while (++a < &g_actors[15]);
    switch (who) {
    case 0x11:
        if (my->target != g_actors) {
            my->target = g_actors;
            actor_set_state(self, 1);
        }
        break;
    case 0x10:
        if (my->target != found) {
            my->target = found;
            actor_set_state(self, 1);
        }
        break;
    case 1:
        if (my->provoked || actor_distance(self, g_actors) < 0x100000) {
            my->target = g_actors;
            actor_set_state(self, 1);
        } else if (my->target != NO_TARGET) {
            my->target = NO_TARGET;
            actor_set_state(self, 2);
        }
        break;
    default:
        if (my->provoked) {
            my->target = g_actors;
            actor_set_state(self, 1);
        } else if (actor_distance(self, g_actors) < 0x500000) {
            my->target = NO_TARGET;
            actor_set_state(self, 2);
        } else if (actor_info(self)->state) {
            actor_set_state(self, 0);
        }
        break;
    }
}

/* chaceLover */
void lovers_chase(Actor *self) {
    ActorInfo *info;
    Actor *target;
    s32 room;
    if (my->target) {
        if (my->target == g_actors) {
            actor_walk_to(self, my->target, 0x2000, 0x40);
            if (self->flags & HELD) {
                return;
            }
            if (my->tired) {
                my->tired--;
            } else if (actor_sees_near(self, g_actors, 0x8c000, 0x1800)) {
                lovers_attack_begin(self);
                return;
            }
        } else {
            target = (Actor *)(u32)my->target;
            if (target->model && !(target->flags & 0x1000) && actor_kind(target) < 50) {
                info = actor_info(target);
                if (target->model && info->id == 0 && info->item.id) {
                    my->target = 0;
                } else {
                    actor_walk_to(self, my->target, 0x2000, 0x40);
                    if (self->flags & HELD) {
                        return;
                    }
                }
            } else {
                my->target = 0;
            }
        }
    }
    if (my->target == g_actors) {
        lovers_look(self);
    } else {
        room = room_inside(self);
        if (room == room_inside(g_actors) || actor_distance(self, g_actors) < 0x500000) {
            lovers_look(self);
        }
    }
}

/* Leaves the dummy behind and flies at the player. If there is no room for the dummy, somebody far away has to go.
 * AT_init_LOVE */
void lovers_attack_begin(Actor *self) {
    Actor *a;
    u16 room;
    u16 id;
    ActorInfo *info;
    Actor *dummy = actor_add(lovers_dummy, 1, 0);
    if (dummy) {
        my->wait = 1;
        id = actor_info(self)->id;
        info = actor_info(dummy);
        info->id = id;
        info->hp = 999;
        info->defence_more = 999;
        dummy->x = self->x;
        dummy->z = self->z;
        dummy->model = &g_lovers_model;
        ((LoversDummy *)dummy)->lovers = self;
        dummy->flags |= 0x1000;
        ((LoversDummy *)dummy)->x = self->x - g_actors[0].x;
        ((LoversDummy *)dummy)->z = self->z - g_actors[0].z;
        ((LoversDummy *)dummy)->angle = g_shake_angle;
        ((LoversDummy *)dummy)->holds = 0;
        ((LoversDummy *)dummy)->player_angle = g_actors[0].angle >> 4;
        dummy->angle = g_shake_angle;
        my->target = dummy;
        TURN_TO_PLAYER(self);
        actor_set_speed(0xa000, 0, self->angle, self);
        my->count = 18;
        my->pause = 0;
        if (self->flags & EXHAUSTED) {
            my->speed = 0x4000;
        } else {
            my->speed = 0xa000;
        }
        sound_play(0x1502, 0, (s32)self);
        actor_set_state(self, 3);
        my->room = room_inside(self);
        return;
    }
    a = &g_actors[1];
    room = room_inside(self);
    do {
        if (self != a && room != room_inside(a) && !(a->flags & 0x1000) && a->model && actor_kind(a) < 50
            && actor_distance(self, a) > 0x300000) {
            actor_remove(a);
            return;
        }
    } while (++a < &g_actors[15]);
}

/* esc */
void lovers_escape(Actor *self) {
    actor_flee(self, g_actors, 0x2000, 0x40);
    lovers_look(self);
}

/* The dummy: the player keeps looking its way while they hold him. */
void lovers_dummy(Actor *self) {
    if (((LoversDummy *)self)->lovers->flags & 0x1000) {
        actor_remove(self);
        return;
    }
    if (((LoversDummy *)self)->holds) {
        g_shake_angle = self->angle;
    }
}

/* Gives up when they have got out of the room and far away. Hisyo_Check */
s32 lovers_lost(Actor *self) {
    u16 room = my->room;
    if (room != room_inside(self) && actor_distance(self, my->target) > 0x100000) {
        actor_remove(my->target);
        my->pause = 0;
        actor_set_state(self, 0);
        self->turn.z = 0;
        return 1;
    }
    return 0;
}

/* Flies at the player. Woo */
void lovers_fly(Actor *self) {
    Counts counts = g_lovers_counts;
    Actor *hit;
    LoversDummy *dummy;
    if (lovers_lost(self)) {
        return;
    }
    if (my->wait) {
        if (my->pause == 0) {
            TURN_TO_PLAYER(self);
        }
        my->pause ^= 1;
        actor_set_speed(my->speed, 0, self->angle, self);
        if (contact_room_level(self)) {
            my->pause = 0;
            actor_set_state(self, 5);
            my->tired = 60;
            return;
        }
        hit = contact_any(self, g_actors, 1);
        if (hit == 0 || hit == my->target || hit == g_actors) {
            actor_move(self);
        } else {
            my->pause = 0;
            actor_set_state(self, 5);
            return;
        }
        my->speed -= 0x333;
        if (actor_distance(self, g_actors) < 0x1e000) {
            my->count = counts.n[random_bits() & 3] + 2;
            my->wait = 6;
            my->pause = 0;
            self->dx = self->x - g_actors[0].x;
            self->dz = self->z - g_actors[0].z;
            my->angle = g_actors[0].angle;
            my->cry = 4;
            my->let_go = 0;
            actor_next_state(self);
            dummy = (LoversDummy *)my->target;
            do {
                dummy->holds = 1;
            } while (0);
            self->model = &g_lovers_model;
            sound_play(0x1501, 0, (s32)self);
            *(u16 *)&my->keys = 0;
            return;
        }
        if (--my->count == 0) {
            self->model = &g_lovers_model;
            if (actor_distance(self, g_actors) < 0x50000) {
                my->pause = 0;
                actor_set_state(self, 5);
            } else {
                actor_set_state(self, 6);
                actor_remove(my->target);
            }
        }
        self->turn.z = (random_next() & 0x70) - 0x40;
    } else {
        self->turn.z = (random_next() & 0x70) - 0x40;
    }
}

/* Hanare_init */
void lovers_part_begin(Actor *self) {
    ((LoversDummy *)my->target)->holds = 0;
    self->turn.z = 0;
    actor_set_speed(0x4000, 0, direction_to(self, my->target) << 4, self);
    my->count = 0;
    my->wait = 10;
    my->drop_wait = 1;
    my->drop = 0;
}

/* A drop of blood that falls from them and leaves a spot. */
EFFECT(LoversDrop, s32 step; s32 side; s32 look; s32 pad68[2]; s32 which; s32 pad74; Actor *from;)
void lovers_drop(LoversDrop *self) {
    Vec3 way;
    Actor *from;
    if (!(self->state & STARTED)) {
        self->size.x = 0x166;
        self->size.y = self->size.z = 0x200;
        self->at.y = (random_next() & 0x7000) - 0x2c000;
        self->turn.z = 0x800;
        self->side = g_lovers_drop_places[self->which] << 12;
        self->look = (random_bits() & 1) + 1;
        self->step = 0;
        self->state |= STARTED | MAY_END;
    }
    switch (self->step) {
    case 0: /* hangs down and gets longer */
        from = self->from;
        self->at.x = from->x + fixed_mul_cos_sin(0x2000, 0, from->scale_x ^ 0x800);
        self->at.z = from->z + fixed_mul_cos_cos(0x2000, 0, from->scale_x ^ 0x800);
        vector_turn(&way, self->side, 0, 0, 0, 0, from->scale_x ^ 0x800);
        self->at.x += way.x;
        self->at.z += way.z;
        self->size.y += 0x99;
        if (self->size.y > 0x500) {
            self->step = 1;
        }
        break;
    case 1: /* falls */
        self->speed.y += 0x666;
        self->at.y += self->speed.y;
        if (self->at.y > 0) {
            self->turn.x = 0x400;
            self->size.x = self->size.y = ((random_next() & 0x1700) >> 3) + 0x300;
            self->at.y = 0;
            self->step = 2;
            self->side = 20;
            self->look = random_bits() & 8;
        }
        break;
    case 2: /* lies there, and dries up */
        if (self->side == 0) {
            self->size.x = self->size.y -= 0x99;
            if (self->size.y <= 0) {
                big_effect_clear(self);
                return;
            }
        } else {
            self->side--;
        }
        break;
    }
    thing_draw(self, 0, g_footprint_model, &self->turn, &self->at, &self->size, self->look + 0x20, 2, 0, 0);
}

/* Back to where the dummy is. Hanare */
void lovers_part(Actor *self) {
    LoversDrop *drop;
    Actor *dummy;
    if (lovers_lost(self)) {
        return;
    }
    if (actor_distance(self, my->target) < 0x7000) {
        dummy = my->target;
        self->x = dummy->x;
        self->z = dummy->z;
        actor_remove(dummy);
        TURN_TO_PLAYER(self);
        actor_next_state(self);
        return;
    }
    actor_move(self);
    actor_set_speed(0x4000, 0, direction_to(self, my->target) << 4, self);
    if (my->pause && --my->drop_wait == 0) {
        my->drop_wait = (random_bits() & 3) + 3;
        drop = (LoversDrop *)big_effect_add(self, lovers_drop);
        if (drop) {
            drop->from = self;
            drop->which = my->drop;
            my->drop = (my->drop + 1) & 3;
        }
    }
}

/* Stop_init */
void lovers_stop_begin(Actor *self) {
    self->turn.z = 0;
    my->count = 25;
}

/* Holds the player and bites. Pushing the pad about shakes them off after 25 changes; so does hurting them, half of the
 * time. */
void lovers_embrace(Actor *self) {
    Vec3 way;
    Actor *target;
    LoversSplash *splash;
    u16 n;
    s32 which;
    u8 keys;
    if (--my->cry == 0) {
        sound_play(0xaa83, 0, (s32)self);
    }
    keys = (g_pad.held & 0xf000) >> 12;
    if (my->keys != keys) {
        my->keys = keys;
        if (++my->key_changes > 24) {
            my->let_go = 0xff;
        }
    }
    if (self->flags & HELD) {
        my->let_go = 0xff;
    } else if (self->flags & 0x100) {
        if (my->let_go == 0) {
            if ((u16)(random_bits() & 7) & 1) {
                my->let_go = 0xff;
            } else {
                my->let_go = 1;
            }
        }
    } else if (my->let_go == 1) {
        my->let_go = 0;
    }
    self->turn.z = (random_next() & 0x70) - 0x40;
    self->x = g_actors[0].x + fixed_mul_cos_sin(0x4000, 0, g_actors[0].angle);
    self->z = g_actors[0].z + fixed_mul_cos_cos(0x4000, 0, g_actors[0].angle);
    vector_turn(&way, self->dx, 0, self->dz, 0, 0, g_actors[0].angle - (u32)my->angle);
    self->x += way.x;
    self->z += way.z;
    if (my->pause) {
        if (--my->pause == 0) {
            if (my->count == 0 || my->let_go == 0xff) {
                my->pause = 1;
                actor_next_state(self);
            } else {
                my->wait = 6;
                actor_set_state(self, 4);
                my->cry = 4;
            }
        }
    } else if (--my->wait == 0) {
        my->count--;
        my->pause = 14;
        TURN_TO_PLAYER(self);
        target = nearest_target(self, 0x8c000, 0x2000, 0);
        if (target) {
            actor_set_attack(self, g_enemy_powers[6], 0);
            actor_hit(self, target, 0x8c000, -0x1000, 0);
            which = (u16)(random_bits() & 7);
            for (n = 0; n < 8; n++) {
                splash = (LoversSplash *)big_effect_add(self, lovers_splash);
                if (splash == 0) {
                    break;
                }
                splash->from = self;
                splash->angle = self->angle;
                splash->delay = n / 2;
                splash->which = which;
                which = (u16)((which + 1) & 7);
            }
        }
    }
}

/* Blood that spurts from the bite. */
void lovers_splash(LoversSplash *self) {
    Actor *from;
    s32 speed, turn;
    if (!(self->state & STARTED)) {
        self->size.x = self->size.y = self->size.z = 0x2800;
        from = self->from;
        self->at.x = from->x + fixed_mul_cos_sin(0x2000, 0, self->angle);
        self->at.z = from->z + fixed_mul_cos_cos(0x2000, 0, self->angle);
        self->at.y = (g_lovers_splash_heights[self->which] << 16) - 0x32000;
        self->turn.z = 0xac0;
        turn = g_lovers_splash_angles[self->which] << 4;
        speed = (random_next() & 0x1700) + 0x2000;
        self->speed.x = fixed_mul_cos_sin(speed, 0, self->angle - turn);
        self->speed.z = fixed_mul_cos_cos(speed, 0, self->angle - turn);
        self->speed.y = -0x2000 - (random_next() & 0x1700);
        self->picture = 5;
        self->which = 3;
        self->state |= STARTED | MAY_END;
    }
    if (self->delay) {
        self->delay--;
        return;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    self->speed.y += 0x800;
    thing_draw(self, 0, g_lovers_splash_model, &self->turn, &self->at, &self->size, self->picture, 0, 0, 0);
    if (--self->which == 0) {
        self->which = 3;
        if (++self->picture == 8) {
            big_effect_clear(self);
        }
    }
}
