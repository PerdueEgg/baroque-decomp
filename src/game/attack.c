#include "effect.h"

/* The player's attacks, and what is to be seen of them. */

extern s32 g_heard;                                  /* 0x1c: the attack that has just started: which of its brands work */
extern __declspec(data) u8 g_brand;                  /* the brand on the player */
extern Actor *g_quake_actor;
extern u16 g_quake_time;                                  /* the camera shakes: frames left */
extern void sound_play(s32 id, s32 a1, s32 a2);
extern s32 actor_hit(Actor *from, Actor *to, s32 reach, s16 angle, s32 speed);
extern void actor_set_attack(Actor *actor, u16 power, u16 a2);
extern void player_attack(void);
extern s32 weapon_kinds(void);
extern __declspec(data) Model g_swing_shape;
extern __declspec(data) s32 g_splinter_speeds[];
extern __declspec(data) u16 g_pillar_pictures[];
extern __declspec(data) s16 g_attack_places[][3];
extern __declspec(data) u16 g_swing_steps[];
extern __declspec(data) s32 g_drift_speeds[8];
extern __declspec(data) s32 g_drop_sizes[8];
extern __declspec(data) struct { s32 side, up; } g_drop_places[4];
extern __declspec(data) s32 g_drop_speeds[4];
extern __declspec(data) u8 g_swing_models[][0x1c], g_drift_model[], g_puff_model[], g_drop_model[];
extern __declspec(data) u8 g_splinter_small[], g_splinter_big[], g_sparkle_model[], g_pillar_colors[], g_pillar_model[], g_light_model[], g_spike_model[];

extern u16 g_blows_left;                                  /* how many of three blows are still going on */
extern __declspec(data) s16 g_contact_angle;                 /* the wall that was hit: how it stands to the thing that flies, */
extern __declspec(data) s32 g_contact_distance;                 /* and how far there is left */
extern __declspec(data) Model g_shot_shape;
extern __declspec(data) void *g_shot_models[4], *g_chip_models[4];
extern __declspec(data) u16 g_shot_pictures[4], g_fire_pictures[4];
extern __declspec(data) s32 g_fire_places[4];
extern __declspec(data) u8 g_fire_model[];
extern s32 g_fire_colors;
extern __declspec(data) ImagePlace g_image_places[];
extern __declspec(data) s32 g_shrink_buffer[];          /* 0x8010a520 */
extern s32 direction_to(Actor *from, Actor *to);
extern Actor *contact_any(Actor *actor, Actor *from, s32 a2);
extern s32 StoreImage(RECT *area, void *data);
void swing(Actor *self);
void light();
void streak();
void chips();
void blade();
void howl_ring();

/* With bare hands. */
void punch(Actor *self) {
    SmallEffect *hit;
    if (!(self->own6c & 1)) {
        self->own6c |= 1;
        sound_play(0x102, 0, 0);
        self->step = 2;
    }
    self->step--;
    if (self->step == 0) {
        player_attack();
        self->model = &g_swing_shape;
        self->x = g_player.x;
        self->y = g_player.y;
        self->z = g_player.z;
        actor_set_speed(0x40000, 0, g_shake_angle, self);
        hit = wall_hit(self);
        if (hit) {
            hit->flags |= 0x100;
        }
        g_player.flags &= ~0x40;
        actor_remove(self);
    }
}

/* How a blow with this weapon looks and what it may do: high half = how strong, low half = which effects. */
s32 weapon_look(void) {
    u16 id, looks, strength;
    if (g_weapon == 0x1313) {
        id = 0x113;
        looks = 0x10;
    } else {
        switch (g_weapon) {
        case 15:
            looks = 2;
            break;
        case 17:
            looks = 0x100;
            break;
        case 21:
            looks = 0x4000;
            break;
        case 16:
            looks = 0x8000;
            break;
        default:
            looks = 0;
            break;
        }
        id = g_weapon | SWORD;
    }
    strength = item_info(id)->values[4];
    if (g_weapon == 20 && g_hp < g_hp_max / 3) {
        strength = 7;
    }
    if (weapon_kinds() & 0x10000) {
        strength += 2;
    }
    if (g_brand == 14) {
        looks |= 2;
    } else if (g_brand == 15) {
        looks |= 0x8000;
    } else if (g_brand == 16) {
        looks |= 0x100;
    }
    g_heard &= ~0x1c;
    if (looks & 0x100) {
        if (random_range(0, 5) == 0) {
            g_heard |= 4;
        } else {
            looks &= ~0x100;
        }
    }
    if (looks & 0x8000) {
        if (random_range(0, 3) == 0) {
            g_heard |= 0x10;
        } else {
            looks &= ~0x8000;
        }
    }
    if (g_weapon == 13 || g_brand == 13) {
        if (random_range(0, 2) == 0) {
            g_heard |= 8;
        }
    }
    if ((g_player.flags & IN_LUST) && g_brand == 20) {
        strength = 7;
    }
    if (strength > 7) {
        strength = 7;
    }
    return strength << 16 | looks;
}

/* Two bits that are knocked off, each flying its own way and bouncing once. */
EFFECT(Splinters, s32 angle; s32 spin; Vec3 way_a; Vec3 way_b;)
void splinters(Splinters *self) {
    Vec3 scale, at;
    s32 angle;
    u16 left = 0;
    if (!(self->state & STARTED)) {
        self->size.x = 0x1333;
        self->size.y = 0x800;
        angle = (self->angle + (random_bits() & 0x7f0)) & 0xff0;
        self->speed.x = fixed_mul_cos_sin(0x1800, 0, angle);
        self->speed.z = fixed_mul_cos_cos(0x1800, 0, angle);
        self->speed.y = g_splinter_speeds[self->spin];
        self->angle = self->turn.z;
        self->turn.z = random_bits() & 0xff0;
        self->spin = (random_bits() & 0xf0) + 0x60;
        self->way_a.x = self->way_a.y = self->way_a.z = self->way_b.x = self->way_b.y = self->way_b.z = 0;
        self->size.z = -0x2000 - (random_bits() & 0x1e00);
        if (self->at.y > -0x1000) {
            self->at.y = -0x1000;
        }
        self->state |= STARTED | MAY_END;
    }
    self->way_a.x += self->speed.x;
    self->way_a.y += self->speed.y;
    self->way_a.z += self->speed.z;
    at.x = self->at.x + self->way_a.x;
    at.y = self->at.y + self->way_a.y;
    at.z = self->at.z + self->way_a.z;
    if (at.y >= 0 && !(self->state & 2)) {
        self->way_a.y = -self->at.y + 0x1000;
        self->speed.y = -(self->speed.y / 2);
        self->state |= 2;
    }
    if (at.y < 0) {
        self->speed.y += 0xb33;
        self->turn.x += self->spin;
        if (!(self->state & 4)) {
            scale.x = scale.y = scale.z = self->size.x;
            thing_draw(self, 0, g_splinter_small, &self->turn, &at, &scale, 0, 0, 0, 0);
        }
        if (self->state & 2) {
            self->state ^= 4;
        }
        left++;
    }
    self->way_b.x -= self->speed.x;
    self->way_b.y += self->size.z;
    self->way_b.z -= self->speed.z;
    at.x = self->at.x + self->way_b.x;
    at.y = self->at.y + self->way_b.y;
    at.z = self->at.z + self->way_b.z;
    if (at.y >= 0 && !(self->state & 8)) {
        self->way_b.y = -self->at.y + 0x1000;
        self->size.z = -(self->size.z / 2);
        self->state |= 8;
    }
    if (at.y < 0) {
        self->size.z += 0xb33;
        scale.x = scale.y = scale.z = self->size.y;
        if (!(self->state & 0x10)) {
            thing_draw(self, 0, g_splinter_big, &self->turn, &at, &scale, 0, 0, 0, 0);
        }
        if (self->state & 8) {
            self->state ^= 0x10;
        }
    }
    if (left == 0) {
        big_effect_clear(self);
    }
}

/* Rises in front of the player. */
EFFECT(Rising, s32 angle;)
void rising(Rising *self) {
    Vec3 way;
    s32 angle;
    if (!(self->state & STARTED)) {
        self->at.y = -0x23000;
        self->size.x = self->size.y = self->size.z = (random_bits() & 0xc0) + 0x600;
        self->turn.z = random_next() & 0xf80;
        self->speed.y = (random_next() & 0x1c000) + 0x1800;
        self->angle = random_next() & 0x3f0;
        self->state |= STARTED;
    }
    angle = g_player.angle - 0x200;
    angle += self->angle;
    vector_turn(&way, 0, 0, 0x20000, 0, 0, angle);
    self->at.x = way.x + g_player.x;
    self->at.z = way.z + g_player.z;
    thing_draw(self, 0, g_sparkle_model, &self->turn, &self->at, &self->size, 0x43, 4, 0, 0);
    self->turn.z += 0x80;
    self->at.y -= self->speed.y;
    if (self->at.y < -0x46000) {
        big_effect_clear(self);
    }
}

/* A pillar of fire: grows, then sinks. */
EFFECT(Pillar, s32 picture; s32 time;)
void pillar(Pillar *self) {
    if (!(self->state & STARTED)) {
        self->at.y = 0;
        self->picture = 0;
        self->time = 0;
        self->size.z = self->size.x = 0x4000;
        self->size.y = 0x3000;
        self->state |= STARTED;
        sound_play(0x126, 0x200, (s32)self);
    }
    if (self->time == 12) {
        big_effect_clear(self);
        return;
    }
    self->time++;
    thing_draw(self, 0, g_pillar_model, &self->turn, &self->at, &self->size, g_pillar_pictures[self->picture], 0, (s32)g_pillar_colors, 0x100);
    if (self->time < 4) {
        if (self->size.y != 0xf000) {
            self->size.y += 0x3000;
        }
    } else if (self->time >= 8) {
        self->size.y -= 0x2000;
    }
    self->size.x = self->size.z = self->size.z + 0x666;
    self->picture = (self->picture + 1) & 3;
    self->turn.y = (self->turn.y + 0x20) & 0xff0;
}

/* Two pairs of sparks that fly apart along the cut and slow down. */
EFFECT(Sparks, Four pictures; Four waits; Vec3 slow; Vec3 way;)
void sparks(Sparks *self) {
    Vec3 at;
    Vec3 way;
    Vec3 scale;
    Four pictures;
    Four waits;
    s32 angle, length;
    u16 n;
    if (!(self->state & STARTED)) {
        self->pictures.all = 0;
        self->waits.all = 0x10001;
        angle = self->slow.x;
        length = -((random_bits() & 0x7c000) + 0x4000);
        vector_turn(&way, 0, length, 0, angle, 0, g_player.angle);
        self->slow.x = way.x;
        self->slow.y = way.y;
        self->slow.z = way.z;
        self->way.x = way.x * 2;
        self->way.y = way.y * 2;
        self->way.z = way.z * 2;
        length = -((random_bits() & 0x7c000) + 0x4000);
        angle += 0x400;
        vector_turn(&way, 0, length, 0, angle, 0, g_player.angle);
        self->size.x = way.x;
        self->size.y = way.y;
        self->size.z = way.z;
        self->speed.x = way.x * 2;
        self->speed.y = way.y * 2;
        self->speed.z = way.z * 2;
        self->state |= STARTED | MAY_END;
    }
    scale.x = scale.y = scale.z = 0x2800;
    pictures.all = self->pictures.all;
    waits.all = self->waits.all;
    if (pictures.one[0] != 8 && waits.one[0] == 0) {
        at.x = self->at.x + self->speed.x;
        at.y = self->at.y + self->speed.y;
        at.z = self->at.z + self->speed.z;
        self->turn.z = random_bits() & 0xf80;
        thing_draw(self, 0, g_light_model, &self->turn, &at, &scale, pictures.one[0] + 0x17, 2, 0, 0);
        pictures.one[0]++;
    }
    if (pictures.one[1] != 8 && waits.one[1] == 0) {
        at.x = self->at.x - self->speed.x;
        at.y = self->at.y - self->speed.y;
        at.z = self->at.z - self->speed.z;
        self->turn.z = random_bits() & 0xf80;
        thing_draw(self, 0, g_light_model, &self->turn, &at, &scale, pictures.one[1] + 0x17, 2, 0, 0);
        pictures.one[1]++;
    }
    self->speed.x += self->size.x;
    self->speed.y += self->size.y;
    self->speed.z += self->size.z;
    self->size.x += -self->size.x / 10;
    self->size.y += -self->size.y / 10;
    self->size.z += -self->size.z / 10;
    if (pictures.one[2] != 8 && waits.one[2] == 0) {
        at.x = self->at.x + self->way.x;
        at.y = self->at.y + self->way.y;
        at.z = self->at.z + self->way.z;
        self->turn.z = random_bits() & 0xf80;
        thing_draw(self, 0, g_light_model, &self->turn, &at, &scale, pictures.one[2] + 0x17, 2, 0, 0);
        pictures.one[2]++;
    }
    if (pictures.one[3] != 8 && waits.one[3] == 0) {
        at.x = self->at.x - self->way.x;
        at.y = self->at.y - self->way.y;
        at.z = self->at.z - self->way.z;
        self->turn.z = random_bits() & 0xf8000;
        thing_draw(self, 0, g_light_model, &self->turn, &at, &scale, pictures.one[3] + 0x17, 2, 0, 0);
        pictures.one[3]++;
    }
    if (waits.two[1] == 0) {
        self->way.x += self->slow.x;
        self->way.y += self->slow.y;
        self->way.z += self->slow.z;
        self->slow.x += -self->slow.x / 10;
        self->slow.y += -self->slow.y / 10;
        self->slow.z += -self->slow.z / 10;
    }
    for (n = 0; n < 4; n++) {
        if (waits.one[n]) {
            waits.one[n]--;
        }
    }
    self->pictures.all = pictures.all;
    self->waits.all = waits.all;
    if (self->pictures.all == 0x8080808) {
        big_effect_clear(self);
    }
}

void hit_flash(BigEffect *self);
void burst(BigEffect *self);

/* The blade cuts into the wall. Returns the place in the swing where it does, or 0xff; out = where that is. */
u16 swing_wall(Swing *self, Vec3 *out) {
    Vec3 at, side;
    BigEffect *flash;
    SmallEffect *hit;
    s16 *place;
    u16 from = self->from;
    u16 to = self->to >> 8;
    s16 n;
    u16 tries, found;
    if (to > 12) {
        to = 12;
    }
    actor_set_speed(0x40000, 0, g_shake_angle, (Actor *)self);
    n = to - 1;
    found = 0xff;
    tries = 0;
    place = g_attack_places[n];
    while (from < n) {
        if (tries < 3 && n > 0) {
            at.x = place[0] << 6;
            at.y = place[1] << 6;
            at.z = 0;
            if (self->scale_x < 0) {
                at.x = -at.x;
            }
            vector_turn(&at, at.x, at.y, at.z, self->turn.z, 0, g_shake_angle);
            switch (self->look & 0x600) {
            default:
                self->at.x = g_player.x + at.x;
                self->at.y = g_player.y + at.y;
                self->at.z = g_player.z + at.z;
                break;
            case 0x400:
                vector_turn(&side, 0x14000, 0, 0x20000, 0, 0, g_shake_angle);
                self->at.x = g_player.x + at.x + side.x;
                self->at.y = g_player.y + at.y + side.y;
                self->at.z = g_player.z + at.z + side.z;
                break;
            case 0x200:
                vector_turn(&side, -0x14000, 0, 0x20000, 0, 0, g_shake_angle);
                self->at.x = g_player.x + at.x + side.x;
                self->at.y = g_player.y + at.y + side.y;
                self->at.z = g_player.z + at.z + side.z;
                break;
            }
            if ((self->look & 0x4000) && (tries == 0 || tries == 2) && n > 0 && n < 10) {
                flash = big_effect_add((Actor *)self, hit_flash);
                if (flash) {
                    flash->x = self->at.x + fixed_mul_cos_sin(0x38000, 0, g_shake_angle);
                    flash->y = self->at.y;
                    flash->z = self->at.z + fixed_mul_cos_cos(0x38000, 0, g_shake_angle);
                    flash->count = g_shake_angle;
                }
            }
            if (contact_room((Actor *)self)) {
                if (self->look & 0x4000) {
                    sound_play(0x114, 0x100, (s32)self);
                }
                sound_play(0x11a, 0, 0);
                g_quake_actor = g_actors;
                g_quake_time = 3;
                found = n;
                out->x = self->at.x;
                out->y = self->at.y;
                out->z = self->at.z;
                hit = wall_hit((Actor *)self);
                if (hit) {
                    hit->flags |= 0x100;
                }
                break;
            }
        }
        tries++;
        n--;
        place -= 3;
    }
    return found;
}

/* A row of spikes that runs away from the player; to one side only one row. */
EFFECT(Row, s32 unused_5c; s32 length; s32 begin; s32 picture; s32 single;)
void spike_row(Row *self) {
    Vec3 at, side;
    u16 n, begin, picture, other;
    if (!(self->state & STARTED)) {
        self->at.x += fixed_mul_cos_sin(0x50000, 0, self->turn.y);
        self->at.z += fixed_mul_cos_cos(0x50000, 0, self->turn.y);
        self->at.y = 0;
        self->speed.x = fixed_mul_cos_sin(0x1a000, 0, self->turn.y);
        self->speed.z = fixed_mul_cos_cos(0x1a000, 0, self->turn.y);
        self->unused_5c = 0;
        self->length = 1;
        self->begin = 0;
        self->picture = 0;
        self->state |= STARTED | MAY_END;
    }
    at.x = self->at.x;
    at.y = self->at.y;
    at.z = self->at.z;
    begin = self->begin;
    picture = self->picture;
    other = picture + 1;
    if (other == 3) {
        other = 0;
    }
    for (n = 0; n < self->length; n++) {
        if (begin == 0) {
            if (self->single == 0) {
                vector_turn(&side, 0x10000, 0, 0, 0, 0, self->turn.y);
                side.x += at.x;
                side.z += at.z;
                thing_draw(self, 0, g_spike_model, 0, &side, &self->size, picture + 0x46, 1, 0, 0x100);
                vector_turn(&side, -0x10000, 0, 0, 0, 0, self->turn.y);
                side.x += at.x;
                side.z += at.z;
                thing_draw(self, 0, g_spike_model, 0, &side, &self->size, other + 0x46, 1, 0, 0x100);
            } else {
                thing_draw(self, 0, g_spike_model, 0, &at, &self->size, picture + 0x46, 1, 0, 0x100);
            }
        } else {
            begin--;
        }
        if (++picture == 3) {
            picture = 0;
        }
        if (++other == 3) {
            other = 0;
        }
        at.x += self->speed.x;
        at.y += self->speed.y;
        at.z += self->speed.z;
    }
    if (++self->picture == 3) {
        self->picture = 0;
    }
    if (self->length == 6) {
        if (++self->begin == 6) {
            big_effect_clear(self);
        }
    } else {
        self->length++;
    }
}

/* Draws the trail of a swing from one of its twelve pieces to another; the seventh is the one that hits. */
void swing_draw(Swing *self, u16 last, s32 from, u16 end, u16 bright) {
    s16 n;
    Vec3 side, at;
    SVec3 turn, turn2;
    Row *row;
    s32 light;
    s16 mode;
    u8 *model;
    self->at.x = g_player.x + fixed_mul_cos_sin(-0x18000, 0, g_shake_angle);
    self->at.y = g_player.y;
    self->at.z = g_player.z + fixed_mul_cos_cos(-0x18000, 0, g_shake_angle);
    n = from;
    model = g_swing_models[n];
    light = bright + 15;
    while (n < end) {
        if (bright >= 7) {
            mode = 0x100;
        } else {
            mode = 0;
        }
        if (n == 6 && !(((Actor *)self)->hits_left & 0x80)) {
            ((Actor *)self)->hits_left |= 0x80;
            player_attack();
            if (self->look & 0x8000) {
                sound_play(0x132, 0, 0);
                row = effect_add(g_actors, spike_row);
                if (row) {
                    row->turn.y = g_player.angle;
                }
                if (self->look & 0x100) {
                    row = effect_add(g_actors, spike_row);
                    if (row) {
                        row->turn.y = (g_player.angle - 0x140) & 0xff0;
                        row->single = 1;
                    }
                    row = effect_add(g_actors, spike_row);
                    if (row) {
                        row->turn.y = (g_player.angle + 0x14000) & 0xff000;
                        row->single = 1;
                    }
                }
            }
        }
        switch (self->look & 0x700) {
        default:
            model_draw(0, model, &self->turn, &self->at, (Vec3 *)&self->scale_x, light, 12, 0, mode);
            break;
        case 0x400:
            if (self->look & 0x800) {
                vector_turn(&side, 0x14000, 0, 0x14000, 0, 0, g_shake_angle);
                turn.x = self->turn.x + 0xc0;
                turn.y = self->turn.y;
                turn.z = self->turn.z;
                at.x = g_player.x + side.x;
                at.y = self->at.y + 0x18000;
                at.z = g_player.z + side.z;
                model_draw(0, model, &turn, &at, (Vec3 *)&self->scale_x, light, 12, 0, mode);
            } else {
                vector_turn(&side, 0x14000, 0, 0x20000, 0, 0, g_shake_angle);
                at.x = g_player.x + side.x;
                at.y = self->at.y + 0x8000;
                at.z = g_player.z + side.z;
                model_draw(0, model, &self->turn, &at, (Vec3 *)&self->scale_x, light, 12, 0, mode);
            }
            break;
        case 0x200:
            if (self->look & 0x800) {
                vector_turn(&side, -0x14000, 0, 0x14000, 0, 0, g_shake_angle);
                turn2.x = self->turn.x + 0xc0;
                turn2.y = self->turn.y;
                turn2.z = self->turn.z;
                at.x = g_player.x + side.x;
                at.y = self->at.y + 0x18000;
                at.z = g_player.z + side.z;
                model_draw(0, model, &turn2, &at, (Vec3 *)&self->scale_x, light, 12, 0, mode);
            } else {
                vector_turn(&side, -0x14000, 0, 0x20000, 0, 0, g_shake_angle);
                at.x = g_player.x + side.x;
                at.y = self->at.y + 0x8000;
                at.z = g_player.z + side.z;
                model_draw(0, model, &self->turn, &at, (Vec3 *)&self->scale_x, light, 12, 0, mode);
            }
            break;
        }
        bright--;
        light--;
        if (n == last) {
            break;
        }
        n++;
        model += 0x1c;
    }
}

/* One frame of the swing: draws it and lets it go on; at the end it is gone. */
void swing_go_on(Swing *self) {
    u16 end = self->to >> 8;
    u16 from = self->from;
    u16 bright = self->length[1];
    if (end > 12) {
        end = 12;
    }
    swing_draw(self, 0xff, from, end, bright);
    end = (self->to += g_swing_steps[self->strength]) >> 8;
    if (self->length[1] != 15) {
        self->grows += g_swing_steps[self->strength];
        if (self->grows > 0xf00) {
            self->grows = 0xf00;
        }
    }
    if (end > 12) {
        s32 left;
        self->from = left = end - 12;
        if (left >= 12) {
            actor_remove((Actor *)self);
        }
    }
}

/* Grows while it drifts away in front of the player. */
EFFECT(Drift, s32 picture; s32 time; s32 before;)
void drift(Drift *self) {
    s32 angle;
    if (!(self->state & STARTED)) {
        self->at.y = -0x2e000;
        angle = ((random_bits() & 0x3f0) - 0x200) * 2;
        angle = (g_player.angle + angle) & 0xff0;
        self->speed.x = fixed_mul_cos_sin(0x4800, 0, angle);
        self->speed.z = fixed_mul_cos_cos(0x4800, 0, angle);
        self->speed.y = g_drift_speeds[random_bits() & 7];
        self->picture = 5;
        self->time = 4;
        self->turn.z = random_bits() & 0xf80;
        self->state |= STARTED;
    }
    if (self->before) {
        self->before--;
        return;
    }
    if (self->size.z < 0xf000) {
        self->size.x = self->size.y = self->size.z += 0xb33;
    } else {
        big_effect_clear(self);
        return;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    thing_draw(self, 0, g_drift_model, &self->turn, &self->at, &self->size, self->picture, 0, 0, 0);
    if (self->picture != 8) {
        if (--self->time == 0) {
            self->picture++;
            self->time = 4;
        }
    }
}

/* For a while hits everybody around the player, every quarter of a second. */
void storm(Actor *self) {
    Actor *actor;
    s32 view;
    if (!(self->flags & 1)) {
        self->done[0] = 120;
        self->done[1] = 1;
        self->flags |= 1;
    }
    if (--self->done[0] == 0) {
        actor_remove(self);
        return;
    }
    if (--self->done[1] == 0) {
        self->done[1] = 15;
        actor_set_attack(self, 70, 1);
        self->x = g_player.x;
        self->z = g_player.z;
        view = (u16)(g_player.angle >> 4 & 0xff) | 0x1800;
        actor = &g_actors[1];
        do {
            if (actor->model && !(actor->flags & 0x1000) && !(actor->flags & 0x700) && actor_sees_near(self, actor, 0xc0000, view)) {
                actor_hit(self, actor, 0, -0x1000, 0);
            }
        } while (++actor < &g_actors[15]);
    }
}

/* One flame of the breath. */
EFFECT(Flame, s32 picture; s32 time;)
void flame(Flame *self) {
    u16 mode = 0;
    s32 angle;
    s32 up;
    if (!(self->state & STARTED)) {
        self->at.y = -0x40000;
        self->at.x = g_player.x + fixed_mul_cos_sin(0x4000, 0, g_player.angle);
        self->at.z = g_player.z + fixed_mul_cos_cos(0x4000, 0, g_player.angle);
        self->at.y = -0x32000;
        angle = (random_next() & 0x30) - 0x20;
        up = (random_next() & 0x70) - 0x40;
        actor_set_speed((random_next() & 0x1c00) + 0x4800, (s16)up, self->picture + angle, (Actor *)self);
        self->size.x = self->size.y = self->size.z = 0x666;
        self->picture = 0;
        self->time = 2;
        self->state |= STARTED | MAY_END;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    if (*(s32 *)&self->picture == 6) {
        mode = 0x100;
    }
    thing_draw(self, 0, g_puff_model, &self->turn, &self->at, &self->size, self->picture + 0x38, 0, 0, mode);
    if (self->picture < 6) {
        self->size.x = self->size.y = self->size.z = self->size.z + 0xa3;
    } else {
        self->speed.y -= 0xccc;
    }
    if (--self->time == 0) {
        self->time = (random_bits() & 1) + 2;
        if (++self->picture == 7) {
            big_effect_clear(self);
        }
    }
}

/* Breathes fire to and fro. */
void fire_breath(Actor *self) {
    BigEffect *new;
    if (self->done[0] == 0) {
        sound_play(0x114, 0, 0);
        self->done[0] = 128;
        self->turn.y = (random_next() & 0x3f0) - 0x200;
        if (self->turn.y < 0) {
            self->done[1] = 0;
        } else {
            self->done[1] = 1;
        }
    }
    new = effect_add(self, flame);
    if (new) {
        new->count = g_player.angle + self->turn.y;
    }
    if (self->done[1] == 0) {
        self->turn.y -= 0x40;
        if (self->turn.y < -0x200) {
            self->done[1] ^= 1;
        }
    } else {
        self->turn.y += 0x40;
        if (self->turn.y > 0x200) {
            self->done[1] ^= 1;
        }
    }
    if (--self->done[0] == 0) {
        actor_remove(self);
        return;
    }
    if (!(self->done[0] & 15)) {
        sound_play(0x114, 0, 0);
    }
}

/* Two arms of explosions that wind their way outwards. */
EFFECT(Spiral, u32 angle; u8 wait_new; s32 unused_64; s32 unused_68; s32 unused_6c; s32 unused_70; s32 time;)
void explosion_spiral(Spiral *self) {
    Vec3 way;
    Row *new;
    s32 angle;
    u16 loud;
    if ((s32)self->owner == 0) {
        self->owner = (Actor *)0x60000;
        self->angle = random_bits() & 0xfc0;
        self->wait_new = 8;
        self->time = 0x1000;
    }
    if (--self->wait_new == 0) {
        self->wait_new = 2;
        angle = self->angle;
        loud = random_bits() & 1;
        new = (Row *)big_effect_add((Actor *)self, burst);
        if (new) {
            new->length = random_bits() & 1;
            vector_turn(&way, 0, 0, (s32)self->owner, 0, 0, angle);
            new->at.x = self->at.x + way.x;
            new->at.z = self->at.z + way.z;
            if (loud) {
                sound_play(0x11d, 0x200, (s32)new);
            }
        }
        new = (Row *)big_effect_add((Actor *)self, burst);
        if (new) {
            new->length = random_bits() & 1;
            vector_turn(&way, 0, 0, (s32)self->owner, 0, 0, angle + 0x800);
            new->at.x = self->at.x + way.x;
            new->at.z = self->at.z + way.z;
            if (loud & 1) {
                sound_play(0x11d, 0x200, (s32)new);
            }
        }
        self->angle = (self->angle + 0x20000) & 0xff000;
        *(u32 *)&self->owner += 0x1e000;
    }
    self->time += 0x666;
    if (self->time > 0xa000) {
        actor_remove((Actor *)self);
    }
}

/* Something that turns around its owner until the owner is gone. */
EFFECT(Short, s32 time;)
void howl(Short *self) {
    BigEffect *new;
    Actor *owner;
    if (!(self->state & STARTED)) {
        self->time = 3;
        self->state |= STARTED;
        sound_play(0x116, 0x200, (s32)self->owner);
    }
    new = effect_add(&self, howl_ring);
    if (new) {
        owner = self->owner;
        if (owner->update) {
            new->y = owner->y + actor_middle(owner);
            new->owner = self->owner;
        } else {
            big_effect_clear(self);
            return;
        }
        if (--self->time == 0) {
            big_effect_clear(self);
        }
    }
}

/* Four drops that run down somebody, one after the other, and get smaller. */
EFFECT(Drops, Four waits; s32 first; Four times; s32 unused_68; s32 way[4];)
void drops(Drops *self) {
    u8 wait;
    Vec3 at;
    Four waits, times;
    Vec3 scale;
    SVec3 turn;
    s32 sizes[4];
    s32 up[4];
    Actor *owner;
    u16 n, which, left;
    if (!(self->state & STARTED)) {
        self->waits.all = 0x3020100;
        self->first = random_bits() & 3;
        self->times.all = 0x6060606;
        which = random_bits() & 7;
        self->way[0] = g_drop_sizes[which];
        self->way[1] = g_drop_sizes[(which + 1) & 7];
        self->way[2] = g_drop_sizes[(which + 2) & 7];
        self->way[3] = g_drop_sizes[(which + 3) & 7];
        self->turn.y = self->turn.x = (g_drop_places[self->first].up >> 8) + actor_middle(self->owner);
        self->speed.y = self->speed.z = g_drop_places[self->first].up + actor_middle(self->owner);
        self->size.x = self->size.y = self->size.z = self->speed.x = 0x1000;
        self->state |= STARTED;
    }
    owner = self->owner;
    if (owner->flags & 0x1000) {
        big_effect_clear(self);
        return;
    }
    self->at.x = owner->x + fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
    self->at.z = owner->z + fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
    left = 0;
    which = self->first;
    sizes[0] = self->size.x;
    sizes[1] = self->size.y;
    sizes[2] = self->size.z;
    sizes[3] = self->speed.x;
    up[0] = self->turn.y;
    up[1] = self->turn.x;
    up[2] = self->speed.y;
    up[3] = self->speed.z;
    waits.all = self->waits.all;
    times.all = self->times.all;
    turn.x = turn.y = turn.z = 0;
    for (n = 0; n < 4; n++) {
        if (!((wait = waits.one[n]) & 15) && sizes[n] > 0x4cc) {
            left++;
            at.y = up[n] -= 0x999;
            at.x = self->at.x + fixed_mul_cos_sin(g_drop_places[which].side, 0, g_shake_angle + 0x400);
            at.z = self->at.z + fixed_mul_cos_cos(g_drop_places[which].side, 0, g_shake_angle + 0x400);
            scale.z = 0x1000;
            scale.x = sizes[n];
            scale.y = self->word[n + 4];
            thing_draw(self, 0, g_drop_model, &turn, &at, &scale, waits.one[0] + 0x29, 1, 0, 3);
            self->word[n + 4] += g_drop_speeds[(u32)which];
            if (times.one[n] == 0) {
                sizes[n] -= 0x199;
            } else {
                times.one[n]--;
            }
        }
        if (wait) {
            waits.one[n]--;
        }
        which = (which + 1) & 3;
    }
    if (left == 0) {
        big_effect_clear(self);
        return;
    }
    self->turn.y = up[0];
    self->turn.x = up[1];
    self->speed.y = up[2];
    self->speed.z = up[3];
    self->size.x = sizes[0];
    self->size.y = sizes[1];
    self->size.z = sizes[2];
    self->speed.x = sizes[3];
    self->waits.all = waits.all;
    self->times.all = times.all;
}

/* Two bursts of three streaks. */
EFFECT(Streak, s32 time; s32 unused_60; s32 unused_64; s32 color;)
void streaks(Short *self) {
    Streak *new;
    u16 n;
    s32 angle;
    if (!(self->state & STARTED)) {
        self->turn.z = -0x100;
        self->time = 0;
        self->state |= STARTED | MAY_END;
    }
    angle = self->turn.z;
    for (n = 0; n < 3; n++) {
        new = (Streak *)big_effect_add((Actor *)self, streak);
        if (new) {
            new->owner = self->owner;
            new->turn.z = angle;
            new->size.x = new->size.z = 0x1000;
            new->size.y = ((random_bits() & 0x3000) * 2 + 0xd000) / 8;
        }
        angle += (random_bits() & 0x30) * 2 + 0x150;
    }
    if (self->time) {
        big_effect_clear(self);
        return;
    }
    self->turn.z = (random_bits() & 0x3000) * 2 - 0x5800;
    self->turn.z >>= 8;
    self->time++;
}

/* Twelve lights that rise around somebody. */
EFFECT(Lights, s32 left; s32 number; s32 unused_64; s32 unused_68; s32 unused_6c; s32 unused_70; s32 angle;)
void lights(Lights *self) {
    Lights *new;
    Actor *owner;
    if (!(self->state & STARTED)) {
        owner = self->owner;
        self->at.x = owner->x;
        self->at.z = owner->z;
        self->left = 12;
        self->number = 0;
        self->state |= STARTED;
        sound_play(0x126, 0, (s32)owner);
    }
    new = (Lights *)big_effect_add((Actor *)&self, light);
    if (new) {
        new->at.x = self->at.x;
        new->at.z = self->at.z;
        new->number = self->number;
        new->angle = g_shake_angle;
        new->owner = self->owner;
        self->number++;
    }
    if (--self->left == 0) {
        big_effect_clear(self);
    }
}

/* A puff in front of somebody. */
EFFECT(Puff, s32 picture; s32 unused_60;)
void puff(Puff *self) {
    Actor *owner = self->owner;
    s32 up;
    if (!(self->state & STARTED)) {
        up = actor_middle(owner);
        self->speed.x = fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
        self->at.y += up;
        self->speed.z = fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
        self->size.x = 0x1000;
        self->size.y = 0x1000;
        self->size.z = 0x1000;
        self->picture = 0;
        self->unused_60 = 6;
        self->state |= STARTED;
        sound_play(0xaa23, 0, (s32)owner);
    }
    self->at.x = self->speed.x + owner->x;
    self->at.z = self->speed.z + owner->z;
    thing_draw(self, 0, g_puff_model, &self->turn, &self->at, &self->size, self->picture + 0x13, 0, 0, 0);
    if (++self->picture == 4) {
        big_effect_clear(self);
    }
}

/* Six blades that fly out of somebody. */
EFFECT(Blades, s32 angle; s32 left; s32 unused_64; s32 unused_68; s32 up;)
void blades(Blades *self) {
    Blades *new;
    Actor *owner;
    if (!(self->state & STARTED)) {
        self->angle = random_bits() & 0xff0;
        self->left = 6;
        sound_play(0x117, 0x200, (s32)self->owner);
        self->state |= STARTED;
    }
    new = effect_add(self, blade);
    if (new) {
        owner = self->owner;
        if (owner->update) {
            new->up = owner->y + actor_middle(owner);
            new->owner = self->owner;
            new->turn.z = self->angle;
            new->left = 6 - self->left;
        } else {
            big_effect_clear(self);
            return;
        }
    }
    if (--self->left == 0) {
        big_effect_clear(self);
    }
}

/* A row of four fires that shoot up beside each other and die down. */
typedef union { s32 all; struct { s16 speed, height; } part; } Rise;
EFFECT(Fires, Four pictures; s32 count; s32 unused_64; s32 unused_68; Rise rises[4];)
void fires(Fires *self) {
    Vec3 side, at;
    Four pictures;
    Rise rise;
    Actor *owner;
    u16 n, left;
    u8 picture;
    if (!(self->state & STARTED)) {
        sound_play(0x114, 0x200, (s32)self);
        self->rises[0].all = self->rises[1].all = self->rises[2].all = self->rises[3].all = 0x1000500;
        self->size.x = self->size.z = 0x1000;
        self->pictures.all = 0;
        self->count = 1;
        self->speed.y = 0x5000;
        self->state |= STARTED;
    }
    owner = self->owner;
    if (owner == g_actors) {
        self->at.x = owner->x + fixed_mul_cos_sin(0x30000, 0, g_player.angle);
        self->at.z = owner->z + fixed_mul_cos_cos(0x30000, 0, g_player.angle);
    } else {
        self->at.x = owner->x + fixed_mul_cos_sin(-0x4000, 0, g_shake_angle);
        self->at.z = owner->z + fixed_mul_cos_cos(-0x4000, 0, g_shake_angle);
    }
    at.y = 0;
    left = 0;
    pictures.all = self->pictures.all;
    for (n = 0; n < self->count; n++) {
        vector_turn(&side, g_fire_places[n], 0, 0, 0, 0, g_shake_angle);
        at.x = self->at.x + side.x;
        at.z = self->at.z + side.z;
        rise.all = self->word[n + 4];
        if (rise.part.height > 0) {
            rise.part.height += rise.part.speed;
            self->size.y = rise.part.height >> 1;
            if (self->size.y > 0) {
                left++;
                rise.part.speed -= 0xe0;
                thing_draw(self, 0, g_fire_model, &self->turn, &at, &self->size, g_fire_pictures[picture = pictures.one[n]] + 0x10, 0, (s32)&g_fire_colors, 7);
                pictures.one[n] = (picture + 1) & 3;
                self->word[n + 4] = rise.all;
            }
        }
    }
    self->pictures.all = pictures.all;
    if (self->count < 4) {
        self->count++;
    } else if (left == 0) {
        big_effect_clear(self);
    }
}

/* Two bursts of two short streaks. */
void short_streaks(Short *self) {
    Streak *new;
    u16 n;
    s32 angle;
    if (!(self->state & STARTED)) {
        self->turn.z = -0x100;
        self->time = 0;
        self->state |= STARTED | MAY_END;
    }
    angle = self->turn.z;
    for (n = 0; n < 2; n++) {
        new = (Streak *)big_effect_add((Actor *)self, streak);
        if (new) {
            new->owner = self->owner;
            new->turn.z = angle;
            new->size.x = new->size.z = 0x4cc;
            new->size.y = ((random_bits() & 0x3000) * 2 + 0xd000) / 20U;
            new->color = 2;
        }
        angle += (random_bits() & 0x30) * 2 + 0x150;
    }
    if (self->time) {
        big_effect_clear(self);
        return;
    }
    self->turn.z = (random_bits() & 0x3000) * 2 - 0x5800;
    self->turn.z >>= 8;
    self->time++;
}

/* Turns an actor's angle towards another one, by so much at most. */
s32 angle_towards(Actor *actor, s32 to, s32 step) {
    s32 way = actor->turn.y;
    s32 angle = way;
    way = (way - to) & 0xfff;
    if (way < 0x800) {
        angle -= step;
        actor = (Actor *)step;              /* the parameter is used again */
        do {
            if (way < (s32)actor) {
                angle = to;
            }
        } while (0);
    } else {
        way += step;
        angle += step;
        if (way >= 0x1000) {
            angle = to;
        }
    }
    return angle & 0xfff;
}

/* Eats away the picture of somebody in video memory by one row of dots all around; 0 = nothing is left of it.
 * The picture has 16 colors: eight dots to a word. */
s32 picture_shrink(Actor *actor) {
    s32 now[16];
    s32 above[16];
    RECT area;
    u16 left;
    ActorInfo *info;
    ImagePlace *place;
    s32 *p;
    s32 word;
    s32 before;
    s32 under;
    s32 over;
    s32 down;
    u16 x;
    s32 up;
    s32 next;
    u16 rows;
    s32 after;
    u16 n;
    left = 0;
    info = actor_info(actor);
    place = &g_image_places[info->id & 0x3ff];
    area.x = place->x + place->u / 4;
    area.y = place->y + place->v;
    area.w = place->width / 4;
    area.h = place->height;
    StoreImage(&area, g_shrink_buffer);
    DrawSync(0);
    p = g_shrink_buffer;
    for (n = 0; n < place->width >> 3; n++) {
        now[n] = p[n];
        above[n] = 0;
    }
    under = p[place->width >> 3];
    over = 0;
    up = 0;
    down = under & 0xf;
    after = *p & 0xf0;
    before = 0;
    rows = place->height;
    do {
        x = 0;
        next = 1;
        do {
            word = *p;
            if (word && (up == 0 || down == 0 || before == 0 || after == 0)) {
                left = 1;
                switch (x & 7) {
                case 7:
                    *p &= ~0xf0000000;
                    break;
                case 6:
                    *p &= ~0xf000000;
                    break;
                case 5:
                    *p &= ~0xf00000;
                    break;
                case 4:
                    *p &= ~0xf0000;
                    break;
                case 3:
                    *p &= ~0xf000;
                    break;
                case 2:
                    *p &= ~0xf00;
                    break;
                case 1:
                    *p &= ~0xf0;
                    break;
                case 0:
                    *p &= ~0xf;
                    break;
                }
            }
            switch (x & 7) {
            case 0:
                up = over & 0xf0;
                down = under & 0xf0;
                before = word & 0xf;
                after = word & 0xf00;
                break;
            case 1:
                up = over & 0xf00;
                down = under & 0xf00;
                before = word & 0xf0;
                after = word & 0xf000;
                break;
            case 2:
                up = over & 0xf000;
                down = under & 0xf000;
                before = word & 0xf00;
                after = word & 0xf0000;
                break;
            case 3:
                up = over & 0xf0000;
                down = under & 0xf0000;
                before = word & 0xf000;
                after = word & 0xf00000;
                break;
            case 4:
                up = over & 0xf00000;
                down = under & 0xf00000;
                before = word & 0xf0000;
                after = word & 0xf000000;
                break;
            case 5:
                up = over & 0xf000000;
                down = under & 0xf000000;
                before = word & 0xf0000000;
                after = word & 0xf00000;
                break;
            case 6:
                up = over & 0xf0000000;
                down = under & 0xf0000000;
                before = word & 0xf000000;
                if (x >= place->width - 2) {
                    after = 0;
                } else {
                    after = p[1] & 0xf;
                }
                break;
            case 7:
                if (x < place->width - 1) {
                    over = above[next >> 3];
                    up = over & 0xf;
                    if (rows != 1) {
                        under = *(p + (place->width >> 3) + 1);
                        down = under & 0xf;
                    }
                    before = word & 0xf0000000;
                    after = p[1] & 0xf0;
                }
                p++;
                break;
            }
            x++;
            next++;
        } while (x < place->width);
        for (n = 0; n < place->width >> 3; n++) {
            above[n] = now[n];
            now[n] = p[n];
        }
        over = above[0];
        up = over & 0xf0000000;
        if (rows > 2) {
            under = p[place->width >> 3];
            down = under & 0xf0000000;
        } else {
            down = 0;
            under = 0;
        }
        before = 0;
        after = *p & 0xf000000;
    } while (--rows);
    LoadImage(&area, g_shrink_buffer);
    DrawSync(0);
    info->frame_left++;
    return left;
}

/* The swing's own words of an actor. */
#define SWING(actor) ((Swing *)(actor))
/* Which side a swing of three goes to; those are 0x200 and 0x400. */
#define THREE 0x700

/* A weapon is swung: draws the trail, hits what is in the way, and goes on with the second and third blow. */
void swing(Actor *self) {
    Vec3 at;
    BigEffect *new;
    Actor *other;
    s32 *to, *from;
    u16 n, first, end, bright, faster, wall, over;
    s16 count;
    s32 last;
    if (!(self->own6c & 1)) {
        self->model = &g_swing_shape;
        *(u16 *)&self->own64 = self->own6c;
        self->own6c |= 1;
        self->turn.x = self->turn.y = self->turn.z = 0;
        self->own68 = 0;
        self->wait = 1;
        self->scale_x = self->scale_y = self->scale_z = 0x1000;
        switch (self->own6c & 0x728) {
        case 8:
        case 0x20:
            self->own6c |= 0x80;
            self->scale_x = -0x1000;
            break;
        case 0x100:
            g_blows_left = 3;
            self->turn.z = 0xd80;
            other = actor_add(swing, 65, 0);
            SWING(other)->strength = SWING(self)->strength;
            other->own6c = (self->own6c & 2) | 0x400;
            other->done[1] = (7 - SWING(self)->strength) / 2 + 1;
            other = actor_add(swing, 65, 0);
            SWING(other)->strength = SWING(self)->strength;
            other->own6c = (self->own6c & 2) | 0x200;
            other->done[1] = (7 - SWING(self)->strength) / 2 + 3;
            break;
        case 0x400:
            self->turn.z = 0xf80;
            break;
        case 0x200:
            self->turn.z = 0x80;
            self->scale_x = -0x1000;
            break;
        default:
            self->own6c |= 0x40;
            break;
        }
        self->done[0] = 0;
        self->done[2] = 1;
        SWING(self)->from = 0;
        SWING(self)->to = g_swing_steps[SWING(self)->strength];
        SWING(self)->grows = SWING(self)->to - 0x100;
        if (self->own6c & 0x4000) {
            sound_play(0x114, 0, 0);
        } else {
            sound_play(0x100, 0, 0);
        }
        g_quake_actor = g_actors;
        g_quake_time = 3;
    }
    if (self->done[1]) {
        self->done[1]--;
        return;
    }
    first = SWING(self)->from;
    faster = g_swing_steps[SWING(self)->strength];
    end = SWING(self)->to >> 8;
    bright = SWING(self)->length[1];
    if (end > 12) {
        end = 12;
    }
    wall = swing_wall(SWING(self), &at);
    swing_draw(SWING(self), wall, first, end, bright);
    if (wall != 0xff) {
        if (self->own6c & THREE) {
            if (--g_blows_left == 0) {
                g_player.flags &= ~0x40;
            }
        } else {
            g_player.flags &= ~0x40;
        }
        for (count = 0; count < 4; count++) {
            new = big_effect_add(self, chips);
            if (new == 0) {
                break;
            }
            ((Row *)new)->length = g_shake_angle;
            new->x = at.x;
            new->y = at.y;
            new->z = at.z;
            if (self->own6c & 0x80) {
                new->size_x = -0x1000;
            } else {
                new->size_x = 0x1000;
            }
            ((Row *)new)->turn.z = self->turn.z;
        }
        actor_remove(self);
        return;
    }
    end = (SWING(self)->to += faster) >> 8;
    if (SWING(self)->length[1] != 15) {
        SWING(self)->grows += faster;
        if (SWING(self)->grows > 0xf00) {
            SWING(self)->grows = 0xf00;
        }
    }
    if (self->own6c & 2) {
        last = 7;
    } else {
        last = 11;
    }
    if (end > 12) {
        s32 left;
        SWING(self)->from = left = end - 12;
        if (left > last) {
            over = 0;
            if (self->own6c & 2) {
                other = actor_add(swing, 65, 0);
                if (other) {
                    to = (s32 *)other;
                    from = (s32 *)self;
                    for (n = sizeof(Actor); n; n--) {
                        *((u8 *)to)++ = *((u8 *)from)++;
                    }
                    other->update = (void *)swing_go_on;
                }
                switch (self->own6c & 0x73c) {
                default:
                    self->turn.z = 0x700;
                    self->own6c &= ~2;
                    break;
                case 8:
                    self->turn.z = 0x900;
                    self->own6c &= ~2;
                    break;
                case 0x10:
                    if (self->own6c & 0x40) {
                        if (self->turn.z) {
                            self->turn.z = 0;
                            self->scale_x = -0x1000;
                            self->own6c &= ~0x40;
                            self->own6c |= 0x80;
                        } else {
                            self->turn.z = 0x700;
                        }
                    } else {
                        if (self->turn.z) {
                            over++;
                        } else {
                            self->turn.z = 0x900;
                            self->own6c &= ~2;
                        }
                    }
                    break;
                case 0x100:
                case 0x200:
                case 0x400:
                    if (self->own6c & 0x800) {
                        over++;
                    } else {
                        self->own6c &= ~2;
                        self->own6c |= 0x800;
                        self->turn.z += 0x800;
                    }
                    break;
                }
            } else {
                switch (self->own6c & 0x30) {
                case 0x10:
                    if (self->own6c & 0x100) {
                        self->own6c = *(u16 *)&self->own64 & ~0x811;
                        return;
                    }
                    if (!(self->own6c & 0x80)) {
                        self->own6c |= 0x80;
                        self->scale_x = -0x1000;
                    } else {
                        over++;
                    }
                    break;
                case 0x20:
                    if (!(*(u16 *)&self->own6c & 0x40)) {
                        self->own6c |= 0x40;
                        self->scale_x = 0x1000;
                    } else {
                        over++;
                    }
                    break;
                default:
                    over++;
                    break;
                }
            }
            if (over) {
                if (self->own6c & THREE) {
                    if (--g_blows_left == 0) {
                        g_player.flags &= ~0x40;
                    }
                } else {
                    g_player.flags &= ~0x40;
                }
                actor_remove(self);
                return;
            }
            self->done[0] &= 0x7f;
            SWING(self)->from = 0;
            SWING(self)->to = g_swing_steps[SWING(self)->strength];
            SWING(self)->grows = SWING(self)->to - 0x100;
            if (self->own6c & 0x4000) {
                sound_play(0x114, 0, 0);
            } else {
                sound_play(0x100, 0, 0);
            }
            g_quake_actor = g_actors;
            g_quake_time = 3;
        }
    }
}

/* The shot of the Angelic Rifle; it ends on walls and kills whom it hits. */
void rifle_shot(Actor *self) {
    Vec3 scale;
    Actor *hit;
    Splinters *new;
    s32 way, n, turned;
    if (!(self->own6c & 1)) {
        g_player.flags &= ~0x40;
        g_quake_actor = g_actors;
        g_quake_time = 3;
        self->angle = g_shake_angle;
        self->x = g_player.x + fixed_mul_cos_sin(0x2000, 0, g_shake_angle);
        self->y = -0x2d000;
        self->z = g_player.z + fixed_mul_cos_cos(0x2000, 0, g_shake_angle);
        actor_set_speed(0x10000, 0, self->angle, self);
        self->model = &g_shot_shape;
        self->flags = g_shake_angle & 0xff0;
        self->own6c |= 1;
        sound_play(0x11b, 0, 0);
        self->done[0] = 0;
    }
    if (self->done[0]) {
        if (--self->done[0] == 0) {
            actor_remove(self);
        }
        return;
    }
    self->x += self->dx;
    self->z += self->dz;
    way = self->flags >> 4;
    way -= direction_to(self, g_actors);
    scale.x = scale.y = scale.z = 0x1000;
    way ^= 0x80;
    way += 0x20;
    way &= 0xff;
    way >>= 6;
    thing_draw(self, 0, g_shot_models[way], &self->turn, (Vec3 *)&self->x, &scale, g_shot_pictures[way] + 0x2d, 3, 0, 0);
    hit = contact_any(self, &g_actors[1], 0);
    if (hit) {
        if (hit != (Actor *)1) {
            if (!(hit->flags & 0x1000)) {
                actor_set_attack(self, 999, 0);
                actor_hit(self, hit, 0, -0x2000, 0);
                actor_remove(self);
            }
        } else {
            actor_set_speed(g_contact_distance, 0, self->angle, self);
            g_quake_actor = self;
            g_quake_time = 3;
            sound_play(0x11c, 0x200, (s32)self);
            self->done[0] = 12;
            turned = g_contact_angle;
            if (turned < 0) {
                way = (self->angle - (turned + 0x40000)) & 0xff000;
                way >>= 8;
            } else {
                way = (self->angle + (-0x40000 - turned)) & 0xff000;
                way >>= 8;
            }
            for (n = 0; n < 5; n++) {
                new = (Splinters *)big_effect_add(self, splinters);
                if (new) {
                    new->at.x = self->x;
                    new->at.z = self->z;
                    new->angle = way;
                    new->spin = n;
                }
            }
            actor_remove(self);
        }
    } else if (actor_distance(self, g_actors) > 0x280000) {
        actor_remove(self);
    }
}

/* The player attacks. */
void attack_start(Actor *actor) {
    Actor *new;
    u32 look;
    switch (g_weapon) {
    case 0:
        actor_add(punch, 65, 0);
        break;
    case 0x201:
        actor_add(rifle_shot, 65, 0);
        break;
    default:
        new = actor_add(swing, 65, 0);
        look = weapon_look();
        SWING(new)->strength = (u16)(look >> 16);
        new->own6c = look;
        break;
    }
}
