// SYMBOL gCountA 0x02027DF0
// SYMBOL gListB 0x02027E00
// SYMBOL gCountB 0x02027F00
// SYMBOL gListA 0x02027F10

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;

struct Hitbox {
    int unk0;
    s8 x0;
    s8 y0;
    s8 x1;
    s8 y1;
};

struct Obj {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x1C - 0xC];
    int x1c;
    int x20;
    u8 pad24[0x60 - 0x24];
    struct Obj *owner;
    u8 pad64[0x94 - 0x64];
    struct Hitbox boxes[2];
};

extern u8 gCountA;
extern struct Obj *gListB[];
extern u8 gCountB;
extern struct Obj *gListA[];

extern u16 func_08005498(struct Obj *, struct Obj *);

void func_08005184(void)
{
    u8 i, j, k;
    struct Obj *p;
    struct Obj *other;
    int x0, y0;
    u16 w0, h0;
    int x1, y1;
    u16 w1, h1;

    for (i = 0; i < gCountA; i++) {
        p = gListA[i];
        for (k = 0; k < 2; k++) {
            if (p == 0 || (p->flags & 0x200))
                continue;
            if (p->boxes[k].unk0 == -1)
                continue;
            x0 = (p->x1c >> 8) + p->boxes[k].x0 + 1;
            y0 = (p->x20 >> 8) + p->boxes[k].y0;
            w0 = p->boxes[k].x1 - p->boxes[k].x0 + 2;
            h0 = p->boxes[k].y1 - p->boxes[k].y0;

            for (j = 0; j < gCountB; j++) {
                other = gListB[j];
                if (other == 0)
                    continue;
                if ((other->flags | p->flags) & 0x200)
                    continue;
                if (other == p->owner)
                    continue;

                if (other->boxes[0].unk0 != -1) {
                    x1 = (other->x1c >> 8) + other->boxes[0].x0;
                    y1 = (other->x20 >> 8) + other->boxes[0].y0;
                    w1 = other->boxes[0].x1 - other->boxes[0].x0;
                    h1 = other->boxes[0].y1 - other->boxes[0].y0;
                    if (((x0 <= x1 && x0 + w0 >= x1) || (x0 >= x1 && x1 + w1 >= x0))
                     && ((y0 <= y1 && y0 + h0 >= y1) || (y0 >= y1 && y1 + h1 >= y0))) {
                        if (k != 0)
                            p->flags |= 0x10000000;
                        else
                            p->flags &= ~0x10000000;
                        other->flags &= ~0x10000000;
                        if (func_08005498(p, other) != 0)
                            gListA[i] = 0;
                        if (func_08005498(other, p) != 0)
                            gListB[j] = 0;
                    }
                }

                if (other == 0 || (other->flags & 0x200))
                    continue;

                if (other->boxes[1].unk0 != -1) {
                    x1 = (other->x1c >> 8) + other->boxes[1].x0;
                    y1 = (other->x20 >> 8) + other->boxes[1].y0;
                    w1 = other->boxes[1].x1 - other->boxes[1].x0;
                    h1 = other->boxes[1].y1 - other->boxes[1].y0;
                    if (((x0 <= x1 && x0 + w0 >= x1) || (x0 >= x1 && x1 + w1 >= x0))
                     && ((y0 <= y1 && y0 + h0 >= y1) || (y0 >= y1 && y1 + h1 >= y0))) {
                        if (k != 0)
                            p->flags |= 0x10000000;
                        else
                            p->flags &= ~0x10000000;
                        other->flags |= 0x10000000;
                        if (func_08005498(p, other) != 0)
                            gListA[i] = 0;
                        if (func_08005498(other, p) != 0)
                            gListB[j] = 0;
                    }
                }

                if (other->flags & 0x80000) {
                    other->flags |= 0x40000;
                    other->flags &= ~0x80000;
                }
            }
        }
        if (p->flags & 0x80000) {
            p->flags |= 0x40000;
            p->flags &= ~0x80000;
        }
    }
}
