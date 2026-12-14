extern unsigned int func_08116C38(unsigned int, unsigned int);
extern unsigned int gRand;
struct E { char p[9]; unsigned char f; char r[0xd0-10]; };
struct A { signed char pad0; signed char idx; char pad[0x1a]; unsigned short cnt; };
void func_080C84D8(struct A *a, unsigned char *b, int unused, unsigned short limit, short chance)
{
    int v = (signed char)((struct E *)0x02029970)[a->idx].f;
    if (v != 0)
        *(unsigned int *)(b + 0x28) |= 8;
    if ((signed char)b[0x4c] == 0x17 && *(short *)(b + 0x90) == 0) {
        int c = a->cnt + 1;
        a->cnt = c;
        if ((int)(c << 16) > (int)(limit << 16)) {
            gRand = gRand * 0x196225 + 0x3C6EF35F;
            if (func_08116C38(gRand, 100) < chance)
                *(unsigned int *)(b + 0x28) |= 0x39;
        }
    }
}
