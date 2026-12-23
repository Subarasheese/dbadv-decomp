/* Player main update. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

typedef struct Player {
    u8 unk0, unk1, unk2[6];
    u32 flags, flags2;
    void (*callback)(struct Player *);
    u8 unk14[8];
    s32 x, y, prevX, prevY;
    s16 speedX, speedY, accelX, accelY, gravity, maxFallSpeed;
    u8 unk38[4], unk3C, unk3D[15];
    u32 unk4C, unk50, unk54;
    u8 unk58[0x13];
    s8 unk6B;
    u8 unk6C[6];
    s16 unk72;
    u8 sprite74[12];
    u16 anim80;
    u8 unk82[12], variant8E, unk8F[4], unk93, unk94[16];
    s16 unkA4, unkA6, unkA8, unkAA, unkAC, unkAE, unkB0, unkB2, unkB4, unkB6, unkB8;
    u8 unkBA[16], character, unkCB[2], unkCD;
    s8 unkCE;
    u8 unkCF[4], unkD3, unkD4[7];
    s8 unkDB;
    u8 unkDC[4], unkE0, unkE1[3];
    u16 unkE4, unkE6, unkE8, unkEA;
    s16 unkEC, unkEE, unkF0, unkF2;
    s32 unkF4, unkF8, unkFC;
    s16 unk100, unk102, unk104, unk106, unk108, unk10A;
    u32 unk10C;
    struct Player *unk110;
} Player;

typedef struct { u32 frames, unk4, unk8; s32 xMask; } Stage;
typedef struct { u16 anim; u8 variant; } AnimInfo;

extern Player gMain;
extern Stage gInput;
extern u32 gRandSeed;
extern s32 gCounter[2];
extern const u8 gTable_08A384D0[];
extern const u16 gTable_08A416F6[];
extern const u8 gData_08A41558[];
extern const AnimInfo *const gAnimPtrTable[];

u8 func_08003DC0(Player *);
void func_080149DC(Player *);
void func_0800DE84(Player *, s16, s16);
void func_0800C7C8(Player *, const void *);
void func_08005D08(Player *);
void func_080259BC(Player *);
void func_08003314(Player *, void *);
void func_08003498(Player *, void *);
void func_080050B4(Player *);
void func_080A7850(s32, s32);

#define Random() (gRandSeed = gRandSeed * 0x196225 + 0x3C6EF35F, gRandSeed >> 16)

void func_08014A6C(void)
{
    Player *p = &gMain;
    void (*callback)(Player *) = p->callback;
    u8 wasSet = 0;

    if (p->unk110 != 0 && ((p->unk110->flags & 0x8000) || (p->unk110->flags2 & 0x4000))) {
        p->unk104 = 0;
        p->unk106 = 0;
        p->unk110 = 0;
    }
    if (func_08003DC0(p))
        return;
    func_080149DC(p);

    if ((!(p->flags & 0x08000000) && (gInput.unk8 & 8)) || (!(p->flags & 0x1000) && (gInput.unk8 & 2)))
        goto skip;

    if (p->unkB2 != 0) {
        if (p->unkAE > p->unkAA || (gInput.unk8 & 0x40))
            p->unkB2 = 0;
        if (p->unkB2 == 0 || --p->unkB2 == 0)
            p->unkAE = 0;
    }
    if (p->unkB8 != 0) {
        p->unkB8--;
        if (gInput.unk8 & 0x40)
            p->unkB8 = 0;
        p->unk4C = 0x405;
        p->unk54 = 0x40000021;
        if (p->unkB8 == 0) {
            p->unk4C = 0x402;
            p->unk54 = 0x40000421;
        }
    }
    if (p->unkB0 != 0) {
        p->unkB0--;
        if (gInput.unk8 & 0x40)
            p->unkB0 = 0;
        p->unk4C = 0x1FDFF;
        p->unk54 = 0x40000021;
        if (!(gInput.unk4 & 0x18))
            p->unk54 = 0x33;
        if (p->unkB0 == 0) {
            p->unk4C = 0x402;
            p->unk54 = 0x40000421;
        }
    }
    if ((p->unkB0 != 0 || p->unkB2 != 0) && !(gInput.frames & 7) && !(p->flags & 0x800)) {
        if (p->unkB0 > 100)
            func_0800DE84(p, 15 - (Random() & 0x1F), 15 - (Random() & 0x1F));
        p->unk93 = 0;
        func_0800C7C8(p, gData_08A41558);
    }
    if (p->unkD3 != 0) {
        if (p->unkD3 <= 8)
            p->unk3C = gTable_08A384D0[8 - p->unkD3];
        if (--p->unkD3 == 0) {
            p->flags &= ~0x20000;
            p->unk3C = 0;
        }
    }
    if (p->unkE0 != 0) {
        if (p->unkE0 <= 8)
            p->unk3C = gTable_08A384D0[8 - p->unkE0];
        if (p->unkE0 <= 4)
            p->unk93 = 0;
        else if (p->unkE0 == 8)
            p->unk93 = 3;
        if (--p->unkE0 == 0)
            p->unk3C = 0;
    }
    if (p->unkCD != 0 && (--p->unkCD != 0 || (p->unk3C = 0, p->unkCD != 0))) {
        wasSet = p->flags & 8;
        p->unk3C = gTable_08A384D0[(5 - p->unkCD) & 3];
        p->flags |= 8;
        p->unkEA |= p->unkE4;
        p->x &= gInput.xMask;
        func_08005D08(p);
    } else {
        if (p->unkCE != 0) {
            p->unkCE--;
            if (!(p->flags & 0x20))
                p->unkCE = 0;
        }
        if (!(p->flags2 & 0x1000) && !(p->flags & 0x900)) {
            if (((p->unk1 & 1) && (p->unk1 & 2)) || (p->unk1 & 0xC) == 0xC) {
                if (!(p->flags & 0x100))
                    p->unkDB++;
                if (p->unkDB > 0x10 && p->unkA6 > 0) {
                    p->unkA6 = 0;
                    func_080259BC(p);
                }
            } else {
                p->unkDB = 0;
            }
        }
        if (p->callback) {
            p->callback(p);
            if (p->flags2 & 0x800) {
                p->flags2 &= ~0x800;
                return;
            }
            if (callback != p->callback)
                p->callback(p);
        }
        if (p->flags2 & 0x800) {
            p->flags2 &= ~0x800;
            return;
        }
        if (p->unkF8 != 0) {
            if (!(p->flags2 & 0x2000)) {
                p->unkF4 = p->unkF8;
                p->flags2 |= 0x2000;
                p->unkEC = p->speedY;
            }
            p->unkF2 = p->unkF0;
        }
        if (p->unkB4 != 0)
            p->speedX += p->unkB4;
        if (!(p->flags & 0x800)) {
            if ((p->flags & 0x20) && (!(p->unk1 & 1) || (p->flags & 0x100))) {
                p->speedY += p->gravity;
                if (p->speedY > p->maxFallSpeed)
                    p->speedY = p->maxFallSpeed;
            }
            p->prevX = p->x;
            p->prevY = p->y;
            p->speedX += p->accelX;
            p->speedY += p->accelY;
            p->x += p->speedX;
            p->y += p->speedY;
            p->x &= gInput.xMask;
        }
        if (p->flags2 & 0x1000) {
            p->x += p->unk100;
            p->y += p->unk102;
        }
        p->unk100 = 0;
        p->unk102 = 0;
        p->unkEC = p->speedY;
        if (p->unkF0 != 0) {
            p->y += p->unkF0;
            if (p->unkF0 < 0) {
                p->unkF0 += gTable_08A416F6[gMain.character];
                if (p->unkF0 > 0)
                    p->unkF0 = 0;
            } else {
                p->unkF0 -= gTable_08A416F6[gMain.character];
                if (p->unkF0 < 0)
                    p->unkF0 = 0;
            }
            {s32 sy = (p->y >> 8) + 0x10; s32 h = p->unk6B; sy += h; if (sy >= p->unk72) {
                s32 t = p->unk72 - 0x10; p->y = (t - h) << 8;
                if (p->unkF8 != 0)
                    p->unkF8 = p->unkF4 - 1;
            }}
        }
        func_08005D08(p);
        if (p->unkB4 != 0) {
            p->speedX -= p->unkB4;
            if (p->unkB4 > 0) {
                p->unkB4 -= 0x14;
                if (p->unkB4 < 0)
                    p->unkB4 = 0;
            } else {
                p->unkB4 += 0x14;
                if (p->unkB4 > 0)
                    p->unkB4 = 0;
            }
        }
        if (p->unkF8 != 0) {
            s16 dy;
            if ((p->unk1 & 1) && !(p->flags & 0x20))
                dy = p->y - p->prevY;
            else
                dy = p->speedY;
            p->unkF4 += dy;
            if (p->unk1 & 1) {
                if (p->flags2 & 0x1000) {
                    s32 d = p->unkF8 - p->unkF4;
                    if (d < 0x1500) {
                        p->unkEE = (0x1500 - d) >> 8;
                        p->unkF8 += p->unkEE << 8;
                    }
                }
                p->flags2 &= ~0x1000;
            }
            {s32 sy = (p->y >> 8) + 0x10; s32 h = p->unk6B; sy += h; if (sy >= p->unk72) {
                s32 t = p->unk72 - 0x10; p->y = (t - h) << 8;
                if (p->unkF8 != 0)
                    p->unkF8 = p->unkF4 - 1;
            }}
            if (p->unkF8 < p->unkF4) {
                p->unk1 |= 1;
                p->unkF8 = 0;
                p->flags2 &= ~0x2000;
                p->flags2 |= 0x1000;
            }
        } else if (p->flags2 & 0x1000) {
            p->unk1 |= 1;
        }
        p->anim80 = gAnimPtrTable[p->character][p->unkA4].anim;
        p->variant8E = gAnimPtrTable[p->character][p->unkA4].variant;
    }
    if (p->unkB6 != 0 && !(gInput.frames & 3))
        p->unkB6--;

skip:
    if (p->unkB8 != 0) {
        p->unk4C = 0x405;
        p->unk54 = 0x40000021;
    }
    if (p->unkB0 != 0) {
        p->unk4C = 0x1FDFF;
        p->unk54 = 0x40000021;
        if (!(gInput.unk4 & 0x18))
            p->unk54 = 0x33;
    }
    func_08003314(p, p->sprite74);
    if (p->unkCD != 0) {
        if (!wasSet)
            p->flags &= ~8;
    } else {
        p->unkEA = 0;
    }
    if (!(p->flags2 & 0x40)) {
        if (p->unk110 != 0) {
            p->unk104 = (p->unk110->x - p->x) >> 9;
            if (p->unk104 > 0x48)
                p->unk104 = 0x48;
            if (p->unk104 < -0x48)
                p->unk104 = -0x48;
            p->unk106 = (p->unk110->y - p->y) >> 9;
            if (p->unk106 > 0x40)
                p->unk106 = 0x40;
            if (p->unk106 < -0x24)
                p->unk106 = -0x24;
        }
        if (p->unk108 != p->unk104) {
            s32 d = (p->unk108 - p->unk104) >> 3;
            if (d != 0)
                p->unk108 -= d;
            else if (p->unk104 < p->unk108)
                p->unk108--;
            else
                p->unk108++;
        }
        if (p->unk10A != p->unk106) {
            s32 d = (p->unk10A - p->unk106) >> 3;
            if (d != 0)
                p->unk10A -= d;
            else if (p->unk106 < p->unk10A)
                p->unk10A--;
            else
                p->unk10A++;
        }
        if ((gInput.unk8 & 0x10040) != 0x40) {
            if (gCounter[0] != 0) {
                s32 d = gCounter[0] >> 3;
                if (d != 0)
                    gCounter[0] -= d;
                else if (gCounter[0] > 0)
                    gCounter[0]--;
                else
                    gCounter[0]++;
            }
            if (gCounter[1] != 0) {
                s32 d = gCounter[1] >> 3;
                if (d != 0)
                    gCounter[1] -= d;
                else if (gCounter[1] > 0)
                    gCounter[1]--;
                else
                    gCounter[1]++;
            }
            func_080A7850((p->x >> 8) + p->unk108, (p->y >> 8) + p->unk10A);
        } else {
            func_080A7850(p->x >> 8, p->y >> 8);
        }
    } else {
        func_080A7850((p->prevX >> 8) + p->unk108, (p->prevY >> 8) + p->unk10A);
    }
    if (!(p->unkB8 & 2))
        func_08003498(p, p->sprite74);
    func_080050B4(p);
}
