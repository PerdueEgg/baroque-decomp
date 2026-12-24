#include "creature.h"

/* What moves when the current is on (0x400000 in g_game_flags): the valves that let off steam, their smoke, and the fans. */

CREATURE(Thing, s32 pad58[4]; s32 way;)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padb00[0x1c]; u8 step; u8 frames; u8 smoke_size; u8 hit_wait; u8 padb20[0x4]; u8 steam_frames; };
    struct { u8 padh00[0x32]; u16 power; };
    struct { u8 padw00[0x2c]; s32 what; };
} Own;
#define own ((Own *)self)

typedef struct Nine { u16 v[9]; } Nine;
extern __declspec(data) u8 st_act00_waits[];
extern __declspec(data) u8 g_steam_model;
extern __declspec(data) u8 st_act01_waits[];
extern u8 g_light_model[];
extern void square_draw_near(Actor *self);
void st_act00();
void haiki();
extern __declspec(data) u16 g_region;
void steam(Actor *self);
void haiki_init(Actor *self);
void move_in_front(Actor *self, u8 *more);
void fan_update(Actor *self);
void fans_three_update(Actor *self);
void fans_two_update(Actor *self);
void fans_four_update(Actor *self);

EFFECT(Haiki, s32 picture; s32 step; s32 picture_wait; s32 way; s32 corner; s32 height; s32 width;)

EFFECT(StAct00, s32 picture; s32 step; s32 picture_wait; s32 way; s32 push;)

/* Steam */
/* Steam. The four wings of a valve open in steps, steam comes out for 20 frames and hurts whoever is near, and it closes
 * again. */
void steam(Actor *self) {
    Actor *other;
    BigEffect *made;
    s32 x, y, z;
    s32 way;
    if (g_game_flags & 0x400000) {
        x = self->x;
        y = self->y;
        z = self->z;
        switch (own->step) {
        case 0:
            own->frames++;
            if (own->frames > 0x28) {
                own->frames = 0;
                own->step = 1;
                own->smoke_size = 6;
            }
            break;
        case 1:
            if ((own->frames == 0) && (actor_distance(self, g_actors) < 0x280000)) {
                sound_play(0xaa39, 0, (s32)self);
                haiki_init(self);
            }
            own->frames++;
            if (self->dz < 0x1000) {
                self->dz += 0x800;
            } else {
                own->step = 5;
                own->frames = 0;
            }
            break;
        case 2:
            self->dz += 0x1000;
            if (self->dz > 0x5000) {
                own->step = 3;
            }
            break;
        case 3:
            self->dz += 0x666;
            if (self->dz > 0x7000) {
                own->step = 4;
            }
            /* fallthrough */
        case 4:
            self->dz += 0x333;
            if (self->dz > 0x9000) {
                own->step = 9;
            }
            break;
        case 5:
            if (self->dz > 0xccc) {
                self->dz -= 0x333;
            } else {
                own->step = 2;
                own->frames = 0;
            }
            break;
        case 9:
            way = own->what;
            other = g_actors;
            if (own->hit_wait >= 5) {
                do {
                    if ((actor_distance(self, other) < 0x80000) && (other->model != 0) && !(other->flags & 0x1000)) {
                        own->what = 0;
                        own->power = 0x32;
                        actor_hit(self, other, 0, 0, 0);
                        if (other == g_actors) {
                            sound_play(0xaaab, 0, 0);
                        }
                    }
                } while (++other < &g_actors[15]);
                own->hit_wait = 0;
            } else {
                own->hit_wait++;
            }
            own->what = way;
            if (actor_distance(self, other) < 0x280000) {
                own->steam_frames++;
                if (own->steam_frames & 2) {
                    if ((made = big_effect_add(self, st_act00)) != 0) {
                        made->x = x;
                        made->y = y;
                        made->z = z;
                        switch (own->what & 0xc000) {
                        case 0:
                            made->z += 0x32000;
                            ((StAct00 *)made)->way = 0;
                            break;
                        case 0x4000:
                            made->x += 0x32000;
                            ((StAct00 *)made)->way = 1;
                            break;
                        case 0x8000:
                            made->z += -0x32000;
                            ((StAct00 *)made)->way = 2;
                            break;
                        case 0xc000:
                            made->x += -0x32000;
                            ((StAct00 *)made)->way = 3;
                            break;
                        }
                    }
                }
            }
            if ((own->frames == 1) && (actor_distance(self, g_actors) < 0x280000)) {
                switch (g_region) {
                case 0x10a:
                    sound_play(0x707, 0, (s32)self);
                    break;
                case 0x10b:
                    sound_play(0x707, 0, (s32)self);
                    break;
                case 0x10c:
                    sound_play(0x906, 0, (s32)self);
                    break;
                case 0x10d:
                    sound_play(0x906, 0, (s32)self);
                    break;
                case 0x10e:
                    sound_play(0xa04, 0, (s32)self);
                    break;
                case 0x111:
                    sound_play(0xa04, 0, (s32)self);
                    break;
                }
            }
            own->frames++;
            if (own->frames > 0x14) {
                own->steam_frames = 0;
                own->frames = 0;
                own->step = 0xa;
            }
            break;
        case 10:
            self->dz -= 0x333;
            if (self->dz < 0x8000) {
                own->step = 0xb;
            }
            break;
        case 11:
            self->dz -= 0x999;
            if (self->dz < 0x6000) {
                own->step = 0xc;
            }
            break;
        case 12:
            self->dz -= 0x1000;
            if (self->dz < 0x3000) {
                own->step = 0xd;
            }
            break;
        case 13:
            self->dz -= 0x1666;
            if (self->dz < 0x1000) {
                own->step = 14;
                if (actor_distance(self, g_actors) < 0x280000) {
                    sound_play(0xaa92, 0, (s32)self);
                }
            }
            break;
        case 14:
            self->dz -= 0x1666;
            if (self->dz < 0) {
                self->dz = 0;
                own->step = 0x28;
            }
            break;
        case 40:
            own->step = 0;
            self->dz = 0;
            break;
        default:
            own->step++;
            break;
        }
        switch (own->what & 0xc000) {
        case 0:
            self->x += self->dz;
            break;
        case 0x4000:
            self->z -= self->dz;
            break;
        case 0x8000:
            self->x -= self->dz;
            break;
        case 0xc000:
            self->z += self->dz;
            break;
        }
        self->y -= self->dz;
        self->turn.z = 0;
        square_draw_near(self);
        self->x = x;
        self->y = y;
        self->z = z;
        switch (own->what & 0xc000) {
        case 0:
            self->x += self->dz;
            break;
        case 0x4000:
            self->z -= self->dz;
            break;
        case 0x8000:
            self->x -= self->dz;
            break;
        case 0xc000:
            self->z += self->dz;
            break;
        }
        self->y += self->dz;
        self->turn.z = 0x400;
        square_draw_near(self);
        self->x = x;
        self->y = y;
        self->z = z;
        switch (own->what & 0xc000) {
        case 0:
            self->x -= self->dz;
            break;
        case 0x4000:
            self->z += self->dz;
            break;
        case 0x8000:
            self->x += self->dz;
            break;
        case 0xc000:
            self->z -= self->dz;
            break;
        }
        self->y += self->dz;
        self->turn.z = 0x800;
        square_draw_near(self);
        self->x = x;
        self->y = y;
        self->z = z;
        switch (own->what & 0xc000) {
        case 0:
            self->x -= self->dz;
            break;
        case 0x4000:
            self->z += self->dz;
            break;
        case 0x8000:
            self->x += self->dz;
            break;
        case 0xc000:
            self->z -= self->dz;
            break;
        }
        self->y -= self->dz;
        self->turn.z = 0xc00;
        square_draw_near(self);
        self->x = x;
        self->y = y;
        self->z = z;
    } else {
        self->turn.z = 0;
        square_draw_near(self);
        self->turn.z = 0x400;
        square_draw_near(self);
        self->turn.z = 0x800;
        square_draw_near(self);
        self->turn.z = 0xc00;
        square_draw_near(self);
    }
}

/* A cloud of steam that flies out. */
void st_act00(StAct00 *self) {
    Nine wait = *(Nine *)st_act00_waits;
    if (!(self->state & STARTED)) {
        self->at.y = -0x40000;
        self->size.x = self->size.y = self->size.z = 0xa00;
        self->picture = 0;
        self->step = 0;
        self->picture_wait = wait.v[self->step];
        self->push = ((random_next() & 0x14) + 0x14) * 0xa;
        if (random_next() & 1) {
            self->speed.y = random_next() & 0x3000;
        } else {
            self->speed.y = -(random_next() & 0x3000);
        }
        self->speed.x = 0;
        self->speed.z = 0;
        switch (self->way) {
        case 0:
        case 2:
if (random_range(0, 1) & 1) {
                self->speed.x = random_range(0, 2) << 0xc;
            } else {
                self->speed.x = self->speed.x - ((s32)random_range(0, 2) << 0xc);
            }
            break;
        case 1:
        case 3:
if (random_range(0, 1) & 1) {
                self->speed.z = random_range(0, 2) << 0xc;
            } else {
                self->speed.z = self->speed.z - ((s32)random_range(0, 2) << 0xc);
            }
            break;
        }
        self->state |= STARTED;
    }
    if (*(s32 *)&self->picture < 8) {
        thing_draw(self, 0, &g_steam_model, &self->turn, &self->at, &self->size, (self->picture + 0x17), 4, 0, 0x100);
    }
    if (--self->picture_wait == 0) {
        if (++self->picture == 8) {
            big_effect_clear(self);
            return;
        }
        self->step++;
        self->picture_wait = wait.v[self->step];
    }
    self->size.x += 0x400;
    self->size.y += 0x400;
    self->wait++;
    switch (self->way) {
    case 0:
        self->at.z -= (self->push / 40) << 0xc;
        self->at.x += self->speed.x;
        break;
    case 1:
        self->at.x -= (self->push / 40) << 0xc;
        self->at.z += self->speed.z;
        break;
    case 2:
        self->at.z += (self->push / 40) << 0xc;
        self->at.x += self->speed.x;
        break;
    case 3:
        self->at.x += (self->push / 40) << 0xc;
        self->at.z += self->speed.z;
        break;
    }
    if (self->wait & 1) {
        self->at.y += self->speed.y;
    }
    self->push -= 6;
}

/* HaikiInit */
/* HaikiInit. Smoke at the four corners as the valve opens. */
void haiki_init(Actor *self) {
    BigEffect *smoke_1;
    BigEffect *smoke_2;
    BigEffect *smoke_3;
    BigEffect *smoke_4;
    if (actor_distance(self, g_actors) < 0x280000) {
        if ((smoke_1 = big_effect_add(self, haiki))) {
            move_in_front((Actor *)smoke_1, (u8 *) self);
            (*(s16 *)((u8 *)smoke_1 + 0x8)) = 0x600;
            (*(s32 *)((u8 *)smoke_1 + 0x6c)) = 0;
            (*(s32 *)((u8 *)smoke_1 + 0x70)) = (s32)((*(u8 *)((u8 *)self + 0x1e)) << 0xc);
        }
        if ((smoke_2 = big_effect_add(self, haiki))) {
            move_in_front((Actor *)smoke_2, (u8 *) self);
            (*(s16 *)((u8 *)smoke_2 + 0x8)) = 0x200;
            (*(s32 *)((u8 *)smoke_2 + 0x6c)) = 1;
            (*(s32 *)((u8 *)smoke_2 + 0x70)) = (s32)((*(u8 *)((u8 *)self + 0x1e)) << 0xc);
        }
        if ((smoke_3 = big_effect_add(self, haiki))) {
            move_in_front((Actor *)smoke_3, (u8 *) self);
            (*(s16 *)((u8 *)smoke_3 + 0x8)) = 0x600;
            (*(s32 *)((u8 *)smoke_3 + 0x6c)) = 2;
            (*(s32 *)((u8 *)smoke_3 + 0x70)) = (s32)((*(u8 *)((u8 *)self + 0x1e)) << 0xc);
        }
        if ((smoke_4 = big_effect_add(self, haiki))) {
            move_in_front((Actor *)smoke_4, (u8 *) self);
            (*(s16 *)((u8 *)smoke_4 + 0x8)) = 0x200;
            (*(s32 *)((u8 *)smoke_4 + 0x6c)) = 3;
            (*(s32 *)((u8 *)smoke_4 + 0x70)) = (s32)((*(u8 *)((u8 *)self + 0x1e)) << 0xc);
        }
    }
}

void haiki(Haiki *self) {
    s32 way;
    Nine wait = *(Nine *)st_act01_waits;
    if (!(self->state & STARTED)) {
        self->at.y = -0x40000;
        self->width = self->size.x = self->size.z = 0x3000;
        self->size.y = self->height;
        self->picture = 2;
        self->step = 0;
        self->picture_wait = wait.v[self->step];
        switch (self->way) {
        case 0:
            self->speed.z = 0;
            switch (self->corner) {
            case 0:
                self->speed.x = -0x3000;
                self->speed.y = -0x3000;
                break;
            case 1:
                self->speed.x = -0x3000;
                self->speed.y = 0x3000;
                break;
            case 2:
                self->speed.x = 0x3000;
                self->speed.y = 0x3000;
                break;
            case 3:
                self->speed.x = 0x3000;
                self->speed.y = -0x3000;
                break;
            }
            break;
        case 1:
            self->speed.x = 0;
            switch (self->corner) {
            case 0:
                self->speed.z = 0x3000;
                self->speed.y = -0x3000;
                break;
            case 1:
                self->speed.z = 0x3000;
                self->speed.y = 0x3000;
                break;
            case 2:
                self->speed.z = -0x3000;
                self->speed.y = 0x3000;
                break;
            case 3:
                self->speed.z = -0x3000;
                self->speed.y = -0x3000;
                break;
            }
            break;
        case 2:
            self->speed.z = 0;
            switch (self->corner) {
            case 0:
                self->speed.x = 0x3000;
                self->speed.y = -0x3000;
                break;
            case 1:
                self->speed.x = 0x3000;
                self->speed.y = 0x3000;
                break;
            case 2:
                self->speed.x = -0x3000;
                self->speed.y = 0x3000;
                break;
            case 3:
                self->speed.x = -0x3000;
                self->speed.y = -0x3000;
                break;
            }
            break;
        case 3:
            self->speed.x = 0;
            switch (self->corner) {
            case 0:
                self->speed.z = -0x3000;
                self->speed.y = -0x3000;
                break;
            case 1:
                self->speed.z = -0x3000;
                self->speed.y = 0x3000;
                break;
            case 2:
                self->speed.z = 0x3000;
                self->speed.y = 0x3000;
                break;
            case 3:
                self->speed.z = 0x3000;
                self->speed.y = -0x3000;
                break;
            }
            break;
        }
        self->at.x += self->speed.x * 0xc;
        self->at.y += self->speed.y * 0xc;
        self->at.z += self->speed.z * 0xc;
        self->state |= STARTED;
    }
    if (*(s32 *)&self->picture < 8) {
        thing_draw(self, 0, g_light_model, &self->turn, &self->at, &self->size, (self->picture + 0x17), 4, 0, 0x100);
    }
    if (--self->picture_wait == 0) {
        if (++self->picture == 8) {
            big_effect_clear(self);
            return;
        }
        self->step++;
        self->picture_wait = wait.v[self->step];
    }
    self->width -= 0x666;
    self->height -= 0x1000;
    if ((self->height < 0) || (self->width < 0)) {
        big_effect_clear(self);
        return;
    }
    self->size.x = self->width;
    self->size.y = self->height;
    self->wait++;
    if (self->wait & 1) {
        self->size.x -= 0x333;
        self->size.y -= 0x333;
    } else {
        self->size.x += 0x333;
        self->size.y += 0x333;
    }
    self->at.x += self->speed.x;
    self->at.y += self->speed.y;
    self->at.z += self->speed.z;
    if (self->speed.z) {
        if (*(s32 *)&self->speed.z > 0) {
            self->speed.z -= 0x333;
        } else {
            self->speed.z += 0x333;
        }
    }
    if (self->speed.x) {
        if (*(s32 *)&self->speed.x > 0) {
            self->speed.x -= 0x333;
        } else {
            self->speed.x += 0x333;
        }
    }
    if (self->speed.y) {
        if (*(s32 *)&self->speed.y > 0) {
            self->speed.y -= 0x333;
        } else {
            self->speed.y += 0x333;
        }
    }
}

/* In front of the wall that it belongs to. */
void move_in_front(Actor *self, u8 *wall) {
    s32 way;
    way = *(s32 *)&((Actor *)wall)->pushed_way & 0xc000;
    switch (way) {                              /* irregular */
    case 0x0:
        self->z += 0x32000;
        my->way = 0;
        return;
    case 0x4000:
        self->x += 0x32000;
        my->way = 1;
        return;
    case 0x8000:
        self->z += -0x32000;
        my->way = 2;
        return;
    case 0xc000:
        self->x += -0x32000;
        my->way = 3;
    }
}

void fan_update(Actor *self) {
    if (g_game_flags & 0x400000) {
        own->step++;
        if (own->step < 0x96) {
            if (own->frames < 60) {
                own->frames++;
            }
        }
        if (own->step >= 0x96) {
            if (own->frames >= 0x15) {
                own->frames--;
            }
        }
        if (own->step >= 251) {
            own->step = 0;
        }
        self->turn.z += (s16)((own->frames / 5) * 0x10);
    }
    square_draw_near(self);
}

/* The fan drawn at three places. */
void fans_three_update(Actor *self) {
    s32 kind;
    s16 way;
    s32 x;
    s32 z;
    x = self->x;
    z = self->z;
    way = self->turn.y;
    kind = own->what;
    if (g_game_flags & 0x400000) {
        own->step++;
        if (own->step < 0x96) {
            if (own->frames < 60) {
                own->frames++;
            }
        }
        if (own->step >= 0x96) {
            if (own->frames >= 0x15) {
                own->frames--;
            }
        }
        if (own->step >= 251) {
            own->step = 0;
        }
        self->turn.z += (s16)((own->frames / 5) * 0x10);
    }
    square_draw_near(self);
    self->x -= 0x380000;
    square_draw_near(self);
    self->x += 0x480000;
    self->z -= 0x300000;
    own->what &= -0xc001;
    own->what |= 0x4000;
    square_draw_near(self);
    self->x = x;
    self->z = z;
    self->turn.y = way;
    own->what = kind;
}

void fans_two_update(Actor *self) {
    s32 x, z, kind;
    s16 way;
    x = self->x;
    z = self->z;
    way = self->turn.y;
    kind = own->what;
    if (g_game_flags & 0x400000) {
        own->step++;
        if (own->step < 150) {
            if (own->frames < 60) {
                own->frames++;
            }
        }
        if (own->step >= 150) {
            if (own->frames > 20) {
                own->frames--;
            }
        }
        if (own->step > 250) {
            own->step = 0;
        }
        self->turn.z += (s16)((own->frames / 5) << 4);
    }
    square_draw_near(self);
    own->what &= ~0xc000;
    own->what |= 0x4000;
    self->x += 0x200000;
    square_draw_near(self);
    self->x = x;
    self->z = z;
    self->turn.y = way;
    own->what = kind;
}

void fans_four_update(Actor *self) {
    s32 x, z, kind;
    s16 way;
    x = self->x;
    z = self->z;
    way = self->turn.y;
    kind = own->what;
    if (g_game_flags & 0x400000) {
        own->step++;
        if (own->step < 150) {
            if (own->frames < 60) {
                own->frames++;
            }
        }
        if (own->step >= 150) {
            if (own->frames > 20) {
                own->frames--;
            }
        }
        if (own->step > 250) {
            own->step = 0;
        }
        self->turn.z += (s16)((own->frames / 5) << 4);
    }
    square_draw_near(self);
    own->what &= ~0xc000;
    own->what |= 0x4000;
    self->x += 0x200000;
    self->z -= 0x80000;
    square_draw_near(self);
    own->what &= ~0xc000;
    own->what |= 0x8000;
    self->x -= 0x100000;
    self->z -= 0x380000;
    square_draw_near(self);
    own->what &= ~0xc000;
    own->what |= 0xc000;
    self->x -= 0x200000;
    self->z += 0x100000;
    square_draw_near(self);
    self->x = x;
    self->z = z;
    self->turn.y = way;
    own->what = kind;
}

