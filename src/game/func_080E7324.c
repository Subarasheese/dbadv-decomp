// SYMBOL gTbl1 0x08A4CA78
// SYMBOL gTbl2 0x08A4CA70
// SYMBOL gTbl3 0x08A4CA98
// SYMBOL gTbl4 0x08A4CA90
// SYMBOL gDispFlags 0x03002BA0
// SYMBOL gPalBuf 0x03003D10

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef volatile unsigned int vu32;

struct S20 {
    u8 pad0[5];
    u8 f5;
    u8 pad6[14];
};

struct S16 {
    u8 pad0[0xa];
    s16 fa;
    s16 fc;
    u16 fe;
};

struct S8 {
    u32 f0;
    u32 f4;
};

struct S40 {
    u8 pad0[0x18];
    u8 f18;
    u8 pad19[3];
    u32 f1c;
    u8 f20;
    u8 pad21[3];
    u32 f24;
};

struct Handle {
    u8 pad0[6];
    u16 f6;
};

struct Unit {
    u32 f0;
    u32 f4;
    u8 pad8[0x12 - 0x8];
    u8 f12;
    u8 pad13[0x18 - 0x13];
    u8 f18;
    u8 f19;
    u8 pad1a[0xe0 - 0x1a];
    struct Handle *fe0;
};

extern struct S20 *gTbl1[];
extern struct S16 *gTbl2[];
extern struct S8 *gTbl3[];
extern struct S40 *gTbl4[];
extern u32 gDispFlags;
extern u16 gPalBuf[];

extern void func_08115A88(struct S20 *, struct S20 *, int);
extern void func_080DFE48(struct S16, struct S20 *, int, int, int);
extern struct Handle *func_080C89CC(struct S20, struct S20, u32, u8 *);
extern void func_080E028C(u8, s16, s16);
extern void func_08114668(u32, int, int);
extern void func_080E023C(void);

#define DMA3_COPY16(src, dst, cnt) do { \
    vu32 *dma = (vu32 *)0x040000D4; \
    dma[0] = (u32)(src); \
    dma[1] = (u32)(dst); \
    dma[2] = 0x80000000 | (cnt); \
    dma[2]; \
} while (0)

int func_080E7324(struct Unit *p)
{
    struct S20 b;
    struct S20 a;
    u8 idx = p->f18;

    if (p->fe0 != 0 && p->fe0->f6 != 0) {
        if (p->f19 != 0)
            return 0;
        p->fe0 = 0;
    }

    func_08115A88(&gTbl1[p->f12][idx], &a, 10);

    if (idx == 3 || idx == 5) {
        func_080DFE48(gTbl2[p->f12][idx], &b, 0, 1, 0x16);
    } else {
        func_080DFE48(gTbl2[p->f12][idx], &b, 0, 1, 0x0E);
    }

    p->fe0 = func_080C89CC(b, a, p->f4, &p->f19);

    func_080E028C(b.f5, gTbl2[p->f12][idx].fa, gTbl2[p->f12][idx].fc);

    if (gDispFlags & 0x10000) {
        func_08114668(gTbl3[p->f12][idx].f4, 0, 0xE0);
    } else {
        DMA3_COPY16(gTbl3[p->f12][idx].f4, gPalBuf, 0xE0);
        gDispFlags |= 1;
    }

    func_080E023C();

    if (p->f12 == 8 && idx == 2) {
        DMA3_COPY16(gTbl4[p->f12]->f1c, gPalBuf + (gTbl4[p->f12]->f18 << 4), 0x10);
        DMA3_COPY16(gTbl4[p->f12]->f24, gPalBuf + (gTbl4[p->f12]->f20 << 4), 0x10);
    }

    gPalBuf[0] = 0;
    gDispFlags |= 1;
    return 1;
}
