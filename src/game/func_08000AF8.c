typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

extern s16 func_08000928(void *);
extern void bios_cpu_set(void *, void *, int);

struct Hd { u8 p[6]; u16 flags; u8 data[4][8]; };
struct Out { u8 b0; u8 b1; u16 h2; u8 body[8]; u16 hc; u8 be; };
struct Obj { u32 fn; u8 pad[0x16]; u8 b1a; u8 pad2; u8 b1c; };
struct Slot { u8 p[4]; u8 body[16]; };
extern struct Slot gSlots[];
extern struct Hd gHd;
extern struct Out gOut;

#define SIOB (*(volatile u8 *)0x04000128)
#define SIOW (*(volatile u32 *)0x04000128)
#define G (*(volatile u32 *)0x03002CC4)

int func_08000AF8(struct Obj *obj)
{
    struct Hd *h = &gHd;
    struct Out *o = &gOut;
    u32 g;
    u32 q;
    u8 *pa, *pb, *src;
    u16 i;
    u32 one;

    h->flags |= 8;
    o->b0 = 2;
    o->b1 = obj->b1a;
    o->h2 = 0x4921;
    o->be = 0x20;
    one = 1;
    o->hc = one;
    if ((SIOB & 0x30) != 0 || ((g = G) & 0x80) == 0
        || ((one << ((SIOW << 26) >> 30)) & g) == 0) {
        h->flags &= 0xFFFC;
        obj->fn = 0x08000A29;
        return -1;
    }
    {
        s16 r = func_08000928(obj);
        if (r != 0)
            return r;
        pa = (u8 *)h + 0x28;
        pb = (u8 *)h + 0x29;
        if (*pa == *pb && *pa > 1) {
            if (h->flags & 4) {
                i = 0;
                q = (u32)h + 8;
                for (; i <= 3; i++) {
                    if (((SIOW << 26) >> 30) == i)
                        bios_cpu_set(o->body, (u8 *)(i * 8 + q), 4);
                    else
                        { src = (u8 *)&gSlots[i]; bios_cpu_set(src + 4, (u8 *)(i * 8 + q), 4); }
                }
                obj->b1c = 0;
                obj->fn = 0x08000C01;
            }
            return 1;
        }
        return 0;
    }
}
