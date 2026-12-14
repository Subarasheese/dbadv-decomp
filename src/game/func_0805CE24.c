typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

struct Obj {
    u8 pad0[4];
    s16 f4;
    u8 pad6[2];
    u32 f8;
    u32 fC;
    u8 pad10[0x3C - 0x10];
    u8 f3C;
    u8 pad3D[0x93 - 0x3D];
    u8 f93;
    u8 pad94[0xA4 - 0x94];
    u8 fA4;
    u8 padA5[0xB0 - 0xA5];
    s16 fB0;
    u8 padB2[0xB6 - 0xB2];
    s16 fB6;
    s16 fB8;
    u8 padBA[0xC0 - 0xBA];
    u32 fC0;
    u32 fC4;
};

void func_08116A20(struct Obj *, u32);
void func_0800E8D8(struct Obj *, int, int);
u8 func_0805D3D8(struct Obj *);
void func_0805CF74(struct Obj *);

void func_0805CE24(struct Obj *o)
{
    u32 flags;

    if (++o->f4 <= 7)
        return;
    o->f8 &= ~0x800;
    if ((o->fC & 0x400) && o->fA4 != 0) {
        o->f93 = o->fA4;
        o->fA4 = 0;
    }
    if (o->fC & 4) {
        o->fC &= ~4;
        if (o->fC4 != 0)
            func_08116A20(o, o->fC4);
    }
    o->f3C = 0;
    flags = o->fC;
    if ((flags & 3) == 1) {
        if (flags & 0x200) {
            if (flags & 0x400)
                func_0800E8D8(o, 0x48, 2);
            flags = o->fC;
            if (flags & 0x1000) {
                o->f8 |= 0x200;
                o->fC = flags & ~0x10;
                func_08116A20(o, o->fC0);
            } else {
                o->f8 |= 0x8000;
            }
        } else if (func_0805D3D8(o) && o->fB0 <= 0) {
            o->f4 = 4;
        }
    } else if (o->fB0 <= 0) {
        if (flags & 0x200) {
            if (!(flags & 0x1000)) {
                o->f8 |= 0x8000;
            } else {
                o->f8 |= 0x200;
                o->fC = flags & ~0x10;
                func_08116A20(o, o->fC0);
            }
        } else if (flags & 0x1000) {
            o->f8 |= 0x200;
            o->fC = flags & ~0x10;
            func_08116A20(o, o->fC0);
        } else if (func_0805D3D8(o)) {
            o->f4 = 4;
        }
    } else {
        if (flags & 2) {
            o->fB6 >>= 1;
            o->fB8 = 0;
        }
        func_0805CF74(o);
    }
}
