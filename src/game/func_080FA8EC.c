typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile u32 vu32;

struct A { u8 r0[5]; u8 b5; u8 r6[2]; u8 b8; u8 b9; u8 ra[4]; u16 he; u16 h10; u8 b12; };
struct B { u16 h0; u8 b2; u16 h4; u16 h6; u8 b8; u16 ha; u16 hc; u16 he; u8 b10; u16 pad; };
struct T16 { u32 w[4]; };
struct Pair { u16 a; u16 b; };
struct E8 { u8 b0; u32 p4; };
struct Obj {
    u8 *p0;
    u8 *p4;
    u8 *p8;
    u8 padC[2];
    u8 fE;
    u8 padF;
    u8 f10[4];
    u8 f14[4];
    u16 f18;
    u8 pad1A[0x28 - 0x1A];
    u32 f28;
};
extern u8 gIdx[];
extern u16 gPairC18[];
extern u16 gPairC58[];
extern u16 gPairBF8[];
extern u16 gPairC38[];
extern struct T16 gT16B28[];
extern struct T16 gT16A60[];
extern struct E8 gE8[];
extern u8 gBF0[];
extern u8 gBE8[];
extern struct E8 gBA8[];
extern u8 gB20[];
extern u32 gPal[];
extern u32 gFlags;
extern u8 gPalBuf[];
extern u8 gX[];

extern void func_080C9110(void);
extern void func_080DFE48(struct T16, struct A *, u8, int, int);
extern u32 func_080C89CC(struct A, struct B, void *, void *);
extern void func_08114668(u32, u8, int);

int func_080FA8EC(struct Obj *obj)
{
    struct A a;
    struct B b;
    u8 flag;
    u8 idx;
    u8 pal;
    u8 sub;
    u16 zero;

    flag = *obj->p8;
    idx = gIdx[*obj->p4];
    zero = 0;
    func_080C9110();
    b.h6 = zero;
    b.b8 = 0xFF;
    b.ha = zero;
    b.he = zero;
    b.hc = 0x1000;
    if (obj->fE & 1) {
        if (*obj->p0 == 14) {
            b.b2 = 4;
            b.h0 = gPairC18[idx * 2];
            b.h4 = *(u16 *)((u8 *)gPairC18 + idx * 4 + 2);
        } else {
            b.b2 = 5;
            b.h0 = gPairC58[idx * 2];
            b.h4 = *(u16 *)((u8 *)gPairC58 + idx * 4 + 2);
        }
        b.b10 = 8;
        if (obj->fE)
            func_080DFE48(gT16B28[idx], &a, gE8[idx].b0, 3, 0x1C);
        else
            func_080DFE48(gT16A60[idx], &a, gE8[idx].b0, 3, 0x1C);
        a.b9 = 1;
        if (gBF0[idx])
            a.he |= 0x100;
        else
            a.he &= ~0x100;
        a.b5 = 3;
        obj->f18 = gPairC18[idx * 2];
    } else {
        if (*obj->p0 == 14) {
            b.b2 = 5;
            b.h0 = gPairBF8[idx * 2];
            b.h4 = *(u16 *)((u8 *)gPairBF8 + idx * 4 + 2);
        } else {
            b.b2 = 4;
            b.h0 = gPairC38[idx * 2];
            b.h4 = *(u16 *)((u8 *)gPairC38 + idx * 4 + 2);
        }
        b.b10 = 4;
        func_080DFE48(gT16A60[idx], &a, gE8[idx].b0, 2, 0x14);
        a.b9 = 1;
        a.b5 = 2;
        obj->f18 = gPairBF8[idx * 2];
        if (gBE8[idx])
            a.he |= 0x100;
        else
            a.he &= ~0x100;
    }
    a.he |= 0x10;
    a.b8 = 0;
    gX[0x16] = 0;
    obj->f28 = func_080C89CC(a, b, obj->f14, obj->f10 + (obj->fE & 1));
    if (flag) {
        if (obj->fE)
            pal = gBA8[idx].b0;
        else
            pal = 0;
        if (gFlags & 0x10000) {
            func_08114668(gPal[idx], pal << 4, 0x10);
        } else {
            vu32 *dma = (vu32 *)0x040000D4;
            dma[0] = gPal[idx];
            dma[1] = (u32)(gPalBuf + pal * 32);
            dma[2] = 0x80000010;
            dma[2];
            gFlags |= 1;
        }
    } else {
        if (obj->fE)
            pal = gBA8[idx].b0;
        else
            pal = 0;
        sub = gB20[idx];
        if (gFlags & 0x10000) {
            func_08114668(gE8[idx].p4 + sub * 32, pal << 4, 0x10);
        } else {
            vu32 *dma = (vu32 *)0x040000D4;
            dma[0] = gE8[idx].p4 + sub * 32;
            dma[1] = (u32)(gPalBuf + pal * 32);
            dma[2] = 0x80000010;
            dma[2];
            gFlags |= 1;
        }
    }
    gFlags |= 1;
    return 1;
}
