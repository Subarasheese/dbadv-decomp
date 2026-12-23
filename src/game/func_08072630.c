// SYMBOL gRng 0x03006C50
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

typedef struct S {
    u8 type;
    u8 pad1[3];
    u16 f4;
    u8 pad2[2];
    u32 flags;
    u32 f0c;
    u8 pad3[0x0C];
    int x;
    int y;
    u8 pad4[8];
    s16 vx;
    s16 vy;
    u8 pad5[0x38];
    s8 f68;
    s8 f69;
    s8 f6a;
    u8 pad6;
    s16 f6c;
    s16 f6e;
    s16 f70;
    u8 pad7[0x34];
    u8 a6;
    u8 pad8[0x15];
    u8 bc;
    u8 pad9[0x17];
    struct S *d4;
} S;

extern u32 gRng;
extern void func_08003CB4(S *s);

void func_08072630(S *s) {
    int v;
    s->vx = 0;
    s->vy = -0x80;
    s->flags &= ~0x400;
    s->flags &= ~0x200;
    s->flags |= 0x40;
    s->f0c |= 8;
    if (s->flags & 1) {
        gRng = gRng * 0x196225 + 0x3C6EF35F;
        s->x = s->d4->x + 0x4000 + ((gRng >> 16) & 0xF00);
        if (s->f70 <= (s->x >> 8) + s->f6a) {
            s->x = s->d4->x - 0x4000;
            if (s->d4->x > s->x)
                s->flags &= ~1;
            else
                s->flags |= 1;
        }
    } else {
        gRng = gRng * 0x196225 + 0x3C6EF35F;
        s->x = s->d4->x - 0x4000 - ((gRng >> 16) & 0xF00);
        if (s->f6c >= (s->x >> 8) + s->f68) {
            s->x = s->d4->x + 0x4000;
            if (s->d4->x > s->x)
                s->flags &= ~1;
            else
                s->flags |= 1;
        }
    }
    s->y = s->d4->y - 0x4000;
    if (s->f6e >= (s->y >> 8) + s->f69) {
        s->y = (s->f6e - s->f69) >> 8;
    }
    func_08003CB4(s);
    if (s->type != 1) {
    l12:
        v = 12;
    } else {
        switch (s->a6) {
        case 0:
            goto l12;
        case 1:
            v = 8;
            break;
        case 2:
            v = 4;
            break;
        default:
            v = 2;
            break;
        }
    }
    s->f4 = v;
    gRng = gRng * 0x196225 + 0x3C6EF35F;
    s->bc = (gRng >> 16) & 1;
}
