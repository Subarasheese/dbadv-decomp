typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct Obj;
struct Other { u8 pad[0x1c]; s32 x1c; };
struct Obj {
    u8 pad0[8];
    u32 f8;
    u32 fc;
    u8 pad10[0xc];
    s32 x1c;
    u8 pad20[0x64];
    u16 x84;
    u8 pad86[0x20];
    u8 xa6;
    u8 padA7[0x2d];
    struct Other *xd4;
};

extern u32 gRng;
extern u32 func_08005A58(struct Other *, struct Obj *, int, int, int, int);
extern void func_0806AFDC(struct Obj *);
extern void func_0806B194(struct Obj *);
extern void func_0806B3D4(struct Obj *, int);
extern void func_0806B490(struct Obj *, int);
extern void func_0806B514(struct Obj *);
extern void func_0806B928(struct Obj *);

void func_0806AE64(struct Obj *p)
{
    s8 x;
    int r7;
    int d;
    int one;

    gRng = gRng * 0x196225 + 0x3C6EF35F;
    x = (gRng >> 16) & 0xf;
    r7 = 0;
    one = 1;
    if (p->xd4->x1c > p->x1c)
        p->f8 &= ~1;
    else
        p->f8 |= one;
    if ((u16)(p->x84 - 0x21) <= 0xae && (p->x1c - p->xd4->x1c >= 0 ? p->x1c - p->xd4->x1c : p->xd4->x1c - p->x1c) <= 0x47ff) {
        p->fc |= 0x10000000;
        func_0806AFDC(p);
        return;
    }
    if (p->xa6 != 0 || (((gRng = gRng * 0x196225 + 0x3C6EF35F) >> 16) & 1) != 0) {
        if ((func_08005A58(p->xd4, p, 0, -0x30, 0x38, 0x60) << 16) != 0) {
            r7 = 4;
            if (p->xa6 != 0)
                r7 = 6;
        }
    }
    x -= r7;
    if (x < 0) { func_0806B514(p); return; }
    x -= 1;
    if (x < 0) { func_0806B928(p); return; }
    x -= 1;
    if (x < 0) { func_0806B194(p); return; }
    x -= 8;
    if (x < 0) { func_0806B3D4(p, 1); return; }
    x -= 5;
    if (x < 0) { func_0806B490(p, 1); return; }
    x -= one;
    if (x < 0) func_0806B3D4(p, -1);
}
