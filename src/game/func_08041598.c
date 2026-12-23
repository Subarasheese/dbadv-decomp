typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed char s8;
typedef signed int s32;

extern u32 func_0810D758(u32, u32, u32, u32, u32);
extern void func_080030CC(u32);
extern void func_0805BFE0(u32, u32);
extern void func_0800CF78(u32);
extern void func_08004040(u32, u32, u32);
extern void func_0810FD70(void *);
extern void func_0800CBAC(u32);

#define RD8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define WR8(p, o, v) (*(u8 *)((u8 *)(p) + (o)) = (u8)(v))
#define RD16(p, o) (*(u16 *)((u8 *)(p) + (o)))
struct Half
{
    u16 value : 16;
};
#define WR16(p, o, v) (*(u16 *)((u8 *)(p) + (o)) = (u16)(v))
#define FH(p, o, v) (((struct Half *)((u8 *)(p) + (o)))->value = (v))
#define RD32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define WR32(p, o, v) (*(u32 *)((u8 *)(p) + (o)) = (u32)(v))
#define RDS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define RDS8(p, o) (*(s8 *)((u8 *)(p) + (o)))

// SYMBOL gDMA 0x040000D4
extern volatile u32 gDMA[];
// SYMBOL gGameState 0x020205A0
extern u8 gGameState[];
// SYMBOL gNullTask 0x03002C70
extern u32 gNullTask;
// SYMBOL gAltDMA 0x03002F1C
extern u32 gAltDMA;

/* Single-iteration blocks preserve agbcc register allocation. */
u32 func_08041598(void *arg0, u32 arg1)
{
    u32 savedArg0;
    u8 index;
    u32 header;
    u32 obj;
    u32 obj2;

    u8 mode;

    u32 ten;
    u8 seventeen;
    u8 buf[0x54];
    u32 tmp, mask;
    s32 val;
    u32 child;
    u32 priority;
    u32 child2;
    u32 altAddr;
    u8 *stackObj;
    struct
    {
        u8 n;
    } neg;
    u32 zero;
    u16 five;
    u32 two;
    u32 hi;
    u32 scratch;

    savedArg0 = (u32)arg0;
    index = (u8)arg1;

    header = func_0810D758(0x08003165, 0x108, 0xD4 << 6, 0x10, (scratch = 0x08003D55));
    if (header == (u32)&gNullTask)
        return 0;

    obj = ({
        u32 ptr = RD16(header, 0x12) & 0x10 ? 0x02000000 + 4 * RD16(header, 6)
                                            : 0x03000000 + RD16(header, 6);
        ptr;
    });
    obj2 = ({
        u32 ptr = RD16(header, 0x12) & 0x10 ? 0x02000000 + 4 * RD16(header, 6)
                                            : 0x03000000 + RD16(header, 6);
        ptr;
    });
    if (obj == 0)
        return 0;

    {
        volatile u32 *dma;
        *(volatile u16 *)buf = 0;
        dma = gDMA;
        dma[0] = (u32)buf;
        dma[1] = obj2;
        dma[2] = 0x81000084;
        (void)dma[2];
    }
    func_080030CC(obj);
    func_0805BFE0(obj, savedArg0);

    mode = gGameState[0xCA];
    switch (mode)
    {
    case 0x0F:
        tmp = (0x06010700);
        FH(obj, 0x2C, 0x10);
        FH(obj, 0x2E, 0xFFFC);
        break;
    case 0x12:
        tmp = (0x06010540);
        FH(obj, 0x2C, 0x18);
        FH(obj, 0x2E, 0xFFF8);
        break;
    default:
        FH(obj, 0x2C, 0x10);
        FH(obj, 0x2E, 0xFFFC);
        tmp = (0x060103C0);
    }

    WR32(obj, 0x74, tmp);
    hi = obj + 0x88;
    zero = 0;
    FH(hi, 0, (0x90 << 2));
    FH(obj + 0x80, 0, (five = 5));
    WR8(obj + 0x8E, 0, five);
    FH(obj + 0x8A, 0, zero);
    WR8(obj + 0x8F, 0, 0xFF);

    WR8(obj + 0x90, 0, (ten = 0x10));
    priority = obj + 0x93;
    WR8(priority, 0, (two = 2));
    WR16(obj + 0x84, 0, zero);
    FH(obj + 0x86, 0, zero);
    WR32(obj, 0x7C, 0x80 << 6);
    WR32(obj, 0x18, 0x08041BED);

    child = obj2 + 0xA4;
    WR32(child, 0, RD32(obj, 0x74));
    FH(child, 0x14, 0x90 << 2);
    FH(child, 0xC, five);

    seventeen = 0x17;
    WR8(child, 0x1A, seventeen);
    FH(child, 0x16, zero);
    mask = -1;
    RD8(child, 27) |= mask;
    WR8(child, 0x1C, ten);
    mask = RD8(priority, 0);
    WR8(child, 0x1f, mask);
    WR16(child, 0x10, zero);
    WR16(child, 0x12, zero);
    do
    {
        scratch = 0x42000;
    } while (0);
    WR32(child, 8, scratch);

    child2 = obj2 + 0xD4;
    WR32(child2, 0, RD32(obj, 0x74) + (0xC0 << 2));
    FH(child2, 0x14, 0x90 << 2);
    FH(child2, 0xC, 5);
    WR8(child2, 0x1A, seventeen);
    FH(child2, 0x16, zero);

    neg.n = -1;
    RD8(child2, 27) |= neg.n;
    WR8(child2, 0x1C, ten);
    WR8(child2, 0x1F, RD8(priority, 0));
    WR16(child2, 0x10, zero);
    WR16(child2, 0x12, zero);
    WR32(child2, 8, scratch);

    {
        u32 tmp = RD32(obj, 8);
        tmp |= 0x80 << 1;
        tmp |= 0x80 << 4;
        tmp |= 0x80 << 9;
        tmp |= 0x40;
        WR32(obj, 8, tmp);
        WR32(obj, 0x10, 0x080418D1);
        if (tmp & 1)
            FH(obj, 0x2C, (u16)(0 - (s32)RD16(obj, 0x2C)));
    }
    val = (s32)RD32(savedArg0, 0x1C) >> 8;
    val += (s32)RD16(obj, 0x2C);
    FH(obj2 + 0x106, 0, (u16)val);
    WR32(obj, 0x20, RD32(savedArg0, 0x20) + ((s32)RDS16(obj, 0x2E) * 256));
    FH(obj2 + 0x104, 0, 0);
    WR8(obj + 0xA0, 0, 0xD0);
    WR8(obj + 0xA2, 0, ten);
    WR8(obj + 0xA1, 0, 0xF0);
    WR8(obj + 0xA3, 0, ten);
    WR32(obj + 0x9C, 0, 0);

    hi = index & 3;
    WR8(obj, 0x3B, hi);
    switch (RDS8(obj, 0x3B))
    {
    case 0:
    case 1:
        break;
    case 2:
        WR8(obj2 + 0xBE, 0, 20);
        WR8(obj2 + 0xEE, 0, seventeen);
        WR16(obj, 6, 0x28);
        func_0800CF78(3);
        func_08004040(obj, 1, 0x0F);
        break;
    case 3:
        WR8(obj2 + 0xBE, 0, 0x0E);
        WR8(obj2 + 0xEE, 0, 0x11);
        WR16(obj, 6, 0x2E);
        func_0800CF78(4);
        func_08004040(obj, 1, 0x10);
        {
            volatile u32 *dma;
            dma = gDMA;
            altAddr = (u32)&gAltDMA;
            dma[0] = altAddr;
            (void)dma[0];
            dma[1] = (u32)(buf + 0x40);
            (void)dma[1];
            dma[2] = 0x8000000A;
            (void)dma[2];
            (void)dma[2];
            stackObj = buf + 4;
            WR32(stackObj, 0, 0xC0 << 19);
            WR16(stackObj, 0xC, five);
            WR8(stackObj, 0x1A, 0x0D);
            RD8(stackObj, 0x1B) = RDS8(stackObj, 0x1b) | neg.n;
            FH(stackObj, 0x10, zero);
            FH(stackObj, 0x12, zero);
            WR16(stackObj, 0x14, zero);
            FH(stackObj, 0x16, zero);
            WR8(stackObj, 0x1C, ten);
            WR8(stackObj, 0x1F, two);
            WR32(stackObj, 8, 0x80 << 12);
            func_0810FD70(stackObj);
            dma[0] = (u32)(buf + 0x40);
            (void)dma[0];
            dma[1] = altAddr;
            (void)dma[1];
            dma[2] = 0x8000000A;
            (void)dma[2];
            (void)dma[2];
        }
        break;
    default:
        break;
    }

    func_0800CBAC(0);
    if (RD32(savedArg0, 8) & (0x80 << 5))
        WR32(obj, 8, RD32(obj, 8) | (0x90 << 5));
    return obj;
}
