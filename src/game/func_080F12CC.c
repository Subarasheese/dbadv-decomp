typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Tbl { u8 pad0[6]; u16 f6; u8 pad8[8]; };
struct Obj { u8 pad0[4]; u32 *p4; u8 pad8[0x17 - 8]; u8 f17; };

extern struct Tbl gUnk_08A4E4C8[];
int func_080F0ED4(struct Obj *);

void func_080F12CC(struct Obj *o)
{
    if (*o->p4 >= gUnk_08A4E4C8[o->f17].f6 && o->f17 == 0) {
        if (func_080F0ED4(o) == 1) {
            if (++o->f17 > 1)
                o->f17 = 1;
        }
    }
}
