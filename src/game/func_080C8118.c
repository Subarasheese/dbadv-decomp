extern unsigned int func_08116C38(unsigned int, unsigned int);
struct E { char pad0[0xb]; signed char b; char pad1[0x12]; short h; char pad2[0x2c]; signed char t; char pad3[0x83]; };
extern unsigned int gSeed;
extern struct E gEnt[];


void func_080C8118(unsigned char *a, unsigned char *b, int r2, short lim, unsigned short chance)
{
    struct E *p = gEnt + (signed char)a[1];
    unsigned short c2 = chance;
    if ((short)++*(unsigned short *)(a + 0x1c) > lim) {
        if (p->t == 0x33) {
            gSeed = gSeed * 0x196225 + 0x3C6EF35F;
            if (func_08116C38(gSeed, 100) < (short)chance)
                *(unsigned int *)(b + 0x28) |= 0x80000;
        } else if (p->h > 0) {
            gSeed = gSeed * 0x196225 + 0x3C6EF35F;
            if (func_08116C38(gSeed, 100) < (short)chance)
                *(unsigned int *)(b + 0x28) |= 0x80000;
        } else if (p->b != 0) {
            gSeed = gSeed * 0x196225 + 0x3C6EF35F;
            if (func_08116C38(gSeed, 100) < (short)chance)
                *(unsigned int *)(b + 0x28) |= 0x80000;
        } else if (p->t == 0x32) {
            gSeed = gSeed * 0x196225 + 0x3C6EF35F;
            if (func_08116C38(gSeed, 100) < (short)chance)
                *(unsigned int *)(b + 0x28) |= 0x80000;
        } else {
            gSeed = gSeed * 0x196225 + 0x3C6EF35F;
            if (func_08116C38(gSeed, 100) < (short)c2)
                *(unsigned int *)(b + 0x28) |= 0x40;
        }
    }
}
