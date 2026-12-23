// SYMBOL gCurTask 0x03003B40
// SYMBOL gDisp 0x030030E0
// SYMBOL gDisp2 0x03003100
// SYMBOL gUnk_03002C58 0x03002C58
// SYMBOL gCamOff 0x02024780
// SYMBOL gGame 0x02028110
// SYMBOL gBgScroll 0x020205A0

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct Task {
    u8 pad0[6];
    u16 f6;
    void (*f8)(void);
    u8 padc[6];
    u16 f12;
};

struct Unk2C58 {
    u16 f0;
    u16 f2;
    u16 f4;
};

struct CamOff {
    s32 x;
    s32 y;
};

struct Game {
    u32 f0;
    u32 f4;
    u32 f8;
};

struct S20 {
    u32 w0;
    u32 w1;
    u32 w2;
    u16 fa0;
    u16 fa2;
    u8 fa4;
    u8 pad[3];
};

struct Obj {
    u8 pad0[0x10];
    s16 f10;
    u16 pad12;
    u32 f14;
    s32 f18;
    s32 f1c;
    u8 pad20[8];
    s32 f28;
    u8 pad2c[0x94 - 0x2c];
    struct S20 f94;
};

extern struct Task *gCurTask;
extern u16 gDisp[];
extern u16 gDisp2;
extern struct Unk2C58 gUnk_03002C58;
extern struct CamOff gCamOff;
extern struct Game gGame;
extern u16 gBgScroll[];

extern void func_080C9A88(int, u8);
extern void func_080C9F68(s32, struct S20);
extern void func_080C996C(int, u8);
extern void func_080C9F24(s32, struct S20);
extern void func_080D5DE4(void);

void func_080D5A9C(void)
{
    u8 done = 0;
    struct Task *task = gCurTask;
    struct Obj *o;

    o = ({
        u32 _a;
        if (task->f12 & 0x10)
            _a = task->f6 * 4 + 0x02000000;
        else
            _a = task->f6 + 0x03000000;
        (struct Obj *)_a;
    });

    gDisp[2] = o->f18 + (o->f1c >> 8);
    gDisp2 = 0;

    o->f10++;
    if (o->f10 <= 0xC7) {
        gDisp[4] = 0x3F01;
        if (o->f10 == 0x62) {
            o->f94.fa2 = 0x400;
            o->f94.fa4 = 0xBF;
            gUnk_03002C58.f0 &= 0xFF3F;
            func_080C9A88(1, o->f94.fa4);
            o->f28 = gUnk_03002C58.f4 << 8;
            gDisp[4] = 0x3F01;
            gDisp[5] = 0x101;
        }
        if (o->f10 >= 0x62 && o->f10 <= 0x6C) {
            o->f28 += o->f94.fa2;
            func_080C9F68(o->f28, o->f94);
        }
        if (o->f10 == 0x8C) {
            gCamOff.y = -0x1E;
            gCamOff.x = 0x44;
            o->f94.fa0 = 0x40;
            o->f94.fa4 = 0xBF;
            gUnk_03002C58.f0 &= 0xFF3F;
            func_080C996C(1, o->f94.fa4);
            o->f28 = gUnk_03002C58.f4 << 8;
            gDisp[4] = 0x3F01;
            gDisp[5] = 0x101;
        }
        if (o->f10 >= 0x8C && o->f10 <= 0xCC) {
            o->f28 -= o->f94.fa2;
            func_080C9F24(o->f28, o->f94);
        }
        gDisp[2] = o->f18 + (o->f1c >> 8);
    } else {
        if (o->f1c >= 0) {
            o->f1c -= 0x100;
            if ((o->f1c >> 8) <= 0) {
                o->f1c = 0;
                done++;
            }
        }
        if ((o->f18 >> 8) <= 0xA0) {
            o->f18 += 0x100;
            if ((o->f18 >> 8) >= 0xA0) {
                o->f18 = 0xA000;
                done++;
            }
        }
        if (o->f10 <= 0x3F) {
            gDisp2 = 0;
            o->f10++;
        } else {
            gDisp2 = 0;
            if (done == 2) {
                o->f10 = 0;
                gGame.f8 &= ~0x40;
                gBgScroll[0x84] = gCamOff.x;
                gBgScroll[0x82] = gCamOff.x;
                gCamOff.x = 0;
                gBgScroll[0x85] = gCamOff.y;
                gBgScroll[0x83] = gCamOff.y;
                gCamOff.y = 0;
                gCurTask->f8 = func_080D5DE4;
            }
        }
    }
}
