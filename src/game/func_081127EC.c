typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;

extern u32 gUnknown_03002BA0;
extern u8 gUnknown_02000518;
extern u32 gUnknown_02000514;
extern u32 gUnknown_02000000;
// SYMBOL gUnknown_03002BA0 0x03002BA0
// SYMBOL gUnknown_02000518 0x02000518
// SYMBOL gUnknown_02000514 0x02000514
// SYMBOL gUnknown_02000000 0x02000000

#define ABS2(x) (__builtin_abs(x) * 2)
void func_081127EC(u32 mode, u8 *p)
{

    u8 *dest;
    s16 dx[2];
    s16 dy[2];
    s16 delta[2];
    s16 stepA[2];
    s16 stepB[2];
    u8 cur[2];
    u8 idx;
    u8 limit;
    u32 i;

    i = (u32)((u8)mode);

    gUnknown_03002BA0 |= 4;
    if (i > 1)
    {
        gUnknown_02000518 = 4;
        if (i & 1)
            dest = (u8 *)gUnknown_02000000 + 2;
        else
            dest = (u8 *)gUnknown_02000000;
        gUnknown_02000514 = 0x04000040;
    }
    else
    {
        gUnknown_02000518 = 2;
        dest = (u8 *)gUnknown_02000000;
        if (i & 1)
            gUnknown_02000514 = 0x04000042;
        else
            gUnknown_02000514 = 0x04000040;
    }

    dx[0] = (s16)(p[2] - p[0]);
    dy[0] = (s16)(p[3] - p[1]);
    stepA[0] = (s16)ABS2((s16)dx[0]);
    stepB[0] = (s16)ABS2((s16)dy[0]);
    dx[1] = (s16)(p[4] - p[0]);
    dy[1] = (s16)(p[5] - p[1]);
    stepA[1] = (s16)ABS2((s16)dx[1]);
    stepB[1] = (s16)ABS2((s16)dy[1]);
    cur[0] = cur[1] = p[0];
    dest += gUnknown_02000518 * p[1];
    delta[0] = -dy[0];
    delta[1] = -dy[1];
    limit = (p[5] <= p[3]) ? p[5] : p[3];
    idx = p[1];
    while (idx < (u8)limit)
    {
        dest[0] = cur[1];
        dest[1] = cur[0];
        delta[0] = (s16)(delta[0] + stepA[0]);
        delta[1] = (s16)(delta[1] + stepA[1]);
        while (delta[0] >= 0)
        {
            if (dx[0] > 0)
            {
                cur[0]++;
                delta[0] = (s16)(delta[0] - stepB[0]);
            }
            else
            {
                if (cur[0])
                    cur[0]--;
                delta[0] = (s16)(delta[0] - stepB[0]);
                if (delta[0] >= 0)
                    dest[1] = cur[0];
            }
        }
        while (delta[1] >= 0)
        {
            if (dx[1] > 0)
            {
                cur[1]++;
                delta[1] = (s16)(delta[1] - stepB[1]);
                if (delta[1] >= 0)
                    dest[0] = (u8)(cur[1] + 1);
            }
            else
            {
                if (cur[1])
                    cur[1]--;
                delta[1] = (s16)(delta[1] - stepB[1]);
            }
        }
        dest = dest + gUnknown_02000518;
        idx++;
    }

    if (p[3] != p[5])
    {
        if (limit == p[3])
        {
            dx[0] = (s16)(p[6] - p[2]);
            dy[0] = (s16)(p[7] - p[3]);
            stepA[0] = (s16)ABS2((s16)dx[0]);
            stepB[0] = (s16)ABS2((s16)dy[0]);
            delta[0] = (s16)-dy[0];
            cur[0] = p[2];
            limit = p[5];
            while (idx < (u8)limit)
            {
                dest[0] = cur[1];
                dest[1] = cur[0];
                delta[0] = (s16)(delta[0] + stepA[0]);
                delta[1] = (s16)(delta[1] + stepA[1]);
                while (delta[0] >= 0)
                {
                    if (dx[0] > 0)
                    {
                        cur[0]++;
                        delta[0] = (s16)(delta[0] - stepB[0]);
                    }
                    else
                    {
                        if (cur[0])
                            cur[0]--;
                        delta[0] = (s16)(delta[0] - stepB[0]);
                        if (delta[0] >= 0)
                            dest[1] = cur[0];
                    }
                }
                while (delta[1] >= 0)
                {
                    if (dx[1] > 0)
                    {
                        cur[1]++;
                        delta[1] = (s16)(delta[1] - stepB[1]);
                        if (delta[1] >= 0)
                            dest[0] = (u8)(cur[1] + 1);
                    }
                    else
                    {
                        if (cur[1])
                            cur[1]--;
                        delta[1] = (s16)(delta[1] - stepB[1]);
                    }
                }
                dest = dest + gUnknown_02000518;
                idx++;
            }

            dx[1] = (s16)(p[6] - p[4]);
            dy[1] = (s16)(p[7] - p[5]);
            stepA[1] = (s16)ABS2((s16)dx[1]);
            stepB[1] = (s16)ABS2((s16)dy[1]);
            delta[1] = (s16)-dy[1];
            cur[1] = p[4];
        }
        else
        {
            dx[1] = (s16)(p[6] - p[4]);
            dy[1] = (s16)(p[7] - p[5]);
            stepA[1] = (s16)ABS2((s16)dx[1]);
            stepB[1] = (s16)ABS2((s16)dy[1]);
            delta[1] = (s16)-dy[1];
            cur[1] = p[4];
            limit = p[3];
            while (idx < (u8)limit)
            {
                dest[0] = cur[1];
                dest[1] = cur[0];
                delta[0] = (s16)(delta[0] + stepA[0]);
                delta[1] = (s16)(delta[1] + stepA[1]);
                while (delta[0] >= 0)
                {
                    if (dx[0] > 0)
                    {
                        cur[0]++;
                        delta[0] = (s16)(delta[0] - stepB[0]);
                    }
                    else
                    {
                        if (cur[0])
                            cur[0]--;
                        delta[0] = (s16)(delta[0] - stepB[0]);
                        if (delta[0] >= 0)
                            dest[1] = cur[0];
                    }
                }
                while (delta[1] >= 0)
                {
                    if (dx[1] > 0)
                    {
                        cur[1]++;
                        delta[1] = (s16)(delta[1] - stepB[1]);
                        if (delta[1] >= 0)
                            dest[0] = (u8)(cur[1] + 1);
                    }
                    else
                    {
                        if (cur[1])
                            cur[1]--;
                        delta[1] = (s16)(delta[1] - stepB[1]);
                    }
                }
                dest = dest + gUnknown_02000518;
                idx++;
            }

            dx[0] = (s16)(p[6] - p[2]);
            dy[0] = (s16)(p[7] - p[3]);
            stepA[0] = (s16)ABS2((s16)dx[0]);
            stepB[0] = (s16)ABS2((s16)dy[0]);
            delta[0] = (s16)-dy[0];
            cur[0] = p[2];
        }
    }
    else
    {
        dx[0] = (s16)(p[6] - p[2]);
        dy[0] = (s16)(p[7] - p[3]);
        stepA[0] = (s16)ABS2((s16)dx[0]);
        stepB[0] = (s16)ABS2((s16)dy[0]);
        delta[0] = (s16)-dy[0];
        cur[0] = p[2];
        dx[1] = (s16)(p[6] - p[4]);
        dy[1] = (s16)(p[7] - p[5]);
        stepA[1] = (s16)ABS2((s16)dx[1]);
        stepB[1] = (s16)ABS2((s16)dy[1]);
        delta[1] = (s16)-dy[1];
        cur[1] = p[4];
    }
    limit = p[7];
    while (idx < (u8)limit)
    {
        dest[0] = cur[1];
        dest[1] = cur[0];
        delta[0] = (s16)(delta[0] + stepA[0]);
        delta[1] = (s16)(delta[1] + stepA[1]);
        while (delta[0] >= 0)
        {
            if (dx[0] > 0)
            {
                cur[0]++;
                delta[0] = (s16)(delta[0] - stepB[0]);
            }
            else
            {
                if (cur[0])
                    cur[0]--;
                delta[0] = (s16)(delta[0] - stepB[0]);
                if (delta[0] >= 0)
                    dest[1] = cur[0];
            }
        }
        while (delta[1] >= 0)
        {
            if (dx[1] > 0)
            {
                cur[1]++;
                delta[1] = (s16)(delta[1] - stepB[1]);
                if (delta[1] >= 0)
                    dest[0] = (u8)(cur[1] + 1);
            }
            else
            {
                if (cur[1])
                    cur[1]--;
                delta[1] = (s16)(delta[1] - stepB[1]);
            }
        }
        dest = dest + gUnknown_02000518;
        idx++;
    }
}
