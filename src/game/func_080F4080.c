typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Src { u8 p0[6]; u16 h6; u8 p8[10]; u16 h12; };
struct Obj { u8 b0; u8 b1; u8 b2; u8 b3; u8 b4; u8 name[9]; u16 he; u32 w10; u32 w14; u32 w18; u32 w1c; };
struct S { u8 a; u8 b; u8 c; u8 d; u32 e; u32 f; u32 g; u32 h; u8 name[9]; };

extern struct Src *func_0810D758(u32, u32, u32, u32, u32);
extern void func_080F4128(struct Obj *);


struct Src *func_080F4080(struct S s)
{
    struct Src *src;
    struct Obj *o;
    u8 i;
    u32 addr;
    src = func_0810D758(0x080F4879, 0x1D0, 0x200, 0, 0x080F4875);
    addr = (src->h12 & 0x10) ? (0x02000000 + src->h6 * 4) : (0x03000000 + src->h6);
    o = (struct Obj *)addr;
    o->b3 = 0;
    o->he = 0;
    o->b0 = s.a;
    o->b1 = s.b;
    o->b2 = s.c;
    o->w1c = s.f;
    o->w10 = s.e;
    o->w14 = s.g;
    o->w18 = s.h;
    o->b4 = s.d;
    for (i = 0; i <= 8; i++)
        o->name[i] = s.name[i];
    func_080F4128(o);
    return src;
}
