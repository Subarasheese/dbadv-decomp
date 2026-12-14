typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Src { u8 p0[6]; u16 h6; u8 p8[10]; u16 h12; };
struct Obj {
    u32 w0; u8 *p4; u32 w8; u32 wc; u32 w10;
    u8 b14; u8 b15; u8 b16; u8 b17; u8 b18; u8 b19; u16 h1a;
    u32 w1c; u32 w20; u32 w24; u32 w28; u32 *p2c;
};
struct Cfg { u8 p[8]; u8 b8; };
struct P { u8 a; u32 b; u8 *c; u32 d; u32 e; u32 f; u32 *g; };
extern struct Cfg gCfg;
extern struct Src *func_0810D758(u32, u32, u32, u32, u32);
extern void func_080FAD24(struct Obj *);

struct Src *func_080FAC50(struct P p)
{
    struct Src *src;
    struct Obj *o;
    u32 addr;
    src = func_0810D758(0x080FAF95, 0xF0, 0x300, 0, 0x080FBB99);
    addr = (src->h12 & 0x10) ? (0x02000000 + src->h6 * 4) : (0x03000000 + src->h6);
    o = (struct Obj *)addr;
    o->b15 = gCfg.b8 - 2;
    o->w0 = p.b;
    o->b18 = 0;
    o->h1a = 0;
    o->b16 = p.a;
    o->w10 = p.f;
    o->p2c = p.g;
    o->w28 = *p.g;
    o->w24 = *p.g;
    o->p4 = p.c;
    o->wc = p.e;
    o->b17 = *o->p4;
    o->w8 = p.d;
    o->b14 = 0;
    if (o->b16 <= 1)
        o->w20 = 0x8400;
    else
        o->w20 = 0x8C00;
    if (o->b16 & 1)
        o->w1c = 0x16800;
    else
        o->w1c = 0xFFFF8800;
    func_080FAD24(o);
    *p.g = o->w28;
    return src;
}
