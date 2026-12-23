typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed char s8;
typedef struct
{
    u32 unk0;
    u32 *unk4;
    u32 *unk8;
} Base;
typedef struct
{
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 padE;
    s16 unk10;
    s16 unk12;
    u8 pad14[11];
    u8 unk1F;
} Object;
typedef struct
{
    u16 a;
    u16 b;
    u16 c;
} Frame;
typedef struct
{
    volatile u32 src;
    volatile u32 dst;
    volatile u32 ctrl;
} DmaReg;
// SYMBOL gDisplayStatus 0x04000004
extern volatile u16 gDisplayStatus;
// SYMBOL gCount 0x03006C20
extern u8 gCount;
// SYMBOL gEntries 0x030065A0
extern u32 *gEntries[];
// SYMBOL gBasePtr 0x03003BE4
extern Base *gBasePtr;
// SYMBOL gPalette 0x03003120
extern u16 gPalette[];
// SYMBOL gTileFlags 0x03003C00
extern u16 gTileFlags;
#define gDma (*(DmaReg *)0x040000D4)
// SYMBOL gTbl1 0x08D27188
extern u8 gTbl1[];
// SYMBOL gTbl2 0x08D27189
extern u8 gTbl2[];
#define TAKE_COUNT(n)                                                                              \
    ({                                                                                             \
        int before = (n);                                                                          \
        (n)--;                                                                                     \
        before;                                                                                    \
    })
/* Single-iteration blocks preserve agbcc register allocation. */
int func_0810EFB4(void)
{
    Frame frame;
    int sizeCode;
    int lowBit;
    u8 i;
    u8 j;
    Object *obj;
    u16 step;
    u32 addr1, addr2, srcPtr;
    u8 w;
    u16 savedLow;
    int tileShift;
    s8 inc, stride;
    u8 cnt, h;
    u16 palIdx;
    s16 xval, yval;
    int xoff, yoff;
    u32 dest;
    u32 destBase;
    u32 layer;
    u16 *tileData;
    lowBit = 1;
    tileShift = 5;
    if ((gDisplayStatus & 1) == 0)
    {
        return 0;
    }
    if (gCount == 0)
    {
        return 1;
    }
    for (i = 0; i < gCount; i++)
    {
        u32 field4;
        obj = (Object *)gEntries[i];
        field4 = obj->unk4;
        if (field4 == (u32)-1)
        {
            continue;
        }
        if ((field4 >> 28) == 0)
        {
            tileData = (u16 *)(gBasePtr->unk4[obj->unkC] + field4 * 12U);
        }
        else
        {
            tileData = (u16 *)(gBasePtr->unk4[obj->unkC] + (field4 << 4));
        }
        layer = (obj->unk8 & 0x18000U) >> 15;
        addr1 = ((u32)(gPalette[layer] & 0xC) << 12) + 0x6000000U;
        addr2 = ((u32)(gPalette[layer] & 0x1F00) << 3) + 0x6000000U;
        if ((gPalette[layer] & 0x80) != 0)
        {
            tileShift = 6;
        }
        if (layer > 1)
        {
            if ((gTileFlags & 3) == 0)
            {
                goto second_path;
            }
            sizeCode = gPalette[layer] >> 14;
            step = 16 << sizeCode;
            srcPtr = gBasePtr->unk8[obj->unkC];
            srcPtr += (u32)(tileData[0] & 0x3FFF) * 6;
            for (j = 0; j < tileData[1]; j++)
            {
                {
                    gDma.src = (u32)srcPtr;
                    gDma.dst = (u32)&frame;
                    gDma.ctrl = 0x80000003;
                    (void)gDma.ctrl;
                }
                srcPtr += 6;
                {
                    unsigned idx;
                    idx = (((frame.a & 0xC000U) >> 12) | ((frame.b & 0xC000U) >> 14)) << 1;
                    w = (u8)(((u8 *)0x08D27188)[idx] >> 3);
                    h = (u8)(((u8 *)0x08D27189)[idx] >> 3);
                    xoff = (int)obj->unk12 - (s16)tileData[5];
                    yoff = (int)obj->unk10 - (s16)tileData[4];
                    yoff &= -16;
                    destBase = addr2 + step * ((xoff + (frame.a & 255)) >> 3);
                    palIdx = (((obj->unk0 - addr1) >> tileShift) + (frame.c & 0x3FF)) & 255;
                    stride = step;
                    while (TAKE_COUNT(h))
                    {
                        dest = destBase + (((frame.b & 511) + yoff) >> 3);
                        cnt = w;
                        while (TAKE_COUNT(cnt))
                        {
                            if (!(dest & 1))
                                savedLow = palIdx;
                            else
                            {
                                savedLow |= palIdx << 8;
                                *(u16 *)dest = savedLow;
                            }
                            palIdx++;
                            dest++;
                        }
                        if (dest & lowBit)
                            *(u16 *)dest = (*(u16 *)dest & 0xff00) | savedLow;
                        destBase += stride;
                    }
                }
            }
            continue;
        }
    second_path:
    {
        u32 destBase;
        step = 0x20;
        sizeCode = gPalette[layer] >> 14;
        if ((u8)(sizeCode - 2) <= 1)
            step = 0x40;
        srcPtr = gBasePtr->unk8[obj->unkC];
        srcPtr += (u32)(tileData[0] & 0x3FFF) * 6;
        for (j = 0; j < tileData[1]; j++)
        {
            {
                gDma.src = (u32)srcPtr;
                gDma.dst = (u32)&frame;
                gDma.ctrl = 0x80000003;
                (void)gDma.ctrl;
            }
            srcPtr += 6;
            {
                unsigned idx;
                idx = (((frame.a & 0xC000U) >> 12) | ((frame.b & 0xC000U) >> 14)) << 1;
                w = (u8)(((u8 *)0x08D27188)[idx] >> 3);
                h = (u8)(((u8 *)0x08D27189)[idx] >> 3);
                yval = frame.b & 511;
                xval = frame.a & 255;
                frame.c = (u16)((((u32)obj->unk1F << 12) + frame.c) & 0xFFFF);
                if (((obj->unk8 >> 11) & lowBit) != (tileData[0] >> 15))
                {
                    frame.b ^= 0x2000U;
                    {
                        int off;
                        if ((tileData[0] & 0x4000) != 0)
                        {
                            {
                                int origin;
                                do
                                {
                                    do
                                    {
                                        origin = (int)obj->unk12;
                                    } while (0);
                                } while (0);
                                off = origin + (s16)tileData[5];
                            }
                        }
                        else
                        {
                            off = (int)obj->unk12 + ((int)tileData[3] - (s16)tileData[5]);
                        }
                        xoff = off;
                    }
                    xoff -= 8;
                    xval = (s16)(-xval);
                }
                else
                {
                    xoff = (int)obj->unk12 - (s16)tileData[5];
                }
                {
                    int a, b, c;
                    a = obj->unk8 >> 10;
                    b = tileData[0] >> 14;
                    c = b ^ a;
                    if (c & lowBit)
                    {
                        {
                            int offset;
                            frame.b ^= 0x1000U;
                            if ((tileData[0] & 0x4000) != 0)
                            {
                                {
                                    int origin;
                                    do
                                    {
                                        do
                                        {
                                            origin = (int)obj->unk10;
                                        } while (0);
                                    } while (0);
                                    offset = origin + (s16)tileData[4];
                                }
                            }
                            else
                            {
                                offset = (int)obj->unk10 + ((int)tileData[2] - (s16)tileData[4]);
                            }
                            yoff = offset - 8;
                        }
                        yval = (s16)(-yval);
                    }
                    else
                    {
                        yoff = (int)obj->unk10 - (s16)tileData[4];
                    }
                }
                yoff &= -16;
                xoff &= -8;
                {
                    int flip = frame.b & 0x1000;
                    inc = 2;
                    if (flip)
                        inc = -2;
                }
                if (frame.b & 0x2000)
                    stride = -2 * step;
                else
                    stride = 2 * step;
                destBase = addr2 + step * ((xoff + xval) >> 2);
                palIdx = (u16)(((obj->unk0 - addr1) >> tileShift) + (int)(frame.c & 0xF3FF) +
                               (int)((frame.b & 0x3000) >> 2));

                while (TAKE_COUNT(h))
                {
                    dest = destBase + ((yval + yoff) >> 2);
                    cnt = w;
                    while (TAKE_COUNT(cnt))
                    {
                        *(u16 *)dest = palIdx++;
                        dest += inc;
                    }
                    do
                    {
                        destBase += stride;
                    } while (0);
                }
            }
        }
    }
    }
    gCount = 0;
    return 1;
}
