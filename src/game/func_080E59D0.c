typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Obj {
    u8 pad0[4];
    u32 p4;
    u32 *p8;
    u8 padC[0x10 - 0xC];
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 pad17[0x28 - 0x17];
    u8 f28[0x43 - 0x28];
    u8 f43;
    u8 pad44[0x6C - 0x44];
    u8 f6C[2];
    u8 f6E;
    u8 pad6F[0x8C - 0x6F];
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

struct Cfg {
    u8 f0;
    u8 f1;
    u8 f2;
};

struct G {
    u8 pad[0x16];
    u8 f16;
};
extern struct Tbl gTblA[];
extern struct Tbl gTblC[];
extern struct Cfg gCfg;

void func_080F134C(void *, u8, int, u32, int, void *);
void func_080E5CE4(struct Obj *);
int func_080E6144(struct Obj *);
int func_080F13DC(void *);
int func_080E5C78(struct Obj *);
void func_080F16C0(void *);
int func_080E5D74(struct Obj *);
int func_080E5F48(struct Obj *);
void func_080E5B80(void);

void func_080E59D0(void)
{
    struct Ctx *ctx = *(struct Ctx **)0x03003B40;
    struct Obj *o;
    u32 a;
    u32 t;
    u8 save;

    if (ctx->f12 & 0x10)
        a = ctx->f6 * 4 + 0x02000000;
    else
        a = ctx->f6 + 0x03000000;
    o = (struct Obj *)a;

    save = o->f11;
    if (*(u32 *)o->p4 > 9999)
        o->f10 = 1;
    if (o->f14 == 0) {
        func_080F134C(o->f6C, o->f13, 1, *o->p8, gCfg.f0, o->f28);
        o->f14 = 1;
        o->f8C = 0xE2;
        o->f8E = 0x94;
    }
    if (*(u32 *)o->p4 <= 9999)
        func_080E5CE4(o);
    if (func_080E6144(o) == 1) {
        if (func_080F13DC(o->f6C) == 1 && func_080E5C78(o) == 1) {
            o->f43 = 0xFF;
            o->f13++;
            o->f14 = 0;
            if (o->f12 > gCfg.f2 && ((struct G *)0x02028110)->f16 == 0)
                *(u32 *)o->p4 = 3000;
        }
        func_080F16C0(o->f6C);
    }
    t = *(u32 *)o->p4;
    if (t > 2999 || o->f10 == 1) {
        o->f11 = save;
        (*(struct Ctx **)0x03003B40)->f8 = func_080E5B80;
        return;
    }
    if (t >= gTblA[o->f16].f6) {
        if (o->f16 <= 4) {
            if (func_080E5D74(o) != 1)
                return;
            if (++o->f16 > 4)
                o->f16 = 4;
        }
    } else if (o->f16 == 4) {
        *(u16 *)0x03003D10 = 0;
        *(u32 *)0x03002BA0 |= 1;
    }
    if (*(u32 *)o->p4 >= gTblC[o->f15].f6 && o->f15 <= 4) {
        if (func_080E5F48(o) == 1) {
            o->f15++;
            o->f14 = 0;
            if (o->f15 > 4)
                o->f15 = 4;
        } else if (o->f14 == 0) {
            o->f14 = 1;
            o->f6E = 0;
        }
    }
}
