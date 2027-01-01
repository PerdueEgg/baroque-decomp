#include "creature.h"

/* Only in STEST: a sound test, left on the disc. It works with the libraries of the main program at other addresses. */

/* Seven lines, each with what is chosen on it, and a place of its own that the sound comes from. */
typedef struct {
    long line;                  /* "long": the compiler keeps copies apart that it would join for an int */
    u8 *names[10];              /* 0x04 */
    long unk2c[10];
    long number[10];             /* 0x54: which sound; -1 = none */
    long bank[10];               /* 0x7c: which file of sounds is to be loaded */
    long loaded[10];             /* 0xa4 */
    Actor at[10];               /* 0xcc */
} SoundTest;
typedef struct { u8 *name; s16 first, count; } SoundBank;
#define TEST D_82050b70

extern __declspec(data) u16 D_82050770[];
extern u8 *func_80050ee0(s32 letter);
extern void func_8004e8a8(), func_8004e9a0();
extern __declspec(data) u8 D_82050970[];
extern __declspec(data) SoundTest D_82050b70;
extern __declspec(data) SoundBank D_820504d0[];
extern __declspec(data) u8 D_82050608[], D_82050618[], D_82050620[];
extern u8 g_bone_7_text[2], g_bone_8_text[2];
extern __declspec(data) u8 D_8205064c[], D_8205065c[], D_8205066c[], D_8205068c[], D_820506a0[], D_820506b8[], D_820506d0[], D_820506ec[], D_82050708[], D_8205071c[], D_82050730[], D_8205074c[];
extern __declspec(data) struct { u16 held, pressed; } D_800b25c8;
extern __declspec(data) Vec3 D_800b288c;
extern u8 D_80068bf3;
extern u8 g_bone_9_text[2], g_bone_10_text[2];
extern void func_8004e910(), func_80013320(), func_80013edc(), func_800102a8(), func_8003dae0(), func_80012c88(), func_80012804(), func_80012a14(), func_8001472c();
extern __declspec(data) u8 D_8205062c[], D_8205063c[];
void stest_4f040(s8 *to, s8 *from);
void stest_4f2a4(s32 x, s32 y, s32 letter, s32 color);
void stest_4f39c(s32 x, s32 y, u8 *text, s32 color);
void stest_4f450(s32 x, s32 y, s32 value, s32 width, u16 color);
void stest_4f4fc(s32 x, s32 y, s32 value, s32 width, u16 color);
void stest_4f5a4(void);
void stest_4f600(s32 line);
void stest_4f8d0(void);

void stest_4f040(s8 *to, s8 *from) {
    s32 c;
    u16 wide;
    while (1) {
        if ((c = *from) == 0) {
            break;
        }
        if (c >= '0' && c <= '9') {
            wide = c - '0' + 0x824f;
            *to++ = wide >> 8;
            *to++ = wide & 0xff;
        } else if (c >= 'A' && c <= 'Z') {
            wide = c - 'A' + 0x8260;
            *to++ = wide >> 8;
            *to++ = wide & 0xff;
        } else if (c >= 'a' && c <= 'z') {
            wide = c - 'a' + 0x8281;
            *to++ = wide >> 8;
            *to++ = wide & 0xff;
        } else if (c == ' ') {
            wide = c - ' ' + 0x8140;
            *to++ = wide >> 8;
            *to++ = wide & 0xff;
        } else if (c == '-') {
            wide = c - '-' + 0x817c;
            *to++ = wide >> 8;
            *to++ = wide & 0xff;
        } else if (c == '+') {
            wide = c - '+' + 0x817b;
            *to++ = wide >> 8;
            *to++ = wide & 0xff;
        } else if (c & 0x80) {
            *to++ = *from++;
            *to++ = *from;
        } else if (c == ' ') {
            *to++ = 0x81;
            *to++ = 0x40;
        } else if (c == '@') {
            *to++ = *from++;
            *to++ = *from;
        } else if (c == '\n') {
            *to++ = c;
        }
        from++;
    }
    *to = 0;
}

void stest_4f2a4(s32 x, s32 y, s32 letter, s32 color) {
    RECT area;
    u16 *to;
    u8 *dots;
    s32 column, row;
    u8 bit;
    to = D_82050770;
    dots = func_80050ee0(letter);
    dots--;
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            if (!(column & 7)) {
                dots++;
                bit = 0x80;
            }
            if (*dots & bit) {
                *to = color;
            } else {
                *to = 0;
            }
            to++;
            bit >>= 1;
        }
    }
    area.x = x;
    area.y = y;
    area.w = 16;
    area.h = 16;
    func_8004e8a8(0);
    func_8004e9a0(&area, D_82050770);
}

void stest_4f39c(s32 x, s32 y, u8 *text, s32 color) {
    s32 left;
    u8 *from;
    u32 c;
    from = D_82050970;
    stest_4f040((s8 *)D_82050970, (s8 *)text);
    left = x;
    while (1) {
        c = *from;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            x = left;
            y += 16;
        } else {
            from++;
            c = c << 8 | *from;
            stest_4f2a4(x, y, c, color);
            x += 16;
        }
        from++;
    }
}

void stest_4f450(s32 x, s32 y, s32 value, s32 width, u16 color) {
    u8 text[20];
    s32 i;
    u8 fill;
    if (width < 0) {
        width = -width;
        fill = '0';
    } else {
        fill = ' ';
    }
    text[width] = 0;
    for (i = 0; i < width; i++) {
        text[i] = fill;
    }
    do {
        i--;
        if (i < 0) {
            break;
        }
        text[i] = value % 10 + '0';
        value /= 10;
    } while (value);
    stest_4f39c(x, y, text, color);
}

void stest_4f4fc(s32 x, s32 y, s32 value, s32 width, u16 color) {
    u8 text[20];
    s32 i, digit;
    u8 fill;
    if (width < 0) {
        width = -width;
        fill = '0';
    } else {
        fill = ' ';
    }
    text[width] = 0;
    for (i = 0; i < width; i++) {
        text[i] = fill;
    }
    do {
        i--;
        if (i < 0) {
            break;
        }
        digit = value & 15;
        if (digit < 10) {
            text[i] = digit + '0';
        } else {
            text[i] = digit + 'A' - 10;
        }
        value >>= 4;
    } while (value);
    stest_4f39c(x, y, text, color);
}

void stest_4f5a4(void) {
    if (D_80068bf3 == 0) {
        stest_4f39c(0x90, 0x100, D_8205062c, 0x7fff);
        return;
    }
    stest_4f39c(0x90, 0x100, D_8205063c, 0x7fff);
}

void stest_4f600(s32 line) {
    s32 off;
    if (line >= 5) {
        if (TEST.names[line]) {
            stest_4f39c(0x60, line * 16 + 0x40, TEST.names[line], 0x7fff);
        } else {
            stest_4f39c(0x60, line * 16 + 0x40, D_82050608, 0x7fff);
        }
    } else {
        if (TEST.bank[line] >= 0) {
            if (TEST.bank[line] == TEST.loaded[line]) {
                stest_4f39c(0x60, line * 16 + 0x40, D_820504d0[TEST.bank[line]].name, 0x7fff);
            } else {
                stest_4f39c(0x60, line * 16 + 0x40, D_820504d0[TEST.bank[line]].name, 0x3ff);
            }
        } else {
            stest_4f39c(0x60, line * 16 + 0x40, D_82050608, 0x7fff);
        }
    }
    if (TEST.number[line] >= 0) {
        stest_4f4fc(0xd0, line * 16 + 0x40, TEST.number[line], 2, 0x7fff);
    } else {
        stest_4f39c(0xd0, line * 16 + 0x40, D_82050618, 0x7fff);
    }
    if (line < 6) {
        off = TEST.at[line].x >> 12;
        off -= 0x100;
        if (off == 0) {
            stest_4f39c(0x120, line * 16 + 0x40, D_82050620, 0xffff);
        } else if (off < 0) {
            stest_4f39c(0x120, line * 16 + 0x40, g_bone_7_text, 0xffff);
            stest_4f450(0x130, line * 16 + 0x40, -off, 3, 0x7fff);
        } else if (off > 0) {
            stest_4f39c(0x120, line * 16 + 0x40, g_bone_8_text, 0xffff);
            stest_4f450(0x130, line * 16 + 0x40, off, 3, 0x7fff);
        }
    }
}

void stest_4f8d0(void) {
    RECT area;
    s32 i, shown;
    u16 wait;
    u16 held;
    u16 keys;
    u16 repeated;
    s32 number;
    s32 count;
    area.x = 0;
    area.y = 0;
    area.w = 640;
    area.h = 480;
    func_8004e910(&area, 0, 0, 0);
    TEST.line = 0;
    shown = -1;
    D_800b288c.x = 0x100000;
    D_800b288c.z = 0;
    for (i = 0; i < 10; i++) {
        TEST.names[i] = 0;
        TEST.number[i] = -1;
        TEST.bank[i] = -1;
        TEST.loaded[i] = -1;
        TEST.at[i].x = 0x100000;
        TEST.at[i].z = 0x40000;
    }
    TEST.bank[0] = TEST.loaded[0] = 0;
    TEST.names[5] = D_8205064c;
    TEST.names[6] = D_8205065c;
    stest_4f39c(0x60, 0x28, D_8205066c, 0x7fff);
    stest_4f39c(0x80, 0x120, D_8205068c, 0x7fff);
    stest_4f39c(0x80, 0x130, D_820506a0, 0x7fff);
    stest_4f39c(0x80, 0x140, D_820506b8, 0x7fff);
    stest_4f39c(0x80, 0x150, D_820506d0, 0x7fff);
    stest_4f39c(0x80, 0x160, D_820506ec, 0x7fff);
    stest_4f39c(0x80, 0x170, D_82050708, 0x7fff);
    stest_4f39c(0x80, 0x180, D_8205071c, 0x7fff);
    stest_4f39c(0x80, 0x190, D_82050730, 0x7fff);
    stest_4f39c(0x80, 0x1a0, D_8205074c, 0x7fff);
    stest_4f5a4();
    for (i = 0; i < 7; i++) {
        stest_4f600(i);
    }
    repeated = held = 0;
    while (1) {
        func_80013320();
        func_80013edc(0xffff);
        func_800102a8();
        func_8003dae0();
        if (D_800b25c8.held == held) {
            if (wait == 0) {
                keys = repeated;
                wait = 4;
            } else {
                keys = 0;
                wait--;
            }
        } else {
            held = D_800b25c8.held;
            keys = D_800b25c8.pressed;
            repeated = D_800b25c8.pressed;
            wait = 16;
        }
        if (D_800b25c8.pressed & 0x800) {
            break;
        }
        if (D_800b25c8.pressed & 0x4000) {
            TEST.line = (TEST.line + 1) % 7;
        } else if (D_800b25c8.pressed & 0x1000) {
            TEST.line = (TEST.line + 6) % 7;
        } else if (keys & 0x2000) {
            switch (TEST.line) {
            case 5:
                TEST.number[TEST.line] = (TEST.number[TEST.line] + 1) % 184;
                break;
            case 6:
                TEST.number[TEST.line] = (TEST.number[TEST.line] + 1) % 9;
                break;
            default:
                if (TEST.loaded[TEST.line] >= 0) {
                    count = D_820504d0[TEST.loaded[TEST.line]].count;
                    if (TEST.number[TEST.line] >= 0) {
                        TEST.number[TEST.line] = (TEST.number[TEST.line] + 1) % count;
                    } else {
                        TEST.number[TEST.line] = 0;
                    }
                }
            }
            stest_4f600(TEST.line);
        } else if (keys & 0x8000) {
            switch (TEST.line) {
            case 5:
                number = TEST.number[TEST.line] + 184;
                TEST.number[TEST.line] = (number - 1) % 184;
                break;
            case 6:
                number = TEST.number[TEST.line] + 9;
                TEST.number[TEST.line] = (number - 1) % 9;
                break;
            default:
                if (TEST.loaded[TEST.line] >= 0) {
                    count = D_820504d0[TEST.loaded[TEST.line]].count;
                    if (TEST.number[TEST.line] >= 0) {
                        TEST.number[TEST.line] = (TEST.number[TEST.line] + count - 1) % count;
                    } else {
                        TEST.number[TEST.line] = 0;
                    }
                }
            }
            stest_4f600(TEST.line);
        } else if (D_800b25c8.pressed & 0x20) {
            if (TEST.number[TEST.line] >= 0) {
                switch (TEST.line) {
                case 5:
                    func_80012c88(TEST.number[TEST.line] + 0xaa00, 0, &TEST.at[TEST.line]);
                    break;
                case 6:
                    func_80012c88((TEST.number[TEST.line] << 8) + 0x28cd, 0, 0);
                    break;
                default:
                    if (TEST.loaded[TEST.line] >= 0) {
                        func_80012c88(TEST.number[TEST.line] + D_820504d0[TEST.loaded[TEST.line]].first, 0, &TEST.at[TEST.line]);
                    }
                }
            }
        } else if (D_800b25c8.pressed & 0x40) {
            func_80012c88(0, 0, 0);
            func_80012804();
            for (i = 0; i < 7; i++) {
                TEST.number[i] = -1;
                stest_4f600(i);
            }
        } else if (D_800b25c8.pressed & 0x80) {
            func_80012c88(0, 0, 0);
            func_80012804();
            for (i = 0; i < 7; i++) {
                TEST.number[i] = -1;
                stest_4f600(i);
            }
            func_80012a14(0, 1);
            for (i = 1; i < 5; i++) {
                if (TEST.bank[i] >= 0) {
                    func_80012a14(D_820504d0[TEST.bank[i]].first, 1);
                    TEST.loaded[i] = TEST.bank[i];
                    stest_4f600(i);
                }
            }
        } else if (D_800b25c8.pressed & 0x10) {
            D_80068bf3 ^= 1;
            func_8001472c();
            stest_4f5a4();
        } else if (D_800b25c8.pressed & 8) {
            if ((s32)TEST.line > 0 && TEST.line < 5) {
                TEST.bank[TEST.line] = (TEST.bank[TEST.line] + 1) % 39;
                stest_4f600(TEST.line);
            }
        } else if (D_800b25c8.pressed & 4) {
            if ((s32)TEST.line > 0 && TEST.line < 5) {
                TEST.bank[TEST.line] = (TEST.bank[TEST.line] + 38) % 39;
                stest_4f600(TEST.line);
            }
        } else if (keys & 2) {
            if (TEST.at[TEST.line].x < 0x200000) {
                TEST.at[TEST.line].x += 0x1000;
                stest_4f600(TEST.line);
            }
        } else if (keys & 1) {
            if (TEST.at[TEST.line].x > 0) {
                TEST.at[TEST.line].x -= 0x1000;
                stest_4f600(TEST.line);
            }
        }
        if (TEST.line != shown) {
            stest_4f39c(0x40, shown * 16 + 0x40, g_bone_9_text, 0x7fff);
            stest_4f39c(0x40, TEST.line * 16 + 0x40, g_bone_10_text, 0x7fff);
            shown = TEST.line;
        }
    }
}
