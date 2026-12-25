#include "saturn.h"
/* The Hanged Man (Hungones), number 12. It hangs from the ceiling, swings, and lets out a bad smell; below half of its health it falls down and goes on on the
 * ground. The PlayStation version has the same functions (../../src/enemy/hanged_man.c), but its swinging does not show there: see docs/saturn.md. */

typedef struct HangedMan {
    ACTOR_HEAD(HangedMan)
    union { s32 swing; struct { u8 wait, step, clouds_left, smelled; } b; } a;      /* 0x60 */
    union { s32 reach; struct { u8 pause, swings_left, strike_wait; } b; } c;       /* 0x64 */
    union { s32 pull; u8 heard; } d;                                                /* 0x68: how hard it swings: 0x10000 in the strike */
    u8 unused_6c, falls;                                                            /* 0x6c */
    s32 unused_70[3];
    s32 scale_x, scale_y;                                                           /* 0x7c */
} HangedMan;

extern u8 hanged_man_body[], g_enemy_powers[];
extern s32 hanged_man_scripts[];
extern u16 g_hanged_man_power, g_hanged_man_ground_power;
void hanged_man(HangedMan *self);

HangedMan *hanged_man_make(void) {
    HangedMan *self = (HangedMan *)actor_add(hanged_man, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 12);
    actor_reset_info(self);
    self->model = hanged_man_body;
    self->flags |= 0x20;
    self->unused_6c = 0;
    return self;
}

void hanged_man_hang(HangedMan *self) {
    self->y = -0x700000;
}

void hanged_man_smell_begin(HangedMan *self) {
    self->a.b.wait = 30;
    self->a.b.step = 0;
    self->a.b.clouds_left = 10;
    self->a.b.smelled = 0;
    self->c.reach = 0xa0000;
    self->d.heard = 0;
}

/* Lower when the player is in lust: it looks different then. */
void hanged_man_keep_height(HangedMan *self) {
    if (g_player.flags & IN_LUST) {
        self->y = -0x380000;
    } else {
        self->y = -0x700000;
    }
}

void hanged_man_look_out(HangedMan *self) {
    hanged_man_keep_height(self);
    if ((g_frame_count & 1) != (g_turn_count & 1)) {
        if (actor_sees_near(self, g_actors, 0x8c0000, 0x7f00) || (self->flags & 0x2100)) {
            actor_next_state(self);
        }
    }
}

void hanged_man_wake_begin(HangedMan *self) {
    sound_play(0xaa79, 0, self);
    self->turn.x = 0;
    self->a.swing = 0x20000;
    self->d.pull = 0x5000;
    self->c.b.pause = 10;
    self->c.b.swings_left = 20;
    self->c.b.strike_wait = 0;
}

void hanged_man_strike_begin(HangedMan *self) {
    self->turn.x = 0;
    self->a.swing = -0x40000;
    self->d.pull = 0x10000;
    self->c.b.pause = 26;
    self->c.b.swings_left = 15;
    self->c.b.strike_wait = 15;
}

/* To and fro; in the strike it hits on the way. */
void hanged_man_swing(HangedMan *self) {
    Actor *target;
    hanged_man_keep_height(self);
    if (self->c.b.strike_wait == 6) {
        sound_play(0xaa7a, 0, self);
    }
    if (self->c.b.strike_wait) {
        if (self->c.b.strike_wait < 12) {
            actor_walk_to(self, g_actors, 0x50000, 0x80000);
        }
        if (--self->c.b.strike_wait == 0) {
            target = nearest_target(self, 0x6e0000, 0x2000, 0);
            if (target) {
                actor_set_attack(self, g_hanged_man_power, 0);
                actor_hit(self, target, 0x6e0000, -0x1000000, 0);
                sound_play(0xaa23, 0, self);
            }
        }
    }
    if (self->c.b.pause == 0) {
        if (self->turn.x < 0) {
            self->a.swing += self->d.pull;
        } else {
            self->a.swing -= self->d.pull;
        }
        self->turn.x += self->a.swing;
        if (--self->c.b.swings_left == 0) {
            if (self->d.pull == 0x10000) {
                actor_set_state(self, 2);
            } else {
                actor_next_state(self);
            }
            self->turn.x = 0;
            TURN_TO_PLAYER(self);
        }
    } else {
        self->c.b.pause--;
    }
}

void hanged_man_go_begin(HangedMan *self) {
    self->turn.x = 0;
    self->turn.z = 0;
    self->a.swing = 0x10000;
}

/* Sways from side to side. */
void hanged_man_go(HangedMan *self) {
    hanged_man_keep_height(self);
    if (actor_health_percent(self) < 51) {
        self->turn.z = 0;
        actor_set_state(self, 6);
        return;
    }
    if (self->turn.z < 0) {
        self->a.swing += 0x3000;
    } else {
        self->a.swing -= 0x3000;
    }
    self->turn.z += self->a.swing;
}

void hanged_man_choose(HangedMan *self) {
    if (!(self->flags & HELD)) {
        if (actor_health_percent(self) < 51) {
            self->turn.z = 0;
            actor_set_state(self, 6);
            return;
        }
        self->a.b.wait = 10;
        self->turn.z = 0;
        if ((random_bits() & 15) < 4) {
            actor_set_state(self, 4);
            self->a.b.step = 15;
        } else {
            actor_next_state(self);
        }
    }
}

void hanged_man_fall_begin(HangedMan *self) {
    self->turn.z = 0;
    self->turn.x = 0;
    self->dy = 0;
    hanged_man_keep_height(self);
    self->a.b.wait = 22;
    self->falls = 1;
}

void hanged_man_fall(HangedMan *self) {
    if (self->a.b.wait == 0) {
        self->dy += 0x9999;
        self->y += self->dy;
        if (g_player.flags & IN_LUST) {
            if (self->y > -0x80000) {
                self->y = 0;
                actor_next_state(self);
            }
        } else if (self->y > -0x440000) {
            actor_next_state(self);
        }
    } else {
        self->a.b.wait--;
    }
}

void hanged_man_land(HangedMan *self) {
    if (self->falls == 0) {
        actor_set_state(self, 2);
        return;
    }
    sound_play(0x1b01, 0, self);
    self->scale_y = 0x9999;
    self->a.b.wait = 0;
    self->a.b.step = 0;
    self->y = 0;
    actor_next_state(self);
}

void hanged_man_ground_wait_begin(HangedMan *self) {
    u16 waits[13] = {9, 9, 15, 9, 9, 15, 9, 9, 9, 9, 9, 9, 15};
    self->a.b.wait = waits[self->a.b.step];
}

void hanged_man_ground_wait(HangedMan *self) {
    if (self->scale_y != 0x10000) {
        self->scale_y += 0x3333;
        if (self->scale_y > 0x10000) {
            self->scale_y = 0x10000;
        }
    } else {
        TURN_TO_PLAYER(self);
        if (!(self->flags & HELD)) {
            if (--self->a.b.wait == 0) {
                actor_next_state(self);
            }
        }
    }
}

void hanged_man_ground_strike_begin(HangedMan *self) {
    self->a.b.wait = 5;
}

/* Bends forward when it strikes. */
void hanged_man_ground_strike(HangedMan *self) {
    Actor *target;
    if (--self->a.b.wait == 0) {
        self->turn.x = 0x100000;
        target = nearest_target(self, 0x6e0000, 0x2800, 0);
        if (target) {
            actor_set_attack(self, g_hanged_man_ground_power, 0);
            actor_hit(self, target, 0x6e0000, -0x1000000, 0);
            sound_play(0xaa91, 0, self);
        } else {
            sound_play(0x1b02, 0, self);
        }
        if (++self->a.b.step > 12) {
            self->a.b.step = 0;
        }
    } else {
        self->turn.x = 0;
    }
}

void hanged_man(HangedMan *self) {
    actor_run_script(self, hanged_man_scripts);
}
