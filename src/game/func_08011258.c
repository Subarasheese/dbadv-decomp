// SYMBOL gUnk_03002BA0 0x03002BA0
// SYMBOL gObjPal 0x03002ED0

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef volatile u32 vu32;

struct Sprite {
    u32 unk0;
    u32 unk4;
    u32 flags;
    u16 tile;
    u16 unkE;
    u16 x;
    u16 y;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u8 palette;
    u8 unk1B;
    u8 unk1C;
    u8 pad1D[2];
    u8 palIdx;
    u8 pad20[0x10];
};

extern u32 gUnk_03002BA0;
extern u16 gObjPal[];

extern void func_0810FD70(struct Sprite *);
extern void func_081145C0(void *, u8, u16);

#define DMA3(s, d, c) { vu32 *dma = (vu32 *)0x040000D4; dma[0] = (u32)(s); dma[1] = (u32)(d); dma[2] = (c); dma[2]; }

void func_08011258(u8 palIdx, u16 srcId, u8 srcSub, u16 dstId, u8 dstSub, u16 alpha)
{
    u16 palA[16];
    u16 palB[16];
    struct Sprite sprite;
    u8 i;
    s8 c;
    u16 color;
    s8 a, b;

    sprite.unk0 = 0x06000000;
    sprite.unk1B = 0xFF;
    sprite.x = 0;
    sprite.y = 0;
    sprite.unk14 = 0;
    sprite.unk16 = 0;
    sprite.unk1C = 0x10;
    sprite.palIdx = palIdx;
    sprite.flags = 0x80000;

    if (dstId == 0 && dstSub == 0) {
        DMA3(&gObjPal[palIdx * 16], palB, 0x80000010);
    }

    if (srcId != 0 || srcSub != 0) {
        sprite.tile = srcId;
        sprite.palette = srcSub;
        func_0810FD70(&sprite);
    }

    DMA3(&gObjPal[palIdx * 16], palA, 0x80000010);

    if (dstId != 0 || dstSub != 0) {
        sprite.tile = dstId;
        sprite.palette = dstSub;
        func_0810FD70(&sprite);
        DMA3(&gObjPal[palIdx * 16], palB, 0x80000010);
    }

    for (i = 1; !(i & 0xF0); i++) {
        a = palA[i] & 0x1F;
        b = palB[i] & 0x1F;
        c = a + (((b - a) * alpha) >> 8);
        if (c & 0xE0) {
            if (c & 0x80)
                c = 0;
            else
                c = 0x1F;
        }
        color = c;

        a = (palA[i] >> 5) & 0x1F;
        b = (palB[i] >> 5) & 0x1F;
        c = a + (((b - a) * alpha) >> 8);
        if (c & 0xE0) {
            if (c & 0x80)
                c = 0;
            else
                c = 0x1F;
        }
        color |= c << 5;

        a = (palA[i] >> 10) & 0x1F;
        b = (palB[i] >> 10) & 0x1F;
        c = a + (((b - a) * alpha) >> 8);
        if (c & 0xE0) {
            if (c & 0x80)
                c = 0;
            else
                c = 0x1F;
        }
        color |= c << 10;

        palA[i] = color;
    }

    if (gUnk_03002BA0 & 0x20000) {
        func_081145C0(palA, palIdx * 16, 16);
    } else {
        DMA3(palA, &gObjPal[palIdx * 16], 0x80000010);
        gUnk_03002BA0 |= 2;
    }
}
