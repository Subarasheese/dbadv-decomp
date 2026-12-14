typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef volatile u32 vu32;

struct Src { u8 p0[6]; u16 h6; u32 w8; u8 pc[6]; u16 h12; };
struct Obj {
    u8 p0[0x14];
    u8 b14, b15, b16, b17;
    u8 p18[6];
    u8 b1e;
    u8 p1f[0x34 - 0x1f];
    u32 w34, w38, w3c, w40, w44, w48, w4c, w50;
    u8 p54[0x388 - 0x54];
    u8 b388;
};
struct Cfg { u8 p[0x68]; u8 b68, b69, b6a; };
extern struct Cfg gCfg;
struct Win { u8 a, b; s8 c; u8 d; };

extern u16 gBgCnt[];
extern u8 gWinFlag[];
extern struct Win gWin[];
extern u16 gScr[];
extern void func_08115A84(void *, void *, u32);
extern void func_080F8664(struct Obj *);
extern void func_080F8800(struct Obj *);
extern void func_080F8EF0(struct Obj *);
extern void func_080C996C(int, int);
extern void func_081145C0(void *, int, int);
extern void func_0810ADB8(int);
extern int func_080E002C(int);


#define DMA3(s, d, c) { vu32 *dma = (vu32 *)0x040000D4; dma[0] = (u32)(s); dma[1] = (u32)(d); dma[2] = (c); dma[2]; }

void func_080F8BB8(void)
{
    struct Src *src = *(struct Src **)0x03003B40;
    struct Obj *o;
    u32 a;
    u32 z;
    u32 *flags;

    if (src->h12 & 0x10)
        a = src->h6 * 4 + 0x02000000;
    else
        a = src->h6 + 0x03000000;
    o = (struct Obj *)a;

    switch (o->b1e) {
    case 0:
        o->b14 = gCfg.b68;
        o->b15 = gCfg.b69;
        o->b16 = gCfg.b6a;
        o->b17 = gCfg.b6a;
        break;
    case 1:
        z = 0;
        DMA3(&z, 0x06000000 + ((gBgCnt[0] & 0xC) << 12), 0x85000010);
        z = 0;
        DMA3(&z, 0x06000000 + ((gBgCnt[1] & 0xC) << 12), 0x85000010);
        z = 0;
        DMA3(&z, 0x06000000 + ((gBgCnt[2] & 0xC) << 12), 0x85000010);
        gWinFlag[2] = 0;
        gWin[2].a = 0;
        gWin[2].b = 0;
        gWin[2].c = -1;
        gWin[2].d = 0x40;
        gWinFlag[1] = 0;
        gWin[1].a = 0;
        gWin[1].b = 0;
        gWin[1].c = -1;
        gWin[1].d = 0x40;
        gWinFlag[0] = 0;
        gWin[0].a = 0;
        gWin[0].b = 0;
        gWin[0].c = -1;
        gWin[0].d = 0x40;
        z = 0;
        func_08115A84(&z, (void *)0x06000000, 0x01006000);
        func_080F8664(o);
        func_080F8800(o);
        func_080F8EF0(o);
        break;
    case 2:
        func_080F8664(o);
        o->b388 = 0x3F;
        func_080C996C(0, 0x3F);
        o->w50 = gScr[2] << 8;
        break;
    case 4:
        o->b1e = 0;
        flags = (u32 *)0x03002BA0;
        if (*flags & 0x20000) {
            func_081145C0((void *)0x08A64834, 0, 0x100);
        } else {
            DMA3(0x08A64834, 0x03002ED0, 0x80000100);
            *flags |= 2;
        }
        func_0810ADB8(4);
        o->w34 = o->w4c;
        o->w38 = o->w4c;
        o->w44 = o->w4c + 0x2480;
        o->w3c = o->w44 + func_080E002C(2) * 32;
        o->w40 = o->w3c;
        o->w48 = o->w3c + 0x1100;
        o->b14 = gCfg.b68;
        o->b15 = gCfg.b69;
        o->b16 = gCfg.b6a;
        o->b17 = gCfg.b6a;
        (*(struct Src **)0x03003B40)->w8 = 0x080F8FE9;
        return;
    case 3:
        break;
    }
    o->b1e++;
}
