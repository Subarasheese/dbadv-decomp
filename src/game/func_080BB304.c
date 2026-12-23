// SYMBOL gEntities 0x02029970
// SYMBOL gThresholds 0x08D39334
// SYMBOL gData_0876214C 0x0876214C
// SYMBOL gData_08762748 0x08762748
// SYMBOL gData_08762EC4 0x08762EC4
// SYMBOL gData_087633C0 0x087633C0
// SYMBOL gData_0876397C 0x0876397C
// SYMBOL gData_08763DF8 0x08763DF8
// SYMBOL gData_087642F4 0x087642F4
// SYMBOL gData_087646B0 0x087646B0
// SYMBOL gData_087648AC 0x087648AC
// SYMBOL gData_08764AA8 0x08764AA8
// SYMBOL gMapBuf 0x02029E18
// SYMBOL gUnk_02029E20 0x02029E20
// SYMBOL gBgCnt 0x03003120
// SYMBOL gUnk_030030D0 0x030030D0
// SYMBOL gSinTable 0x08D26750
// SYMBOL gBg2Affine 0x03002C90

#include "gba.h"

typedef volatile u16 vu16;

struct Entity {
    u8 f0;
    s8 type;
    u8 pad2[0xD0 - 2];
};

struct EntArg {
    u8 pad0[4];
    s32 f4;
    s16 angle;
    u8 padA[4];
    s16 fE;
    s16 f10;
    s8 idx;
};

struct Work {
    u8 pad0[0x30];
    u32 f30;
    u8 pad34[0x48 - 0x34];
    void *f48;
    u32 f4C;
    u32 f50;
    u16 f54;
    u16 f56;
    u32 f58;
    u8 pad5C[0x64 - 0x5C];
    u16 f64;
    u16 f66;
    u16 f68;
    u16 f6A;
    u16 f6C;
    u16 f6E;
    u16 f70;
    u16 f72;
    u16 f74;
    u8 f76;
    u8 pad77[3];
    u16 f7A;
};

union SubEntry {
    u32 w;
    struct {
        u16 f0;
        u16 f2;
    } h;
};

struct BgAffine {
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    s32 x;
    s32 y;
};

extern struct Entity gEntities[];
extern const s16 gThresholds[];
extern const u8 gData_0876214C[];
extern const u8 gData_08762748[];
extern const u8 gData_08762EC4[];
extern const u8 gData_087633C0[];
extern const u8 gData_0876397C[];
extern const u8 gData_08763DF8[];
extern const u8 gData_087642F4[];
extern const u8 gData_087646B0[];
extern const u8 gData_087648AC[];
extern const u8 gData_08764AA8[];
extern void *gMapBuf;
extern void *gUnk_02029E20;
extern u16 gBgCnt[];
extern union SubEntry **gUnk_030030D0;
extern const s16 gSinTable[];
extern struct BgAffine gBg2Affine;

extern void func_080C579C(struct EntArg *);
extern void func_080BF6C0(struct EntArg *);
extern void func_080BF9B4(struct EntArg *);
extern void func_080BFCAC(struct EntArg *);
extern void func_080BFEFC(struct EntArg *);
extern void func_080C0178(struct EntArg *);
extern void func_080C0350(struct EntArg *);
extern void func_080C0520(struct EntArg *);
extern void func_080BE7FC(struct EntArg *);
extern void func_08115A88(const void *, void *, u32);
extern void func_0810DCA8(void *);

void func_080BB304(struct Work *w, struct EntArg *e)
{
    s32 type = gEntities[e->idx].type;
    s16 saved = e->f4;
    s16 s, c, sNeg, cNeg;
    s16 tmpS, tmpC;

    if (e->f4 < gThresholds[(type << 2) + 0]) {
        func_080C579C(e);
        func_08115A88(gData_0876214C, &w->f30, 0xE);
    } else if (e->f4 < gThresholds[(type << 2) + 1]) {
        e->f4 = (e->f4 - gThresholds[(type << 2) + 0]) << 1;
        if (e->f4 & 4) {
            func_080BF6C0(e);
            func_08115A88(gData_08762748, &w->f30, 0xE);
        } else {
            func_080BF9B4(e);
            func_08115A88(gData_08762EC4, &w->f30, 0xE);
        }
    } else if (e->f4 < gThresholds[(type << 2) + 2] - 4) {
        e->f4 = (e->f4 - gThresholds[(type << 2) + 0]) << 1;
        if (e->f4 & 4) {
            func_080BFCAC(e);
            func_08115A88(gData_087633C0, &w->f30, 0xE);
        } else {
            func_080BFEFC(e);
            func_08115A88(gData_0876397C, &w->f30, 0xE);
        }
    } else if (e->f4 < (gThresholds[(type << 2) + 2] + 12) * 2) {
        e->f4 = (e->f4 - gThresholds[(type << 2) + 0]) << 1;
        if (e->f4 & 4) {
            func_080C0178(e);
            func_08115A88(gData_08763DF8, &w->f30, 0xE);
        } else {
            func_080C0350(e);
            func_08115A88(gData_087642F4, &w->f30, 0xE);
        }
    } else if (e->f4 < gThresholds[(type << 2) + 2] - 8) {
        e->f4 = (e->f4 - gThresholds[(type << 2) + 0]) << 1;
        func_080C0520(e);
        func_08115A88(gData_087646B0, &w->f30, 0xE);
    } else if (e->f4 < gThresholds[(type << 2) + 2]) {
        e->f4 = (e->f4 - gThresholds[(type << 2) + 0]) << 1;
        if (e->f4 & 4) {
            func_080BE7FC(e);
            func_08115A88(gData_087648AC, &w->f30, 0xE);
        } else {
            func_080BE7FC(e);
            func_08115A88(gData_08764AA8, &w->f30, 0xE);
        }
    } else {
        vu16 fill = 0;
        func_08115A88((void *)&fill, gMapBuf, 0x01000060);
    }

    e->f4 = saved;
    w->f30 = 0x00200020;
    w->f48 = gMapBuf;
    gUnk_02029E20 = &w->f30;
    w->f50 = 0x06000000 + ((gBgCnt[2] & 0xC) << 12);
    w->f56 = 0;
    w->f58 = 0x06000000 + ((gBgCnt[2] & 0x1F00) << 3);
    w->f64 = 0;
    w->f66 = 0;
    w->f68 = 0;
    w->f6A = 0;
    w->f6C = 0;
    w->f6E = 0;
    w->f70 = 0;
    w->f72 = gUnk_030030D0[w->f68]->w;
    w->f74 = gUnk_030030D0[w->f68]->h.f2;
    w->f76 = 0;
    w->f7A = 2;
    func_0810DCA8(&w->f4C);

    s = gSinTable[e->angle] >> 6;
    c = gSinTable[e->angle + 256] >> 6;
    sNeg = gSinTable[1024 - e->angle] >> 6;
    if (e->angle == 0)
        cNeg = gSinTable[256] >> 6;
    else
        cNeg = gSinTable[1280 - e->angle] >> 6;

    gBg2Affine.pa = c;
    gBg2Affine.pb = s;
    gBg2Affine.pc = -s;
    gBg2Affine.pd = c;

    tmpS = s * 20;
    tmpC = (256 - c) * 20;

    gBg2Affine.x = (-e->fE) * cNeg - (-e->f10) * sNeg - ((tmpS * cNeg - tmpC * sNeg) >> 8) - sNeg * 20;
    gBg2Affine.y = (-e->fE) * sNeg + (-e->f10) * cNeg - ((tmpC * cNeg + tmpS * sNeg) >> 8) + cNeg * 20;
}
