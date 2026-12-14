typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct Obj {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x68 - 0x24];
    s8 left;
    s8 top;
    s8 right;
    s8 bottom;
    u16 r6C[4];
};

extern u16 gUnk_02027FE0[4];

void func_08005ADC(struct Obj *);
s32 func_08005C30(s32, s32);

u8 func_08007118(struct Obj *o)
{
    func_08005ADC(o);
    gUnk_02027FE0[0] = o->r6C[0];
    gUnk_02027FE0[1] = o->r6C[1];
    gUnk_02027FE0[2] = o->r6C[2];
    gUnk_02027FE0[3] = o->r6C[3];
    if (func_08005C30((o->x >> 8) + o->left, (o->y >> 8) + o->top))
        return 1;
    if (func_08005C30((o->x >> 8) + o->left, (o->y >> 8) + o->bottom))
        return 1;
    if (func_08005C30((o->x >> 8) + o->right, (o->y >> 8) + o->top))
        return 1;
    if (func_08005C30((o->x >> 8) + o->right, (o->y >> 8) + o->bottom))
        return 1;
    return 0;
}
