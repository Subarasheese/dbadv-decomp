typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

struct Task {
    u8 pad0[6];
    u16 data;
    void (*func)(void);
    u8 padC[6];
    u16 flags;
};

struct Pos {
    u8 pad0[6];
    s16 x;
    s16 y;
};

struct Work {
    u8 pad0[8];
    u16 done;
};

struct Target {
    u8 pad0[0x16];
    s16 x;
    u8 pad18[0xE6 - 0x18];
    s16 y;
};

extern struct Task *gCurTask;
extern struct Task *gUnk_02029C44;
extern struct Target gUnk_02029970;

extern void func_080AC284(u32);

void func_080ACE50(void)
{
    struct Pos *p;
    struct Work *w;
    u32 a;

    if (gUnk_02029C44->flags & 0x10)
        a = gUnk_02029C44->data * 4 + 0x02000000;
    else
        a = gUnk_02029C44->data + 0x03000000;
    p = (struct Pos *)a;

    if (gCurTask->flags & 0x10)
        a = gCurTask->data * 4 + 0x02000000;
    else
        a = gCurTask->data + 0x03000000;
    w = (struct Work *)a;

    if (gUnk_02029970.x > p->x) {
        p->x += gUnk_02029970.x >> 5;
        if ((gUnk_02029970.x >> 5) == 0)
            p->x++;
        if (gUnk_02029970.x < p->x)
            p->x = gUnk_02029970.x;
    }
    if (gUnk_02029970.y > p->y) {
        p->y += gUnk_02029970.y >> 5;
        if ((gUnk_02029970.y >> 5) == 0)
            p->y++;
        if (gUnk_02029970.y < p->y)
            p->y = gUnk_02029970.y;
    }
    if (gUnk_02029970.y == p->y && gUnk_02029970.x == p->x)
        w->done = 1;
    func_080AC284(0);
}
