// SYMBOL __modsi3 0x08116C39
// SYMBOL gRng 0x03006C50
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

typedef struct A {
    u8 pad0[6];
    s16 f06;
    u8 pad1[2];
    s16 f0a;
    s8 f0c;
    u8 pad2[0x0F];
    s16 f1c;
    s16 f1e;
} A;

typedef struct B {
    u8 pad0[7];
    u8 f07;
    u8 pad1[3];
    s8 f0b;
    u8 pad2[0x1C];
    u32 flags;
} B;

extern u32 gRng;

void func_080C7D44(A *a, B *b, int unused, s16 d1, s16 d2) {
    if (b->f0b != 0) {
        if (a->f0c != 0 && b->f07 != 0)
            b->flags |= 4;
        else if (a->f0c != 0 && b->f07 == 0)
            b->flags |= 8;
        if (a->f0c == 0 && b->f07 != 0)
            b->flags |= 8;
        else if (a->f0c == 0 && b->f07 == 0)
            b->flags |= 4;
        return;
    }
    if (a->f06 > d1)
        b->flags |= 0x10;
    else if (a->f06 > (d1 >> 1))
        b->flags |= 4;

    if (a->f0a < d2) {
        b->flags |= 0x804;
        return;
    }
    if (a->f0a < (d2 >> 1)) {
        b->flags |= 0x20;
        return;
    }
    if (a->f06 < d2) {
        b->flags |= 8;
        return;
    }

    a->f1c--;
    if (a->f1c <= 0) {
        if (a->f06 < ((d1 + d2) >> 2)) {
            gRng = gRng * 0x196225 + 0x3C6EF35F;
            if (((int)gRng % 3) == 0) {
                a->f1e = 0;
                a->f1c = 10;
                b->flags |= 0x20;
                goto do_switch;
            }
        }
        gRng = gRng * 0x196225 + 0x3C6EF35F;
        a->f1e = ((int)gRng % 7);
        gRng = gRng * 0x196225 + 0x3C6EF35F;
        a->f1c = ((int)gRng % 10);
        if (a->f1c < 0)
            a->f1c *= -1;
        a->f1c += 5;
    }

do_switch:
    switch (a->f1e) {
    case 0:
    case 1:
    case 2:
    case 5:
        break;
    case 3:
    case 4:
        b->flags |= 4;
        break;
    case 6:
        b->flags |= 8;
        break;
    default:
        a->f1c = 0;
        a->f1e = 0;
        break;
    }
}
