#include "gba.h"

extern void func_0810D2F8(void);
extern void func_08115ACC(void);
extern void func_08115434(void);

#define REG_DISPCNT (*(volatile u16 *)0x04000000)
#define REG_BG0CNT  (*(volatile u16 *)0x04000008)
#define REG_BG0HOFS (*(volatile u16 *)0x04000010)
#define REG_BG0VOFS (*(volatile u16 *)0x04000012)
#define REG_BLDCNT  (*(volatile u16 *)0x04000050)
#define REG_BLDY    (*(volatile u16 *)0x04000054)

#define DMA3_COPY(src, dst, cnt) do { \
    volatile u32 *dmaRegs = (volatile u32 *)0x040000D4; \
    dmaRegs[0] = (u32)(src); \
    dmaRegs[1] = (u32)(dst); \
    dmaRegs[2] = (cnt); \
    dmaRegs[2]; \
} while (0)

// SYMBOL gUnk_08D273E0 0x08D273E0
// SYMBOL gUnk_08D271E0 0x08D271E0
// SYMBOL gUnk_08D2B3E0 0x08D2B3E0
// SYMBOL gUnk_03003F6C 0x03003F6C
// SYMBOL gUnk_03002BA0 0x03002BA0
extern const u8 gUnk_08D273E0[];
extern const u8 gUnk_08D271E0[];
extern const u8 gUnk_08D2B3E0[];
extern volatile u16 gUnk_03003F6C;
extern volatile u32 gUnk_03002BA0;

void func_0811528C(void)
{
    int timer = 0;
    s8 counter = 0;
    int state = 0;
    u16 fade = 32;

    DMA3_COPY(gUnk_08D273E0, 0x06008000, 0x80002000);
    DMA3_COPY(gUnk_08D271E0, 0x05000000, 0x80000100);
    DMA3_COPY(gUnk_08D2B3E0, 0x06000000, 0x80000280);

    REG_BG0CNT = 0x88;
    REG_DISPCNT = 0x1100;
    REG_BLDCNT = 0x81;
    REG_BLDY = 0x10;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;

    while (1) {
        func_0810D2F8();
        switch (state) {
        case 0:
            REG_BLDY = fade >> 1;
            fade--;
            if (fade == 0)
                state = 1;
            break;
        case 1:
            REG_BLDY = 0;
            if (timer++ < 120)
                state = 2;
            break;
        case 2:
            REG_BLDY = fade >> 1;
            fade++;
            break;
        }
        if ((gUnk_03003F6C & 0xF0) == 0xF0)
            counter++;
        if (fade == 32 && state == 2)
            break;
        func_08115ACC();
    }

    if (counter > 1) {
        gUnk_03002BA0 |= 0x80000;
        func_08115434();
    }
}
