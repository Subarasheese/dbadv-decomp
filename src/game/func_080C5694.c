void func_080C5694(int *p)
{
    unsigned short *base = (unsigned short *)((char *)*(int *)0x02029E18 + 0x40);
    int i;
    int n;
    int j;
    *base |= 1;
    i = 1;
    n = p[1];
    if (n > 0) {
        int one = 1, two = 2;
        j = n;
        do {
            int h;
            if (i >= 0 && (h = i >> 1) <= 15)
                base[h] |= two << ((i & one) * 8);
            i++;
            j--;
        } while (j != 0);
    }
}
