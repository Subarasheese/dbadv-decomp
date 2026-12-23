/* Background copy queue. Same engine routine as sub_8002B20 in the SAT-R/sa2
 * decompilation, which served as the structural reference. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile unsigned short vu16; typedef volatile unsigned int vu32;

typedef struct {
    u32 unk0, unk4, unk8;
    u16 *layoutVram;
    const u16 *layout;
    u16 xTiles, yTiles, unk18, unk1A, unk1C, unk1E, unk20, unk22, unk24;
    u16 targetTilesX, targetTilesY;
    u8 paletteOffset, animFrameCounter, animDelayCounter, pad;
    u16 flags, scrollX, scrollY, prevScrollX, prevScrollY;
    const u16 *metatileMap;
    u16 mapWidth, mapHeight;
} Background;

extern u8 gCursor, gIndex;
extern Background *gQueue[16];
extern u16 gDispCnt, gBgCntRegs[4];
extern u16 gBgScrollRegs[4][2];
s32 Div(s32 num, s32 denom);

#define REG_DISPSTAT (*(vu16 *)0x04000004)
#define REG_VCOUNT (*(vu16 *)0x04000006)
#define P(base, off) ((void *)((u8 *)(base) + (off)))
#define DmaCopy16(src, dest, size) { vu32 *dma = (vu32 *)0x040000D4; dma[0] = (vu32)(src); dma[1] = (vu32)(dest); dma[2] = (vu32)(0x80000000 | ((size) / 2)); dma[2]; }

s32 func_0810DDCC(void)
{
    u16 sp00;
    s32 sp04 = 0;
    s32 bpt;
    u16 sp0C;
    u16 sp10;
    u16 sp14;
    s32 i, j;
    u32 bgId; u32 affine;
    u16 k;
    u16 rows; u16 *dst; const u16 *src;

    while (gCursor != gIndex) {
        Background *bg;

        if (!(REG_DISPSTAT & 1))
            return 0;
        REG_VCOUNT;
        {
            Background **queue = gQueue;
            s32 index = gCursor;
            bg = queue[index];
            gCursor = (gCursor + 1) % 16u;
        }
        if ((bg->flags & 0x20) && bg->scrollX == bg->prevScrollX && bg->scrollY == bg->prevScrollY)
            continue;

        sp00 = bg->xTiles;
        bgId = bg->flags & 3;
        if (bgId > 1 && (gDispCnt & 3)) {
            affine = gBgCntRegs[bgId] >> 14;
            sp0C = 0x10 << affine;
            bpt = 1;
        } else {
            sp0C = 32;
            affine = gBgCntRegs[bgId] >> 14;
            if (affine == 1 || affine == 3)
                sp04 = 0x800;
            bpt = 2;
        }
        sp0C *= bpt;

        if (!(bg->flags & 0x20)) {
            if (!(bg->flags & 0x40)) {

                dst = P(P(bg->layoutVram, bg->unk24 * sp0C), bg->unk22 * bpt);
                rows = bg->targetTilesY;

                if (bg->flags & 0x100) {
                    if (bg->flags & 0x80) {
                        src = P(P(bg->layout, (bg->unk20 + rows - 1) * bg->xTiles * bpt), (bg->unk1E + bg->targetTilesX - 1) * bpt);
                        while (rows-- != 0) {
                            for (k = 0; k < bg->targetTilesX; k++)
                                dst[k] = *(src - k) ^ 0xC00;
                            dst = P(dst, sp0C);
                            src = P(src, -(sp00 * bpt));
                        }
                    } else {
                        src = P(P(bg->layout, bg->unk20 * bg->xTiles * bpt), (bg->unk1E + bg->targetTilesX - 1) * bpt);
                        while (rows-- != 0) {
                            for (k = 0; k < bg->targetTilesX; k++)
                                dst[k] = *(src - k) ^ 0x400;
                            dst = P(dst, sp0C);
                            src = P(src, sp00 * bpt);
                        }
                    }
                } else if (bg->flags & 0x80) {
                    src = P(P(bg->layout, (bg->unk20 + rows - 1) * bg->xTiles * bpt), bg->unk1E * bpt);
                    while (rows-- != 0) {
                        for (k = 0; k < bg->targetTilesX; k++)
                            dst[k] = src[k] ^ 0x800;
                        dst = P(dst, sp0C);
                        src = P(src, -(sp00 * bpt));
                    }
                } else {
                    s32 len2, len1;
                    if ((affine & 1) && bpt == 2 && (len1 = 32 - bg->unk22) > 0 && (len2 = bg->targetTilesX + bg->unk22 - 32) > 0) {
                        src = bg->layout + bg->unk20 * bg->xTiles + bg->unk1E;
                        len1 *= 2;
                        len2 *= 2;
                        while (rows-- != 0) {
                            DmaCopy16(src, dst, len1);
                            DmaCopy16(P(src, len1), P(dst, sp04), len2);
                            dst = P(dst, sp0C);
                            src = P(src, sp00 * bpt);
                        }
                    } else {
                        src = P(P(bg->layout, bg->unk20 * bg->xTiles * bpt), bg->unk1E * bpt);
                        while (rows-- != 0) {
                            DmaCopy16(src, dst, bg->targetTilesX * bpt);
                            dst = P(dst, sp0C);
                            src = P(src, sp00 * bpt);
                        }
                    }
                }
            } else {
                sp10 = bg->unk1E;
                sp14 = bg->unk20;
                for (i = 0; i < bg->targetTilesX;) {
                    s32 x = sp10 + i;
                    s32 qx = Div(x, bg->xTiles);
                    s32 rx = x - qx * bg->xTiles;
                    s32 left = bg->targetTilesY;
                    s32 w = bg->xTiles;
                    s32 size;
                    s32 avail = bg->targetTilesX - i;
                    w -= rx;
                    if (w > avail)
                        w = avail;
                    size = w * bpt;
                    for (j = 0; j < bg->targetTilesY;) {
                        s32  y = sp14 + j;
                        s32 qy = Div(y, bg->yTiles);
                        s32 ry = y - qy * bg->yTiles;
                        s32 h = bg->yTiles - ry;
                        s32 my = bg->mapWidth * 2;
                        s32 mx;
                        s32 v;
                        u8 *dst; const u8 *src;
                        my *= qy;
                        mx = qx * 2;
                        v = *(u16 *)P(P(bg->metatileMap, my), mx);
{u32 t = v * bg->xTiles * bg->yTiles; t += ry * bg->xTiles + rx; t *= bpt; v = t;}
src = P(bg->layout, v);
                        dst = P(P(P(P(bg->layoutVram, bg->unk24), sp0C * j), bg->unk22), i * bpt);
                        j += h;
                        if (h > left)
                            h = left;
                        left -= h;
                        while (h-- != 0) {
                            DmaCopy16(src, dst, size);
                            dst += sp0C;
                            src += sp00 * bpt;
                        }
                    }
                    i += w;
                }
            }
        } else {
            if (!(bg->flags & 0x40)) {
                while (bg->scrollX >= bg->xTiles * 8)
                    bg->scrollX -= bg->xTiles * 8;
                while (bg->scrollY >= bg->yTiles * 8)
                    bg->scrollY -= bg->yTiles * 8;
            }
            gBgScrollRegs[bgId][0] = bg->scrollX % 8;
            gBgScrollRegs[bgId][1] = bg->scrollY % 8;
            if (bg->prevScrollX / 8 != bg->scrollX / 8 || bg->prevScrollY / 8 != bg->scrollY / 8) {
                if (!(bg->flags & 0x40)) {
                    s16  rest;

                    sp10 = bg->unk1E + (bg->scrollX / 8);
                    sp14 = bg->unk20 + (bg->scrollY >> 3);
                    dst = P(P(bg->layoutVram, bg->unk24 * sp0C), bpt * bg->unk22);
                    if (sp10 + bg->targetTilesX + 1 > bg->xTiles)
                        rest = sp10 + bg->targetTilesX - (bg->xTiles - 1);
                    else
                        rest = 0;
                    rows = bg->targetTilesY + 1;
                    if (bg->flags & 0x100) {
                        if (bg->flags & 0x80) {
                            src = P(P(bg->layout, (bg->unk20 + rows - 1) * bg->xTiles * bpt), (bg->unk1E + bg->targetTilesX - 1) * bpt);
                            while (rows-- != 0) {
                                for (k = 0; k < bg->targetTilesX; k++)
                                    dst[k] = *(src - k) ^ 0xC00;
                                dst = P(dst, sp0C);
                                src = P(src, -(sp00 * bpt));
                            }
                        } else {
                            src = P(P(bg->layout, bg->unk20 * bg->xTiles * bpt), (bg->unk1E + bg->targetTilesX - 1) * bpt);
                            while (rows-- != 0) {
                                for (k = 0; k < bg->targetTilesX; k++)
                                    dst[k] = *(src - k) ^ 0x400;
                                dst = P(dst, sp0C);
                                src = P(src, sp00 * bpt);
                            }
                        }
                    } else if (bg->flags & 0x80) {
                        src = P(P(bg->layout, (sp14 + rows - 1) * bg->xTiles * bpt), sp10 * bpt);
                        while (rows-- != 0) {
                            for (k = 0; k < bg->targetTilesX; k++)
                                dst[k] = src[k] ^ 0x800;
                            dst = P(dst, sp0C);
                            src = P(src, -(sp00 * bpt));
                        }
                    } else {
                        src = P(P(bg->layout, sp14 * bg->xTiles * bpt), sp10 * bpt);
                        while (rows-- != 0) {
                            s32 r;
                            DmaCopy16(src, dst, (s32)({u32 q = bg->targetTilesX - (r = rest - 1); q *= bpt; q;}));
                            dst = P(dst, sp0C);
                            src = P(src, sp00 * bpt);
                        }
                    }
                    if (rest != 0) {
                        dst = P(P(bg->layoutVram, sp0C * bg->unk24), (bg->unk22 + bg->xTiles - sp10) * bpt);
                        rows = bg->targetTilesY + 1;
                        if (bg->flags & 0x100) {
                            if (bg->flags & 0x80) {
                                src = P(P(bg->layout, (sp14 + rows - 1) * bg->xTiles * bpt), (rest - 1) * bpt);
                                while (rows-- != 0) {
                                    for (k = 0; k < bg->targetTilesX; k++)
                                        dst[k] = *(src - k) ^ 0xC00;
                                    dst = P(dst, sp0C);
                                    src = P(src, -(sp00 * bpt));
                                }
                            } else {
                                src = P(P(bg->layout, sp14 * bg->xTiles * bpt), (rest - 1) * bpt);
                                while (rows-- != 0) {
                                    for (k = 0; k < bg->targetTilesX; k++)
                                        dst[k] = *(src - k) ^ 0x400;
                                    dst = P(dst, sp0C);
                                    src = P(src, sp00 * bpt);
                                }
                            }
                        } else if (bg->flags & 0x80) {
                            src = P(bg->layout, (sp14 + rows - 1) * bg->xTiles * bpt);
                            while (rows-- != 0) {
                                for (k = 0; k < rest; k++)
                                    dst[k] = src[k] ^ 0x800;
                                dst = P(dst, sp0C);
                                src = P(src, -(sp00 * bpt));
                            }
                        } else {
                            src = P(bg->layout, sp14 * bg->xTiles * bpt);
                            while (rows-- != 0) {
                                DmaCopy16(src, dst, rest * bpt);
                                dst = P(dst, sp0C);
                                src = P(src, sp00 * bpt);
                            }
                        }
                    }
                } else {
                    sp10 = (bg->scrollX >> 3) + bg->unk1E;
                    sp14 = (bg->scrollY >> 3) + bg->unk20;
                    for (i = 0; i < bg->targetTilesX;) {
                        s32 x = sp10 + i;
                        s32 qx = Div(x, bg->xTiles);
                        s32 rx = x - qx * bg->xTiles;
                        s32 left = bg->targetTilesY;
                        s32 w = bg->xTiles;
                        s32 size;
                        s32 avail = bg->targetTilesX - i;
                        w -= rx;
                        if (w > avail)
                            w = avail;
                        size = w * bpt;
                        for (j = 0; j < bg->targetTilesY;) {
                            s32 y = sp14 + j;
                            s32 qy = Div(y, bg->yTiles);
                            s32 ry = y - qy * bg->yTiles;
                            s32 h = bg->yTiles - ry;
                            s32 my = bg->mapWidth * 2;
                        s32 mx;
                        s32 v;
                            const u8 *src;
                            u8 *dst;
                            my *= qy;
                        mx = qx * 2;
                        v = *(u16 *)P(P(bg->metatileMap, my), mx);
{u32 t = v * bg->xTiles * bg->yTiles; t += ry * bg->xTiles + rx; t *= bpt; v = t;}
    src = P(bg->layout, v);
                            dst = P(P(P(P(bg->layoutVram, bg->unk24), sp0C * j), bg->unk22), i * bpt);
                            j += h;
                            if (h > left)
                                h = left;
                            left -= h;
                            while (h-- != 0) {
                                DmaCopy16(src, dst, size);
                                dst += sp0C;
                                src += sp00 * bpt;
                            }
                        }
                        i += w;
                    }
                }
            }
        }
        REG_VCOUNT;
        bg->prevScrollX = bg->scrollX;
        bg->prevScrollY = bg->scrollY;
    }
    return 1;
}
