typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef signed char s8;

struct Src { u8 p0[6]; u16 h6; u8 p8[10]; u16 h12; };
struct G70 { u8 p0; s8 b1; u8 p2[0x14]; s16 h16; u8 p18[0xe6 - 0x18]; s16 he6; };
struct E { u8 p0[0xe]; s16 he; };
struct T { u8 *p0; u16 h4; };
struct U { u8 p0[4]; int w4; u8 p8; u8 b9; };

extern void func_080AACA0(void);
extern void func_080B48D8(int);
extern void func_080B48B0(int);
extern void func_080B88F4(int);
extern void func_080AD0FC(void);
extern void func_080B92AC(void);
extern void func_080B896C(void);
extern struct Src *func_0810D758(u32, u32, u32, u32, u32);
extern void func_0810ADB8(u16);


extern struct G70 gG;
struct Cfg { u8 p[0x66]; u8 b66; };
extern struct Cfg gCfg;
#define G gG

extern struct U *TU[];
extern struct T TT[];
extern struct E *TE[];
int func_080A8BBC(void)
{
    struct Src *s;
    struct Src *s2;
    u32 *p;
    u32 a;
    u32 b;
    u16 f = **(u16 **)0x02029958 & 8;

    if (f) {
        func_080AACA0();
    } else if (G.h16 <= 0) {
        func_080B48D8(0);
        if (G.he6 <= 0)
            G.he6++;
        func_080B48B0(1);
        func_080B88F4(0x1e);
        func_080AD0FC();
        func_080B92AC();
        func_080B896C();
        s = func_0810D758(0x080AAC41, 4, 0x100E, 0, 0);
        if (s->h12 & 0x10)
            a = s->h6 * 4 + 0x02000000;
        else
            a = s->h6 + 0x03000000;
        *(u32 *)a = 0xF0;
        s2 = *(struct Src **)0x03003B40;
        if (s2->h12 & 0x10)
            b = s2->h6 * 4 + 0x02000000;
        else
            b = s2->h6 + 0x03000000;
        p = (u32 *)b;
        *p++ = 0;
        *p = 0x45;
        gCfg.b66 = 1;
        if (G.b1 <= 7) {
            if (TU[TT[TE[G.b1]->he].h4]->w4 < 0 || TU[TT[TE[G.b1]->he].h4]->b9 <= TT[TE[G.b1]->he].p0[2])
                func_0810ADB8(TE[G.b1]->he);
        }
        return 1;
    } else if (G.he6 <= 0) {
        func_080B48D8(1);
        func_080B48B0(0);
        func_080AD0FC();
        func_080B92AC();
        func_080B896C();
        if (s->h12 & 0x10)
            a = s->h6 * 4 + 0x02000000;
        else
            a = s->h6 + 0x03000000;
        *(u32 *)a = 0xF0;
        s2 = *(struct Src **)0x03003B40;
        if (s2->h12 & 0x10)
            b = s2->h6 * 4 + 0x02000000;
        else
            b = s2->h6 + 0x03000000;
        p = (u32 *)b;
        *p++ = 0;
        *p = 0;
        gCfg.b66 = 1;
        return 1;
    }
    return 0;
}
