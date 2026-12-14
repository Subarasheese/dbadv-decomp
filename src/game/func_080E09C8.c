typedef unsigned char u8;
typedef unsigned int u32;

struct Obj {
    u8 pad0[4];
    u32 *p4;
    u8 pad8[0x11 - 8];
    u8 f11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 pad17[0x1B - 0x17];
    u8 f1B;
    u8 pad1C[0x43 - 0x1C];
    u8 f43;
    u8 pad44[0x6C - 0x44];
    u8 f6C[4];
    u8 f70;
    u8 pad71[0xE4 - 0x71];
    u8 fE4[4];
};

struct G { u8 pad[0x16]; u8 f16; };
struct Ctx {
    u8 pad[8];
    void *f8;
};

int func_080F13DC(void *);
int func_080E0B20(struct Obj *);
int func_080E012C(void *, void *, void *, u8, u8);
void func_080F16C0(void *);
void func_080E087C(void);

int func_080E09C8(struct Obj *o)
{
    int t;
    if (o->f12 == 8 && o->f70 != 0 && o->f16 == 4) {
        o->f70 = 0;
        (*(struct Ctx **)0x03003B40)->f8 = func_080E087C;
        return 1;
    }
    if ((u8)(o->f12 - 2) <= 7 && (o->f1B == 0 || o->f13 == 0))
        o->f70 = 0;
    if (func_080F13DC(o->f6C) == 1) {
        if (func_080E0B20(o) == 1) {
            o->f14++;
            o->f43 = 0xFF;
            o->f15 = 0;
            t = o->f14 - 8;
            o->f11 = t;
            if (o->f12 > 0x13) {
                if (((struct G *)0x02028110)->f16 == 0)
                    *o->p4 = 3000;
                o->f11--;
            } else {
                o->f11 = t;
            }
        }
    } else if (func_080E012C(o->f6C, o->fE4, (void *)0x08A4A5EC, o->f11, o->f15)) {
        u8 save = o->f70;
        if ((u8)(o->f12 - 8) <= 1 && (o->f1B == 0 || o->f13 == 0))
            o->f70 = 0;
        func_080F16C0(o->f6C);
        o->f70 = save;
    }
    return 0;
}
