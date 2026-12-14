extern unsigned int func_0800105C();
#define func_0800105C_() func_0800105C()
extern int func_08001048(void);
extern void func_0800101C(void);
extern void func_08001038(void);
extern void func_08114D70(void);
extern unsigned short gKeys;
extern unsigned char gB[];
struct S { unsigned char a, b, c, d; unsigned short e; };
struct T { int a, b, c; };
extern struct T *gCur;
int func_080F3BD0(struct S *p)
{
    int r5 = 0;
    int ret;
    p->d = func_0800105C(p);
    if (func_08001048() != 0 && (gKeys & 2) != 0) {
        if (p->d != 2) {
            func_0800101C();
            func_08114D70();
            p->c = 3;
            r5 = 1;
        }
    } else {
        switch ((short)(func_0800105C_() + 6)) {
        case 7:
            if ((*(volatile unsigned char *)0x04000128 & 0x30) == 0
                && gB[0x29] == 2)
                func_08001038();
            goto chk;
        case 8:
            func_0800101C();
            p->c = 1;
            r5 = 1;
            goto chk;
        case 0: case 1: case 2: case 3: case 4: case 5:
            p->c = 2;
            goto chk;
        case 6:
        default:
            p->e++;
            p->c = 0;
        }
    chk:
        if (p->c == 2 || p->e > 0x1e) {
            func_0800101C();
            func_08114D70();
            p->b = 0;
            p->e = 0;
            gCur->c = 0x080F38E5;
            ret = 1;
            goto done;
        }
    }
    if (r5 != 1)
        ret = 0;
    else {
        p->e = 0;
        gCur->c = 0x080F3E95;
        ret = 1;
    }
done:
    return ret;
}
