// SYMBOL gDispCnt 0x03003C00
// SYMBOL gBgOfs 0x03003BF0

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef volatile u32 vu32;

struct BgLayer {
    u8 pad0[0xC];
    u32 dstBase;
    u32 srcBase;
    u16 mapW;
    u16 mapH;
    u8 pad18[0x1E - 0x18];
    u16 f1E;
    u16 f20;
    u16 dstX;
    u16 dstY;
    u16 copyW;
    u16 copyH;
    u8 pad2A[0x2E - 0x2A];
    u16 flags;
    u16 scrollX;
    u16 scrollY;
    u16 prevScrollX;
    u16 prevScrollY;
};

extern u16 gDispCnt;
extern u16 gBgOfs[][2];

void func_080FF078(struct BgLayer *bg)
{
    u16 mapW;
    u32 bgId;
    u16 stride;
    s32 tileBytes;
    u16 tileX, tileY;
    u32 dst, src;
    s16 wrapW;
    u16 rows;

    if ((bg->flags & 0x20) && *(u32 *)&bg->scrollX == *(u32 *)&bg->prevScrollX)
        return;

    mapW = bg->mapW;
    bgId = bg->flags & 3;
    if (bgId <= 1 || !(gDispCnt & 3)) {
        stride = 32;
        tileBytes = 2;
    }
    stride = stride * tileBytes;

    if (!(bg->flags & 0x20))
        goto end_update;

    if (!(bg->flags & 0x40)) {
        while (bg->scrollX >= bg->mapW * 8)
            bg->scrollX -= bg->mapW * 8;
        while (bg->scrollY >= bg->mapH * 8)
            bg->scrollY -= bg->mapH * 8;
    }

    gBgOfs[bgId][0] = bg->scrollX % 8;
    gBgOfs[bgId][1] = bg->scrollY % 8;

    if ((bg->prevScrollX >> 3) == (bg->scrollX >> 3) &&
        (bg->prevScrollY >> 3) == (bg->scrollY >> 3))
        goto end_update;

    if (bg->flags & 0x40)
        goto end_update;

    tileX = bg->f1E + (bg->scrollX >> 3);
    tileY = (bg->scrollY >> 3) + bg->f20;
    dst = bg->dstBase + bg->dstY * stride + bg->dstX * tileBytes;

    if (tileX + bg->copyW + 1 > bg->mapW)
        wrapW = (tileX + bg->copyW) - (bg->mapW - 1);
    else
        wrapW = 0;

    rows = bg->copyH + 1;
    if (!(bg->flags & 0x100)) {
        if (!(bg->flags & 0x80)) {
            src = bg->srcBase + tileY * bg->mapW * tileBytes + tileX * tileBytes;
            while (rows-- != 0) {
                vu32 *dma = (vu32 *)0x040000D4;
                dma[0] = src;
                dma[1] = dst;
                dma[2] = (((bg->copyW + 1 - wrapW) * tileBytes) / 2) | 0x80000000;
                dma[2];
                dst += stride;
                src += mapW * tileBytes;
            }
        }
    }

    if (wrapW != 0) {
        dst = bg->dstBase + bg->dstY * stride + (bg->dstX + bg->mapW - tileX) * tileBytes;
        rows = bg->copyH + 1;
        if (!(bg->flags & 0x100)) {
            if (!(bg->flags & 0x80)) {
                src = bg->srcBase + tileY * bg->mapW * tileBytes;
                while (rows-- != 0) {
                    vu32 *dma = (vu32 *)0x040000D4;
                    dma[0] = src;
                    dma[1] = dst;
                    dma[2] = ((wrapW * tileBytes) / 2) | 0x80000000;
                    dma[2];
                    dst += stride;
                    src += mapW * tileBytes;
                }
            }
        }
    }

end_update:
    bg->prevScrollX = bg->scrollX;
    bg->prevScrollY = bg->scrollY;
}
