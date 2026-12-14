typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

u32 func_080E012C(u8 *p, u32 unused, u8 *arr, u8 idx, u8 flag)
{
    u32 c = arr[idx];

    if (c == 0xFF || idx == 0xFF || idx == 0)
        return 1;
    if (p[1] == 0) {
        if (c == arr[idx - 1])
            return 1;
        if (flag == 0 || p[2] == 0)
            return 0;
        return 1;
    }
    if (p[2] != 0 && flag != 0)
        return 1;
    if (arr[idx] == arr[idx - 1])
        return 1;
    return 0;
}
