// SYMBOL __divsi3 0x08116A59

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

struct Src {
    u8 p0[6];
    u16 h6;
    u8 p8[10];
    u16 h12;
};

struct A {
    u8 b0[5];
    u8 x5;
    u8 b6[10];
    u16 x10;
    u8 x12;
    u8 pad13;
};

struct B {
    u16 x0;
    u8 x2;
    u8 pad3;
    u16 x4;
    s16 x6;
    u8 x8;
    u8 pad9;
    s16 xa;
    u16 xc;
    u16 xe;
    u8 x10;
    u8 pad11[3];
};

struct Obj {
    u8 *x0;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 pad7;
    u32 x8;
    u16 xc;
    u16 xe;
    u32 x10;
    u8 pad14[0x54 - 0x14];
    u8 x54[0x14];
    u16 x68;
    u8 x6a;
    u8 pad6b;
    u16 x6c;
    s16 x6e;
    u8 x70;
    u8 pad71;
    s16 x72;
    u16 x74;
    u16 x76;
    u8 x78;
};

extern struct Src *func_0810D758(void *, u32, u32, u32, void *);
extern void func_08115A88(const void *, void *, u32);
extern void func_080C8BDC(void);
extern void func_080C90DC(void);

struct Src *func_080C89CC(struct A a, struct B b, u32 arg3, u8 *arg4)
{
    struct Src *src;
    struct Obj *o;
    u32 addr;

    src = func_0810D758(func_080C8BDC, 0x7C, 0x200, 0, func_080C90DC);
    addr = (src->h12 & 0x10) ? (0x02000000 + src->h6 * 4) : (0x03000000 + src->h6);
    o = (struct Obj *)addr;
    o->x4 = 0;
    o->x0 = arg4;
    if (arg4 != 0) {
        *arg4 = 1;
    }
    o->x68 = b.x0;
    o->x6a = b.x2;
    o->x6c = b.x4;
    o->x6e = b.x6;
    o->x70 = b.x8;
    o->x72 = b.xa;
    o->x74 = b.xc;
    o->x76 = b.xe;
    o->x78 = b.x10;
    o->x8 = 0;
    o->xc = 0;
    o->x10 = arg3;
    if (o->x76 == 0) {
        o->xe = a.x10;
    } else if ((u8)(o->x6a - 4) <= 3) {
        u8 d;
        if (o->x6e - o->x72 >= 0) {
            d = (u8)o->x6e - (u8)o->x72;
        } else {
            d = (u8)o->x72 - (u8)o->x6e;
        }
        o->xe = a.x10 - (d << 8) / b.xe - 2;
    } else {
        o->xe = a.x10 - 0x1000 / b.xe - 2;
    }
    o->x5 = a.x5;
    o->x6 = a.x12;
    func_08115A88(&a, o->x54, 10);
    return src;
}
