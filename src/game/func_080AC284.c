typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

extern void func_08110CA0(void *);

// SYMBOL g_02029C44 0x02029C44
extern u8 *g_02029C44;

// SYMBOL g_02029970 0x02029970
extern u8 g_02029970[];

// SYMBOL g_03002ED0 0x03002ED0
extern u16 g_03002ED0[];

// SYMBOL g_08D2C240 0x08D2C240
extern u16 g_08D2C240[];

// SYMBOL g_03002BA0 0x03002BA0
extern u32 g_03002BA0;

void func_080AC284(u8 *arg)
{
    u8 *self;
    u8 *actor;
    u8 *base;
    u8 *elem;
    u8 *sys;
    s16 raw;
    u16 raw_u;
    s16 n;
    int count;
    s16 i;

    self = arg;
    actor = g_02029C44;
    base = ({
        u8 *tmp;
        if ((*(u16 *)(actor + 0x12) & 0x10) != 0)
            tmp = (u8 *)(((u32)(*(u16 *)(actor + 6)) << 2) + 0x02000000);
        else
            tmp = (u8 *)((u32)(*(u16 *)(actor + 6)) + 0x03000000);
        tmp;
    });

    if ((*(u8 *)(base + 3) & 2) != 0)
    {
        sys = g_02029970;
        raw_u = *(u16 *)(sys + 0x16);
    }
    else
        raw_u = *(u16 *)(base + 6);
    n = (s16)raw_u >> 2;
    raw_u = n;
    if (raw_u == 0 && *(s16 *)(base + 6) > 0)
        n = 1;
    if (n < 0)
        n = 0;

    count = 0;
    while (n > 64)
    {
        n -= 64;
        count++;
    }

    do
    {
        g_03002ED0[0x9E] = g_08D2C240[count + 1];
        g_03002ED0[0x97] = g_08D2C240[count];
    } while (0);
    do
    {
        g_03002BA0 |= 2;
    } while (0);

    elem = (u8 *)*(u32 *)(base + 0x14) + 0x2D0;
    *(u32 *)(elem + 8) &= 0xFFFFFBFF;
    *(u16 *)(elem + 0x12) = (u16)(self + 12);
    *(u8 *)(elem + 0x1F) = 9;

    i = 0;
    while (1)
    {
        if (n <= 8)
        {
            elem = (u8 *)*(u32 *)(base + 0x14) + (n * 48 + 0x150);
            *(u16 *)(elem + 0x10) = (u16)(i * 8 + 0x20);
            *(u16 *)(elem + 0x12) = (u16)(self + 12);
            *(u8 *)(elem + 0x1F) = 9;
            *(u32 *)(elem + 8) &= 0xFFFFFBFF;
            func_08110CA0(elem);
            break;
        }
        *(u16 *)(elem + 0x10) = (u16)(i * 8 + 0x20);
        func_08110CA0(elem);
        n -= 8;
        i++;
        if (i > 7)
            break;
    }

    elem = (u8 *)*(u32 *)(base + 0x14) + 0x150;
    *(u32 *)(elem + 8) &= 0xFFFFFBFF;
    *(u16 *)(elem + 0x12) = (u16)(self + 12);
    *(u8 *)(elem + 0x1F) = 9;
    for (; i <= 7; i++)
    {
        *(u16 *)(elem + 0x10) = (u16)(i * 8 + 0x20);
        func_08110CA0(elem);
    }

    if ((*(u8 *)(base + 3) & 2) != 0)
    {
        sys = g_02029970;
        raw_u = *(u16 *)(sys + 0xE6);
    }
    else
        raw_u = *(u16 *)(base + 8);
    n = (s16)raw_u >> 2;
    raw_u = n;
    if (raw_u == 0 && *(s16 *)(base + 8) > 0)
        n = 1;
    if (n < 0)
        n = 0;

    count = 0;
    while (n > 64)
    {
        n -= 64;
        count++;
    }

    do
    {
        g_03002ED0[0xAE] = g_08D2C240[count + 1];
        g_03002ED0[0xA7] = g_08D2C240[count];
    } while (0);
    do
    {
        g_03002BA0 |= 2;
    } while (0);

    elem = (u8 *)*(u32 *)(base + 0x14) + 0x2D0;
    *(u32 *)(elem + 8) |= 0x400;
    *(u16 *)(elem + 0x12) = (u16)(self + 12);
    *(u8 *)(elem + 0x1F) = 10;

    i = 0;
    while (n >= 0)
    {
        if (n <= 8)
        {
            elem = (u8 *)*(u32 *)(base + 0x14) + (n * 48 + 0x150);
            *(u16 *)(elem + 0x10) = (u16)(0xD0 - i * 8);
            *(u16 *)(elem + 0x12) = (u16)(self + 12);
            *(u32 *)(elem + 8) |= 0x400;
            *(u8 *)(elem + 0x1F) = 10;
            func_08110CA0(elem);
            break;
        }
        *(u16 *)(elem + 0x10) = (u16)(0xD0 - i * 8);
        func_08110CA0(elem);
        n -= 8;
        i++;
        if (i > 7)
            break;
    }

    elem = (u8 *)*(u32 *)(base + 0x14) + 0x150;
    *(u32 *)(elem + 8) |= 0x400;
    *(u16 *)(elem + 0x12) = (u16)(self + 12);
    *(u8 *)(elem + 0x1F) = 10;
    for (; i <= 7; i++)
    {
        *(u16 *)(elem + 0x10) = (u16)(0xD0 - i * 8);
        func_08110CA0(elem);
    }

    sys = g_02029970;
    raw = *(s16 *)(sys + 0x18);
    if (raw < 0)
        n = 0;
    else
        n = (s16)(raw << 1);

    elem = (u8 *)*(u32 *)(base + 0x14) + 0x480;
    *(u32 *)(elem + 8) &= 0xFFFFFBFF;
    *(u16 *)(elem + 0x12) = (u16)(self + 20);

    i = 0;

    while (1)
    {
        if (n < 0)
            break;
        if (n > 8)
        {
            *(u16 *)(elem + 0x10) = (u16)(i * 8 + 0x20);
            func_08110CA0(elem);
        }
        else
        {
            elem = (u8 *)*(u32 *)(base + 0x14) + (n * 48 + 0x300);
            *(u16 *)(elem + 0x10) = (u16)(i * 8 + 0x20);
            *(u16 *)(elem + 0x12) = (u16)(self + 20);
            *(u32 *)(elem + 8) &= 0xFFFFFBFF;
            func_08110CA0(elem);
        }
        n -= 8;
        i++;
        if (i > 3)
            break;
    }

    elem = (u8 *)*(u32 *)(base + 0x14) + 0x300;
    *(u32 *)(elem + 8) &= 0xFFFFFBFF;
    *(u16 *)(elem + 0x12) = (u16)(self + 20);
    for (; i <= 3; i++)
    {
        *(u16 *)(elem + 0x10) = (u16)(i * 8 + 0x20);
        func_08110CA0(elem);
    }

    sys = g_02029970;
    raw = *(s16 *)(sys + 0xE8);
    if (raw < 0)
        n = 0;
    else
        n = (s16)(raw << 1);

    elem = (u8 *)*(u32 *)(base + 0x14) + 0x480;
    *(u32 *)(elem + 8) |= 0x400;
    *(u16 *)(elem + 0x12) = (u16)(self + 20);

    i = 0;

    while (1)
    {
        if (n < 0)
            break;
        if (n > 8)
        {
            *(u16 *)(elem + 0x10) = (u16)(0xD0 - i * 8);
            func_08110CA0(elem);
        }
        else
        {
            elem = (u8 *)*(u32 *)(base + 0x14) + (n * 48 + 0x300);
            *(u16 *)(elem + 0x10) = (u16)(0xD0 - i * 8);
            *(u16 *)(elem + 0x12) = (u16)(self + 20);
            *(u32 *)(elem + 8) |= 0x400;
            func_08110CA0(elem);
        }
        n -= 8;
        i++;
        if (i > 3)
            break;
    }

    elem = (u8 *)*(u32 *)(base + 0x14) + 0x300;
    *(u32 *)(elem + 8) |= 0x400;
    *(u16 *)(elem + 0x12) = (u16)(self + 20);
    for (; i <= 3; i++)
    {
        *(u16 *)(elem + 0x10) = (u16)(0xD0 - i * 8);
        func_08110CA0(elem);
    }
}
