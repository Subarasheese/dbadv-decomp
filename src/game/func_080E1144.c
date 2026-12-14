typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct Entry {
    u8 pad0[6];
    u16 threshold;
    u8 pad8[8];
};

struct Obj {
    u8 pad0[4];
    u32 *counter;
    u8 pad8[0xF];
    u8 state;
};

extern const struct Entry gUnknown_08A4A3C8[];
extern u32 func_080E0D08(struct Obj *obj);

void func_080E1144(struct Obj *obj)
{
    if (*obj->counter >= gUnknown_08A4A3C8[obj->state].threshold && obj->state == 0) {
        if (func_080E0D08(obj) == 1) {
            if (++obj->state > 1)
                obj->state = 1;
        }
    }
}
