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

struct Obj {
    u8 f0;
    u8 f1;
    s16 f2;
    s16 f4;
    u16 pad6;
    u32 flags;
    u32 flags2;
    u8 pad10[0x2c - 0x10];
    s16 vx;
    s16 vy;
    u8 pad30[0xa5 - 0x30];
    u8 state;
    u8 f_a6;
    u8 f_a7;
    u8 pad_a8[0xbc - 0xa8];
    u8 f_bc;
    u8 f_bd;
};

extern struct SndEnt *gSndTab[];
extern struct SeDef gSeDef[];
extern struct Game gGame;

extern void func_0810ADB8(int);
extern void func_08069CD8(struct Obj *);
extern void func_0806A03C(struct Obj *);
extern void func_08069EDC(struct Obj *);

#define DIFF_VAL(p, a, b, c, d) ({ \
    int _v; \
    if ((p)->f0 != 1) _v = (a); \
    else switch ((p)->f_a6) { \
    case 0: _v = (a); break; \
    case 1: _v = (b); break; \
    case 2: _v = (c); break; \
    default: _v = (d); break; \
    } \
    _v; \
})

void func_0806A2C0(struct Obj *p)
{
    if (p->f1 & 4) {
        p->flags ^= 1;
        p->vx = -p->vx;
    }

    switch (p->state) {
    case 1:
        if (p->f2 == 0x80) {
            {
                struct SndEnt *e = gSndTab[gSeDef[0xCA].id];
                if ((e->f4 < 0 || e->f9 <= gSeDef[0xCA].p[2]) &&
                    (gSeDef[0xCA].id == 0 || !(gGame.f4 & 0x400))) {
                    func_0810ADB8(0xCA);
                }
            }
            p->flags |= 0x20;
            p->vx = DIFF_VAL(p, 0x100, 0x120, 0x140, 0x180);
            p->vy = DIFF_VAL(p, -0x280, -0x280, -0x280, -0x280);
            if (p->f_a7 == 1 && !(p->flags2 & 0x10000000)) {
                p->vx += 0x80;
            }
            if (p->flags & 1) {
                p->vx = -p->vx;
            }
            if (p->f_bd) {
                p->vx = -p->vx;
            }
        }
        if (p->vy > 0) {
            p->flags |= 4;
            p->state = 2;
        }
        /* fall through */
    case 2:
        if (p->state == 2 || (p->state == 1 && p->f2 > 0x80)) {
            if (p->f1 & 1) {
                p->vx = 0;
                p->vy = 0;
                p->state = 3;
                p->flags &= ~4;
                p->f4 = 0;
                if (p->f_bc) {
                    p->f_bc--;
                    p->state = 1;
                }
            }
        }
        break;
    case 3:
        p->f4++;
        if (p->f4 > 4) {
            switch (p->f_a7) {
            case 0:
            default:
                func_08069CD8(p);
                break;
            case 1:
                if (p->flags2 & 0x10000000) {
                    func_0806A03C(p);
                } else {
                    func_08069EDC(p);
                }
                break;
            }
        }
        break;
    }
}
