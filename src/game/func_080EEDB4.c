#include "gba.h"

extern void func_080EF230(u8 idx);
extern void func_08115A98(const void *src, void *dst);
extern void func_08115A88(const void *src, void *dst, u32 cnt);
extern void func_08114668(const void *src, u8 offset, u16 count);

#define DMA3_COPY(src, dst, cnt) do { \
    volatile u32 *dmaRegs = (volatile u32 *)0x040000D4; \
    dmaRegs[0] = (u32)(src); \
    dmaRegs[1] = (u32)(dst); \
    dmaRegs[2] = (cnt); \
    dmaRegs[2]; \
} while (0)

struct BgEntry {
    u8 bg;
    u8 prio;
    s16 gfxId;
    u8 srcPal;
    u8 dstPal;
    u8 palCnt;
    u8 hflip;
    u16 hofs;
    u16 vofs;
};

struct GfxInfo {
    u8 width;
    u8 pad1;
    u8 height;
    u8 pad3[5];
    const void *tiles;
    u8 padC[4];
    const u8 *palette;
    u8 pad14[4];
    const u16 *tilemap;
};

struct BgScroll {
    u16 x;
    u16 y;
};

// SYMBOL gBgEntries 0x08A4E33C
// SYMBOL gDefaultGfxId 0x08A4E338
// SYMBOL gGfxTable 0x0882323C
// SYMBOL gBgCnt 0x03003120
// SYMBOL gPalBuf 0x03003D10
// SYMBOL gBgScroll 0x03003BF0
extern const struct BgEntry gBgEntries[];
extern const u16 gDefaultGfxId;
extern const struct GfxInfo * const gGfxTable[];
extern u16 gBgCnt[];
extern u16 gPalBuf[];
extern struct BgScroll gBgScroll[];

#define gUnk_03002BA0 (*(u32 *)0x03002BA0)

void func_080EEDB4(u8 idx)
{
    const struct BgEntry *entry = &gBgEntries[idx];
    u8 bg = entry->bg;
    u16 gfxId = entry->gfxId >= 0 ? (u16)entry->gfxId : gDefaultGfxId;
    const struct GfxInfo *info;
    const void *tiles;
    const u16 *tilemap;
    u32 charBase;
    u16 *vram;
    u16 width;
    u8 height;
    u16 y;
    u8 x;

    if (idx == 10) {
        func_080EF230(10);
        return;
    }

    gBgCnt[bg] &= 0xFFFC;
    gBgCnt[bg] |= entry->prio;

    info = gGfxTable[gfxId];
    tiles = info->tiles;
    tilemap = info->tilemap;
    charBase = (gBgCnt[bg] >> 2) & 3;
    vram = (u16 *)(0x06000000 + (((gBgCnt[bg] >> 8) & 0x1F) << 11));
    width = info->width;
    height = info->height;

    func_08115A98(tiles, (void *)(0x06000000 + (charBase << 14)));

    if (entry->hflip == 0) {
        for (y = 0; y < height; y++) {
            func_08115A88(&tilemap[width * y], &vram[y * 32], ((u32)(width * 2) >> 1) & 0x1FFFFF);
        }
    } else {
        const u16 *src = tilemap;
        for (y = 0; y < height; y++) {
            u16 *dst = &vram[(y * 32) + (-1 + width)];
            u8 x2;
            for (x2 = 0; x2 < width; x2++) {
                *dst-- = *src++ ^ 0x400;
            }
        }
    }

    if (entry->srcPal != entry->dstPal) {
        u16 palBits = entry->dstPal << 12;
        for (y = 0; y < height; y++) {
            u16 *dst = &vram[y * 32];
            for (x = 0; x < width; x++) {
                *dst = (*dst & 0xFFF) | palBits;
                dst++;
            }
        }
    }

    if (entry->palCnt != 0) {
        if (gUnk_03002BA0 & 0x10000) {
            func_08114668(gGfxTable[gfxId]->palette + entry->srcPal * 32,
                          (u8)(entry->dstPal << 4),
                          entry->palCnt << 4);
        } else {
            DMA3_COPY(gGfxTable[gfxId]->palette + entry->srcPal * 32,
                      &gPalBuf[entry->dstPal * 16],
                      (entry->palCnt << 4) | 0x80000000);
            gUnk_03002BA0 |= 1;
        }
    }

    gPalBuf[0] = 0;
    gUnk_03002BA0 |= 1;
    ((volatile u16 *)&gBgScroll[bg])[0] = entry->hofs;
    ((volatile u16 *)&gBgScroll[bg])[1] = entry->vofs;
}
