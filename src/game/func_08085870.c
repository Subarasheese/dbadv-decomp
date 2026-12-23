typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

extern u8 gTable_08A46150[][12];
// SYMBOL gTable_08A46150 0x08A46150
extern u32 *gPtrArray_08D2BAE4[];
// SYMBOL gPtrArray_08D2BAE4 0x08D2BAE4
extern u16 gWord_08A69068[];
// SYMBOL gWord_08A69068 0x08A69068
extern u32 gWord_02028110[];
// SYMBOL gWord_02028110 0x02028110
extern u32 gRngState_03006C50;
// SYMBOL gRngState_03006C50 0x03006C50

extern void func_0810ADB8(int arg0);
extern void func_08087080(void *arg0, int arg1, int arg2, int arg3, int arg4);

void func_08085870(void *arg0, int arg1)
{
    u8 *actor;
    u8 *enemy;
    struct Work
    {
        u8 pad[0x1a0];
        struct
        {
            u8 p[14];
            u8 state;
            u8 rest[33];
        } states[2];
        u8 extra[0x224 - 0x1a0 - 96];
        u32 flags[3];
        u16 timers[3];
        s16 next[3];
        u8 delay[3], delay2[3];
        u8 pad2[6];
        s16 distance;
    } *work;
    int idx;
    int state;
    u16 *p16;
    u8 *p8;
    int v;
    u8 delayValue;
    u16 entryIndex;
    u8 *ptr, *base;
    s32 diff;
    s32 a;
    s32 b;
    int distance;
    u32 value;
    int adjusted;
    u16 verticalOffset;

    /* Single-pass blocks preserve agbcc register allocation, including the shared base pointer. */
    actor = (u8 *)arg0;
    do
    {
        idx = (u8)arg1;
    } while (0);
    do
    {
        work = (struct Work *)actor;
    } while (0);

    enemy = *(u8 **)(actor + 0x60);

    if (idx != 0)
    {
        goto check_one;
    }
    if ((*(u32 *)(actor + 0xc) & 0x10000000) != 0)
    {
        goto check_one;
    }
    goto init;

check_one:
    if (idx == 1)
    {
        if ((*(u32 *)(actor + 0xc) & 0x20000000) != 0)
        {
            goto dispatch;
        }
    }
    else
    {
        goto dispatch;
    }

init:
    do
    {
        work->timers[idx] = 0;
    } while (0);
    p16 = ({
        u16 *q = (u16 *)work->next;
        q + idx;
    });
    if (enemy[0] != 1)
    {
    defaultCount:
        *p16 = 0x20;
    }
    else
        switch (enemy[0xa6])
        {
        case 0:
            goto defaultCount;
        case 1:
            *p16 = 0xc;
            break;
        case 2:
            *p16 = 0xc;
            break;
        default:
            *p16 = 0xc;
            break;
        }
    p8 = ({
        u8 *q = work->delay2;
        q + idx;
    });
    if (enemy[0] != 1)
    {
    defaultDelay:
        delayValue = 0x12;
    }
    else
        switch (enemy[0xa6])
        {
        case 0:
            goto defaultDelay;
        case 1:
            delayValue = 0xa;
            break;
        case 2:
            delayValue = 0xa;
            break;
        default:
            delayValue = 0xa;
            break;
        }
    v = 0;
    *p8 = delayValue;
    work->delay[idx] = v;
    if (idx == 0)
    {
        *(u32 *)(actor + 0xc) |= 0x10000000;
    }
    if (idx == 1)
    {
        *(u32 *)(actor + 0xc) |= 0x20000000;
    }

    work->states[idx].state = gTable_08A46150[idx][0];

    {
        u32 **table = gPtrArray_08D2BAE4;
        base = (u8 *)gWord_08A69068;
        do
        {
            do
            {
                do
                {
                    ptr = (u8 *)table[*(u16 *)(base + 0xce4)];
                    entryIndex = *(u16 *)(base + 0xce4);
                } while (0);
            } while (0);
        } while (0);
        do
        {
            do
            {
                if (*(s32 *)(ptr + 4) < 0 || ptr[9] <= (*(u8 **)(base + 0xce0))[2])
                    if (!entryIndex || !(gWord_02028110[1] & 0x400))
                        func_0810ADB8(0x19c);
            } while (0);
        } while (0);
    }
dispatch:
    state = work->states[idx].state;
    switch (state)
    {
    case 0:
    case 14:
        if (((work->flags[idx]) & 2) == 0)
        {
            return;
        }
        work->states[idx].state = gTable_08A46150[idx][1];
        return;
    case 1:
    case 15:
        if (((work->flags[idx]) & 2) == 0)
        {
            return;
        }
        if (work->delay[idx] != 0)
        {
            work->delay[idx] = (u8)(work->delay[idx] - 1);
            if (work->delay[idx] != 0)
            {
                return;
            }
            work->states[idx].state = gTable_08A46150[idx][11];
            return;
        }
        if (--work->next[idx] < 0)
        {
            work->states[idx].state = gTable_08A46150[idx][2];
        }
        return;
    case 3:
    case 17:
        if (((work->flags[idx]) & 2) == 0)
        {
            return;
        }
        work->states[idx].state = gTable_08A46150[idx][3];
        return;
    case 4:
    case 18:
        if (((work->flags[idx]) & 2) == 0)
        {
            return;
        }

        if (--work->delay2[idx])
        {
            return;
        }
        work->states[idx].state = gTable_08A46150[idx][6];
        if (idx == 1)
        {
            s32 ax, bx;
            u8 *other = *(u8 **)(enemy + 0xd4);
            ax = *(s32 *)(enemy + 0x1c);
            bx = *(s32 *)(other + 0x1c);
            diff = ax - bx;
            if (diff < 0)
            {
                diff = bx - ax;
            }
            value = (u16)(diff >> 6);
        }
        else
        {
            if (((*(u32 *)(enemy + 8)) & 1) != 0)
            {
                b = *(s32 *)((*(u8 **)(enemy + 0xd4)) + 0x1c) + 0x2800;
                a = *(s32 *)(enemy + 0x1c);
            }
            else
            {
                b = *(s32 *)((*(u8 **)(enemy + 0xd4)) + 0x1c) - 0x2800;
                a = *(s32 *)(enemy + 0x1c);
            }
            diff = a - b;
            if (diff < 0)
            {
                diff = b - a;
            }
            value = (u16)(diff >> 6);
        }

        do
        {
            do
            {
                distance = value;
            } while (0);
            do
            {
                do
                {
                    do
                    {
                        base = (u8 *)&gRngState_03006C50;
                    } while (0);
                } while (0);
            } while (0);
            value = (*(u32 *)base);
            (*(u32 *)base) = value * 0x196225 + 0x3c6ef35f;
            adjusted = (s16)distance + 127;
            distance = (u16)(adjusted - (((*(u32 *)base) >> 16) & 255));
        } while (0);
        (*(u32 *)base) = (*(u32 *)base) * 0x196225 + 0x3c6ef35f;
        verticalOffset = -(((*(u32 *)base) >> 16) & 255);
        if (idx == 0)
        {
            work->distance = (u16)distance;
        }
        if (work->distance <= 159)
            distance = (u16)work->distance;
        else
            distance = (u16)(work->distance - 64);
        if (idx == 0)
        {
            func_08087080(enemy, 0x22, -6, (s16)distance, (s16)verticalOffset);
        }
        if (idx == 1)
        {
            func_08087080(enemy, -8, -6, (s16)distance, (s16)verticalOffset);
        }
        return;
    case 7:
    case 21:
        if (((work->flags[idx]) & 2) == 0)
        {
            return;
        }
        {
            u8 *p8 = ({
                u8 *q = work->delay;
                q + idx;
            });
            if (enemy[0] != 1)
            {
            resetDelay:
                *p8 = 32;
            }
            else
            {
                int t = enemy[0xa6];
                if (t == 1)
                    goto resetDelay;
                if (t <= 1)
                {
                    if (t == 0)
                        goto resetDelay;
                }
                else if (t == 2)
                    goto resetDelay;
                *p8 = 14;
            }
        }
        work->states[idx].state = gTable_08A46150[idx][1];
        return;
    case 2:
    case 16:
        if (((work->flags[idx]) & 2) == 0)
        {
            return;
        }
        work->states[idx].state = 0;
        if (idx == 0)
        {
            *(u32 *)(actor + 0xc) &= 0xefffffff;
        }
        if (idx == 1)
        {
            *(u32 *)(actor + 0xc) &= 0xdfffffff;
        }
        return;
    default:
        return;
    }
}
