typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

typedef struct
{
    u8 pad0[2];
    u16 id;
    u8 pad2[3];
    u8 flag;
} Target;

typedef struct
{
    u8 pad0[4];
    s16 timer;
    s16 mode;
    u32 field8;
    u32 fieldC;
    u8 pad10[12];
    s32 x;
    s32 y;
    u8 pad24[8];
    s16 field2c;
    u8 pad2e[30];
    u32 field4c;
    u8 pad50[4];
    u32 field54;
    u8 pad58[77];
    u8 byte_a5;
    u8 pad_a6[1];
    u8 byte_a7;
    u8 byte_a8;
    u8 byte_a9;
    u8 byte_aa;
    u8 byte_ab;
    u8 pad_ac[1];
    u8 byte_ad;
    u8 pad_ae[2];
    s16 field_b0;
    s16 field_b2;
    u8 pad_b4[9];
    u8 byte_bd;
    u8 pad_be[1];
    u8 byte_bf;
    u32 field_c0;
    u8 pad_c4[4];
    u32 field_c8;
    u8 pad_cc[16];
    Target *target;
} Entity;

// SYMBOL gRom_08A69068 0x08A69068
extern u8 gRom_08A69068[];
// SYMBOL gTable_08D2BAE4 0x08D2BAE4
extern void *gTable_08D2BAE4[];
// SYMBOL gState_02028110 0x02028110
extern u32 gState_02028110[];
// SYMBOL gSeed_03006C50 0x03006C50
extern u32 gSeed_03006C50;

extern void func_0805BCE0(Entity *obj);
extern void *func_0800E8D8(Entity *obj, int a, int b);
extern void func_0800E984(Entity *obj, s32 x, s32 y, int a, int b);
extern void func_0810ADB8(int a);
extern void func_08116A20(Entity *obj, u32 a);

#define CHECK_SOUND(idxOff, chkOff, snd)                                                           \
    do                                                                                             \
    {                                                                                              \
        void **table_ = gTable_08D2BAE4;                                                           \
        u8 *rom_ = gRom_08A69068;                                                                  \
        void *entry_ = table_[*(u16 *)(rom_ + (idxOff))];                                          \
        u16 idx_ = *(u16 *)(rom_ + (idxOff));                                                      \
        if (*(s32 *)((u8 *)entry_ + 4) < 0 ||                                                      \
            *(u8 *)((u8 *)entry_ + 9) <= *(u8 *)(*(u32 *)(rom_ + (chkOff)) + 2))                   \
        {                                                                                          \
            if (idx_ == 0 || (gState_02028110[1] & 0x400) == 0)                                    \
            {                                                                                      \
                func_0810ADB8(snd);                                                                \
            }                                                                                      \
        }                                                                                          \
    } while (0)

void func_0805DC6C(Entity *obj)
{
    Entity *self;
    u16 id;
    s32 nx;
    s32 ny;
    void *ret;

    self = obj;
    if (self->field2c < 0)
    {
        self->field2c += 16;
        if (self->field2c > 0)
        {
            self->field2c = 0;
        }
    }
    else
    {
        self->field2c -= 16;
        if (self->field2c < 0)
        {
            self->field2c = 0;
        }
    }

    if (self->mode == 7)
    {
        self->timer += 1;
        if (self->timer > 8 && (self->field8 & 2) != 0)
        {
            if (self->field_c8 == 0)
            {
                self->field_b2 = 0;
            }
            else if (self->field_b2 > 0x200)
            {
                self->field_b2 = 0;
            }
            self->field8 &= 0xFFFDFFFF;
            self->field54 &= 0xFFFFFBFF;
            self->field4c = 0x402;
            if (self->byte_a8 > 2)
            {
                self->byte_ab = 0x40;
                self->byte_a9 = self->byte_aa;
            }
            self->byte_a8 = 0;
            self->field8 &= 0xFFFFFDFF;
            self->fieldC &= -0x11;
            func_08116A20(self, self->field_c0);
            return;
        }
        goto tail;
    }
    else
    {
        self->timer += 1;
        if (self->timer > 0x18)
        {
            self->field2c = 0;
            if (self->field_b0 > 0)
            {
                goto special_b0;
            }
            self->byte_a8 = 0;

            id = self->target->id;
            if (id == 0x42 || id == 0x45 || id == 0x44)
            {
                if (self->target->flag != 0)
                {
                    self->fieldC &= 0xFFFFF7FF;
                }
            }
            if (self->target->id == 0x41)
            {
                self->fieldC &= 0xFFFFF7FF;
                if (self->timer == 0x1b)
                {
                    func_0800E8D8(self, 0x4b, 0);
                    CHECK_SOUND(0xFCC, 0xFC8, 0x1F9);
                    self->timer = 0x2c;
                }
            }
            if (self->target->id == 0x34)
            {
                self->fieldC &= 0xFFFFF7FF;
                self->fieldC |= 0x4000;
                if (self->byte_a7 == 0 && self->timer == 0x1b)
                {

                    func_0800E8D8(self, 0x49, 0);
                    ret = func_0800E8D8(self, 0x49, 0);
                    *(s32 *)((u8 *)ret + 0x1c) += -0x1000;
                    *(s32 *)((u8 *)ret + 0x20) += (0xC0 << 5);
                    ret = func_0800E8D8(self, 0x49, 0);
                    *(s32 *)((u8 *)ret + 0x1c) += (0x80 << 5);
                    *(s32 *)((u8 *)ret + 0x20) += (0xC0 << 5);
                    CHECK_SOUND((0x80 << 5) - 0x3c, (0x80 << 5) - 0x40, 0x1F8);
                    self->timer = 0x2c;
                }
            }
            if (!(self->fieldC & 0x800))
            {

                if (self->timer > 0x18)
                {
                    if ((self->fieldC & 0x400) == 0)
                    {
                        if (self->timer & 2)
                        {
                            self->field8 |= 0x400;
                        }
                        else
                        {
                            self->field8 &= 0xFFFFFBFF;
                        }
                    }
                }
                if (self->timer > 0x30)
                {
                    if (self->fieldC & 0x400)
                    {
                        func_0800E8D8(self, 0x48, 2);
                        CHECK_SOUND(0xFC4, 0xFC0, 0x1F8);
                    }
                    self->field8 |= 0x8000;
                    return;
                }
                goto tail;
            }
            else
            {
                if (self->timer != 0x80)
                {
                    goto tail;
                }
                func_0805BCE0(self);
                goto tail;
            }
        }
        else
        {
            goto tail;
        }
    }

special_b0:
    self->timer = 0;
    self->byte_a5 = self->byte_bf + 7;
    if (self->fieldC & 0x400)
    {
        self->byte_a5 = self->byte_bf;
    }
    self->mode = 7;

tail:

    if ((self->fieldC & (0x400)) == 0)
    {
        return;
    }
    if (self->field_b0 > 0)
    {
        return;
    }

    if ((self->byte_bd & 0x1f) != 0)
    {
        goto increment_bd;
    }

    gSeed_03006C50 = gSeed_03006C50 * 0x196225 + 0x3c6ef35f;
    nx = self->x + 0x1000;
    nx -= ((gSeed_03006C50 >> 16) & 0x1fff);
    gSeed_03006C50 = gSeed_03006C50 * 0x196225 + 0x3c6ef35f;
    ny = self->y + 0x1000;
    ny -= ((gSeed_03006C50 >> 16) & 0x1fff);
    func_0800E984(self, nx, ny, 0x48, 1);
    CHECK_SOUND(0xFC4, 0xFC0, 0x1F8);
increment_bd:
    if ((self->byte_bd & 7) == 0)
    {
        self->byte_ad = 8;
    }
    self->byte_bd += 1;
}
