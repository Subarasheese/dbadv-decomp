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
extern void func_080639A4(void *, int, int, int, int, int, int, int, int);
extern void func_080640F4(void *, int, int, int, int, int, int, int);
extern void func_0810ADB8(int);
static inline int speed(u8 *enemy)
{
    if (enemy[0] != 1)
        return 0x180;
    switch (enemy[0xa6])
    {
    case 0:
        return 0x180;
    case 1:
        return 0x1c0;
    case 2:
        return 0x200;
    default:
        return 0x240;
    }
}

#define SHOT_WIDTH(enemy)                                                                          \
    ({                                                                                             \
        int width;                                                                                 \
        if (enemy[0] != 1)                                                                         \
            width = 32;                                                                            \
        else                                                                                       \
            switch (enemy[0xa6])                                                                   \
            {                                                                                      \
            case 0:                                                                                \
                width = 32;                                                                        \
                break;                                                                             \
            case 1:                                                                                \
                width = 32;                                                                        \
                break;                                                                             \
            case 2:                                                                                \
                width = 48;                                                                        \
                break;                                                                             \
            default:                                                                               \
                width = 48;                                                                        \
                break;                                                                             \
            }                                                                                      \
        width;                                                                                     \
    })

void func_08085D20(void *arg0, int arg1)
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
    s16 *p16;
    u8 *p8;
    int v;
    u8 delayValue;
    u16 w;
    u8 *ptr;
    actor = (u8 *)arg0;
    idx = (u8)arg1;
    work = (struct Work *)actor;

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
    work->timers[idx] = 0;

    p16 = ({
        s16 *q = work->next;
        q + idx;
    });
    if (enemy[0] != 1)
    {
    normalTimer:
        *p16 = 0x20;
    }
    else
        switch (enemy[0xa6])
        {
        case 0:
            goto normalTimer;
            break;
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
    normalDelay:
        delayValue = 0x40;
    }
    else
        switch (enemy[0xa6])
        {
        case 0:
            goto normalDelay;
            break;
        case 1:
            delayValue = 0x20;
            break;
        case 2:
            delayValue = 0x20;
            break;
        default:
            delayValue = 0x20;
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
        u8 *rom = (u8 *)gWord_08A69068;
        ptr = (u8 *)table[*(u16 *)(rom + 0xce4)];
        w = *(u16 *)(rom + 0xce4);
        if (*(s32 *)(ptr + 4) < 0 || ptr[9] <= (*(u8 **)(rom + 0xce0))[2])
            if (!w || !(gWord_02028110[1] & 0x400))
                func_0810ADB8(0x19c);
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
            work->states[idx].state = gTable_08A46150[idx][4];
        }
        return;
    case 5:
    case 19:
        if (((work->flags[idx]) & 2) == 0)
        {
            return;
        }
        work->states[idx].state = gTable_08A46150[idx][5];
        return;
    case 6:
    case 20:
        if (((work->flags[idx]) & 2) == 0)
        {
            return;
        }

        if (--work->delay2[idx])
        {
            return;
        }
        work->states[idx].state = gTable_08A46150[idx][6];

        if (enemy[0xa6])
        {
            if (idx == 0)
                func_080639A4(enemy, 34, -14, speed(enemy), SHOT_WIDTH(enemy), 16, 32, 80, 96);
            if (idx == 1)
                func_080639A4(enemy, -8, -14, speed(enemy), SHOT_WIDTH(enemy), 16, 32, 80, 96);
        }
        else
        {
            if (idx == 0)
                func_080640F4(enemy, 34, -14, speed(enemy), 0, SHOT_WIDTH(enemy), 0, 96);
            if (idx == 1)
                func_080640F4(enemy, -8, -14, speed(enemy), 0, SHOT_WIDTH(enemy), 0, 96);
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
            normalReset:
                *p8 = 32;
            }
            else
                switch (enemy[0xa6])
                {
                case 0:
                    goto normalReset;
                case 1:
                    *p8 = 24;
                    break;
                case 2:
                    *p8 = 18;
                    break;
                default:
                    *p8 = 14;
                    break;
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
