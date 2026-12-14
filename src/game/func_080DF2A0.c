typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Task {
    u8 pad0[6];
    u16 data;
    void (*func)(void);
    u8 padC[6];
    u16 flags;
};

struct Work {
    u8 *p0;
    u32 *p4;
    u8 pad8;
    u8 mode;
    u8 padA;
    u8 bB;
    u8 padC[0x26 - 0xC];
    u16 timer;
    u8 pad28[0x8C - 0x28];
    u32 limit;
};

extern struct Task *gCurTask;
extern void (*gUnk_08A4A314[])(struct Work *);

extern int func_080DF35C(struct Work *);
extern void func_0810D894(struct Task *);
extern void func_080E03E0(void);

void func_080DF2A0(void)
{
    struct Work *w;
    u32 a;

    if (gCurTask->flags & 0x10)
        a = gCurTask->data * 4 + 0x02000000;
    else
        a = gCurTask->data + 0x03000000;
    w = (struct Work *)a;

    if (w->mode != 1)
        w->timer++;
    gUnk_08A4A314[w->mode](w);
    if (func_080DF35C(w) == 1 && w->mode != 0) {
        func_0810D894(gCurTask);
        return;
    }
    if (*w->p4 > w->limit || *w->p0 > 9) {
        if (w->mode == 1) {
            w->bB = 3;
            gCurTask->func = func_080E03E0;
        } else if (w->mode == 2) {
            if (*w->p4 <= 9999)
                func_0810D894(gCurTask);
        } else {
            func_0810D894(gCurTask);
        }
    }
}
