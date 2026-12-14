typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Tbl { u8 pad0[6]; u16 f6; u8 pad8[8]; };
struct Obj { u8 pad0[4]; u32 *p4; u8 pad8[0x15 - 8]; u8 f15; };

extern struct Tbl gUnk_08A4E048[];
extern u16 gUnk_03003D10;
extern u32 gUnk_03002BA0;
int func_080EE2D4(struct Obj *);

void func_080EE5F8(struct Obj *o)
{
    if (*o->p4 >= gUnk_08A4E048[o->f15].f6 && o->f15 <= 2) {
        if (func_080EE2D4(o) == 1) {
            if (++o->f15 > 3)
                o->f15 = 3;
        }
    } else {
        gUnk_03003D10 = 0;
        gUnk_03002BA0 |= 1;
    }
}
