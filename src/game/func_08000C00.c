// SYMBOL gHd 0x02028C80
// SYMBOL gOut 0x03003C20
// SYMBOL gSlots 0x03002C00
// SYMBOL gStatus 0x03002CC4

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

struct Hd {
    u8 p[6];
    u16 flags;
    u8 data[4][8];
    u8 count;
};

struct Out {
    u8 b0;
    u8 b1;
    u16 h2;
    u8 body[8];
    u16 hc;
    u8 be;
};

struct Obj {
    void (*fn)(struct Obj *);
    u8 pad[0x16];
    u8 b1a;
    u8 pad2;
    u8 b1c;
};

struct Slot {
    u8 b0;
    u8 b1;
    u16 h2;
    u8 body[10];
    u8 be;
    u8 pad[5];
};

extern struct Slot gSlots[];
extern struct Hd gHd;
extern struct Out gOut;
extern volatile u32 gStatus;

extern void func_08000A28(struct Obj *);
extern void func_08000AF8(struct Obj *);
extern void func_08001100(struct Obj *);

#define SIOB (*(volatile u8 *)0x04000128)
#define SIOW (*(volatile u32 *)0x04000128)
#define G gStatus

int func_08000C00(struct Obj *obj)
{
    struct Hd *h = &gHd;
    struct Out *o = &gOut;
    u32 g;
    s16 ret;
    u16 i;

    h->flags &= ~8;
    o->b0 = 2;
    o->b1 = obj->b1a;
    o->h2 = 0x4921;
    o->be = 0x22;
    o->hc |= 1;

    if ((SIOB & 0x30) != 0 || ((g = G) & 0x80) == 0
        || ((1 << ((SIOW << 26) >> 30)) & g) == 0) {
        h->flags &= 0xFFFC;
        obj->fn = func_08000A28;
        return -1;
    }

    if (obj->b1c++ > 10) {
        h->flags &= ~4;
        obj->fn = func_08000AF8;
        obj->fn(obj);
        return 0;
    }

    ret = 0;
    for (i = 0; i < h->count; i++) {
        if (((SIOW << 26) >> 30) == i) {
            o->hc |= 1 << i;
            o->hc |= 0x10 << i;
        } else if ((0x100 << i) & G) {
            struct Slot *s = &gSlots[i];
            if (s->b0 == 2) {
                if (obj->b1a != s->b1) {
                    ret = -5;
                } else if (s->h2 != 0x4921) {
                    ret = -6;
                } else {
                    switch (s->be) {
                    case 0x40:
                    case 0x41:
                        o->hc |= 1 << i;
                        break;
                    case 0x42:
                        o->hc |= 1 << i;
                        o->hc |= 0x10 << i;
                        break;
                    }
                }
            }
        }
    }

    if (ret != 0)
        return ret;

    for (i = 0; i < h->count; i++) {
        if (!(o->hc & (0x10 << i)))
            break;
    }

    if (i != h->count)
        return 1;

    obj->fn = func_08001100;
    return 2;
}
