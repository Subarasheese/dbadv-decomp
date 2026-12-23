// SYMBOL gTbl_08A45D52 0x08A45D52
// SYMBOL gTbl_08A384D0 0x08A384D0
// SYMBOL gSinTable 0x08D26750
// SYMBOL gSndTab 0x08D2BAE4
// SYMBOL gSeDef 0x08A69068
// SYMBOL gGame 0x02028110

#include "gba.h"

struct SndEnt {
    u32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
};

struct SeDef {
    u8 *p;
    u16 id;
    u16 pad;
};

struct Game {
    u32 f0;
    u32 f4;
};

struct Target {
    u8 pad[0x1C];
    s32 x;
    s32 y;
};

struct Owner {
    u8 f0;
    u8 pad1[0x20 - 1];
    s32 y;
    u8 pad24[0x8E - 0x24];
    u8 f8E;
    u8 pad8F[0xA6 - 0x8F];
    u8 fA6;
    u8 padA7[0xD4 - 0xA7];
    struct Target *target;
};

struct Actor {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s16 timer;
    s16 state;
    u32 flags;
    u8 padC[0x1C - 0xC];
    s32 x;
    s32 y;
    u8 pad24[0x2C - 0x24];
    s16 vx;
    s16 vy;
    u8 pad30[4];
    s16 f34;
    s16 f36;
    u8 pad38[3];
    s8 f3B;
    u8 f3C;
    u8 f3D;
    u8 pad3E[2];
    u16 f40;
    u8 pad42[0x60 - 0x42];
    struct Owner *owner;
    u8 pad64[4];
    s8 f68;
    s8 f69;
    u8 pad6A[0x8E - 0x6A];
    u8 f8E;
};

extern const s16 gTbl_08A45D52[];
extern const u8 gTbl_08A384D0[];
extern const s16 gSinTable[];
extern struct SndEnt *gSndTab[];
extern struct SeDef gSeDef[];
extern struct Game gGame;

extern void func_08004040(struct Actor *, int, int);
extern void func_08003B90(struct Actor *, int, int);
extern void func_0807AED4(struct Actor *);
extern u16 func_08115A80(s16, s16);
extern u8 func_0800768C(struct Actor *, int, int);
extern void func_0810ADB8(int);
extern void func_0800CF78(int);

void func_0807A9B8(struct Actor *p)
{
    if (!(p->owner != 0 && p->timer > 0 && (u8)(p->owner->f8E - 0x15) <= 9)) {
        if ((p->flags & 0x40000000) && (u8)(p->owner->f8E - 0x15) > 9) {
            func_0807AED4(p);
            return;
        }
        if (p->state <= 1) {
            p->flags &= ~0x10000;
            p->state = 2;
            p->timer = 0;
            if (p->flags & 0x40000000) {
                if (p->f8E == 0) {
                    func_08004040(p, 1, 0x49);
                    p->f40 += 0x3C;
                } else if (p->f8E == 0x28) {
                    func_08004040(p, 1, 0x47);
                } else {
                    func_08004040(p, 1, 0x48);
                }
                p->f40 += 0xA;
            } else {
                if (p->f8E == 0) {
                    func_08003B90(p, 1, 0x49);
                } else if (p->f8E == 0x28) {
                    func_08003B90(p, 1, 0x47);
                } else {
                    func_08003B90(p, 1, 0x48);
                }
            }
        }
    }

    switch (p->state) {
    case 0:
        p->timer--;
        if (p->owner != 0) {
            if (p->y > p->owner->y - (p->f68 << 8)) {
                p->state = 1;
                if (p->flags & 0x40000000) {
                    p->flags &= ~0x10000;
                }
            }
        }
        break;

    case 1:
        p->timer--;
        p->vy = gTbl_08A45D52[(p->timer >> 3) & 3];
        if (p->owner != 0 && p->f69 == 1 && p->timer > 0x10) {
            if ((p->owner->target->x - p->x >= 0
                     ? p->owner->target->x - p->x
                     : p->x - p->owner->target->x) <= 0xFFF) {
                p->timer = 0x10;
            }
        }
        break;

    case 2:
        p->vy = 0;
        p->f3C = gTbl_08A384D0[p->timer & 7];
        p->f3D = gTbl_08A384D0[p->timer & 7];
        p->timer++;
        if (p->timer > 8) {
            p->f3C = 0;
            p->f3D = 0;
            p->state = 3;
            if (p->f69 == 2 && p->owner != 0) {
                struct Owner *owner = p->owner;
                s16 angle;
                s32 speed;
                s16 dx = (owner->target->x - p->x) >> 8;
                s16 dy = (owner->target->y - p->y) >> 8;
                angle = func_08115A80(dx, dy) >> 6;
                if (owner->f0 != 1) {
                    speed = 0x300;
                } else {
                    switch (owner->fA6) {
                    case 0:
                        speed = 0x300;
                        break;
                    case 1:
                        speed = 0x380;
                        break;
                    case 2:
                        speed = 0x400;
                        break;
                    default:
                        speed = 0x400;
                        break;
                    }
                }
                p->vx = (gSinTable[angle + 256] * speed) >> 14;
                p->vy = (gSinTable[angle] * speed) >> 14;
            } else {
                if (p->f69 == 3) {
                    p->vy = 0x200;
                } else {
                    p->vy = 0x200;
                }
                p->f34 = 0x60;
                p->f36 = 0x700;
                p->flags = (p->flags & ~0x40) | 0x20;
            }
        }
        break;

    case 3:
        if (p->f69 != 4) {
            if (p->f3B != 0 && p->f1 != 0) {
                func_0807AED4(p);
                return;
            }
            if (p->f1 == 0) {
                p->f3B = 1;
            }
        } else {
            if (p->vy > 0x6FF)
                p->vy = 0x700;
            if (func_0800768C(p, 0, 0x2A)) {
                if (p->f3B != 0) {
                    struct SndEnt *e = gSndTab[gSeDef[0x193].id];
                    if ((e->f4 < 0 || e->f9 <= gSeDef[0x193].p[2]) &&
                        (gSeDef[0x193].id == 0 || !(gGame.f4 & 0x400))) {
                        func_0810ADB8(0x193);
                    }
                    p->vy = -0x200;
                    p->flags &= ~0x10000;
                    func_0800CF78(4);
                    p->state = 4;
                }
                if (p->flags & 0x40000) {
                    p->flags |= 0x200;
                }
            } else {
                p->f3B = 1;
            }
        }
        break;

    case 4:
        if (p->vy > 0x6FF)
            p->vy = 0x700;
        break;
    }

    if (p->f69 != 4 && (p->flags & 0x60000)) {
        func_0807AED4(p);
    }
}
