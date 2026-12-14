typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

struct Task {
    u8 pad0[6];
    u16 handle;
    void (*func)(void);
    u8 padC[6];
    u16 flags;
};

struct Obj {
    u8 pad0[4];
    u32 *p4;
    u8 pad8[0x15 - 8];
    u8 f15;
    u8 pad16[0x1C - 0x16];
    int state;
    u8 pad20[0x60 - 0x20];
    u8 f60;
    u8 pad61[0xCC - 0x61];
    u32 fCC;
};

struct Entry {
    u8 pad0[6];
    u16 f6;
    u8 pad8[8];
};

struct G1 { u8 pad0[6]; s16 f6; };
struct G2 { u8 pad0[4]; u16 f4; };

extern struct Task *gCurTask;
extern struct Entry gUnk_08A4E048[];
extern struct G1 gUnk_03003BF0;
extern struct G2 gUnk_03002C58;
extern u16 gUnk_03003C00;

void func_080C996C(int, int);
void func_080DFD68(u32, u32 *, int, int);
int func_080EE2D4(struct Obj *);
void func_0810ADB8(int);
void func_080EE3F0(void);

void func_080EDF48(void)
{
    struct Obj *o = 0;
    u32 a;

    if (gCurTask->flags & 0x10)
        a = gCurTask->handle * 4 + 0x02000000;
    else
        a = gCurTask->handle + 0x03000000;
    o = (struct Obj *)a;

    switch (o->state) {
    case 0:
        if (*o->p4 >= gUnk_08A4E048[o->f15].f6) {
            if (func_080EE2D4(o) == 1) {
                o->f15++;
                o->state++;
            }
        } else {
            o->state = 1;
        }
        break;
    case 1:
        o->f60 = 0x3F;
        func_080C996C(0, 0x3F);
        o->state++;
        break;
    case 2:
        func_080DFD68(o->fCC, o->p4, 5000, 0);
        o->state++;
        break;
    case 3:
        gUnk_03003BF0.f6 = -0xA0;
        o->state = gUnk_03002C58.f4 << 8;
        func_0810ADB8(0x1A);
        gUnk_03003C00 |= 0x1040;
        gCurTask->func = func_080EE3F0;
        break;
    }
}
