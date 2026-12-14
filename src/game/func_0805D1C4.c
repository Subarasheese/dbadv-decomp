typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

struct Obj {
    u8 pad0;
    u8 f1;
    u8 pad2[2];
    s16 f4;
    u8 pad6[2];
    u32 f8;
    u32 fC;
    u8 pad10[0x2E - 0x10];
    u16 f2E;
    u8 pad30[0x3C - 0x30];
    u8 f3C;
    u8 pad3D[0x54 - 0x3D];
    u32 f54;
    u8 pad58[0xA8 - 0x58];
    u8 fA8;
    u8 padA9[0xAD - 0xA9];
    u8 fAD;
    u8 padAE[0xC0 - 0xAE];
    u32 fC0;
};

u8 func_08007118(struct Obj *);
void func_08116A20(struct Obj *, u32);

void func_0805D1C4(struct Obj *o)
{
    if (o->f8 & 0x100) {
        o->f1 = 0;
        if (!func_08007118(o))
            o->f8 &= ~0x100;
    }
    if (o->f1 & 1)
        o->f2E = 0;
    if (!(o->f4 & 7))
        o->fAD = 7;
    if (--o->f4 < 0) {
        o->f3C = 0;
        o->f54 = 0x40000021;
        o->fA8 = 0;
        o->f8 &= ~0x20000;
        o->fC &= ~0x10;
        func_08116A20(o, o->fC0);
    }
}
