typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

struct Target {
    u8 pad_00[0x1c];
    int x;
    int y;
};

struct Entity {
    u8 pad_00[1];
    u8 active;
    u8 pad_02[6];
    int flags;
    u8 pad_0c[4];
    int state;
    u8 pad_14[8];
    int x;
    int y;
    u8 pad_24[0x60];
    short field84;
    short field86;
    u8 pad_88[0x4c];
    struct Target *target;
};

extern u32 gRandSeed;
extern short func_08005A58(struct Target *target, struct Entity *self, int b, int c, int d, int e);
extern void func_08066588(struct Entity *self);
extern void func_08068034(struct Entity *self);
extern void func_08066A04(struct Entity *self, int a);
extern void func_0806681C(struct Entity *self, int a);

// SYMBOL gRandSeed 0x03006C50

void func_080662A4(struct Entity *self)
{
    /* Weights are named for the selected routine and its argument. */
    s8 roll;
    s8 weight66588;
    s8 weight6681CPlus1;
    s8 weight6681CMinus1;
    s8 positive66A04;
    s8 weight6681CPlus2;
    s8 weight68034;
    s8 negative66A04;
    int diff;

    gRandSeed = gRandSeed * 0x00196225 + 0x3C6EF35F;
    roll = (gRandSeed >> 16) & 15;

    diff = self->target->x - self->x;
    if (diff < 0)
        diff = self->x - self->target->x;

    weight6681CMinus1 = 2;
    if (diff <= 0x1FFF) {
        weight66588 = 1;
        weight68034 = 1;
        weight6681CPlus1 = 0;
        weight6681CPlus2 = 3;
        weight6681CMinus1 = 7;
        positive66A04 = 2;
        negative66A04 = 2;
    } else if (diff <= 0x77FF) {
        weight66588 = 1;
        weight68034 = 1;
        weight6681CPlus1 = 0;
        weight6681CPlus2 = 5;
        weight6681CMinus1 = 5;
        positive66A04 = 2;
        negative66A04 = 2;
    } else if (diff <= 0x93FF) {
        weight66588 = 3;
        weight68034 = 4;
        weight6681CPlus1 = 1;
        weight6681CPlus2 = 0;
        positive66A04 = 3;
        negative66A04 = 3;
    } else {
        weight66588 = 1;
        weight68034 = 2;
        weight6681CPlus1 = 8;
        weight6681CPlus2 = 0;
        weight6681CMinus1 = 1;
        positive66A04 = 2;
        negative66A04 = 2;
    }

    if (func_08005A58(self->target, self, 0, -0x1c, 0xc8, 0x3e) != 0) {
        weight66588 -= 1;
        weight68034 += 4;
    }

    if (self->active != 0) {
        positive66A04 += weight68034;
        weight68034 = 0;
    }

    diff = self->y - self->target->y;
    if (diff < -0x10) {
        negative66A04 += positive66A04;
        positive66A04 = 0;
    } else if (diff > 0x24) {
        positive66A04 += negative66A04;
        negative66A04 = 0;
    }

    if (self->state == 0x08066C7D) {
        weight66588 += weight68034;
        weight68034 = 0;
    }

    /* Keep the two bounds separate for agbcc instruction selection. */
    if (self->field84 <= 3) {
        weight6681CPlus2 = 0x10;
        positive66A04 = 0;
        weight6681CMinus1 = 0;
        weight6681CPlus1 = 0;
        negative66A04 = 0;
        weight68034 = 0;
    } else if (self->field84 > 0xec) {
        weight6681CPlus2 = 0x10;
        positive66A04 = 0;
        weight6681CMinus1 = 0;
        weight6681CPlus1 = 0;
        negative66A04 = 0;
        weight68034 = 0;
    }

    if (self->field86 <= 7) {
        negative66A04 = 0x10;
        positive66A04 = 0;
        weight6681CMinus1 = 0;
        weight6681CPlus2 = 0;
        weight6681CPlus1 = 0;
        weight68034 = 0;
    } else if (self->field86 > 0x90) {
        positive66A04 = 0x10;
        negative66A04 = 0;
        weight6681CMinus1 = 0;
        weight6681CPlus2 = 0;
        weight6681CPlus1 = 0;
        weight68034 = 0;
    }

    roll -= weight66588;
    if (roll < 0) {
        func_08066588(self);
        return;
    }

    roll -= weight68034;
    if (roll < 0) {
        if (self->target->x > self->x)
            self->flags &= ~1;
        else
            self->flags |= 1;
        func_08068034(self);
        return;
    }

    roll -= positive66A04;
    if (roll < 0) {
        gRandSeed = gRandSeed * 0x00196225 + 0x3C6EF35F;
        if (((gRandSeed >> 0x10) & 1) != 0)
            func_08066A04(self, 1);
        else
            func_08066A04(self, 2);
        return;
    }

    roll -= negative66A04;
    if (roll < 0) {
        gRandSeed = gRandSeed * 0x00196225 + 0x3C6EF35F;
        if (((gRandSeed >> 0x10) & 1) != 0)
            func_08066A04(self, -1);
        else
            func_08066A04(self, -2);
        return;
    }

    roll -= weight6681CPlus1;
    if (roll < 0) {
        func_0806681C(self, 1);
        return;
    }

    roll -= weight6681CMinus1;
    if (roll < 0) {
        func_0806681C(self, -1);
        return;
    }

    if ((s8)(roll - weight6681CPlus2) < 0)
        func_0806681C(self, 2);
}
