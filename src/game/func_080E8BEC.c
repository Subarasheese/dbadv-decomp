typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

// SYMBOL g_03003B40 0x03003B40
extern u32 g_03003B40;
// SYMBOL g_03003F6C 0x03003F6C
extern u16 g_03003F6C;
// SYMBOL g_03003D10 0x03003D10
extern u16 g_03003D10;
// SYMBOL g_03002BA0 0x03002BA0
extern u32 g_03002BA0;
// SYMBOL g_02028110 0x02028110
extern u8 g_02028110[];
// SYMBOL g_08A4D8A0 0x08A4D8A0
extern u32 g_08A4D8A0[];
// SYMBOL g_08A4D8B8 0x08A4D8B8
extern u32 g_08A4D8B8[];
// SYMBOL g_08A4D7AC 0x08A4D7AC
extern u8 g_08A4D7AC[][3];
// SYMBOL g_08A4D7C0 0x08A4D7C0
extern u32 g_08A4D7C0[];
// SYMBOL g_08A4D7F0 0x08A4D7F0
extern u32 g_08A4D7F0[];
// SYMBOL g_08A4D856 0x08A4D856
extern u8 g_08A4D856[];
// SYMBOL g_08A4D850 0x08A4D850
extern u8 g_08A4D850[];
// SYMBOL g_08D4CB78 0x08D4CB78
extern u32 g_08D4CB78[];

extern void func_080EA0BC(void *);
extern u32 func_08116A20(void *, u32);
extern u32 func_080E9228(void *);
extern void func_0810ADB8(u32);
extern u32 func_080F13DC(void *);
extern u32 func_080E012C(void *, void *, u32, u32, u32);
extern void func_080F16C0(void *);
extern u32 func_080EA144(void *);
extern u32 func_080EA2E4(void *);

struct Byte
{
    u8 v : 8;
};
#define B(p, o) ((u8 *)(p))[o]
#define F(p, o) (((struct Byte *)((u8 *)(p) + (o)))->v)
#define H(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(u32 *)((u8 *)(p) + (o)))

void func_080E8BEC(void)
{
    u8 *p;
    u8 saved;
    u32 ret;
    u16 h1a;

    p = ({
        u8 *ptr =
            (u8 *)((H((u8 *)g_03003B40, 0x12) & 0x10) ? 0x02000000 + 4 * H((u8 *)g_03003B40, 6)
                                                      : 0x03000000 + H((u8 *)g_03003B40, 6));
        ptr;
    });

    saved = B(p, 0x13);

    if (*(u32 *)W(p, 4) > 9999)
    {
        F(p, 0x10) = 1;
    }
    // The repeated check preserves the timer reload after setting the flag.
    if (*(u32 *)W(p, 4) > 9999)
        F(p, 0x10) = 1;
    if (B(p, 0x12) == 5 && B(p, 0x15) > 0x3F && H(p, 0x1E) != 0)
    {
        H(p, 0x1E) = H(p, 0x1E) - 1;
    }

    if (F(p, 0x16) == 0)
    {
        func_080EA0BC(p);
    }

    if (B(p, 0x12) == 4 && (h1a = H(p, 0x1A)) == 0 && (W(p, 0x14) & 0xFF0000FF) == 0x04000004)
    {
        func_08116A20(p, g_08A4D8A0[B(p, 0x12)]);
        F(p, 0x74) = h1a;
        ((u32 *)g_03003B40)[2] = 0x080E9459;
        goto done;
    }

    if (*(u32 *)W(p, 4) <= 0x270F)
    {
        func_08116A20(p, g_08A4D8B8[B(p, 0x12)]);
    }
    {
        if (func_080E9228(p) != 1)
        {
            goto tail46;
        }
    }

    if (B(p, 0x12) == 5)
    {
        if (B(p, 0x15) == 0x3F && B(p, 0x72) == 8)
        {
            func_0810ADB8(0xE4 << 2);
            H(p, 0x1E) = 0x50;
        }
    }

    if (B(p, 0x12) == 5)
    {
        if (B(p, 0x15) == 0x40 && B(p, 0x72) == 0)
        {
            func_0810ADB8(0xDA);
        }
    }

    if (B(p, 0x12) == 3)
    {
        if (B(p, 0x14) == 0x0A)
        {
            if (B(p, 0x1A) != 0 && B(p, 0x1B) != 0)
            {
                F(p, 0x74) = 0;
                g_03003F6C = 0;
            }
        }
        else if ((u8)(B(p, 0x14) - 2) <= 7 && H(p, 0x1A) != 0x202)
        {
            F(p, 0x74) = 0;
            g_03003F6C = 0;
        }
    }

    if (B(p, 0x12) == 1 && (B(p, 0x14) == 5 || B(p, 0x14) == 0x0F))
    {
        if (B(p, 0x19) != 2)
        {
            F(p, 0x74) = 0;
        }
    }

    if (B(p, 0x12) == 3 && F(p, 0x74) != 0 && B(p, 0x14) == 9)
    {
        func_08116A20(p, g_08A4D8A0[B(p, 0x12)]);
    }

    if (B(p, 0x12) == 5 && F(p, 0x74) != 0 && B(p, 0x14) == 8)
    {
        func_08116A20(p, g_08A4D8A0[B(p, 0x12)]);
    }

    if (B(p, 0x12) == 4 && B(p, 0x14) == 4 && H(p, 0x1A) != 0)
    {
        F(p, 0x74) = 0;
        g_03003F6C = 0;
    }

    if (B(p, 0x12) == 1 && B(p, 0x15) == 0x13 && H(p, 0x18) != 0x203)
    {
        F(p, 0x74) = 0;
        g_03003F6C = 0;
    }

    ret = func_080F13DC(p + 0x70);
    if (ret == 1)
    {
        if (func_08116A20(p, g_08A4D8A0[B(p, 0x12)]) != 1)
        {
            goto tail1c;
        }

        B(p, 0x47) = 0xFF;
        F(p, 0x15)++;
        F(p, 0x16) = 0;

        if (B(p, 0x14) > g_08A4D7AC[B(p, 0x12)][2])
        {
            if (g_02028110[0x16] == 0)
            {
                *(u32 *)W(p, 4) = 0x1388;
            }
            B(p, 0x13) = (u8)(~g_08A4D7AC[B(p, 0x12)][1] + B(p, 0x15));
        }

        else
        {
            B(p, 0x13) = (u8)(B(p, 0x15) - g_08A4D7AC[B(p, 0x12)][1]);
        }
        if ((B(p, 0x12) == 1 && B(p, 0x14) == 3) || (B(p, 0x12) == 0 && B(p, 0x14) == 4))
        {
            ((u32 *)g_03003B40)[2] = 0x080E93A1;
            goto done;
        }
        goto tail1c;
    }
    else
    {
        ret = func_080E012C(p + 0x70, p + 0xE4, g_08D4CB78[B(p, 0x12)], B(p, 0x13), F(p, 0x16));
        if (ret == 0)
        {
            goto tail1c;
        }

        if (B(p, 0x12) == 1 && B(p, 0x14) == 0x0E && F(p, 0x74) != 0 && B(p, 0x17) > 4)
        {
            func_08116A20(p, g_08A4D8A0[B(p, 0x12)]);
            F(p, 0x74) = 0;
        }

        if (B(p, 0x12) == 1 && B(p, 0x14) == 0x0F && H(p, 0x18) != 0x203)
        {
            F(p, 0x74) = 0;
        }

        func_080F16C0(p + 0x70);
    }

tail1c:
    if (B(p, 0x12) == 1 && B(p, 0x14) == 4 && F(p, 0x74) != 0)
    {
        F(p, 0x74) = 0;
        func_08116A20(p, g_08A4D8A0[B(p, 0x12)]);
    }

tail46:
    if (*(u32 *)W(p, 4) > 0x1387 || F(p, 0x10) == 1)
    {
        B(p, 0x13) = saved;
        ((u32 *)g_03003B40)[2] = 0x080E9059;
        goto done;
    }

    if (*(u32 *)W(p, 4) >= H((u8 *)g_08A4D7C0[B(p, 0x12)] + B(p, 0x18) * 16, 6) &&
        B(p, 0x18) < g_08A4D856[B(p, 0x12)])
    {
        if (func_080EA144(p) != 1)
        {
            goto done;
        }
        B(p, 0x18) = B(p, 0x18) + 1;
        if ((u8)(B(p, 0x18)) > g_08A4D856[B(p, 0x12)])
        {
            B(p, 0x18) = g_08A4D856[B(p, 0x12)];
        }
    }
    else if (B(p, 0x18) == g_08A4D856[B(p, 0x12)])
    {
        g_03003D10 = 0;
        g_03002BA0 |= 1;
    }

    if (*(u32 *)W(p, 4) >= H((u8 *)g_08A4D7F0[B(p, 0x12)] + B(p, 0x17) * 16, 6) &&
        B(p, 0x17) < g_08A4D850[B(p, 0x12)])
    {
        if (func_080EA2E4(p) == 1)
        {
            F(p, 0x17)++;
            F(p, 0x16) = 0;
            if ((u8)(B(p, 0x17)) > g_08A4D850[B(p, 0x12)])
            {
                B(p, 0x17) = g_08A4D850[B(p, 0x12)];
            }
        }
        else if (F(p, 0x16) == 0)
        {
            F(p, 0x16) = 1;
            B(p, 0x72) = 0;
        }
    }

done:
    return;
}
