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
    u8 b0;
    u8 state;
    u8 b2;
    u8 mode;
    u8 w4[2];
    u8 b6;
    u8 pad7[5];
    u8 wC[0x4A4 - 0xC];
    u32 result;
};

extern struct Task *gCurTask;
extern u16 gUnk_03003C00;

extern int func_080F722C(struct Work *);
extern void func_080F7508(struct Work *);
extern void func_0810AEEC(u8);
extern u32 func_080F5094(u32, void *, void *, u32);
extern void func_080F7090(void);
extern void func_080F7118(void);

void func_080F6FD8(void)
{
    struct Work *w;
    u32 a;
    int ret;
    u32 type;

    if (gCurTask->flags & 0x10)
        a = gCurTask->data * 4 + 0x02000000;
    else
        a = gCurTask->data + 0x03000000;
    w = (struct Work *)a;

    gUnk_03003C00 |= 0x200;
    ret = func_080F722C(w);
    func_080F7508(w);
    if (ret != 1)
        return;
    if (w->state != 2) {
        type = 0;
        if (w->mode != 0) {
            if (w->mode == 1) {
                if (w->b6 != 0) {
                    type = 3;
                    func_0810AEEC(w->b6);
                } else {
                    type = 4;
                }
            } else if (w->mode == 2) {
                type = 4;
            }
            w->result = func_080F5094(0, w->wC, w->w4, type);
            gCurTask->func = func_080F7090;
            return;
        }
    }
    gCurTask->func = func_080F7118;
}
