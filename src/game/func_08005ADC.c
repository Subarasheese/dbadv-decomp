// SYMBOL gHitList 0x02027FA0
// SYMBOL gObjList 0x02027FF0

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;

struct Obj {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x1C - 0xC];
    int x1c;
    int x20;
    int x24;
    int x28;
    u8 pad2C[0x60 - 0x2C];
    struct Obj *owner;
    u8 pad64[0x68 - 0x64];
    s8 x68;
    s8 x69;
    s8 x6a;
    s8 x6b;
};

extern struct Obj *gHitList[];
extern struct Obj *gObjList[];

void func_08005ADC(struct Obj *p)
{
    u8 i = 0;
    u8 count = 0;
    struct Obj *other;
    int x0, y0;
    u16 w0, h0;

    gHitList[0] = 0;
    if (gObjList[0] == 0)
        return;
    if (p->flags & 0x01000000)
        return;

    x0 = (p->x1c >> 8) + p->x68 - 4;
    w0 = (p->x24 >> 8) + p->x6a - x0 + 4;
    y0 = (p->x20 >> 8) + p->x69 - 4;
    h0 = (p->x28 >> 8) + p->x6b - y0 + 4;

    other = gObjList[0];
    do {
        if (other != p && other->owner != p && p->owner != other) {
            int x1 = (other->x1c >> 8) + other->x68;
            int y1 = (other->x20 >> 8) + other->x69;
            u16 w1 = other->x6a - other->x68;
            u16 h1 = other->x6b - other->x69;
            if (((x0 <= x1 && x0 + w0 >= x1) || (x0 >= x1 && x1 + w1 >= x0))
             && ((y0 <= y1 && y0 + h0 >= y1) || (y0 >= y1 && y1 + h1 >= y0))) {
                gHitList[count] = other;
                gHitList[count + 1] = 0;
                count++;
            }
        }
        i++;
        other = gObjList[i];
    } while (other != 0);
}
