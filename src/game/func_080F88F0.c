typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile u32 vu32;

struct Task {
    u8 pad0[6];
    u16 handle;
    void (*func)(void);
    u8 padC[6];
    u16 flags;
};

struct Obj {
    u8 pad0[2];
    u8 f2;
    u8 pad3[0x14 - 3];
    u8 f14;
    u8 f15;
    u8 f16;
    u8 pad17[0x1A - 0x17];
    u8 f1A;
    u8 pad1B[0x1E - 0x1B];
    u8 state;
    u8 pad1F[0x28 - 0x1F];
    u16 f28;
    u8 pad2A[0x34 - 0x2A];
    u32 f34;
    u32 f38;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u8 pad54[0x388 - 0x54];
    u8 f388;
};

#define gCurTask (*(struct Task **)0x03003B40)

extern int func_080F3D64(void);
extern void func_0810DBF8(int, int);
extern void func_080F39FC(void);
extern void func_08115A84(void *, void *, u32);
extern void func_080F8664(struct Obj *);
extern void func_080F8800(struct Obj *);
extern void func_080F8EF0(struct Obj *);
extern void func_080C996C(int, int);
extern int func_080FA344(struct Obj *, int);
extern void func_081145C0(void *, int, int);
extern void func_0810ADB8(int);
extern int func_080E002C(int);
extern int func_080F8DD4(struct Obj *);
extern void func_080F8FE8(void);
extern u16 gBgCnt[];
extern u8 gA[];
extern u8 gB[];
extern u16 gC[];
extern u8 gD[];

void func_080F88F0(void)
{
    struct Obj *obj;
    u32 zero;
    s8 r;

    {
        struct Task *t = gCurTask;
        u32 a;
        if (t->flags & 0x10)
            a = t->handle * 4 + 0x02000000;
        else
            a = t->handle + 0x03000000;
        obj = (struct Obj *)a;
    }

    if (obj->state <= 2 && (obj->f2 == 1 || obj->f2 == 3)) {
        obj->f1A++;
        if (func_080F3D64() == 0 || obj->f1A > 0x3C) {
            if (++obj->f28 > 10) {
                func_0810DBF8(0, 0xFFFF);
                *(u8 *)0x03003F74 = *(u8 *)0x03003D00;
                *(u8 *)0x03006C20 = 0;
                *(u8 *)0x030065E8 = *(u8 *)0x03003F10;
                func_080F39FC();
                return;
            }
        } else {
            obj->f28 = 0;
        }
    }

    switch (obj->state) {
    case 0:
        break;
    case 1:
        zero = 0;
        {
            vu32 *dma = (vu32 *)0x040000D4;
            dma[0] = (u32)&zero;
            dma[1] = ((gBgCnt[0] & 0xC) << 12) + 0x06000000;
            dma[2] = 0x85000010;
            dma[2];
        }
        zero = 0;
        {
            vu32 *dma = (vu32 *)0x040000D4;
            dma[0] = (u32)&zero;
            dma[1] = ((gBgCnt[1] & 0xC) << 12) + 0x06000000;
            dma[2] = 0x85000010;
            dma[2];
        }
        zero = 0;
        {
            vu32 *dma = (vu32 *)0x040000D4;
            dma[0] = (u32)&zero;
            dma[1] = ((gBgCnt[2] & 0xC) << 12) + 0x06000000;
            dma[2] = 0x85000010;
            dma[2];
        }
        gA[2] = 0;
        gB[8] = 0;
        gB[9] = 0;
        gB[10] = 0xFF;
        gB[11] = 0x40;
        gA[1] = 0;
        gB[4] = 0;
        gB[5] = 0;
        gB[6] = 0xFF;
        gB[7] = 0x40;
        gA[0] = 0;
        gB[0] = 0;
        gB[1] = 0;
        gB[2] = 0xFF;
        gB[3] = 0x40;
        zero = 0;
        func_08115A84(&zero, (void *)0x06000000, 0x01006000);
        func_080F8664(obj);
        func_080F8800(obj);
        func_080F8EF0(obj);
        break;
    case 2:
        func_080F8664(obj);
        obj->f388 = 0x3F;
        func_080C996C(0, 0x3F);
        obj->f50 = gC[2] << 8;
        *(u16 *)0x0202A0B8 = 0;
        break;
    case 3:
        func_080FA344(obj, 0);
        break;
    case 4:
        r = func_080FA344(obj, 1);
        if (r == 1) {
            obj->state = 0;
            if (*(u32 *)0x03002BA0 & 0x20000) {
                func_081145C0((void *)0x08A64834, 0, 0x100);
            } else {
                {
                    vu32 *dma = (vu32 *)0x040000D4;
                    dma[0] = 0x08A64834;
                    dma[1] = 0x03002ED0;
                    dma[2] = 0x80000100;
                    dma[2];
                }
                *(u32 *)0x03002BA0 |= 2;
            }
            func_0810ADB8(4);
            obj->f38 = obj->f34 = obj->f4C;
            obj->f44 = obj->f4C + 0x2480;
            obj->f40 = obj->f3C = obj->f44 + (func_080E002C(2) << 5);
            obj->f48 = obj->f3C + 0x1100;
            gD[0x68] = obj->f14;
            gD[0x69] = obj->f15;
            gD[0x6A] = obj->f16;
            gCurTask->func = func_080F8FE8;
        } else if (r == -1) {
            func_0810DBF8(0, 0xFFFF);
            *(u8 *)0x03003F74 = *(u8 *)0x03003D00;
            *(u8 *)0x03006C20 = 0;
            *(u8 *)0x030065E8 = *(u8 *)0x03003F10;
            func_080F39FC();
        }
        return;
    }
    if (func_080F8DD4(obj))
        obj->state++;
    else
        obj->state = 0;
}
