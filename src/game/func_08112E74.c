typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

extern void func_081184A8(void *, const void *, u32);
extern void func_08118508(void *, u32, u32);

// SYMBOL gRam02000000 0x02000000
extern u32 gRam02000000;
// SYMBOL gReg02000514 0x02000514
extern u32 gReg02000514;
// SYMBOL gStride02000518 0x02000518
extern u8 gStride02000518;
// SYMBOL gFlags03002BA0 0x03002BA0
extern u32 gFlags03002BA0;

void func_08112E74(u32 arg0, u8 *p, int unused, int c)
{
    s16 d1[2];
    s16 d2[2];
    s16 neg[2];
    s16 a1[2];
    s16 a2[2];
    u8 start[2];
    u8 limit;
    u8 *ptr;
    u8 x;
    u8 cur;

    x = (u8)arg0;

    func_081184A8((void *)d2, (const void *)0x08D271A0, 4);
    func_08118508(a1, 0, 4);
    func_08118508(a2, 0, 4);

    gFlags03002BA0 = gFlags03002BA0 | 4;

    if (x > 1)
    {
        gStride02000518 = 4;
        if (x & 1)
            ptr = (u8 *)gRam02000000 + 2;
        else
            ptr = (u8 *)gRam02000000;
        gReg02000514 = 0x04000040;
    }
    else
    {
        gStride02000518 = 2;
        ptr = (u8 *)gRam02000000;
        if (x & 1)
            gReg02000514 = 0x04000042;
        else
            gReg02000514 = 0x04000040;
    }

    cur = p[5] > p[1] ? p[1] : p[5];
    limit = p[5] < p[1] ? p[1] : p[5];

    ptr = ptr + (u32)(cur * gStride02000518);

    d1[0] = (s16)((s16)p[2] - (s16)p[0]);
    d2[0] = (s16)((s16)p[3] - (s16)p[1]);
    a1[0] = (s16)(__builtin_abs(d1[0]) * 2);
    a2[0] = (s16)(__builtin_abs(d2[0]) * 2);
    d1[1] = (s16)((s16)p[6] - (s16)p[4]);
    d2[1] = (s16)((s16)p[7] - (s16)p[5]);

    a1[1] = (s16)(__builtin_abs(d1[1]) * 2);
    a2[1] = (s16)(__builtin_abs(d2[1]) * 2);

    start[0] = p[0];
    start[1] = p[4];
    neg[0] = (s16)-d2[0];
    neg[1] = (s16)-d2[1];

    if (cur != (u8)limit)
    {
        if (p[1] < p[5])
        {
            while (cur < (u8)limit)
            {
                ptr[0] = c;
                ptr[1] = start[0];
                neg[0] = (s16)(neg[0] + a1[0]);
                while (neg[0] >= 0)
                {
                    if (d1[0] > 0)
                    {
                        if (c > start[0])
                            start[0]++;
                        neg[0] = (s16)(neg[0] - a2[0]);
                    }
                    else
                    {
                        if (start[0])
                            start[0]--;
                        neg[0] = (s16)(neg[0] - a2[0]);
                        if (neg[0] >= 0)
                            ptr[1] = start[0];
                    }
                }
                ptr = ptr + gStride02000518;
                cur++;
            }
        }
        else
        {
            while (cur < (u8)limit)
            {
                ptr[0] = start[1];
                ptr[1] = 0;
                neg[1] = (s16)(neg[1] + a1[1]);
                while (neg[1] >= 0)
                {
                    if (d1[1] > 0)
                    {
                        if (c > start[1])
                            start[1]++;
                        neg[1] = (s16)(neg[1] - a2[1]);
                        if (neg[1] >= 0)
                            ptr[0] = (u8)(start[1] + 1);
                    }
                    else
                    {
                        if (start[1])
                            start[1]--;
                        neg[1] = (s16)(neg[1] - a2[1]);
                    }
                }
                ptr = ptr + gStride02000518;
                cur++;
            }
        }
    }

    limit = p[7] > p[3] ? p[3] : p[7];
    while (cur < (u8)limit)
    {
        ptr[0] = start[1];
        ptr[1] = start[0];
        neg[0] = (s16)(neg[0] + a1[0]);
        neg[1] = (s16)(neg[1] + a1[1]);
        while (neg[0] >= 0)
        {
            if (d1[0] > 0)
            {
                if (c > start[0])
                    start[0]++;
                neg[0] = (s16)(neg[0] - a2[0]);
            }
            else
            {
                if (start[0])
                    start[0]--;
                neg[0] = (s16)(neg[0] - a2[0]);
                if (neg[0] >= 0)
                    ptr[1] = start[0];
            }
        }
        while (neg[1] >= 0)
        {
            if (d1[1] > 0)
            {
                if (c > start[1])
                    start[1]++;
                neg[1] = (s16)(neg[1] - a2[1]);
                if (neg[1] >= 0)
                    ptr[0] = (u8)(start[1] + 1);
            }
            else
            {
                if (start[1])
                    start[1]--;
                neg[1] = (s16)(neg[1] - a2[1]);
            }
        }
        ptr = ptr + gStride02000518;
        cur++;
    }
    limit = p[7] < p[3] ? p[3] : p[7];
    if (p[3] <= p[7])
    {
        while (cur < (u8)limit)
        {
            ptr[0] = start[1];
            ptr[1] = 0;
            neg[1] = (s16)(neg[1] + a1[1]);
            while (neg[1] >= 0)
            {
                if (d1[1] > 0)
                {
                    if (c > start[1])
                        start[1]++;
                    neg[1] = (s16)(neg[1] - a2[1]);
                    if (neg[1] >= 0)
                        ptr[0] = (u8)(start[1] + 1);
                }
                else
                {
                    if (start[1])
                        start[1]--;
                    neg[1] = (s16)(neg[1] - a2[1]);
                }
            }
            ptr = ptr + gStride02000518;
            cur++;
        }
    }
    else
    {
        while (cur < (u8)limit)
        {
            ptr[0] = c;
            ptr[1] = start[0];
            neg[0] = (s16)(neg[0] + a1[0]);
            while (neg[0] >= 0)
            {
                if (d1[0] > 0)
                {
                    if (c > start[0])
                        start[0]++;
                    neg[0] = (s16)(neg[0] - a2[0]);
                }
                else
                {
                    if (start[0])
                        start[0]--;
                    neg[0] = (s16)(neg[0] - a2[0]);
                    if (neg[0] >= 0)
                        ptr[1] = start[0];
                }
            }
            ptr = ptr + gStride02000518;
            cur++;
        }
    }
}
