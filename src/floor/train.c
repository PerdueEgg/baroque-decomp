#include "creature.h"

/* Only in TRAIN. Made from the drafts; what some of it is for is not clear yet. */

CREATURE(Thing, union { struct { u8 unk58; u8 unk59; u8 unk5a; u8 unk5b; }; s32 unk58_s32; }; s32 unk5c; union { s32 unk60; struct { u8 unk60_u8; u8 end61; u16 end62; }; };)
#define my ((Thing *)self)

/* The words that things of this file keep for themselves. */
typedef union Own {
    struct { u8 padc00[0x58]; s8 c58; s8 c59; };
    struct { u8 padw00[0x74]; s32 w74; s32 w78; s32 w7c; };
} Own;
#define own ((Own *)self)

extern __declspec(data) u8 D_800c4f30;

/* What the main program of that earlier build had there: moving something, the parts x and z of a length, a sound. */
extern void func_8001d650(s32 length, s16 up, s16 angle, void *actor);
extern s32 func_8001d738(s32 length, s16 up, s16 angle);
extern s32 func_8001d7a0(s32 length, s16 up, s16 angle);
extern void func_8004e150(Actor *actor, u16 what, s32 how);
extern void *func_80045e04(Actor *actor);
extern u32 func_80046f88(void);
extern u32 func_8012a1fc(void);

void train_90bc4(Actor *self);
extern u16 D_80068dc6;
extern u16 g_frame;

void train_90710(Actor *self);
extern __declspec(data) u8 D_80136528;
extern __declspec(data) Model D_820a9a20;
extern __declspec(data) u16 D_800776ea;

void train_91cec(Actor *self);
extern __declspec(data) u8 D_80136578;
void train_91ba0();
extern void train_90324_twin();
extern void train_90324_twin_();
extern void train_90324_twin__();
extern void train_90324();
extern void train_90324();
extern void train_90324();
extern __declspec(data) u8 D_820a0f7c[];
extern __declspec(data) u8 D_820a1008[];
extern __declspec(data) u8 D_820a104c[];
extern __declspec(data) u8 D_820a73d0[];
extern __declspec(data) s32 D_820a73e4[];
extern __declspec(data) u8 D_820a8798[];
extern __declspec(data) Model D_820a9a04;
extern __declspec(data) u16 D_820a9a34[];
extern __declspec(data) u8 D_820aa05c[];
extern __declspec(data) u16 D_800776ec;
extern __declspec(data) u16 D_800776f0;
extern __declspec(data) u16 D_800776f2;
extern __declspec(data) u16 D_800776f4;
extern __declspec(data) u16 D_800c3f5c;
extern __declspec(data) s16 D_800c4744;
extern __declspec(data) u16 D_800c4746;
extern __declspec(data) s16 D_800c4748;

extern __declspec(data) u8 D_800c56b0;
void train_911a8();
void train_90040(void);
void *train_90070(void);
void *train_900f4(void);
void *train_901a8(void);
void *train_90234(void);
void *train_902c8(void);
void train_90324(s32 self);
void train_90354();
void train_90568(Actor *self);
void train_905cc(Actor *self);
void train_907ac(Actor *self);
void train_907dc(Actor *self);
void train_90a0c(Actor *self);
void train_90a30(Actor *self);
void train_90aac(Actor *self);
void train_90b10(Actor *self);
void train_90b50(s32 self);
void train_90b78(s32 self);
void train_90c64(Actor *self);
void train_90d7c(Actor *self);
void train_90e38(Actor *self);
void train_90f9c(Actor *self);
void train_90ff8(Actor *self);
void train_9115c(Actor *self);
void train_91478(Actor *self);
void train_914e4(Actor *self);
void train_915c8(Actor *self);
void train_91800(Actor *self);
void train_91874(Actor *self);
void train_91a40(Actor *self);
void train_922f0(Actor *self);
void train_9236c(Actor *self);
s32 train_92398(void);
s32 train_923c8(void);
s32 train_9240c(void);
s32 train_92450(void);
s32 train_92480(void);
s32 train_924c4(void);
s32 train_92500(void);
s32 train_9253c(Actor *self);

EFFECT(Train90354, s32 unk5c; s32 unk60;)

EFFECT(Train91Ba0, s32 pad5c; s32 unk60;)

EFFECT(Train911A8, s32 unk5c; s32 pad60; s32 unk64;)

void train_90040(void) {
    func_80104660(0xb, 0);
    train_902c8();
}

void *train_90070(void) {
    u8 *temp_v0;
    temp_v0 = (void *)(func_800466e0(&train_90324_twin, 1, 0));
    if (temp_v0 == 0) {
        return 0;
    }
    func_80045a84(temp_v0, 0x17);
    func_80045ed4(temp_v0);
    (*(s32 **)((u8 *)temp_v0 + 0x30)) = (void *)(&D_820a9a04);
    ((Own *)temp_v0)->c58 = 0;
    ((Own *)temp_v0)->c59 = 0;
    return temp_v0;
}

void *train_900f4(void) {
    u8 *temp_v0;
    temp_v0 = (void *)(func_800466e0(&train_90324_twin_, 1, 0));
    if (temp_v0 == 0) {
        return 0;
    }
    func_80045a84(temp_v0, 0x1a);
    func_80045ed4(temp_v0);
    (*(s32 **)((u8 *)temp_v0 + 0x30)) = (void *)(D_820a8798);
    ((Actor *)temp_v0)->flags = (s32)(((Actor *)temp_v0)->flags | 0x20);
    ((Own *)temp_v0)->w74 = ((Own *)temp_v0)->w78 = ((Own *)temp_v0)->w7c = 0x4cc;
    ((Actor *)temp_v0)->y = -0x22000;
    func_80048310(temp_v0);
    return temp_v0;
}

void *train_901a8(void) {
    u8 *temp_v0;
    temp_v0 = (void *)(func_800466e0(&train_90324_twin__, 1, 0));
    if (temp_v0 == 0) {
        return 0;
    }
    func_80045a84(temp_v0, 0x19);
    func_80045ed4(temp_v0);
    ((Own *)temp_v0)->w74 = ((Own *)temp_v0)->w78 = ((Own *)temp_v0)->w7c = 0x800;
    (*(s32 **)((u8 *)temp_v0 + 0x30)) = (void *)(D_820a73d0);
    return temp_v0;
}

void *train_90234(void) {
    u8 *temp_v0;
    temp_v0 = (void *)(func_800466e0(train_90324, 1, 0));
    if (temp_v0 == 0) {
        return 0;
    }
    func_80045a84(temp_v0, 0x18);
    func_80045ed4(temp_v0);
    (*(s32 **)((u8 *)temp_v0 + 0x30)) = (void *)(D_820a0f7c);
    ((Own *)temp_v0)->w74 = ((Own *)temp_v0)->w78 = ((Own *)temp_v0)->w7c = 0x999;
    ((Actor *)temp_v0)->y = 0x4000;
    return temp_v0;
}

void *train_902c8(void) {
    u8 *temp_v0;
    temp_v0 = (void *)(func_800466e0(train_922f0, 1, 0));
    if (temp_v0 == 0) {
        return 0;
    }
    ((Own *)temp_v0)->c59 = 4;
    return temp_v0;
}

void train_90324(s32 self) {
    func_8004c128(self, D_820a1008);
}

void train_90354(Train90354 *self) {
    Actor *temp_s1;
    if (!(self->state & STARTED)) {
        temp_s1 = self->owner;
        self->at.x += func_8001d738(-0xa000, 0, temp_s1->angle);
        self->at.z += func_8001d7a0(-0xa000, 0, temp_s1->angle);
        self->at.y = -0xc000;
        self->speed.x = func_8001d738(-0x2666, 0, temp_s1->angle);
        self->speed.z = func_8001d7a0(-0x2666, 0, temp_s1->angle);
        self->size.x = self->size.y = self->size.z = 0x1000;
        self->unk5c = 5;
        self->unk60 = 2;
        self->turn.z = func_80046f88() & 0xf80;
        self->state |= STARTED | MAY_END;
    }
    if (self->size.z < 0xf000) {
        self->size.x = self->size.y = self->size.z += 0xb33;
    } else {
        func_80046d64(self);
        return;
    }
    self->at.x += self->speed.x;
    self->at.z += self->speed.z;
    func_80047300(self, 0, D_820a104c, &self->turn, &self->at, &self->size, (s32)(s16)self->unk5c, 0, 0, 0);
    if (self->unk5c != 8) {
        if (--self->unk60 == 0) {
            self->unk5c++;
            self->unk60 = 2;
        }
    }
}

void train_90568(Actor *self) {
    self->dy = -0x2800;
    func_80046a9c(self, train_90354);
    self->flags |= 0x20;
    func_80013cf8(0xaa54, 0, self);
}

void train_905cc(Actor *self) {
    self->flags |= 0x20;
    self->y += self->dy;
    self->dy += 0x333;
    if ((self->dy > 0) && (self->y >= 0x4001)) {
        self->y = 0x4000;
        self->flags &= ~0x20;
        if (!(self->flags & HELD) && (func_8004a7c4(self, &D_800c4f30, 0x100000, 0x800) != 0)) {
            func_8004e0f4(self);
            return;
        }
        self->dy = -0x2800;
        func_80013cf8(0xaa54, 0, self);
        func_80046a9c(self, train_90354);
        goto block_6;
    }
block_6:
    self->scale_x = ((s32)self->y / 80) + 0x999;
    self->scale_y = 0x999 - ((s32)self->y / 80);
}

void train_90710(Actor *self) {
    if (self->flags & 0x2100) {
        func_8004e0f4(self);
        return;
    }
    if ((D_80068dc6 & 1) != (g_frame & 1) && func_8004a7c4(self, &D_800c4f30, 0x180000, 0x3800)) {
        func_8004e0f4(self);
    }
}

void train_907ac(Actor *self) {
    my->unk58 = 0xa;
    my->unk59 = 0xd;
    my->unk5a = 0;
}

void train_907dc(Actor *self) {
    s32 temp_v0_2;
    s32 dy;
    if (my->unk58) {
        if (--my->unk58 == 0) {
            self->dy = -0x7000;
            self->flags |= 0x20;
            func_80013cf8(0xaa5a, 0, self);
        }
    } else {
        if (my->unk59) {
            my->unk59--;
            if (my->unk59 >= 8) {
                func_8004ad2c(self, &D_800c4f30, 0x9800, 0x30);
            } else {
                dy = self->dy;
                func_8001d650(0x9800, 0, self->angle, self);
                self->dy = dy;
                if (func_800392a8(self, &D_800c4f30, 0) == 0) {
                    self->x += self->dx;
                    self->z += self->dz;
                }
            }
            if (my->unk5a == 0) {
                temp_v0_2 = func_8004aa6c(self, 0x50000, 0x1000, 0);
                if (temp_v0_2) {
                    my->unk5a++;
                    func_8004e150(self, D_800776ec, 0);
                    func_8001aee4(self, temp_v0_2, 0x50000, -0x1000, 0);
                    func_80013cf8(0xaa57, 0, self);
                }
            }
        }
        self->y += self->dy;
        self->dy += 0x1000;
        if (self->y >= 0x4001) {
            self->y = 0x4000;
            self->flags &= ~0x20;
        }
    }
}

void train_90a0c(Actor *self) {
    self->wait = 0xf;
}

void train_90a30(Actor *self) {
    if (--self->wait == 0) {
        func_8004e0f4(self);
    }
}

/* The things that are kept for an actor were in another order then. */
typedef struct { u8 unused_00[8]; u16 item; } OldInfo;

void train_90aac(Actor *self) {
    OldInfo *info = func_80045e04(self);
    self->y = D_820a73e4[info->item - 1];
}

void train_90b10(Actor *self) {
    self->flags |= 0x20;
    self->y = 0;
    self->dy = -0x8000;
    self->wait = 0x10;
}

void train_90b50(s32 self) {
    train_90aac((Actor *)self);
}

void train_90b78(s32 self) {
    if ((u32)func_8004e378(self) < 0x33) {
        func_8004e208(self, 6);
    }
}

void train_90bc4(Actor *self) {
    if (self->flags & 0x2100) {
        func_8004e0f4(self);
        return;
    }
    if ((D_80068dc6 & 1) != (g_frame & 1) && func_8004a7c4(self, &D_800c4f30, 0x96000, 0x7f00)) {
        func_8004e0f4(self);
    }
}

void train_90c64(Actor *self) {
    s32 temp_v0;
    temp_v0 = func_8004aa6c(self, 0x8c000, 0x1000, 0);
    if (temp_v0) {
        func_8004e150(self, D_800776f0, 0);
        func_8001aee4(self, temp_v0, 0x8c000, -0x1000, 0);
        my->unk58_s32 = -0xa000;
        self->wait = 0xf;
        self->dy = -0x2000;
        my->unk60 = -0xccc;
        my->unk5c = 1;
        func_80013cf8(0x12d, 0, self);
        func_8004e0f4(self);
        return;
    }
    func_80013cf8(0x1802, 0, self);
    self->wait = 0xf;
    my->unk58_s32 = 0;
    my->unk5c = 0;
    my->unk60 = 0;
    func_8004e208(self, 4);
}

void train_90d7c(Actor *self) {
    if (--self->wait == 0) {
        self->scale_x = 0xb33;
        self->scale_y = 0xb33;
    } else {
        self->scale_x = 0x800;
        self->scale_y = 0x800;
    }
    self->y += self->dy;
    self->dy += 0xccc;
    if ((u16)self->wait >= 6) {
        func_8004ad2c(self, &D_800c4f30, 0x6000, 0x80);
    }
}

void train_90e38(Actor *self) {
    if ((my->unk58_s32 != 0) || (self->y != 0)) {
        self->dx = func_8001d738(my->unk58_s32, 0, self->angle);
        self->dz = func_8001d7a0(my->unk58_s32, 0, self->angle);
        if ((my->unk58_s32 != 0) && (func_800392a8(self, &D_800c4f30, 0) == 0)) {
            func_80046ef8(self);
        }
        if (my->unk58_s32) {
            my->unk58_s32 = my->unk58_s32 + 0x9800;
            if (my->unk58_s32 >= 0) {
                my->unk58_s32 = 0;
            }
        }
        self->y += self->dy;
        self->dy += 0x999;
        if (self->y > 0) {
            self->y = 0;
            self->flags &= ~0x20;
        }
    } else {
        if (--self->wait == 0) {
            func_8004e208(self, 1);
        }
    }
}

void train_90f9c(Actor *self) {
    self->y += self->dy;
    self->dy += 0x999;
    if (self->y > 0) {
        self->y = 0;
        self->dy = -0x7000;
    }
}

void train_90ff8(Actor *self) {
    u16 sp2E;
    Actor *other;
    Actor *temp_v0;
    for (sp2E = 0; sp2E < 8; sp2E++) {
        temp_v0 = (Actor *)func_80046a9c(self, train_911a8);
        if (temp_v0) {
            temp_v0->x = self->x;
            temp_v0->z = self->z;
        }
    }
    func_80013cf8(0x11d, 0x200, self);
    func_8004e150(self, D_800776f2, 1);
    other = (Actor *)&D_800c4f30;
    do {
        if ((self != other) && (other->model != 0) && !(other->flags & 0x1000) && (func_8004693c(self, other) < 0x64000)) {
            func_8001aee4(self, other, 0, -0x1000, 0);
        }
    } while (++other < (Actor *)&D_800c56b0);
    func_800469b4(self);
}

void train_9115c(Actor *self) {
    my->unk60_u8 = 0;
    my->unk58 = 3;
    my->unk59 = 0;
    self->dy = 0;
    func_80013cf8(0xaa6f, 0x200, self);
}

void train_911a8(Train911A8 *self) {
    s32 around, up;
    Vec3 at;
    s32 length;
    Vec3 size;
    if (!(self->state & STARTED)) {
        self->unk5c = 0;
        self->unk64 = 0;
        around = func_80046f88() & 0xff0;
        up = func_80046f88() & 0xff0;
        length = -((func_80046f88() & 0x3c000) + 0x2000);
        func_8001d650(length, up, around, self);
        self->size.x = self->speed.x;
        self->size.y = self->speed.y;
        self->size.z = self->speed.z;
        self->speed.x *= 2;
        self->speed.y *= 2;
        self->speed.z *= 2;
        self->state |= STARTED | MAY_END;
    }
    size.x = size.y = size.z = 0x1000;
    at.x = self->at.x + self->speed.x;
    at.y = self->at.y + self->speed.y;
    at.z = self->at.z + self->speed.z;
    func_80047300(self, 0, &D_80136528, &self->turn, &at, &size, (s32)(s16)(self->unk5c + 0x17), 2, 0, 0);
    at.x = self->at.x - self->speed.x;
    at.y = self->at.y - self->speed.y;
    at.z = self->at.z - self->speed.z;
    func_80047300(self, 0, &D_80136528, &self->turn, &at, &size, (s32)(s16)(self->unk5c + 0x17), 2, 0, 0);
    self->speed.x += self->size.x;
    self->speed.y += self->size.y;
    self->speed.z += self->size.z;
    if (++self->unk5c == 9) {
        func_80046d64(self);
    }
}

void train_91478(Actor *self) {
    if (!(self->flags & HELD) && (func_8004a7c4(self, &D_800c4f30, 0x3c000, 0) != 0)) {
        func_8004e0f4(self);
    }
}

void train_914e4(Actor *self) {
    u16 var_s1;
    var_s1 = 0;
    if (!(D_800c3f5c & 0xff00)) {
        if (func_8004a524(self, &D_800c4f30, 0x80000)) {
            var_s1 = 1;
        }
    } else if ((func_8004a4b0(self, &D_800c4f30) != 0xffff) || (func_8004a524(self, &D_800c4f30, 0x200000) != 0)) {
        var_s1 = 1;
    }
    if (var_s1) {
        self->flags |= 0x4000;
        func_8004e0f4(self);
    }
}

void train_915c8(Actor *self) {
    s32 hit;
    self->angle = func_8001d808(self, &D_800c4f30) * 0x10;
    switch (self->wait) {
    case 1:
        self->y += self->dy += 0x2800;
        if (self->y >= -0x1efff) {
            func_80013cf8(0xaa94, 0, self);
            self->scale_x = self->scale_y = self->scale_z = 0x666;
            self->y = -0x1f000;
            self->wait++;
            hit = func_8004aa6c(self, 0x4b000, 0, 0);
            if (hit) {
                func_8004e150(self, D_800776f4, 0);
                func_8001aee4(self, hit, 0x4b000, -0x1000, 0);
            }
        }
        func_8004ad2c(self, &D_800c4f30, 0x6000, 0x80);
        break;
    case 2:
        self->step++;
        self->scale_x = self->scale_y = self->scale_z = 0x4cc;
        if (self->step == 0x17) {
            func_8004e0f4(self);
            self->step = 0;
            self->y = -0x22000;
        }
        break;
    default:
        self->step++;
        if (self->step == 5) {
            self->wait++;
            self->step = 0;
            self->dy = -0x6000;
            self->dx = self->dx / 2;
            self->dz = self->dz / 2;
        }
        break;
    }
}

void train_91800(Actor *self) {
    func_8001d650(0x3000, 0, self->angle, self);
    self->wait = 0;
    self->step = 0;
}

void train_91874(Actor *self) {
    u8 temp_v0_2;
    switch (my->unk58) {                              /* irregular */
    case 0:
        if (self->y == 0) {
            self->scale_y = (s32)D_820a9a34[my->unk59];
            if (++my->unk59 == 8) {
                self->dx = self->x;
                self->dz = self->z;
                my->unk58 = 1;
                my->unk59 = 0x14;
                my->unk5a = 0x1e;
                my->unk5c = 0;
                return;
            }
        } else {
            if (my->unk58 == 0) {
                self->model = &D_820a9a04;
                if (func_80039168(self) == 0) {
                    func_80046ef8(self);
                }
                self->model = 0;
            } else {
                my->unk58--;
                func_80046ef8(self);
            }
            self->y += my->unk5c;
            my->unk5c += 0x1333;
            if (self->y > 0) {
                self->y = 0;
                self->scale_y = 0xa00;
                my->unk59 = 0;
                func_80013cf8(0x111, 0, self);
                return;
            }
            return;
        }
        break;
    case 1:
        if (--my->unk59 == 0) {
            func_8004e0f4(self);
            func_80013cf8(0xaaa4, 0, self);
        }
        break;
    }
}

void train_91a40(Actor *self) {
    Vec3 speed;
    if (my->unk5a & 1) {
        self->x = self->dx;
        self->z = self->dz;
    } else {
        self->x = self->dx + func_8001d738(-0x1000, 0, (s16)(func_80046f88() & 0xff0));
        self->z = self->dz + func_8001d7a0(-0x1000, 0, (s16)(func_80046f88() & 0xff0));
    }
    speed.x = self->dx;
    speed.y = self->dy;
    speed.z = self->dz;
    self->dx = self->dy = self->dz = 0;
    if (--my->unk5a == 0) {
        my->unk58 = 0;
        my->unk5b = 0;
        self->model = &D_820a9a04;
        self->flags &= ~0x1000;
        func_8004e0f4(self);
    }
    self->dx = speed.x;
    self->dy = speed.y;
    self->dz = speed.z;
}

void train_91ba0(Train91Ba0 *self) {
    if (!(self->state & STARTED)) {
        self->speed.x += func_8001d738(-0x2000, 0, self->turn.y);
        self->speed.z += func_8001d7a0(-0x2000, 0, self->turn.y);
        self->speed.y = -0x4000;
        self->size.x = self->size.y = self->size.z = 0xccc;
        self->unk60 = 2;
        self->state |= STARTED | MAY_END;
    }
    func_80046ef8(self);
    self->speed.y += 0xb33;
    func_80047300(self, 0, &D_80136578, &self->turn, &self->at, &self->size, (s32)(s16)(self->unk60 + 0x20), 2, 0, 0);
    if ((self->speed.y > 0) && (self->at.y > 0)) {
        func_80046d64(self);
    }
}

void train_91cec(Actor *self) {
    s32 around;
    u16 n;
    Actor *hit;
    Train91Ba0 *thing;
    u16 wait;
    switch (my->unk58) {
    case 0:
        around = func_80046f88() & 0xf80;
        for (n = 0; n < 32; n++) {
            func_8001d650(0x40000, 0, around, self);
            if (func_800392a8(self, &D_800c4f30, 0) == 0) {
                break;
            }
            around = around + 0x80 & 0xff0;
            if (n == 31) {
                break;
            }
        }
        func_8001d650(0x2800, 0, around, self);
        self->dy = 0;
        self->angle = around;
        my->unk5c = -0x8000;
        my->unk58 = 1;
        my->unk59 = 0;
        func_8004e208(self, 2);
        func_80013cf8(0xaaa2, 0, self);
        break;
    case 1:
        if (func_800392a8(self, &D_800c4f30, 0) == 0) {
            func_80046ef8(self);
        }
        self->y += my->unk5c;
        if (my->unk59 == 0) {
            hit = (Actor *)func_8004aa6c(self, 0x46000, 0x1800, 0);
            if (hit) {
                if (my->unk5b && !(self->flags & HELD)) {
                    func_8004e150(self, D_800776ea, 0);
                    func_8001aee4(self, hit, 0x46000, -0x1000, 0);
                    func_80013cf8(0x1904, 0, self);
                }
                func_8001d650(0x2800, 0, self->angle ^ 0x800, self);
                self->dy = 0;
                my->unk5c = -0x5000;
                func_80048310(self);
                my->unk59 = 1;
            }
        }
        my->unk5c += 0xb33;
        self->dy = my->unk5c;
        if (my->unk5c > 0x1000 && func_800391bc(self)) {
            func_80013cf8(0x111, 0, self);
            self->dx = self->dy = self->dz = 0;
            self->y = 0;
            my->unk58 = 2;
            my->unk59 = 0;
            if (self->flags & EXHAUSTED) {
                wait = 40;
            } else {
                wait = 0;
            }
            if (my->unk5b) {
                my->unk59 = wait + 7;
            } else {
                my->unk59 = wait + ((func_8012a1fc() & 7) + 10);
            }
            self->model = &D_820a9a20;
            func_8004e0f4(self);
        } else {
            self->dy = 0;
            if (self->y > 0xa000) {
                func_8012e390(self);
                func_80013cf8(0x128, 0x200, self);
                func_800469b4(self);
            }
        }
        break;
    case 2:
        if (!(self->flags & PARALYSED)) {
            my->unk59--;
        }
        if (my->unk59 == 0) {
            self->model = &D_820a9a04;
            func_80048310(self);
            my->unk58 = 0;
            if (func_8004a524(self, &D_800c4f30, 0xb4000) && !(self->flags & (CONFUSED | IN_DARKNESS))) {
                my->unk58 = 3;
                my->unk5b = 1;
            } else {
                my->unk58 = 0;
                my->unk5b = 0;
            }
        } else {
            hit = (Actor *)func_8004aa6c(self, 0x28000, 0xff00, 0);
            if (hit && !(hit->flags & 0x20)) {
                func_80046c2c(self);
                around = func_80046f88() & 0xf80;
                for (n = 0; n < 8; n++) {
                    if (!(thing = (Train91Ba0 *)func_80046a9c(self, train_91ba0))) {
                        break;
                    }
                    thing->turn.y = around;
                    around += 0x200;
                }
                if (hit == (Actor *)&D_800c4f30) {
                    func_8001cc7c(self);
                }
                func_80013cf8(0xaa85, 0x200, self);
                func_800469b4(self);
            }
        }
        break;
    case 3:
        around = func_8001d808(self, &D_800c4f30) * 0x10;
        func_8001d650(0x2800, 0, around, self);
        self->dy = 0;
        self->angle = around;
        my->unk5c = -0x8000;
        my->unk58 = 1;
        func_8004e0f4(self);
        func_80013cf8(0xaaa3, 0, self);
        break;
    }
}

void train_922f0(Actor *self) {
    if (my->unk59) {
        my->unk59--;
        return;
    }
    if (my->unk58) {
        func_800469b4(self);
    }
    func_8004c128(self, D_820aa05c);
}

void train_9236c(Actor *self) {
    my->unk58++;
}

s32 train_92398(void) {
    if (D_800c4748 < 0x1f) {
        return 0;
    }
    return 1;
}

s32 train_923c8(void) {
    Actor *a = (Actor *)&D_800c4f30;
    if (a->flags & STOMACH_ACHE) {
        return 0;
    }
    return 1;
}

s32 train_9240c(void) {
    Actor *a = (Actor *)&D_800c4f30;
    if (a->flags & 0x7f000000) {
        return 0;
    }
    return 1;
}

s32 train_92450(void) {
    if (D_800c4748 < 0x15) {
        return 0;
    }
    return 1;
}

s32 train_92480(void) {
    if (((s32)D_800c4746 / 3) > D_800c4744) {
        return 0;
    }
    return 1;
}

s32 train_924c4(void) {
    if (func_80123d40(0x300)) {
        return 0;
    }
    return 1;
}

s32 train_92500(void) {
    if (func_80123d40(0x100)) {
        return 0;
    }
    return 1;
}

s32 train_9253c(Actor *self) {
    my->unk58++;
    return 1;
}

