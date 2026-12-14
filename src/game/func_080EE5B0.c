typedef unsigned char u8;
typedef unsigned int u32;

struct Obj {
    u8 pad0[4];
    u32 *p4;
    u8 pad8[0xA];
    u8 f12;
    u8 f13;
    u8 f14;
    u8 pad15[0x3B - 0x15];
    u8 f3B;
    u8 pad3C[0x64 - 0x3C];
    u8 f64[4];
};

int func_080F13DC(void *);
int func_080EE1FC(struct Obj *);
void func_080F16C0(void *);

void func_080EE5B0(struct Obj *obj)
{
    if (func_080F13DC(obj->f64) == 1 && func_080EE1FC(obj) == 1) {
        obj->f3B = 0xFF;
        obj->f13++;
        obj->f14 = 0;
        if (obj->f12 > 8)
            *obj->p4 = 5000;
    }
    func_080F16C0(obj->f64);
}
