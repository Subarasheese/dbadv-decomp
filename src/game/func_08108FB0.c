typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef short s16;
typedef int s32;
struct S {
    u32 flags;
    u32 padf;
    void *fn;
    s16 pad0;
    u8 pad1[0x18-0xe];
    s32 f18;
    s32 f1c;
    s32 f20;
    u8 pad2[4];
    s32 f28;
    u8 pad3[0x58-0x2c];
    u16 a58;
    u16 a5a;
    s16 a5c;
    u8 a5e;
};
extern u32 func_08116AF0(u32, u32);
extern u32 func_08116A58(u32, u32);
extern void func_08109128(void);
extern s16 gSin[];
extern u16 gTab[];
extern u32 gRng;
void func_08108FB0(struct S *p)
{
    s16 *q;
    u32 t;
    p->a58 = func_08116AF0(p->a58 + 1, 0x1c2);
    q = gSin;
    t = func_08116A58(p->a58 << 10, 0x1c2);
    p->f1c = q[t] * 8 + 0x180000;
    p->a5a++;
    if ((s16)p->a5a >= p->a5c) {
        p->a5e = (p->a5e + 1) & 7;
        p->a5a = 0;
        p->a5c = gTab[p->a5e];
        switch (p->a5e) {
        case 1:
            p->f28 = -0x120;
            break;
        case 7:
            p->f28 = -0xc0;
            break;
        case 2:
        case 6:
            p->f28 = 0;
            gRng = gRng * 0x196225 + 0x3C6EF35F;
            { s32 t = p->a5c; t -= 7; t += gRng & 0xf; p->a5c = t; }
            break;
        case 3:
            p->f28 = 0xc0;
            break;
        case 5:
            p->f28 = 0x120;
            break;
        case 0:
        case 4:
            p->f28 = 0;
            p->f20 = 0;
            gRng = gRng * 0x196225 + 0x3C6EF35F;
            { s32 t = p->a5c; t += -0x100; t += gRng & 0x1ff; p->a5c = t; }
            break;
        }
    }
    p->f20 += p->f28;
    p->f18 += p->f20;
    if (p->flags & 0x20) {
        if (p->f20 > 0) p->f28 = -0x200;
        else if (p->f20 < 0) p->f28 = 0x200;
        p->pad0 = 0;
        p->fn = (void *)func_08109128 + 1;
    }
}
