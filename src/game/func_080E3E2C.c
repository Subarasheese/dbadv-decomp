// SYMBOL gTable_08D4CB5C 0x08D4CB5C
extern void *gTable_08D4CB5C[];
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern void func_080E51EC(void *);
extern int func_08116A20(void *, void *);
extern int func_080E4340(void *);
extern void func_0810ADB8(int);
extern int func_080F13DC(void *);
extern void func_080E0094(int);
extern int func_080E012C(void *, void *, void *, u8, u8);
extern void func_080F16C0(void *);
extern int func_080E524C(void *);
extern int func_080E53EC(void *);

// SYMBOL gCurrentHeader 0x03003B40
extern void *gCurrentHeader;
// SYMBOL gWord_03003D10 0x03003D10
extern struct Half
{
    unsigned value : 16;
} gWord_03003D10;
// SYMBOL gFlags_03002BA0 0x03002BA0
extern u32 gFlags_03002BA0;
// SYMBOL gData_02028110 0x02028110
extern u8 gData_02028110[];
// SYMBOL gTable_08A4C3C8 0x08A4C3C8
extern void *gTable_08A4C3C8[];
// SYMBOL gTable_08A4C3BC 0x08A4C3BC
extern void *gTable_08A4C3BC[];
// SYMBOL gData_08A4C324 0x08A4C324
extern u8 gData_08A4C324[][3];
// SYMBOL gTable_08A4C330 0x08A4C330
extern u8 *gTable_08A4C330[];
// SYMBOL gData_08A4C37B 0x08A4C37B
extern u8 gData_08A4C37B[];
// SYMBOL gTable_08A4C348 0x08A4C348
extern u8 *gTable_08A4C348[];
// SYMBOL gData_08A4C378 0x08A4C378
extern u8 gData_08A4C378[];
// SYMBOL gTable_08A4C360 0x08A4C360
extern u8 *gTable_08A4C360[];

struct Byte
{
    u8 v : 8;
};
#define B(p, o) ((u8 *)(p))[o]
#define F(p, o) (((struct Byte *)((u8 *)(p) + (o)))->v)
#define H(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(u32 *)((u8 *)(p) + (o)))

void func_080E3E2C(void)
{
    u8 *p;
    u8 saved;
    u32 ret;

    p = ({
        u8 *ptr = (u8 *)((H((u8 *)gCurrentHeader, 0x12) & 0x10)
                             ? 0x02000000 + 4 * H((u8 *)gCurrentHeader, 6)
                             : 0x03000000 + H((u8 *)gCurrentHeader, 6));
        ptr;
    });

    saved = B(p, 0x13);
    if (*(u32 *)W(p, 4) > 0x270F)
    {
        B(p, 0x10) = 1;
    }
    if (B(p, 0x16) == 0)
    {
        func_080E51EC(p);
    }
    if (*(u32 *)W(p, 4) <= 0x270F)
    {
        func_08116A20(p, gTable_08A4C3C8[F(p, 0x12)]);
    }
    ret = func_080E4340(p);
    if (ret != 1)
    {
        goto end;
    }
    if (F(p, 0x12) == 2)
    {
        if (B(p, 0x15) == 0x3C)
        {
            if (B(p, 0x72) == 8)
            {
                func_0810ADB8(0x390);
            }
        }
        else if (B(p, 0x15) == 0x3D)
        {
            if (B(p, 0x72) == 0)
            {
                func_0810ADB8(0xDA);
            }
        }
    }
    ret = func_080F13DC(p + 0x70);
    if (ret != 1)
    {
        goto alt;
    }
    if (func_08116A20(p, gTable_08A4C3BC[F(p, 0x12)]) != 1)
    {
        goto check1;
    }
    (p)[0x47] = 0xFF;
    F(p, 0x15)++;
    F(p, 0x16) = 0;
    if (B(p, 0x14) > gData_08A4C324[F(p, 0x12)][2])
    {
        if (gData_02028110[0x16] == 0)
        {
            *(u32 *)W(p, 4) = 0x1388;
        }
        B(p, 0x13) = (u8)((~gData_08A4C324[F(p, 0x12)][1]) + B(p, 0x15));
    }
    else
    {
        B(p, 0x13) = (u8)(B(p, 0x15) - gData_08A4C324[F(p, 0x12)][1]);
    }
    {

        if (F(p, 0x12) == 0)
        {
            if (B(p, 0x14) == 8)
            {
                if (B(p, 0x16) == 0)
                {
                    func_080E51EC(p);
                    B(p, 0x16) = 1;
                }
                ((u32 *)gCurrentHeader)[2] = 0x080E44A1;
                return;
            }
        }
        if (F(p, 0x12) == 1)
        {
            if (B(p, 0x14) == 9)
            {
                func_080E0094(0x400);
                if (B(p, 0x16) == 0)
                {
                    func_080E51EC(p);
                    B(p, 0x16) = 1;
                }
                ((u32 *)gCurrentHeader)[2] = 0x080E46E9;
                return;
            }
            goto check1;
        }
    }
    goto end;
alt:
    ret = func_080E012C(p + 0x70, p + 0xE4, gTable_08D4CB5C[F(p, 0x12)], B(p, 0x13), B(p, 0x16));
    if (ret != 0)
    {
        func_080F16C0(p + 0x70);
    }
check1:
    if (F(p, 0x12) == 1 && B(p, 0x14) == 4 && B(p, 0x74) != 0)
    {
        B(p, 0x74) = 0;
        func_08116A20(p, gTable_08A4C3BC[F(p, 0x12)]);
    }
end:
    if (*(u32 *)W(p, 4) > 0x1387 || F(p, 0x10) == 1)
    {
        B(p, 0x13) = saved;
        ((u32 *)gCurrentHeader)[2] = 0x080E41ED;
        return;
    }

    if (*(u32 *)W(p, 4) > H((u8 *)gTable_08A4C330[F(p, 0x12)] + B(p, 0x18) * 16, 6) &&
        B(p, 0x18) < gData_08A4C37B[F(p, 0x12)])
    {
        if (func_080E524C(p) != 1)
        {
            return;
        }
        B(p, 0x18) = B(p, 0x18) + 1;
        if ((u8)(B(p, 0x18)) > gData_08A4C37B[F(p, 0x12)])
        {
            B(p, 0x18) = gData_08A4C37B[F(p, 0x12)];
        }
    }
    else if (B(p, 0x18) == gData_08A4C37B[F(p, 0x12)])
    {
        gWord_03003D10.value = 0;
        gFlags_03002BA0 |= 1;
    }

    if (*(u32 *)W(p, 4) >= H((u8 *)gTable_08A4C348[F(p, 0x12)] + B(p, 0x17) * 16, 6) &&
        B(p, 0x17) < gData_08A4C378[F(p, 0x12)])
    {
        if (func_080E53EC(p) == 1)
        {
            F(p, 0x17)++;
            F(p, 0x16) = 0;
            if ((u8)(B(p, 0x17)) > gData_08A4C378[F(p, 0x12)])
            {
                B(p, 0x17) = gData_08A4C378[F(p, 0x12)];
            }
        }
        else if (F(p, 0x16) == 0)
        {
            F(p, 0x16) = 1;
            B(p, 0x72) = 0;
        }
    }

    if (B(p, 0x12) == 1 && B(p, 0x14) > 0x1F)
    {
        gWord_03003D10.value = 0;
        gFlags_03002BA0 |= 1;
    }
    else if ((B(p, 0x12) == 0 && B(p, 0x17) == 6 && B(p, 0x18) == 2) ||
             (B(p, 0x12) == 1 && B(p, 0x17) == 3 && B(p, 0x18) == 3))
    {
        gWord_03003D10.value = 0xFFFF;
        gFlags_03002BA0 |= 1;
    }
    if (B(p, 0x12) == 1 && B(p, 0x14) == 0x22)
    {
        u8 *base;
        volatile u32 *dma;
        u8 val;

        base = gTable_08A4C360[B(p, 0x12)];
        val = base[0x60];
        dma = (volatile u32 *)0x040000D4;
        dma[0] = *(u32 *)(base + 0x64) + ((u32)val << 5);
        dma[1] = (u32)&gWord_03003D10 + ((u32)val << 5);
        dma[2] = 0x80000010;
        (void)dma[2];
        {
            u8 *base = gTable_08A4C360[B(p, 0x12)];
            val = base[0x68];
            dma[0] = *(u32 *)(base + 0x6C) + ((u32)val << 5);
            dma[1] = (u32)&gWord_03003D10 + ((u32)val << 5);
            dma[2] = 0x80000010;
            (void)dma[2];
        }
        gFlags_03002BA0 |= 1;
    }
}
