#include "gba.h"

extern void func_08115A88(const void *src, void *dst, u32 cnt);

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
    const void *palette;
    u8 pad14[4];
    const u16 *tilemap;
};

// SYMBOL gBgEntries 0x08A4E33C
// SYMBOL gDefaultGfxId 0x08A4E338
// SYMBOL gGfxTable 0x0882323C
// SYMBOL gBgCnt 0x03003120
extern const struct BgEntry gBgEntries[];
extern const u16 gDefaultGfxId;
extern const struct GfxInfo * const gGfxTable[];
extern u16 gBgCnt[];

void func_080EEFE8(u8 idx)
{
    const struct BgEntry *entry = &gBgEntries[idx];
    u8 bg = entry->bg;
    u16 gfxId = entry->gfxId >= 0 ? (u16)entry->gfxId : gDefaultGfxId;
    const struct GfxInfo *info = gGfxTable[gfxId];
    const u16 *tilemap = info->tilemap;
    u16 *vram = (u16 *)(0x06000000 + (((gBgCnt[bg] >> 8) & 0x1F) << 11));
    u16 width = info->width;
    u8 height = info->height;
    u16 y;
    u8 x;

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
}
