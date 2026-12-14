extern const unsigned char gTileRuns[][4];
#define T(i, k) gTileRuns[i][k]
#define FILL(c) ((c) | ((c) << 4) | ((c) << 8) | ((c) << 12) | ((c) << 16) | ((c) << 20) | ((c) << 24) | ((c) << 28))
void func_080EF29C(unsigned char block)
{
    unsigned char n = 9;
    unsigned int *dst = (unsigned int *)(0x06000000 + (block << 14));
    unsigned char i, j;
    unsigned int word;
    unsigned char count;

    for (i = 0; i < n; i++) {
        word = FILL(T(i, 0));
        count = T(i, 1);
        for (j = 0; j < count; j++)
            *dst++ = word;
        word = FILL(T(i, 2));
        count = T(i, 3);
        for (j = 0; j < count; j++)
            *dst++ = word;
    }
}
