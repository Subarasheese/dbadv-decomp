typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

struct GlobalData
{
    u32 field0;
    u32 flags;
};

struct Entry
{
    u8 b0 : 8;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
};

struct Slot
{
    u8 b0 : 8;
    u8 pad1;
    u16 field2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u32 field8;
    u32 fieldc;
    u16 field10;
    u16 field12;
    u16 field14;
    u16 field16;
    u16 field18;
    u16 field1a;
    u32 field1c;
    u32 field20;
    u32 field24;
};

struct Entity
{
    u8 pad0[0x1c];
    s32 field1c;
    s32 field20;
    u8 pad24[0x17];
    s8 field3b;
    u8 pad3c[0x78];
    s16 index;
    u8 padB6[6];
    u8 fieldBC;
    u8 fieldBD;
    u8 padBE[0x1e];
    u32 *fielddc;
    void *fieldE0[5];
    u8 fieldF4;
    s8 fieldF5;
};

struct TargetData
{
    u8 padBA[0xba];
    u16 fieldBA;
};

extern struct GlobalData gGlobalData;
// SYMBOL gGlobalData 0x02028110
extern u32 gRNG;
// SYMBOL gRNG 0x03006C50
extern u32 gMaskA;
// SYMBOL gMaskA 0x02028B50
extern u32 gMaskB;
// SYMBOL gMaskB 0x02028140
extern struct Slot gSlots[64];
// SYMBOL gSlots 0x02028150
extern struct TargetData gTargetData;
// SYMBOL gTargetData 0x020205A0
extern u8 gByteData[32];
// SYMBOL gByteData 0x02029F30
extern struct Entry gTableA[];
// SYMBOL gTableA 0x08A46958
extern struct Entry gTableB[];
// SYMBOL gTableB 0x08A46A88
extern struct Entry gTableC[];
// SYMBOL gTableC 0x08A467F8
extern struct Entry gTableD[];
// SYMBOL gTableD 0x08A46838
extern void *gFuncTable[];
// SYMBOL gFuncTable 0x08A43FAC

extern s32 func_08026DB4(void *arg0, s32 arg1, s32 arg2);
extern void func_0805B38C(void *arg0);
extern s32 func_080A7838(void);
extern s32 func_080A7844(void);
extern void *func_08116A20(struct Slot *arg0, void *arg1);

#define ADJUST_SB_MINUS                                                                            \
    do                                                                                             \
    {                                                                                              \
        offsetX = (u16)((((u32)offsetX << 16) + 0xFFB80000u) >> 16);                               \
        offsetY = 0x30;                                                                            \
    } while (0)
#define ADJUST_SB_PLUS                                                                             \
    do                                                                                             \
    {                                                                                              \
        offsetX = (u16)((((u32)offsetX << 16) + 0x480000u) >> 16);                                 \
        offsetY = 0x30;                                                                            \
    } while (0)

void func_080998E8(struct Entity *arg)
{
    struct Entity *entity = arg;
    s32 x;
    s32 y;
    s16 offsetX;
    s16 offsetY;
    u8 flag;
    s16 *indexPtr;
    struct Entry *entry;

    u8 i;
    void *result;
    void *spawned;
    u32 packed;
    u8 slotIndex;
    u8 j;

    x = entity->field1c >> 8;
    y = entity->field20 >> 8;
    offsetX = 0;
    offsetY = 0;
    flag = 0;

    if ((gGlobalData.flags & 0x100) != 0)
    {
        entry = &gTableA[entity->index];
    }
    else
    {
        entry = &gTableB[entity->index];
    }
    indexPtr = &entity->index;

    if (((entry->b5 & 4) != 0) && (entity->fieldBC != 0))
    {
        if ((s8)entity->field3b == 0)
        {
            return;
        }
        if ((gGlobalData.flags & 0x100) != 0)
        {
            entry = (struct Entry *)((u8 *)gTableC + ((s8)entity->fieldF5 << 5) +
                                     ((s8)entity->fieldF4 << 3));
        }
        else
        {
            entry = (struct Entry *)((u8 *)gTableD + ((s8)entity->fieldF5 << 5) +
                                     ((s8)entity->fieldF4 << 3));
        }
        flag = 1;
    }

    if ((entry->b5 & 8) != 0)
    {
        if (((func_08026DB4(&gTargetData, 0, 0) << 24) != 0))
        {
            gByteData[0x1f] = 1;
            gTargetData.fieldBA = 0xFFFF;
            func_0805B38C(&gTargetData);
        }
        return;
    }

    switch (entry->b4)
    {
    case 0:
        break;
    case 1:
        offsetX = (u16)(0x100 - ((entity->field1c >> 8) - func_080A7838()));
        if ((entry->b0 == 6 && ((entry->b6 & 0x20) || *((u8 *)entry + 1) == 6)) ||
            (entry->b0 == 0xc && *((u8 *)entry + 1) == 0))
        {
            ADJUST_SB_MINUS;
        }
        break;
    case 3:

        gRNG = gRNG * 0x00196225 + 0x3C6EF35F;
        if (((gRNG >> 16) & 1) != 0)
        {
            offsetX = (u16)(0x100 - ((entity->field1c >> 8) - func_080A7838()));
            if ((entry->b0 == 6 && ((entry->b6 & 0x20) || *((u8 *)entry + 1) == 6)) ||
                (entry->b0 == 0xc && *((u8 *)entry + 1) == 0))
            {
                ADJUST_SB_MINUS;
            }
            break;
        }
    case 2:
        offsetX = (u16)(func_080A7838() - (entity->field1c >> 8) - 0x10);
        if ((entry->b0 == 6 && ((entry->b6 & 0x20) || *((u8 *)entry + 1) == 6)) ||
            (entry->b0 == 0xc && *((u8 *)entry + 1) == 0))
        {
            ADJUST_SB_PLUS;
        }
        break;
    case 4:
        offsetY = (u16)(func_080A7844() - (entity->field20 >> 8) - 0x10);
        break;
    default:
        break;
    }

    packed = ((u32)entry->b6 << 8) | ((u32)entry->b7 << 16);
    packed |= (((*(u32 *)((u8 *)entity->fielddc + 0x1c)) & 0x1e000000) >> 24);

    if ((entry->b0 == 6) && (*((u8 *)entry + 1) == 6))
    {
        offsetY = (u16)((((u32)offsetY << 16) + 0x200000) >> 16);
    }

    if ((entry->b0 == 0) || (entry->b0 == 0xc) || (entry->b0 == 7) || (entry->b0 == 8) ||
        ((entry->b0 == 0xa) && (*((u8 *)entry + 1) == 2)))
    {
        offsetY = (u16)(func_080A7844() - (entity->field20 >> 8) + 0x2c);
    }

    result = 0;
    i = 0;
    while (1)
    {
        if (i <= 0x1f)
        {
            if ((gMaskA & (1u << i)) == 0)
            {
                gMaskA |= (1u << i);
                break;
            }
        }
        else
        {
            if ((gMaskB & (1u << (i - 0x20))) == 0)
            {
                gMaskB |= (1u << (i - 0x20));
                break;
            }
        }
        i = (u8)(i + 1);
        if (i > 0x3f)
        {
            goto done;
        }
    }

    if (i > 0x3f)
        goto done;
    gSlots[i].b0 = 0xff;
    gSlots[i].field2 = entry->b0;
    gSlots[i].b4 = (u8)-1;
    gSlots[i].b5 = entry->b1;
    gSlots[i].b6 = entry->b3;
    gSlots[i].field10 = offsetX;
    gSlots[i].b7 = entry->b2;
    /* Keep these stores in a single-pass block for agbcc register allocation. */
    do
    {
        gSlots[i].field1c = packed;
        gSlots[i].field8 = (u32)x;
        gSlots[i].fieldc = (u32)(y + (s32)(s16)offsetY);
        gSlots[i].field14 = 0;
        gSlots[i].field16 = 0;
        gSlots[i].field18 = 0;
        gSlots[i].field1a = 0;
        gSlots[i].field20 = 0;
        gSlots[i].field24 = 0;
    } while (0);
    result = func_08116A20(&gSlots[i], gFuncTable[entry->b0]);
done:
    spawned = result;
    if (spawned == 0)
    {
        return;
    }

    if ((entry->b5 & 1) != 0)
    {
        entity->field3b = (s8)(entity->field3b + 1);
        *(u32 *)((u8 *)spawned + 0xc) |= 0x800000;
    }
    if ((entry->b5 & 4) != 0)
    {
        entity->fieldF5 = (s8)(entity->fieldF5 + 1);
    }
    if (!flag)
        (*indexPtr)++;
    else
        entity->fieldF4 = (entity->fieldF4 + 1) & 3;
    entity->fieldBC = (u8)(entity->fieldBC + 1);
    entity->fieldBD = (u8)(entity->fieldBD + 1);

    {
        struct Entity *parent = entity;
        slotIndex = 0xff;
        for (j = 0; j <= 4; j++)
        {
            if (parent->fieldE0[j] == 0)
            {
                slotIndex = (u8)j;
                break;
            }
        }
        if (slotIndex > 4)
        {
            return;
        }
        parent->fieldE0[slotIndex] = spawned;
    }
}
