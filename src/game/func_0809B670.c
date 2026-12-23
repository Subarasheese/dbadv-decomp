// SYMBOL gMapWindow 0x02029E30
// SYMBOL gTilesA 0x08A3FC2C
// SYMBOL gTilesB 0x08A3F5D0
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

struct MapWindow {
    u8 pad[4];
    s16 dirty;
    u16 unused;
    u32 flags;
    u8 padC[24];
    int prevX, prevY;
    s16 x, y;
};

extern struct MapWindow *gMapWindow;
extern const u16 gTilesA[], gTilesB[];

#define DMA3 ((volatile u32 *)0x040000D4)
#define SCREEN ((u16 *)0x0600E800)

void func_0809B670(void)
{
    struct MapWindow *win;
    u8 dirty = 0;
    u8 x = 0;
    s8 width = 9;
    u8 y = 0;
    s8 height = 8;
    u8 i;
    volatile u32 zero;

    win = gMapWindow;
    if (!win)
        return;
    if ((win->x >> 3) >= 0) {
        x = win->x >> 3;
        width -= win->x >> 3;
    } else if ((win->x >> 3) <= -21) {
        width += (win->x >> 3) + 22;
    }
    if ((win->y >> 3) >= 0) {
        y = win->y >> 3;
        height -= win->y >> 3;
    } else if ((win->y >> 3) < -12) {
        height += (win->y >> 3) + 13;
    }
    if ((win->x >> 3) != (win->prevX >> 3) || win->dirty)
        dirty = 1;
    if ((win->y >> 3) != (win->prevY >> 3) || win->dirty)
        dirty = 1;
    if (!dirty && !win->dirty)
        return;

    i = 0;
    win->dirty = 0;
    zero = 0;
    {
        volatile u32 *dma = DMA3;
        dma[0] = (u32)&zero;
        dma[1] = (u32)SCREEN;
        dma[2] = 0x85000080;
        (void)dma[2];
    }

    if (height > 0 && width > 0) {
        if (win->flags & 1) {
            for (; i < height; i++) {
                volatile u32 *dma = DMA3;
                dma[0] = (u32)(gTilesA + (x + y * 32 + i * 32));
                dma[1] = 0x0600E800 + i * 64 + x * 2 + y * 64;
                dma[2] = 0x80000000 | width;
                (void)dma[2];
            }
        } else {
            for (; i < height; i++) {
                volatile u32 *dma = DMA3;
                /* This single-pass block preserves agbcc's register allocation. */
                do {
                    dma[0] = (u32)(gTilesB + (x + y * 32 + i * 32));
                    dma[1] = 0x0600E800 + i * 64 + x * 2 + y * 64;
                    dma[2] = 0x80000000 | width;
                } while (0);
                (void)dma[2];
            }
        }
    }
}
