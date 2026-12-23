// SYMBOL gRng 0x03006C50
// SYMBOL gTab 0x08A442B4
// SYMBOL gB 0x02028110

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

struct C {
    u16 pad0;
    u16 idx;
};

struct Obj {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x1C - 0xC];
    s32 x;
    s32 y;
    u8 pad24[0x6C - 0x24];
    s16 f6C;
    u16 pad6E;
    s16 f70;
    u8 pad72[0xA6 - 0x72];
    u8 fA6;
    u8 padA7[0xB0 - 0xA7];
    s16 h;
    u8 padB2[0xD4 - 0xB2];
    struct Target *tgt;
    u8 padD8[4];
    struct C *c;
};

extern u32 gRng;
extern u16 gTab[];
extern u8 gB[];

extern s16 func_080A7418(void);
extern void func_0807C34C(struct Obj *);
extern void func_0807BBBC(struct Obj *);
extern void func_0807BE8C(struct Obj *, s32);
extern void func_0807BD40(struct Obj *, s32);
extern void func_0807BFDC(struct Obj *);
extern void func_0807C0D4(struct Obj *);
extern void func_0807C5E4(struct Obj *);
extern void func_0807C960(struct Obj *);
extern void func_0807CAAC(struct Obj *);

void func_0807B6C8(struct Obj *a)
{
    s8 r;
    s32 tx, ox, dx, px;
    s8 w0, w1, w3, w2, w4, w5, w6, w7, w8, w9;

    gRng = gRng * 0x196225 + 0x3C6EF35F;
    r = (gRng >> 16) & 0xF;

    tx = a->tgt->x;
    ox = a->x;
    dx = tx - ox;
    if (dx < 0)
        dx = ox - tx;

    if (tx > ox)
        a->flags &= ~1;
    else
        a->flags |= 1;

    if (dx <= 0x17FF) {
        w1 = 3;
        w2 = 0;
        w3 = 4;
        w4 = 0;
        w5 = 4;
        w6 = 2;
        w7 = 1;
        w8 = 1;
        w9 = 0;
        w0 = 1;
        if (a->tgt->y < a->y - 0x2A00) {
            w6 = 6;
            w5 = 0;
        }
    } else if (dx <= 0x2FFF) {
        w1 = 2;
        w2 = 0;
        w3 = 2;
        w4 = 0;
        w5 = 3;
        w6 = 3;
        w7 = 2;
        w8 = 2;
        w9 = 0;
        w0 = 2;
        if (a->tgt->y < a->y - 0x2A00) {
            w6 = 6;
            w5 = 0;
        }
    } else if (dx <= 0x47FF) {
        w1 = 0;
        w2 = 3;
        w3 = 0;
        w4 = 2;
        w5 = 0;
        w6 = 2;
        w7 = 3;
        w8 = 3;
        w9 = 0;
        w0 = 3;
        if (a->h <= ((s16)gTab[gB[0x14] + a->c->idx * 3] >> 1) || a->fA6 != 0 || func_080A7418() != 0) {
            w8 = 2;
            w9 = 1;
        }
    } else {
        w1 = 0;
        w2 = 4;
        w3 = 0;
        w4 = 3;
        w5 = 0;
        w6 = 0;
        w7 = 2;
        w8 = 4;
        w9 = 0;
        w0 = 3;
        if (a->h <= ((s16)gTab[gB[0x14] + a->c->idx * 3] >> 1) || a->fA6 != 0 || func_080A7418() != 0) {
            w8 = 2;
            w9 = 2;
        }
    }

    px = a->x >> 8;
    if ((px - a->f6C <= 0x47 && (a->flags & 1)) || (a->f70 - px <= 0x47 && !(a->flags & 1))) {
        w6 += w7;
        w7 = 0;
    }

    r -= w0;
    if (r < 0) {
        if (a->fA6 != 0 || func_080A7418() != 0)
            func_0807C34C(a);
        else
            func_0807BBBC(a);
        return;
    }
    r -= w1;
    if (r < 0) {
        func_0807BE8C(a, 1);
        return;
    }
    r -= w2;
    if (r < 0) {
        func_0807BD40(a, 1);
        return;
    }
    r -= w3;
    if (r < 0) {
        func_0807BE8C(a, 2);
        return;
    }
    r -= w4;
    if (r < 0) {
        func_0807BD40(a, 2);
        return;
    }
    r -= w5;
    if (r < 0) {
        func_0807BFDC(a);
        return;
    }
    r -= w6;
    if (r < 0) {
        func_0807C0D4(a);
        return;
    }
    r -= w7;
    if (r < 0) {
        func_0807C5E4(a);
        return;
    }
    r -= w8;
    if (r < 0) {
        func_0807C960(a);
        return;
    }
    r -= w9;
    if (r < 0) {
        func_0807CAAC(a);
    }
}
