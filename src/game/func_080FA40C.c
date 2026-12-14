typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

struct Src { u8 p0[6]; u16 h6; u8 p8[10]; u16 h12; };
struct Obj {
    u32 w0; u8 *p4; u32 w8;
    u8 b0c; u8 b0d; u8 b0e; u8 b0f; u8 b10; u8 b11; u8 b12; u8 b13;
    u32 w14; u16 h18; u16 h1a; u32 w1c; u32 w20; u32 w24;
    u8 pad28[8];
    u16 h30; u8 b32; u8 pad33; u16 h34; u16 h36; u8 b38; u8 pad39; u16 h3a; u16 h3c; u16 h3e;
};
struct P { u8 a; u32 b; u8 *c; u32 d; u32 e; u32 f; u32 *g; };
struct Ent { u16 h0; u16 h2; };
extern struct Src *func_0810D758(u32, u32, u32, u32, u32);
extern void bios_cpu_set(void *, void *, u32);
extern int func_080E002C(int);
extern struct Ent gTblA[];
extern struct Ent gTblB[];

struct Src *func_080FA40C(struct P p)
{
    struct Src *src = 0;
    struct Obj *o;
    u32 addr;
    vu16 z;
    u8 idx;
    struct Ent *e;
    idx = *((struct Obj *)src)->p4;
    src = func_0810D758(0x080FA505, 0x44, 0x200, 0, 0x080FBB49);
    addr = (src->h12 & 0x10) ? (0x02000000 + src->h6 * 4) : (0x03000000 + src->h6);
    o = (struct Obj *)addr;
    z = 0;
    bios_cpu_set((void *)&z, o, 0x01000022);
    o->w0 = p.b;
    o->b13 = 0;
    o->w14 = 0;
    o->b0e = p.a;
    o->p4 = p.c;
    o->w8 = p.f;
    o->b0c = 0;
    o->b0f = *p.c;
    o->b12 = 0;
    o->w20 = o->w24 = *p.g;
    p.g += func_080E002C(2) * 32;
    o->h1a = 0;
    o->w1c = 0;
    if (o->b0e & 1)
        o->h18 = gTblA[idx].h0 << 8;
    else
        o->h18 = gTblB[idx].h0 << 8;
    o->h30 = 0;
    o->b32 = 1;
    o->h34 = 0;
    o->h36 = 0;
    o->b38 = 1;
    o->h3a = 0x10;
    o->h3c = 0x80;
    o->h3e = 0x80;
    return src;
}
