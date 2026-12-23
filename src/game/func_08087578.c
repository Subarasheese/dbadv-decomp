// SYMBOL gRng 0x03006C50

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct Target {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
};

struct Obj {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x84 - 0x24];
    s16 f84;
    s16 f86;
    u8 pad88[0xD4 - 0x88];
    struct Target *tgt;
};

extern u32 gRng;

extern void func_08089658(struct Obj *);
extern void func_080878E8(struct Obj *);
extern void func_08087A94(struct Obj *, s32);
extern void func_080896B4(struct Obj *);
extern void func_08087E5C(struct Obj *);

void func_08087578(struct Obj *a)
{
    s8 r;
    s32 dx, dy;
    s8 w0, w1, w2, w3, w4, w5, w6, w7;

    gRng = gRng * 0x196225 + 0x3C6EF35F;
    r = (gRng >> 16) & 0xF;

    dx = a->tgt->x - a->x;
    if (dx < 0)
        dx = a->x - a->tgt->x;
    dy = a->tgt->y - a->y;

    if (dx <= 0x3BFF) {
        w0 = 4;
        w1 = 0;
        w2 = 3;
        w4 = 2;
        w3 = 3;
        w5 = 2;
        w7 = 2;
        w6 = 1;
    } else {
        w0 = 2;
        w1 = 5;
        w2 = 2;
        w4 = 2;
        w3 = 2;
        w5 = 2;
        w7 = 0;
        w6 = 1;
    }

    if (a->f84 <= 0x77) {
        w0 = 16;
        w6 = 0;
        w7 = 0;
        w4 = 0;
        w3 = 0;
        w2 = 0;
        w1 = 0;
        w5 = 0;
    } else if (a->f84 <= 0x9F) {
        w0 = 8;
    }

    if (a->f84 > 0xD0) {
        w1 += w0;
        w7 += w6;
        w0 = 0;
        w6 = 0;
    }

    if (a->f86 <= 0x2F) {
        w5 = 16;
        w6 = 0;
        w7 = 0;
        w4 = 0;
        w3 = 0;
        w2 = 0;
        w1 = 0;
        w0 = 0;
    } else if (a->f86 > 0x88) {
        w4 = 16;
        w6 = 0;
        w7 = 0;
        w5 = 0;
        w3 = 0;
        w2 = 0;
        w1 = 0;
        w0 = 0;
    } else if (a->f86 <= 0x3F || (dy < 0 && dy > -0x3C00)) {
        w3 += w2;
        w5 += w4;
        w2 = 0;
        w4 = 0;
    } else if (a->f86 > 0x70 || (dy >= 0 && dy <= 0x3BFF)) {
        w2 += w3;
        w4 += w5;
        w3 = 0;
        w5 = 0;
    }

    r -= w0;
    if (r < 0) {
        func_08089658(a);
        return;
    }
    r -= w1;
    if (r < 0) {
        func_080878E8(a);
        return;
    }
    r -= w2;
    if (r < 0) {
        func_08087A94(a, -1);
        return;
    }
    r -= w3;
    if (r < 0) {
        func_08087A94(a, 1);
        return;
    }
    r -= w4;
    if (r < 0) {
        func_08087A94(a, -2);
        return;
    }
    r -= w5;
    if (r < 0) {
        func_08087A94(a, 2);
        return;
    }
    r -= w6;
    if (r < 0) {
        func_080896B4(a);
        return;
    }
    r -= w7;
    if (r < 0) {
        func_08087E5C(a);
    }
}
