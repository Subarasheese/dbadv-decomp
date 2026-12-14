typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Tbl { u8 pad0[6]; u16 f6; u8 pad8[8]; };
struct Obj { u8 pad0[4]; u32 *p4; u8 pad8[0x18 - 8]; u8 f18; };

extern struct Tbl gUnk_08A4E480[];
int func_080F0DE8(struct Obj *);

void func_080F130C(struct Obj *o)
{
    if (*o->p4 >= gUnk_08A4E480[o->f18].f6 && o->f18 == 0) {
        if (func_080F0DE8(o) == 1) {
            if (++o->f18 > 1)
                o->f18 = 1;
        }
    }
}
