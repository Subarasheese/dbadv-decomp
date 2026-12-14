typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Src { u8 p0[6]; u16 h6; u8 p8[10]; u16 h12; };
struct Obj { u32 w0; u32 w4; u8 b8; u8 b9; u8 ba; u8 bb; u16 hc; u16 pe; u32 w10; u32 w14; u32 *w18; u32 w1c; };
struct Cfg { u8 p[8]; u8 b8; };
struct P { u8 a; u32 b; u32 c; u32 d; u32 e; u32 f; u32 *g; };
extern struct Cfg gCfg;
extern struct Src *func_0810D758(u32, u32, u32, u32, u32);
extern void func_080FB1E0(struct Obj *);

struct Src *func_080FB12C(struct P p)
{
    struct Src *src;
    struct Obj *o;
    u32 addr;
    src = func_0810D758(0x080FBC45, 0x80, 0x300, 0, 0x080FBBED);
    addr = (src->h12 & 0x10) ? (0x02000000 + src->h6 * 4) : (0x03000000 + src->h6);
    o = (struct Obj *)addr;
    o->b9 = gCfg.b8 - 2;
    o->w0 = p.b;
    o->bb = 0;
    o->hc = 0;
    o->ba = p.a;
    o->w18 = p.g;
    o->w1c = *p.g;
    o->w4 = p.c;
    if (o->ba <= 1)
        o->w14 = 0x8400;
    else
        o->w14 = 0x8C00;
    if (o->ba & 1)
        o->w10 = 0x16800;
    else
        o->w10 = 0xFFFF8800;
    func_080FB1E0(o);
    return src;
}
