typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

struct Obj {
    u32 f0;
    u32 pad4;
    u32 f8;
    u16 fC;
    u16 padE;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 pad18;
    u8 f1A;
    u8 f1B;
    u8 f1C;
    u8 pad1D[2];
    u8 f1F;
    u8 pad20[0x10];
};

struct G {
    u8 pad0[8];
    s8 f8;
    u8 pad9[0x14 - 9];
    s8 f14;
    u8 pad15[0x1C - 0x15];
    struct Obj *f1C;
};

struct H {
    u8 pad0[8];
    u8 f8;
};

struct Task {
    u8 pad0[6];
    u16 f6;
    void *f8;
    u8 padC[6];
    u16 f12;
};

struct SndEnt {
    int f0;
    int f4;
    u8 f8;
    u8 f9;
};

struct SeDef {
    u8 *p;
    u16 id;
};
extern struct G gG;
extern struct H gH;
extern u16 *gKeys;
extern int gBase;
extern struct Task *gTask;
extern u32 gDispFlags;
extern u8 gSnd0[], gSnd1[], gSnd2[], gSnd3[];
extern struct SndEnt *gSndTab[];
extern struct SeDef gSeDef[];
extern u16 gDisp[];
extern u16 gTypeA[];
extern u16 * gTileA[];
extern u16 * gPalA[];
extern u16 gXA[];
extern u16 gYA[];
extern u16 * gTypeB[];
extern u16 * gTileB[];
extern u16 gRefB[];
extern s8 gXB[];
extern s8 gYB[];


#define PLAY_SE(n) do { struct SndEnt *e_ = gSndTab[gSeDef[n].id]; \
    if (e_->f4 < 0 || e_->f9 <= gSeDef[n].p[2]) func_0810ADB8(n); } while (0)

void *func_0811562C(int);
void func_0810FD70(struct Obj *);
void func_08110CA0(struct Obj *);
void func_0810ADB8(int);
void func_0810AF50(void *, int);

void func_080A96B0(void)
{
    int base;
    int i;
    u16 v;
    u16 w;
    u16 t;

    base = gBase;
    switch (gG.f14) {
    case 1:
        if (gG.f1C == 0)
            gG.f1C = func_0811562C(0x4B0);
        for (i = 0; i < 16; i++) {
            switch (gTypeA[i]) {
            case 0: v = base; break;
            case 1: case 8: v = base + 0xE0; break;
            case 2: v = base + 0x100; break;
            case 3: case 4: v = base + 0x120; break;
            case 5: v = base + 0x1A0; break;
            case 6: case 7: v = base + 0x1E0; break;
            case 9: v = base + 0x220; break;
            case 10: v = base + 0x340; break;
            }
            gG.f1C[i].f0 = (s16)v + 0x06013800;
            gG.f1C[i].f14 = 0;
            gG.f1C[i].fC = gTileA[gH.f8][i];
            gG.f1C[i].f1A = gPalA[gH.f8][i];
            gG.f1C[i].f16 = 0;
            gG.f1C[i].f1B = 0xFF;
            gG.f1C[i].f1C = 0x10;
            gG.f1C[i].f1F = 6;
            gG.f1C[i].f10 = gXA[i] * 8 + 0x44;
            gG.f1C[i].f12 = gYA[i] * 8 + 0x40;
            gG.f1C[i].f8 = 0x40080;
            if (i == 0)
                gG.f1C[0].f8 &= ~0x40000;
            if (i == 15 && gG.f8 != 1 && gG.f8 != 3 && gG.f8 != 4)
                gG.f1C[15].f1A++;
            func_0810FD70(&gG.f1C[i]);
        }
        gG.f14++;
        for (i = 0; i < 16; i++)
            func_08110CA0(&gG.f1C[i]);
        break;
    case 2:
    case 3:
        if (*gKeys & 1) {
            if (gG.f14 == 3) {
                if (gG.f8 == 4 || gG.f8 == 1 || gG.f8 == 3) {
                    gG.f14 = 4;
                    PLAY_SE(0x65);
                } else {
                    u32 *p;
                    if (gTask->f12 & 0x10)
                        p = (u32 *)(gTask->f6 * 4 + 0x02000000);
                    else
                        p = (u32 *)(gTask->f6 + 0x03000000);
                    *p = 0;
                    gTask->f8 = (void *)0x080A8769;
                    func_0810AF50(gSnd0, 1);
                    func_0810AF50(gSnd1, 1);
                    func_0810AF50(gSnd2, 1);
                    func_0810AF50(gSnd3, 1);
                    PLAY_SE(0x66);
                }
            } else {
                gG.f14 = (u8)gG.f14 | 0xFF;
                PLAY_SE(0x66);
                return;
            }
        }
        if (*gKeys & 8) {
            gG.f14 = 0xFF;
            PLAY_SE(0x70);
            return;
        } else if (*gKeys & 0x40) {
            if (gG.f14 != 2) {
                t = gDisp[0x68];
                gDisp[0x68] = gDisp[0x69];
                gDisp[0x69] = t;
                gDispFlags |= 2;
                gG.f14 = 2;
                PLAY_SE(0x64);
            }
        } else if (*gKeys & 0x80) {
            if (gG.f14 != 3) {
                t = gDisp[0x68];
                gDisp[0x68] = gDisp[0x69];
                gDisp[0x69] = t;
                gDispFlags |= 2;
                gG.f14 = 3;
                PLAY_SE(0x64);
            }
        }
        for (i = 0; i < 16; i++)
            func_08110CA0(&gG.f1C[i]);
        break;
    case 4:
        for (i = 0; i < 25; i++) {
            switch (gTypeB[gH.f8][i]) {
            case 0: break;
            case 1: case 8: w = base; break;
            case 2: case 15: w = base + 0x100; break;
            case 3: case 4:
                if (gTileB[gH.f8][i] != gRefB[i])
                    w = base + 0x320;
                else
                    w = base + 0x120;
                break;
            case 5:
                if (gTileB[gH.f8][i] != gRefB[i])
                    w = base + 0x920;
                else
                    w = base + 0x1A0;
                break;
            case 6: case 7:
                if (gTileB[gH.f8][i] != gRefB[i])
                    w = base + 0x9E0;
                else
                    w = base + 0x1E0;
                break;
            case 12: case 13: w = base + 0x220; break;
            case 14: w = base + 0x2A0; break;
            case 16: w = base + 0x320; break;
            case 17: w = base + 0x920; break;
            case 18: w = base + 0x9E0; break;
            }
            gG.f1C[i].f0 = (s16)w + 0x06013800;
            gG.f1C[i].f14 = 0;
            gG.f1C[i].fC = gTileB[gH.f8][i];
            gG.f1C[i].f1A = gTypeB[gH.f8][i];
            gG.f1C[i].f16 = 0;
            gG.f1C[i].f1B = 0xFF;
            gG.f1C[i].f1C = 0x10;
            gG.f1C[i].f1F = 6;
            gG.f1C[i].f10 = gXB[i] * 8 + 0x40;
            gG.f1C[i].f12 = gYB[i] * 8 + 0x30;
            gG.f1C[i].f8 = 0x40080;
            if (i == 0)
                gG.f1C[0].f8 &= ~0x40000;
            func_0810FD70(&gG.f1C[i]);
        }
        for (i = 0; i < 25; i++)
            func_08110CA0(&gG.f1C[i]);
        gG.f14++;
        break;
    case 5:
    case 6:
        if (*gKeys & 1) {
            if (gG.f14 == 6) {
                u32 *p;
                if (gTask->f12 & 0x10)
                    p = (u32 *)(gTask->f6 * 4 + 0x02000000);
                else
                    p = (u32 *)(gTask->f6 + 0x03000000);
                *p = 0;
                gTask->f8 = (void *)0x080A8769;
                func_0810AF50(gSnd0, 1);
                func_0810AF50(gSnd1, 1);
                func_0810AF50(gSnd2, 1);
                func_0810AF50(gSnd3, 1);
                PLAY_SE(0x65);
            } else {
                gG.f14 = 1;
                PLAY_SE(0x66);
            }
        } else if (*gKeys & 8) {
            gG.f14 = 0xFF;
            PLAY_SE(0x70);
            return;
        } else if (*gKeys & 0x40) {
            if (gG.f14 != 5) {
                t = gDisp[0x68];
                gDisp[0x68] = gDisp[0x69];
                gDisp[0x69] = t;
                gDispFlags |= 2;
                gG.f14 = 5;
            }
        } else if (*gKeys & 0x80) {
            if (gG.f14 != 6) {
                t = gDisp[0x68];
                gDisp[0x68] = gDisp[0x69];
                gDisp[0x69] = t;
                gDispFlags |= 2;
                gG.f14 = 6;
                PLAY_SE(0x64);
            }
        }
        for (i = 0; i < 25; i++)
            func_08110CA0(&gG.f1C[i]);
        break;
    }
}
