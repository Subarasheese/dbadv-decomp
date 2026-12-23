// SYMBOL gIntrCheck 0x03007FF8
// SYMBOL gVBlankFlag 0x03006C4C
// SYMBOL gIrqFlags 0x03003BE0
// SYMBOL gHdmaSrc 0x02000000
// SYMBOL gHdmaDst 0x02000514
// SYMBOL gHdmaSize 0x02000518
// SYMBOL gVCountTarget 0x03003C34
// SYMBOL gDispFlags 0x03002BA0
// SYMBOL gUnk_03003100 0x03003100
// SYMBOL gVBlankCount 0x030030D4

#include "gba.h"

typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

extern void func_0810A6D8(void);
extern void func_08115AA0(u8);

extern vu16 gIntrCheck;
extern u8 gVBlankFlag;
extern u32 gIrqFlags;
extern u32 gHdmaSrc;
extern u32 gHdmaDst;
extern u8 gHdmaSize;
extern u8 gVCountTarget;
extern u32 gDispFlags;
extern u16 gUnk_03003100;
extern u32 gVBlankCount;

#define REG_DISPSTAT (*(vu16 *)0x04000004)
#define REG_KEYINPUT (*(vu16 *)0x04000130)
#define REG_IE       (*(vu16 *)0x04000200)
#define REG_IF       (*(vu16 *)0x04000202)
#define REG_IME      (*(vu16 *)0x04000208)

#define DMA_STOP(n) do { \
    vu16 *dma = (vu16 *)(0x040000B0 + (n) * 12); \
    dma[5] &= 0xC5FF; \
    dma[5] &= 0x7FFF; \
    dma[5]; \
} while (0)

#define DMA_WAIT(n) do { \
    vu32 *dma = (vu32 *)(0x040000B0 + (n) * 12); \
    while (dma[2] & 0x80000000); \
} while (0)

void func_0810D024(void)
{
    DMA_STOP(0);
    func_0810A6D8();
    gIntrCheck |= 1;
    gVBlankFlag = 1;

    if (gIrqFlags & 4) {
        REG_IE |= 2;
        DMA_WAIT(0);
        {
            vu32 *dma = (vu32 *)0x040000B0;
            dma[0] = gHdmaSrc;
            dma[1] = gHdmaDst;
            dma[2] = (gHdmaSize >> 1) | 0x80000000;
            dma[2];
        }
        {
            vu32 *dma = (vu32 *)0x040000B0;
            dma[0] = gHdmaSrc + gHdmaSize;
            dma[1] = gHdmaDst;
            dma[2] = (gHdmaSize >> 1) | 0xA2600000;
            dma[2];
        }
    } else if (gHdmaDst != 0) {
        REG_IE &= ~2;
        gHdmaDst = 0;
    }

    if (gIrqFlags & 0x40) {
        REG_DISPSTAT |= 0x20;
        REG_DISPSTAT &= 0xFF;
        REG_DISPSTAT |= gVCountTarget << 8;
        REG_DISPSTAT &= ~4;
        REG_DISPSTAT |= 0x20;
        REG_IE |= 4;
    } else {
        REG_DISPSTAT &= ~4;
        REG_DISPSTAT &= ~0x20;
        REG_IE &= ~4;
    }

    if (!(gIrqFlags & 0x8000) && (((REG_KEYINPUT ^ 0x3FF) & 0xF) == 0xF)) {
        gDispFlags |= 0x8000;
        REG_IE = 0;
        REG_IME = 0;
        REG_DISPSTAT = 0;
        gDispFlags &= ~4;
        DMA_STOP(0);
        DMA_STOP(1);
        DMA_STOP(2);
        DMA_STOP(3);
        gUnk_03003100 = 0xF;
        func_08115AA0(0x20);
    }

    gVBlankCount++;
    REG_IF = 1;
}
