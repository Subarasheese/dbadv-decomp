typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Obj {
    u8 pad0[4];
    u32 *p4;
    u32 *p8;
    u8 padC[0x10 - 0xC];
    u8 f10;
    u8 pad11;
    u8 f12;
    u8 pad13;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    u8 pad18[0x28 - 0x18];
    u8 f28[0x43 - 0x28];
    u8 f43;
    u8 pad44[0x6C - 0x44];
    u8 f6C[4];
    u8 f70;
    u8 pad71[0x8C - 0x71];
    u16 f8C;
    u16 f8E;
};

struct Ctx {
    u8 pad0[6];
    u16 f6;
    void *f8;
    u8 padC[0x12 - 0xC];
    u16 f12;
};
struct Tbl {
    u8 pad0[6];
    u16 f6;
    u8 pad8[8];
};

extern struct Tbl gTblA[];
extern struct Tbl gTblB[];
void func_080F134C(void *, u8, int, u32, int, void *);
void func_080CC644(struct Obj *);
int func_080F13DC(void *);
int func_080CA4B0(struct Obj *);
void func_080CA544(struct Obj *);
void func_080F16C0(void *);
int func_080CC0C0(struct Obj *);
int func_080CBF84(struct Obj *);
void func_080CC42C(void);
void func_080CC3C8(void);

void func_080CA280(void)
{
    struct Ctx *ctx = *(struct Ctx **)0x03003B40;
    struct Obj *o;
    u32 t;
    int r;
    u32 a;

    if (ctx->f12 & 0x10)
        a = ctx->f6 * 4 + 0x02000000;
    else
        a = ctx->f6 + 0x03000000;
    o = (struct Obj *)a;

    if (*o->p4 > 9999)
        o->f10 = 1;
    if (o->f15 == 0) {
        func_080F134C(o->f6C, o->f14, 1, *o->p8, 4, o->f28);
        o->f15 = 1;
        o->f8C = 0xE2;
        o->f8E = 0x94;
    }
    func_080CC644(o);
    if (func_080F13DC(o->f6C) == 1) {
        if (func_080CA4B0(o) == 1) {
            o->f43 = 0xFF;
            if (++o->f14 > 0x19)
                o->f14 = 0;
            o->f15 = 0;
        }
    } else {
        if (*o->p4 > 9999 || o->f10 == 1) {
            (*(struct Ctx **)0x03003B40)->f8 = func_080CC42C;
            return;
        }
        func_080CA544(o);
    }
    if (o->f12 == 0)
        o->f70 = 0;
    func_080F16C0(o->f6C);
    t = *o->p4;
    if (t > 899) {
        (*(struct Ctx **)0x03003B40)->f8 = func_080CC3C8;
        return;
    }
    if (t >= gTblA[o->f16].f6 && o->f16 <= 2 && func_080CC0C0(o) == 1) {
        if (++o->f16 > 3)
            o->f16 = 3;
    }
    if (*o->p4 >= gTblB[o->f17].f6 && o->f17 == 0 && (r = func_080CBF84(o)) == 1) {
        if (++o->f17 > 1)
            o->f17 = r;
    }
}
