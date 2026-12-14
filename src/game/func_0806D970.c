typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
struct O { u8 p0[0x1c]; int x1c; };
struct S {
    u8 p0[8];
    u32 f8;
    u32 fc;
    u8 p10[0xc];
    int x1c;
    u8 p20[0x84-0x20];
    u16 x84;
    u8 p86[0xa6-0x86];
    u8 xa6;
    u8 pa7[0xb4-0xa7];
    s16 xb4;
    u8 pb6[0xd4-0xb6];
    struct O *xd4;
};
extern u32 gRng;
extern int func_08005A58(struct O *, struct S *, int, int, int, int);
extern void func_0806DAC8(struct S *);
extern void func_0806DCE8(struct S *);
extern void func_0806DD7C(struct S *);
extern void func_0806DE74(struct S *, int);
void func_0806D970(struct S *p)
{
    s8 x;
    int r7;
    int one;

    gRng = gRng * 0x196225 + 0x3C6EF35F;
    x = (gRng >> 16) & 0xf;
    one = 1;
    r7 = 1;
    if (p->xd4->x1c > p->x1c)
        p->f8 &= ~1;
    else
        p->f8 |= one;
    if ((u16)(p->x84 - 0x21) <= 0xae) {
        if ((p->x1c - p->xd4->x1c >= 0 ? p->x1c - p->xd4->x1c : p->xd4->x1c - p->x1c) <= 0x63ff || ++p->xb4 > 0x10) {
            p->fc |= 0x10000000;
            func_0806DAC8(p);
            return;
        }
    }
    if (p->xa6 != 0 || (((gRng = gRng * 0x196225 + 0x3C6EF35F) >> 16) & 1) != 0) {
        if ((func_08005A58(p->xd4, p, -8, -0x18, 0x50, 0x30) << 16) != 0) {
            r7 = 4;
            if (p->xa6 != 0)
                r7 = 6;
        }
    }
    x -= r7;
    if (x < 0) { func_0806DCE8(p); return; }
    x -= one;
    if (x < 0) { func_0806DD7C(p); return; }
    x -= 14;
    if (x < 0) func_0806DE74(p, 3);
    else func_0806DD7C(p);
}
