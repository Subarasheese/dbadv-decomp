// SYMBOL gRng 0x03006C50

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct Target {
    u8 pad[0x1c];
    s32 x;
};

struct Target2 {
    u8 pad[0x1c];
    u32 f1c;
};

struct Obj {
    u8 pad0[8];
    u32 flags;
    u32 flags2;
    u8 pad10[0x1c - 0x10];
    s32 x;
    u8 pad20[0x3b - 0x20];
    s8 f3b;
    u8 pad3c[0x84 - 0x3c];
    u16 f84;
    u8 pad86[0xa6 - 0x86];
    u8 f_a6;
    u8 pad_a7[0xb4 - 0xa7];
    s16 f_b4;
    u8 pad_b6[0xd4 - 0xb6];
    struct Target *o;
    u32 pad_d8;
    struct Target2 *o2;
};

extern u32 gRng;

extern s32 func_08005A58(struct Target *, struct Obj *, s32, s32, s32, s32);
extern void func_08062DCC(struct Obj *);
extern void func_08062614(struct Obj *);
extern void func_08062C90(struct Obj *);
extern void func_08061F80(struct Obj *);
extern void func_08064724(struct Obj *, s32);
extern void func_08062F6C(struct Obj *, s32);

void func_08062438(struct Obj *p)
{
    s8 r;
    s32 a;
    s8 b;
    s8 c;

    gRng = gRng * 0x196225 + 0x3C6EF35F;
    r = (gRng >> 16) & 15;
    c = 1;
    a = 1;
    b = 7;

    if (p->o->x > p->x)
        p->flags &= ~1;
    else
        p->flags |= 1;

    if ((p->o2->f1c & 0x600) == 0x200 && p->f3b == 0) {
        func_08062DCC(p);
        return;
    }

    if (p->f84 > 0x20 && p->f84 <= 0xCF) {
        u32 thr;
        gRng = gRng * 0x196225 + 0x3C6EF35F;
        thr = 0x77FF;
        gRng = gRng * 0x196225 + 0x3C6EF35F;
        thr -= ((gRng >> 16) & 0xFFF);
        if ((u32)(p->x - p->o->x >= 0 ? p->x - p->o->x : p->o->x - p->x) < thr || ++p->f_b4 > 0x10) {
            p->flags2 |= 0x10000000;
            func_08062614(p);
            return;
        }
    }

    if (p->f_a6 || (gRng = gRng * 0x196225 + 0x3C6EF35F, (gRng >> 16) & 1)) {
        if (func_08005A58(p->o, p, 0x18, -0x18, 0xB4, 0x30) << 16) {
            a = 2;
            if (p->f_a6)
                a = 4;
        }
    }

    if ((p->o2->f1c & 0x600) == 0x200) {
        b += a;
        a = 0;
    }

    r = r - c;
    if (r < 0) {
        func_08062C90(p);
        return;
    }
    r -= a;
    if (r < 0) {
        func_08061F80(p);
        return;
    }
    r -= b;
    if (r < 0) {
        func_08064724(p, 0);
        return;
    }
    r -= 7;
    if (r < 0) {
        func_08062F6C(p, 2);
    }
}
