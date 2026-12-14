void func_08114A8C(unsigned short *palette, unsigned char start, unsigned short count)
{
    unsigned short i;
    for (i = 0; i < count; i++) {
        unsigned short gray = ((palette[start + i] & 0x1F) * 77 + ((palette[start + i] & 0x3E0) >> 5) * 150 + ((palette[start + i] & 0x7C00) >> 10) * 29) >> 8;
        if (gray > 31)
            palette[start + i] = 0x7FFF;
        else
            palette[start + i] = gray | (gray << 5) | (gray << 10);
    }
}
