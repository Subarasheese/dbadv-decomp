// SYMBOL gRng 0x03006C50

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;

struct Target {
    u8 pad[0x1C];
    int x1c;
};

struct Sub {
    u16 x00;
    u16 x02;
};

struct Actor {
    u8 pad0[0x1C];
    int x1c;
    u8 pad20[0xA6 - 0x20];
    u8 xa6;
    u8 padA7[0xD4 - 0xA7];
    struct Target *xd4;
    u8 padD8[0xDC - 0xD8];
    struct Sub *xdc;
};

extern u32 gRng;
extern void func_080660B8(struct Actor *);
extern void func_08065F70(struct Actor *);
extern void func_08066034(struct Actor *);
extern void func_080653D8(struct Actor *);

void func_08064B04(struct Actor *p)
{
    s8 x;
    s8 w0, w1, w2, w3;
    int dx;

    gRng = gRng * 0x196225 + 0x3C6EF35F;
    x = (gRng >> 16) & 7;
    w1 = 8;
    w3 = 8;
    if (p->xdc->x02 == 1) {
        dx = p->xd4->x1c - p->x1c;
        if (dx < 0)
            dx = p->x1c - p->xd4->x1c;
        w3 = 0;
        switch (p->xa6) {
        case 0:
            w2 = 0;
            w0 = 0;
            break;
        case 1:
        case 2:
            w1 = 4;
            w2 = 4;
            w0 = 0;
            break;
        case 4:
            w1 = 3;
            w2 = 3;
            w0 = 2;
            break;
        default:
            if (dx <= 0x4FFF) {
                w1 = 5;
                if (p->xa6 != 0) {
                    w2 = 2;
                    w0 = 1;
                } else {
                    w2 = 3;
                    w0 = 0;
                }
            } else {
                w2 = 5;
                if (p->xa6 != 0) {
                    w1 = 2;
                    w0 = 1;
                } else {
                    w1 = 3;
                    w0 = 0;
                }
            }
            break;
        }
    } else {
        w1 = 0;
        w2 = 0;
        w0 = 0;
    }

    x -= w0;
    if (x < 0) {
        func_080660B8(p);
        return;
    }
    x -= w1;
    if (x < 0) {
        func_08065F70(p);
        return;
    }
    x -= w2;
    if (x < 0) {
        func_08066034(p);
        return;
    }
    x -= w3;
    if (x < 0) {
        func_080653D8(p);
    }
}
