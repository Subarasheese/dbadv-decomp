extern void func_081184A8(void *dst, const void *src, int n);
extern void func_0810ADB8(int n);

struct G { char pad[0x24]; unsigned char f; };
extern struct G gG;
extern unsigned short gKeys;
extern unsigned char gTab[];
struct S { int a; unsigned char *p; unsigned char idx; };

int func_080F5C60(struct S *s)
{
    unsigned char buf[4];
    unsigned char v;
    func_081184A8(buf, gTab, 3);
    v = buf[s->idx];
    if (s->idx == 2) {
        if (gG.f & 0x10) v++;
        if (gG.f & 0x80) v++;
    }
    if (gKeys & 0xC0) {
        unsigned int t;
        func_0810ADB8(100);
        t = (unsigned short)(gKeys & 0x40);
        if (t != 0) {
            (*s->p)--;
            if (*s->p >= v) *s->p = v - 1;
        } else if (gKeys & 0x80) {
            (*s->p)++;
            if (*s->p >= v) *s->p = t;
        }
    }
    return 0;
}
