// SYMBOL gRng 0x03006C50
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
    u8 pad[0x1C];
    s32 x1c;
    s32 x20;
};

struct Actor {
    u8 pad0[8];
    u32 flags;
    u32 flags2;
    void (*x10)(struct Actor *);
    u8 pad14[0x1C - 0x14];
    s32 x1c;
    s32 x20;
    u8 pad24[0x2C - 0x24];
    s16 vx;
    s16 vy;
    u8 pad30[0x40 - 0x30];
    s16 x40;
    u8 pad42[0x69 - 0x42];
    s8 x69;
    u8 pad6A[0x6E - 0x6A];
    s16 x6e;
    u8 pad70[0xA6 - 0x70];
    u8 xa6;
    u8 xa7;
    u8 padA8[0xBD - 0xA8];
    u8 xbd;
    u8 padBE[0xD4 - 0xBE];
    struct Target *xd4;
};

extern u32 gRng;
extern struct SndEnt *gSndTab[];
extern struct SeDef gSeDef[];
extern struct Game gGame;

extern void func_0805ED00(struct Actor *, int, void (*)(struct Actor *));
extern void func_08003CB4(struct Actor *);
extern void func_08003B90(struct Actor *, int, int);
extern void func_0810ADB8(int);
extern void func_080723A4(struct Actor *);
extern void func_08072B14(struct Actor *);

void func_0807225C(struct Actor *p)
{
    func_0805ED00(p, 0xC, func_080723A4);
    p->vx = 0;
    p->vy = -0x180;
    p->flags &= ~0x400;
    p->flags &= ~0x200;
    p->flags2 |= 8;
    p->x1c = p->xd4->x1c;
    p->x20 = p->xd4->x20 - 0x4000;
    if (p->x6e >= (p->x20 >> 8) + p->x69) {
        p->x20 = (p->x6e - p->x69) >> 8;
    }
    func_08003CB4(p);
    func_08003B90(p, 1, 0x2E);
    if (p->xa7 != 0) {
        p->x40 >>= 1;
    }
    if (p->xa7 == 0 && p->xa6 != 0) {
        u32 r;
        u8 v;
        gRng = gRng * 0x196225 + 0x3C6EF35F;
        r = gRng >> 16;
        if (r <= 0x5554)
            v = 0;
        else if (r <= 0xAAA9)
            v = 1;
        else
            v = 2;
        p->xbd = v;
        if (p->xa6 != 0) {
            p->x10 = func_08072B14;
        }
    }
    {
        struct SndEnt *e = gSndTab[gSeDef[0xC8].id];
        if ((e->f4 < 0 || e->f9 <= gSeDef[0xC8].p[2]) &&
            (gSeDef[0xC8].id == 0 || !(gGame.f4 & 0x400))) {
            func_0810ADB8(0xC8);
        }
    }
}
