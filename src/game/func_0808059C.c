// SYMBOL gSndTab 0x08D2BAE4
// SYMBOL gSeDef 0x08A69068
// SYMBOL gGame 0x02028110

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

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
    u8 pad0[0x1C];
    s32 x;
};

struct C {
    u8 pad0[0xC];
    s32 fC;
};

struct Obj {
    u8 f0;
    u8 f1;
    u8 pad2[6];
    u32 flags;
    u32 flags2;
    u8 pad10[0x1C - 0x10];
    s32 x;
    s32 y;
    u8 pad24[0x2C - 0x24];
    s16 vx;
    s16 vy;
    u8 pad30[0x4C - 0x30];
    u32 f4C;
    u32 pad50;
    u32 f54;
    u8 pad58[0x93 - 0x58];
    u8 f93;
    u8 pad94[0xA4 - 0x94];
    u8 fA4;
    u8 state;
    u8 fA6;
    u8 padA7[0xBD - 0xA7];
    u8 fBD;
    u8 padBE[0xD4 - 0xBE];
    struct Target *tgt;
    u8 padD8[4];
    struct C *c;
};

extern struct SndEnt *gSndTab[];
extern struct SeDef gSeDef[];
extern struct Game gGame;

extern void func_0810ADB8(s32);
extern void func_08080FF0(struct Obj *);
extern void func_080812A4(struct Obj *);
extern void func_08080910(struct Obj *);
extern void func_08080D64(struct Obj *);
extern void func_0800CFDC(struct Obj *);
extern void func_0807FE78(struct Obj *);

static inline s16 get_maxvx(struct Obj *a)
{
    if (a->f0 != 1)
        return 0x260;
    switch (a->fA6) {
    case 0:
        return 0x260;
    case 1:
        return 0x280;
    case 2:
        return 0x2C0;
    default:
        return 0x300;
    }
}

void func_0808059C(struct Obj *a)
{
    switch (a->state) {
    case 9:
        if (!(a->flags & 2))
            break;
        a->vy = -0x480;
        a->vx = 0;
        a->f1 = 0;
        if (a->fBD == 3) {
            s16 maxvx = get_maxvx(a);
            if ((a->vx = (a->tgt->x - a->x) >> 5) > maxvx)
                a->vx = maxvx;
            if (a->vx < -maxvx)
                a->vx = -maxvx;
        }
        a->flags |= 0x20;
        a->flags |= 4;
        a->state = 10;
        {
            struct SndEnt *e = gSndTab[gSeDef[0xC8].id];
            if ((e->f4 < 0 || e->f9 <= gSeDef[0xC8].p[2]) &&
                (gSeDef[0xC8].id == 0 || !(gGame.f4 & 0x400))) {
                func_0810ADB8(0xC8);
            }
        }
        break;
    case 10:
        if (a->vy > -0x40) {
            a->state = 11;
            a->flags &= ~4;
            a->flags &= ~2;
            switch (a->fBD) {
            case 0:
                func_08080910(a);
                return;
            case 1:
                func_08080FF0(a);
                return;
            case 2:
                func_080812A4(a);
                return;
            }
        }
    case 11:
        if (a->state == 11 && (a->flags & 2)) {
            a->flags |= 4;
            a->state = 12;
        }
    case 12:
        if (a->fBD == 3) {
            s32 dx = a->tgt->x - a->x;
            if (dx < 0)
                dx = a->x - a->tgt->x;
            if (a->state == 0x14) {
                if (dx <= 0x1FFF) {
                    if (a->flags & 1) {
                        a->vx += 8;
                        if (a->vx < -0x300)
                            a->vx = -0x300;
                        else if (a->vx > 0x300)
                            a->vx = 0x300;
                    } else {
                        a->vx -= 8;
                        if (a->vx > 0x300)
                            a->vx = 0x300;
                        else if (a->vx < -0x300)
                            a->vx = -0x300;
                    }
                } else if (dx <= 0x27FF) {
                    if (a->vx < 0) {
                        a->vx += 0x20;
                        if (a->vx > 0)
                            a->vx = 0;
                    } else {
                        a->vx -= 0x20;
                        if (a->vx < 0)
                            a->vx = 0;
                    }
                } else {
                    if (a->flags & 1) {
                        a->vx -= 8;
                        if (a->vx < -0x300)
                            a->vx = -0x300;
                        else if (a->vx > 0x300)
                            a->vx = 0x300;
                    } else {
                        a->vx += 8;
                        if (a->vx > 0x300)
                            a->vx = 0x300;
                        else if (a->vx < -0x300)
                            a->vx = -0x300;
                    }
                }
            }
        }
        if (a->c->fC + 0x20 < (a->y >> 8)) {
            func_08080910(a);
            break;
        }
        if (a->f1 & 1) {
            if (a->fBD == 3) {
                func_08080D64(a);
                break;
            }
            a->flags &= ~4;
            a->state = 13;
            {
                struct SndEnt *e = gSndTab[gSeDef[0xCB].id];
                if ((e->f4 < 0 || e->f9 <= gSeDef[0xCB].p[2]) &&
                    (gSeDef[0xCB].id == 0 || !(gGame.f4 & 0x400))) {
                    func_0810ADB8(0xCB);
                }
            }
        }
        break;
    case 13:
        if (a->flags & 2) {
            a->flags2 &= ~8;
            if (a->flags2 & 0x40000000) {
                if (a->flags2 & 0x10000000) {
                    a->f4C -= 2;
                    a->f54 = 0x40000021;
                    a->flags2 &= ~0x10000000;
                    a->flags2 &= ~0x40000000;
                    if (a->fA4 != 0)
                        a->f93 = a->fA4;
                    func_0800CFDC(a);
                }
                a->flags2 &= ~0x10000000;
            }
            func_0807FE78(a);
        }
        break;
    }
}
