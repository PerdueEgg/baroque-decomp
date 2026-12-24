#include "main.h"

/* The controller: buttons, the analog sticks turned into a second d-pad, and the two motors. */

extern u8 g_draw_shown;                       /* 0 = there is no controller to read */
extern u16 g_pad_held_before, g_pad_held;      /* bit clear = held */
extern u16 g_pad_right, g_pad_left;    /* the sticks: x in the high byte, y in the low one */
extern u16 g_stick, g_stick_before;
extern __declspec(data) u8 g_pad_buffer[];
extern __declspec(data) u8 g_motor_align[6];
extern u8 g_motor[2];                   /* the small motor (or 0x40 on an old pad), the big one */
extern s32 g_motor_off;                 /* 1 = the player does not want them */
extern s16 g_motor_time;                /* frames until the motors stop */
extern s32 PadGetState(s32 port);
extern s32 PadInfoMode(s32 port, s32 what, s32 n);
extern void PadSetAct(s32 port, u8 *data, s32 size);
extern s32 PadSetActAlign(s32 port, u8 *data);

void pad_copy(s32 kind, u16 *out);
enum { PAD_PLAIN = 1, PAD_STICKS = 2 };

#define PAD_KIND (g_pad_buffer[1] & 0xf0)       /* 0x40 = a plain pad, 0x70 = one with sticks */

/* Tells the pad which byte drives which motor. */
#define MOTOR_ALIGN() \
    g_motor_align[0] = 0; \
    g_motor_align[1] = 1

void pad_copy_stick(s32 kind, Pad *pad) {
    pad->pressed = g_pad_held_before & (g_pad_held ^ 0xffff);
    pad->repeated = g_pad_held & (g_pad_held_before ^ 0xffff);
    pad->held = g_pad_held ^ 0xffff;
    pad->x = g_pad_left >> 8;
    pad->y = g_pad_left;
    pad->right_y = 0;
    pad->right_x = 0;
    g_stick_before = g_stick;
    g_stick = 0;
    if (pad->y < 0x40) {
        g_stick |= 0x1000;
    } else if (pad->y > 0xc0) {
        g_stick |= 0x4000;
    }
    if (pad->x < 0x40) {
        g_stick |= 0x8000;
    } else if (pad->x > 0xc0) {
        g_stick |= 0x2000;
    }
    pad->stick_pressed = g_stick & (g_stick_before ^ 0xffff);
    pad->stick_repeated = g_stick_before & (g_stick ^ 0xffff);
    pad->stick_held = g_stick;
    if (pad->x > 0x48 && pad->x < 0xa8) {
        pad->x = 0x80;
    }
    if (pad->y > 0x48 && pad->y < 0xa8) {
        pad->y = 0x80;
    }
}

/* Takes over what the pad sent since the last frame. */
void pad_update(void) {
    if (g_draw_shown) {
        g_pad_held_before = g_pad_held;
        if (g_pad_buffer[0] == 0) {
            if (PAD_KIND == 0x40 || PAD_KIND == 0x70) {
                g_pad_held = g_pad_buffer[2] << 8 | g_pad_buffer[3];
                if (PAD_KIND == 0x70) {
                    g_pad_right = g_pad_left;
                    g_pad_left = g_pad_buffer[6] << 8 | g_pad_buffer[7];
                }
            } else {
                g_pad_held = 0xffff;
                g_pad_left = 0x8080;
            }
        } else {
            g_pad_held = 0xffff;
            g_pad_left = 0x8080;
        }
    } else {
        g_pad_held = 0xffff;
        g_pad_left = 0x8080;
    }
}

/* The same between two frames: only adds what was let go. */
void pad_update_more(void) {
    if (g_draw_shown) {
        if (g_pad_buffer[0] == 0) {
            if (PAD_KIND == 0x40 || PAD_KIND == 0x70) {
                g_pad_held |= g_pad_buffer[2] << 8 | g_pad_buffer[3];
                if (PAD_KIND == 0x70) {
                    g_pad_right = g_pad_left;
                    g_pad_left |= g_pad_buffer[6] << 8 | g_pad_buffer[7];
                }
            } else {
                g_pad_held = 0xffff;
                g_pad_left = 0x8080;
            }
        } else {
            g_pad_held = 0xffff;
            g_pad_left = 0x8080;
        }
    } else {
        g_pad_held = 0xffff;
        g_pad_left = 0x8080;
    }
}

s32 pad_get(s32 port, s32 slot) {
    if (g_pad_buffer[0] == 0) {
        if (PAD_KIND == 0x40) {
            return PAD_PLAIN;
        }
        if (PAD_KIND == 0x70) {
            return PAD_STICKS;
        }
    }
    return 0;
}

void pad_read(s32 kind, Pad *pad) {
    if (kind == PAD_PLAIN) {
        pad->type = 2;
        pad_copy(kind, &pad->held);
    } else if (kind == PAD_STICKS) {
        pad->type = 0x16;
        pad_copy_stick(kind, pad);
    } else {
        pad->type = 0;
    }
}

/* Turns the motors on for a moment, to show that they are on. Returns 1 if that is done. */
s32 motor_ready(void) {
    s32 state, result;
    if (g_motor_off) {
        return 1;
    }
    do {
        result = state = PadGetState(0);
        if (state == 0) goto done;
    } while (PadGetState(0) != 6 && PadGetState(0) != 2);
    if (PadInfoMode(0, 2, 0)) {
        if (g_motor_time < -4) {
            g_motor_align[0] = 0;
            g_motor[0] = g_motor_align[1] = 1;
            g_motor_align[2] = g_motor_align[3] = g_motor_align[4] = g_motor_align[5] = 0xff;
            PadSetAct(0, g_motor, 2);
            PadSetActAlign(0, g_motor_align);
            g_motor_time = 10;
            return 1;
        }
    } else if (g_motor_time < -4) {
        g_motor[0] = 0x40;
        g_motor[1] = 1;
        PadSetAct(0, g_motor, 2);
        g_motor_time = 10;
        return 1;
    }
    result = 0;
done:
    return result;
}

void motor_stop(void) {
    while (1) {
        if (PadGetState(0) == 0) {
            return;
        }
        if (PadGetState(0) == 6 || PadGetState(0) == 2) {
            break;
        }
    }
    if (PadInfoMode(0, 2, 0)) {
        MOTOR_ALIGN();
        g_motor[0] = 0;
        g_motor_align[2] = g_motor_align[3] = g_motor_align[4] = g_motor_align[5] = 0xff;
        PadSetAct(0, g_motor, 2);
        PadSetActAlign(0, g_motor_align);
    } else {
        g_motor[0] = 0x40;
        g_motor[1] = 0;
        PadSetAct(0, g_motor, 2);
    }
    g_motor_time = -10;
}

/* Runs the big motor at the given strength for a number of frames. */
s32 motor_set(u8 strength, s16 frames) {
    s32 state, result;
    if (g_motor_off) {
        return 1;
    }
    if (!PadInfoMode(0, 2, 0)) {
        return 0;
    }
    do {
        result = state = PadGetState(0);
        if (state == 0) goto done;
    } while (PadGetState(0) != 6 && PadGetState(0) != 2);
    if (PadGetState(0) == 2) {
        return 0;
    }
    PadSetAct(0, g_motor, 2);
    if (PadInfoMode(0, 2, 0)) {
        if (g_motor_time < 0) {
            MOTOR_ALIGN();
            g_motor[1] = strength;
            g_motor_align[2] = g_motor_align[3] = g_motor_align[4] = g_motor_align[5] = 0xff;
            PadSetActAlign(0, g_motor_align);
            g_motor_time = frames;
        }
        return 1;
    }
    result = 0;
done:
    return result;
}

void motor_quiet(void) {
    if (PadInfoMode(0, 2, 0)) {
        while (1) {
            if (PadGetState(0) == 0) {
                return;
            }
            if (PadGetState(0) == 6 || PadGetState(0) == 2) {
                break;
            }
        }
        if (PadGetState(0) != 2) {
            PadSetAct(0, g_motor, 2);
            if (PadInfoMode(0, 2, 0)) {
                MOTOR_ALIGN();
                g_motor[1] = 0;
                g_motor_align[2] = g_motor_align[3] = g_motor_align[4] = g_motor_align[5] = 0xff;
                PadSetActAlign(0, g_motor_align);
                g_motor_time = -10;
            }
        }
    }
}
