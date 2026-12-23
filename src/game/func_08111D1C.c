typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

// SYMBOL gReg_03002BA0 0x03002BA0
extern u32 gReg_03002BA0;
// SYMBOL gBase_02000000 0x02000000
extern u32 gBase_02000000;
// SYMBOL gReg_04000010 0x04000010
extern u32 gReg_04000010;
// SYMBOL gDest_02000514 0x02000514
extern u32 gDest_02000514;
// SYMBOL gFlag_02000518 0x02000518
extern u32 gFlag_02000518;

extern s32 func_08116A58(s32 arg0, s32 arg1);
extern u32 func_08116BC0(u32 arg0, u32 arg1);

void func_08111D1C(u8 p0, u16 p1, u16 p2, u8 p3, u8 p4, s16 rate, u16 p6, u8 p7, u16 p8)
{
    s8 flag;
    u8 cur;

    s16 dx;
    s16 dy;

    u32 t;

    u16 *ptr;
    u16 x;
    s16 step;
    s32 ret;
    s16 adj;
    s16 v;
    s16 sb;

    /* Single-pass blocks preserve agbcc register allocation and spill order. */
    flag = 1;

    if (rate == 0 || rate == 256)
    {
        gReg_03002BA0 = gReg_03002BA0 & ~4;
        return;
    }

    do
    {
        dx = (s16)(p6 - p1);
        dy = (s16)(p2 - p6);

    } while (0);
    if (rate < 0)
    {
        flag = -1;
        rate = -rate;
        p2 = p6 + dx;
        p1 = p6 - dy;
        dx ^= dy;
        dy ^= dx;
        dx ^= dy;
    }
    if ((((s32)dx * (s32)rate) >> 8) < (s32)(s16)(p7 - p3))
    {
        s32 q;
        do
        {
            cur = p3;

            q = (s32)(((u32)rate << 8) * (s32)dx << 8) >> 24;

            p3 = (u8)(p7 - (u8)q);

            ptr = (u16 *)((u32)gBase_02000000 + ((u32)cur << 2));
            x = (p1 - cur) & 511u;

        } while (0);
        while (cur < p3)
        {
            *ptr = p8;
            ptr++;
            *ptr = x--;
            ptr++;

            cur = (u8)(cur + 1);
        }
    }

    do
    {
        if ((((s32)dy * (s32)rate) >> 8) < (s32)(s16)(p4 - p7))
        {
            u8 old = p4;

            s32 q = (s32)(((u32)rate << 8) * (s32)dy << 8) >> 24;

            p4 = (u8)(p7 + (u8)q);
            cur = p4;
            ptr = (u16 *)((u32)gBase_02000000 + ((u32)cur << 2));
            x = (p2 - cur) & 511u;
            while (cur < old)
            {
                *ptr = p8;
                ptr++;
                *ptr = x--;
                ptr++;

                cur = (u8)(cur + 1);
            }
        }
    } while (0);

    gReg_03002BA0 = gReg_03002BA0 | 4;
    gDest_02000514 = ((u32)p0 << 2) + (u32)&gReg_04000010;
    *(u8 *)&gFlag_02000518 = 4;

    ptr = (u16 *)((u32)gBase_02000000 + ((u32)p3 << 2));

    t = (u32)(p7 - p3) << 8;
    ret = func_08116A58(t << 8, rate) >> 8;
    if (((u32)flag << 24) != 0xff000000)
        x = (p6 - ret - p3) & 511;
    else
        x = (p6 + ret - p3) & 511;
    step = t - ret * (u32)rate;
    adj = (s16)step;
    if (adj != 0)
    {
        x = (u16)(x - (s8)flag);
        step = (u16)(rate - adj);
    }

    if (rate > 256)
    {

        {
            cur = p3;
            while (cur < p4)
            {
                *ptr = p8;
                ptr++;
                *ptr = x;
                ptr++;
                x--;
                step = (u16)((s16)step + 256);

                {
                    while ((s16)step > rate)
                    {
                        x = (u16)(x + (s8)flag);
                        step = step - rate;
                    }
                }
                x = x & 511u;
                cur++;
            }
        }
        return;
    }
    else
    {

        s16 inc;
        v = (u16)((func_08116BC0(0x10000, (u32)rate) >> 8) & 0xFF);
        inc = 256 - v * rate;
        sb = (u16)(v - 1);
        if (((u32)flag << 24) == 0xff000000)
        {
            sb = (u32)(-(((u32)sb << 16) + 0x20000)) >> 16;
        }

        {
            cur = p3;
            while (cur < p4)
            {
                *ptr = p8;
                ptr++;
                *ptr = x;
                ptr++;
                x = (u16)(x + (u16)sb);
                step = (u16)((s16)step + inc);

                {
                    while ((s16)step > rate)
                    {
                        x = (u16)(x + (s8)flag);
                        step = step - rate;
                    }
                }
                x = x & 511u;
                cur++;
            }
        }
        return;
    }
}
