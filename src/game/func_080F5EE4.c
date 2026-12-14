typedef unsigned char u8;
typedef unsigned short u16;
struct G { u16 a; u8 b; u8 c; u8 pad[4]; u8 d; };
struct O { u8 pad0[4]; u8 *sel; u8 pad1[1]; u8 st; u8 pad2[18]; u16 t; };
extern struct G gG;
extern u8 gTab[];
extern u16 gKeys;
extern u16 gKeys2;
extern void func_08002D34(int);
extern void func_08002100(void);
extern int func_08002DD8(void);
extern void func_08001A8C(void);
extern void func_0810ADB8(int);
int func_080F5EE4(struct O *o)
{
    struct G *g = &gG;
    u8 v;
    int r;
    u8 n = 2;
    if (o->st == 2) {
        v = g->c;
        func_08002D34(v);
        g->c = v;
        g->d = 2;
        func_08002100();
        gTab[v] = 0;
        o->t = 0;
        o->st++;
    }
    if (o->st == 3) {
        if (o->t == 0) {
            g->a = func_08002DD8();
            g->b &= 0xfe;
            func_08001A8C();
        }
        o->t++;
        if (o->t > 0x3c) {
            o->st = 4;
        }
        r = 1; goto end;
    }
    if (o->st <= 1 && (gKeys & 0x30)) {
        func_0810ADB8(0x64);
        if (gKeys & 0x20) {
            (*o->sel)--;
            if (*o->sel >= n) *o->sel = 1;
        } else if (gKeys & 0x10) {
            (*o->sel)++;
            if (*o->sel >= n) *o->sel = 0;
        }
    }
    if (gKeys2 & 1) {
        if (*o->sel == 1) {
            u8 s = o->st;
            if (s <= 1) {
                if (s == 0) {
                    func_0810ADB8(0x65);
                    *o->sel = s;
                } else {
                    func_0810ADB8(0x67);
                }
                o->st++;
            } else {
func_0810ADB8(0x66); goto done;
            }
        } else {
            if (o->st == 1) {
                o->st--;
                if (*o->sel == 1) {
                    func_0810ADB8(0x67);
                } else {
func_0810ADB8(0x66); r = 1; goto end;
                }
            } else {
func_0810ADB8(0x66); goto done;
            }
        }
    }
    if (!(gKeys2 & 2)) return 0;
    func_0810ADB8(0x66);
    o->st = 0;
done:
    return 1;
end:
    return r;
}
