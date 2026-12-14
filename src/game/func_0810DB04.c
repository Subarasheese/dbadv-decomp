typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef volatile u32 vu32;

/* IWRAM heap block header; next is an offset from the start of IWRAM. */
struct Node {
    u16 next;
    s16 size;   /* negative while the block is in use */
};

/* Handle table entry: ptr holds the low half of a block's data address. */
struct Handle {
    u8 pad0[6];
    u16 ptr;
    u8 pad8[0xC];
};

#define IWRAM 0x03000000
#define HANDLES ((struct Handle *)0x03002150)

/* Compact the IWRAM heap: merge adjacent free blocks and move used blocks
 * down over free ones, updating the handle that points at a moved block. */
void func_0810DB04(void)
{
    struct Node *cur;
    struct Node *next;
    vu32 *dma;
    u8 *src;
    u8 *dst;
    int oldSize;
    int i;

    cur = (struct Node *)0x03003F90;
    if ((struct Node *)(IWRAM + cur->next) != (struct Node *)IWRAM) {
        do {
            if (cur->size >= 0) {
                if (((struct Node *)(cur->next + IWRAM))->size >= 0) {
                    cur->size += ((struct Node *)(IWRAM + cur->next))->size;
                    cur->next = ((struct Node *)(cur->next + IWRAM))->next;
                } else {
                    src = 4 + (u8 *)(struct Node *)(cur->next + IWRAM);
                    dst = (u8 *)cur + 4;
                    oldSize = cur->size;
                    cur->size = ((struct Node *)(IWRAM + cur->next))->size;
                    cur->next = ((struct Node *)(cur->next + IWRAM))->next;
                    i = 0;
                    while (0x7F >= i) {
                        if (HANDLES[i].ptr == (u16)(u32)src) {
                            HANDLES[i].ptr = (u32)dst;
                            break;
                        }
                        ++i;
                    }
                    dma = (vu32 *)0x040000D4;
                    dma[0] = (u32)src;
                    dma[1] = (u32)dst;
                    dma[2] = ((sizeof(struct Node) + cur->size) / 4) | 0x84000000;
                    dma[2];
                    next = (struct Node *)((u8 *)cur + cur->size);
                    next->next = cur->next;
                    next->size = oldSize;
                    cur = next;
                    cur->next = (u32)cur;
                }
            } else {
                cur = (struct Node *)(IWRAM + cur->next);
            }
        } while ((struct Node *)(cur->next + IWRAM) != (struct Node *)IWRAM);
    }
}
