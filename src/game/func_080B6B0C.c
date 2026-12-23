/* Resolve hits between the two fighters: attack against attack, guard, then body. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

typedef struct { u16 unk0, unk2, left, top, right, bottom; } Body;

typedef struct {
    s8 unk0, character, unk2, slot;
    u8 unk4[3];
    s8 facing;
    u8 unk8[9];
    s8 unk11;
    u8 unk12[2], unk14, unk15;
    u16 health;
    s16 guard;
    u8 unk1A[10];
    u32 flags;
    u8 unk28[8];
    s32 power;
    u8 unk34[0x14];
    s32 unk48;
    s8 unk4C;
    u8 unk4D[0x13];
    Body *body;
    u8 unk64[12];
    s32 x, y;
    u8 unk78[0x1C];
    u16 unk94;
    u8 unk96[0x12];
    u32 unkA8;
    u8 unkAC[0x24];
} Fighter;

typedef struct { s16 left, top, right, bottom; u32 flags; u32 unkC; } Box;

typedef struct { u8 unk0[3], unk3, unk4[11], hits[2], unk11[5]; u16 unk16, turn; } Battle;

typedef struct { u8 trackCount, blockCount, priority, reverb; } SongHeader;
typedef struct { SongHeader *header; u16 ms, me; } Song;
typedef struct { SongHeader *header; u32 status; u8 trackCount, priority; } MusicPlayer;
typedef struct { u8 unk0[10]; s16 voice; } Character;

extern Battle gBattle;
extern Fighter gFighters[2];
extern Box gHitBoxes[2][10];
extern Box gBodyBoxes[2];
extern const Song gSongTable[];
extern MusicPlayer *const gMusicPlayers[];
extern const Character *const gCharacters[];

void func_080B64E8(s32);
void func_080B8CA8(s32, u32, s16, s16);
void func_080B89F8(s16, s32);
void func_0810ADB8(u16);

#define PlaySound(id) \
    { \
        MusicPlayer *mp = gMusicPlayers[gSongTable[id].ms]; \
        if ((mp->status & 0x80000000) || mp->priority <= gSongTable[id].header->priority) \
            func_0810ADB8(id); \
    }

static inline s32 Overlap(const Box *p, const Box *q)
{
    if ((p->left >= q->left && p->left <= q->right) || (q->left >= p->left && q->left <= p->right))
        if ((p->top >= q->top && p->top <= q->bottom) || (q->top >= p->top && q->top <= p->bottom))
            return 1;
    return 0;
}

void func_080B6B0C(void)
{
    Fighter *a;
    Box *boxA;
    s16 cx, cy;
    s16 side;
    Fighter *b;
    Box *boxB;
    s32 diff;

    side = gBattle.turn & 1;
    a = &gFighters[side];
    b = &gFighters[1 - side];
    a->flags = 0;
    b->flags = 0;

    boxA = gHitBoxes[side];
    while (boxA->flags != 0) {
        boxB = gHitBoxes[1 - side];
        while (boxB->flags != 0) {
            cx = boxA->left + boxA->right + boxB->left + boxB->right;
            cy = boxA->top + boxA->bottom + boxB->top + boxB->bottom;
            cx = cx >> 2;
            cy = cy >> 2;
            if (!Overlap(boxA, boxB)) {
                goto next2;
            }
            if ((boxA->flags & 0x400) && (boxB->flags & 0x400)) {
                break;
            }
            if ((boxA->flags & 0x800) && !(boxB->flags & 0x400)) {
                b->flags |= 0x2004;
                a->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                gBattle.hits[side]++;
                return;
            }
            if ((boxB->flags & 0x800) && !(boxA->flags & 0x400)) {
                a->flags |= 0x2004;
                b->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                gBattle.hits[1 - side]++;
                return;
            }
            if ((boxA->flags & 0x1000) && !(boxB->flags & 0x400)) {
                b->flags |= 0x10004;
                a->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                return;
            }
            if ((boxB->flags & 0x1000) && !(boxA->flags & 0x400)) {
                a->flags |= 0x10004;
                b->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                return;
            }
            if ((boxA->flags & 0x2000) && !(boxB->flags & 0x400)) {
                b->flags |= 0x20000;
                a->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                return;
            }
            if ((boxB->flags & 0x2000) && !(boxB->flags & 0x400)) {
                a->flags |= 0x20000;
                b->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                return;
            }
            if ((boxA->flags & 0x400) && !(boxB->flags & 0x400)) {
                b->power = 0;
            } else if ((boxB->flags & 0x400) && !(boxA->flags & 0x400)) {
                a->power = 0;
            }
            if ((boxA->flags & 0x80) && (boxB->flags & 0x80)) {
                return;
            }
            if ((boxA->flags & 0x80) && (boxB->flags & 2)) {
                if (boxB->flags & 0x40) {
                    a->health -= b->power;
                    b->power = 0;
                    b->unk48 = 0;
                    a->guard = 0;
                    a->flags |= 4;
                    b->flags |= 0x1000;
                    gBattle.unk16 = 0x23;
                    func_080B64E8(2);
                    a->unk14 = 2;
                    a->unk15 = 0xD;
                    func_080B8CA8(4, b->unkA8, cx, cy);
                    gBattle.unk3 = 1;
                    gBattle.hits[b->slot]++;
                    if (a->character <= 7)
                        PlaySound(gCharacters[a->character]->voice);
                    PlaySound(0xCD);
                    return;
                }
                PlaySound(0xD6);
                a->flags |= 0x80;
                a->unk48 = 0;
                b->flags |= 1;
                func_080B8CA8(0x12, b->unkA8, cx, cy);
                b->power = 0;
                gBattle.unk16 = 0x16;
                func_080B89F8(side, 0x7FFF);
                return;
            }
            if ((boxB->flags & 0x80) && (boxA->flags & 2)) {
                if (boxA->flags & 0x40) {
                    b->health -= a->power;
                    a->power = 0;
                    a->unk48 = 0;
                    b->guard = 0;
                    b->flags |= 4;
                    a->flags |= 0x1000;
                    gBattle.unk16 = 0x23;
                    func_080B64E8(2);
                    b->unk14 = 2;
                    b->unk15 = 0xD;
                    func_080B8CA8(4, a->unkA8, cx, cy);
                    gBattle.unk3 = 1;
                    gBattle.hits[a->slot]++;
                    if (b->character <= 7)
                        PlaySound(gCharacters[b->character]->voice);
                    PlaySound(0xCD);
                    return;
                }
                PlaySound(0xD6);
                a->flags |= 1;
                b->flags |= 0x80;
                b->unk48 = 0;
                a->power = 0;
                func_080B8CA8(0x12, a->unkA8, cx, cy);
                gBattle.unk16 = 0x16;
                func_080B89F8(1 - side, 0x7FFF);
                return;
            }
            if ((boxA->flags & 1) && (boxB->flags & 1)) {
                b->flags |= 0x8000;
                a->flags |= 0x8000;
                return;
            }
            if ((boxA->flags & 1) && (boxB->flags & 2)) {
                b->flags |= 0x400;
                a->flags |= 0x4000;
                return;
            }
            if ((boxA->flags & 2) && (boxB->flags & 1)) {
                a->flags |= 0x400;
                a->flags |= 0x4000;
                return;
            }
            if ((boxA->flags & 0x100) && (boxB->flags & 2)) {
                a->unk94 = boxB->unkC;
                if (boxB->flags & 0x600) {
                    a->guard -= b->power >> 2;
                } else {
                    a->guard -= b->power >> 1;
                }
                if (a->guard <= 0) {
                    a->health -= b->power;
                    b->power = 0;
                    b->unk48 = 0;
                    a->guard = 0;
                    a->flags |= 4;
                    b->flags |= 0x1000;
                    gBattle.unk16 = 0x23;
                    func_080B64E8(2);
                    a->unk14 = 2;
                    a->unk15 = 0xD;
                    func_080B8CA8(4, b->unkA8, cx, cy);
                    gBattle.unk3 = 1;
                    gBattle.hits[b->slot]++;
                    if (a->character <= 7)
                        PlaySound(gCharacters[a->character]->voice);
                    PlaySound(0xCD);
                    return;
                }
                b->power = 0;
                b->flags |= 0x80;
                a->flags |= 0x800;
                if (!(boxB->flags & 0x400)) {
                    gBattle.unk16 = 7;
                } else {
                    a->flags |= 0x80000;
                }
                PlaySound(0xD3);
                func_080B8CA8(3, a->unkA8, cx, cy);
                a->unk14 = 1;
                a->unk15 = 0xA;
                return;
            }
            if ((boxB->flags & 0x100) && (boxA->flags & 2)) {
                b->unk94 = boxA->unkC;
                if (boxA->flags & 0x600) {
                    b->guard -= a->power >> 2;
                } else {
                    b->guard -= a->power >> 1;
                }
                if (b->guard <= 0) {
                    b->health -= a->power;
                    a->power = 0;
                    a->unk48 = 0;
                    b->guard = 0;
                    b->flags |= 4;
                    a->flags |= 0x1000;
                    gBattle.unk16 = 0x23;
                    func_080B64E8(2);
                    b->unk14 = 2;
                    b->unk15 = 0xD;
                    func_080B8CA8(4, a->unkA8, cx, cy);
                    gBattle.unk3 = 1;
                    gBattle.hits[a->slot]++;
                    if (b->character <= 7)
                        PlaySound(gCharacters[b->character]->voice);
                    PlaySound(0xCD);
                    return;
                }
                a->power = 0;
                a->flags |= 0x80;
                b->flags |= 0x800;
                if (!(boxA->flags & 0x400)) {
                    gBattle.unk16 = 7;
                } else {
                    b->flags |= 0x80000;
                }
                PlaySound(0xD3);
                func_080B8CA8(3, b->unkA8, cx, cy);
                b->unk14 = 1;
                b->unk15 = 0xA;
                return;
            }
            if ((boxA->flags & 0x100) && (boxB->flags & 1)) {
                boxB++;
                continue;
            }
            if ((boxB->flags & 0x100) && (boxA->flags & 1)) {
                boxB++;
                continue;
            }
            if ((boxA->flags & 0x80) && (boxB->flags & 1)) {
                a->flags |= 0x400;
                return;
            }
            if ((boxB->flags & 0x80) && (boxA->flags & 1)) {
                b->flags |= 0x400;
                return;
            }
            if ((boxA->flags & 0x100) && (boxB->flags & 0x80)) {
                boxB++;
                continue;
            }
            if ((boxB->flags & 0x100) && (boxA->flags & 0x80)) {
                boxB++;
                continue;
            }
            diff = a->power - b->power;
            if (diff > 0) {
                b->power = 0;
                a->power = diff;
                a->flags |= 0x400;
                b->flags |= 1;
                func_080B8CA8(0xF, b->unkA8, cx, cy);
                PlaySound(0xD5);
                if (!(boxA->flags & 0x400)) {
                    gBattle.unk16 = 5;
                }
                return;
            } else if (diff < 0) {
                b->power = -diff;
                a->power = 0;
                a->flags |= 1;
                b->flags |= 0x400;
                func_080B8CA8(0xF, a->unkA8, cx, cy);
                PlaySound(0xD5);
                if (!(boxA->flags & 0x400)) {
                    gBattle.unk16 = 5;
                }
                return;
            } else {
                a->flags |= 0x80;
                b->flags |= 0x80;
                func_080B8CA8(0xF, a->unkA8, cx, cy);
                b->power = 0;
                a->power = 0;
                PlaySound(0xD5);
                gBattle.unk16 = 0xF;
                return;
            }
    next2:
            boxB++;
        }
        boxA++;
    }

    if (a->unk11) {
        gBodyBoxes[side].left = gBodyBoxes[side].right = 0;
        gBodyBoxes[side].top = gBodyBoxes[side].bottom = 0;
    } else if (a->facing) {
        gBodyBoxes[side].left = (a->x >> 8) + a->body->left;
        gBodyBoxes[side].top = (a->y >> 8) + a->body->top;
        gBodyBoxes[side].right = (a->x >> 8) + a->body->right;
        gBodyBoxes[side].bottom = (a->y >> 8) + a->body->bottom;
    } else {
        gBodyBoxes[side].left = (a->x >> 8) - a->body->right;
        gBodyBoxes[side].top = (a->y >> 8) + a->body->top;
        gBodyBoxes[side].right = (a->x >> 8) - a->body->left;
        gBodyBoxes[side].bottom = (a->y >> 8) + a->body->bottom;
    }
    if (b->unk11) {
        gBodyBoxes[1 - side].left = gBodyBoxes[1 - side].right = 0;
        gBodyBoxes[1 - side].top = gBodyBoxes[1 - side].bottom = 0;
    } else if (b->facing) {
        gBodyBoxes[1 - side].left = (b->x >> 8) + b->body->left;
        gBodyBoxes[1 - side].top = (b->y >> 8) + b->body->top;
        gBodyBoxes[1 - side].right = (b->x >> 8) + b->body->right;
        gBodyBoxes[1 - side].bottom = (b->y >> 8) + b->body->bottom;
    } else {
        gBodyBoxes[1 - side].left = (b->x >> 8) - b->body->right;
        gBodyBoxes[1 - side].top = (b->y >> 8) + b->body->top;
        gBodyBoxes[1 - side].right = (b->x >> 8) - b->body->left;
        gBodyBoxes[1 - side].bottom = (b->y >> 8) + b->body->bottom;
    }

    boxA = &gBodyBoxes[side];
    boxB = gHitBoxes[1 - side];
    if (boxA->left != boxA->right) {
        while (boxB->flags != 0) {
            if (!(boxB->flags & 2)) {
                if ((boxB->flags & 1) && Overlap(boxA, boxB)) {
                    a->flags |= 0x40000;
                }
                boxB++;
                continue;
            }
            if (!Overlap(boxA, boxB)) {
                goto next3;
            }
            if (boxB->flags & 0x800) {
                a->flags |= 0x2004;
                b->flags |= 0x100;
                func_080B8CA8(4, b->unkA8, cx, cy);
                gBattle.hits[1 - side]++;
                return;
            }
            if (boxB->flags & 0x1000) {
                a->flags |= 0x10004;
                b->flags |= 0x100;
                func_080B8CA8(4, b->unkA8, cx, cy);
                return;
            }
            if (boxB->flags & 0x2000) {
                a->flags |= 0x20000;
                b->flags |= 0x100;
                func_080B8CA8(4, b->unkA8, cx, cy);
                return;
            }
            if (a->unk4C == 2 && a->guard > 0) {
                a->unk94 = boxB->unkC;
                if (boxB->flags & 0x600) {
                    a->guard -= b->power >> 2;
                } else {
                    a->guard -= b->power >> 1;
                }
                if (a->guard <= 0) {
                    a->health -= b->power;
                    b->power = 0;
                    b->unk48 = 0;
                    a->guard = 0;
                    a->flags |= 4;
                    b->flags |= 0x1000;
                    gBattle.unk16 = 0x23;
                    func_080B64E8(2);
                    a->unk14 = 2;
                    a->unk15 = 0xD;
                    func_080B8CA8(4, b->unkA8, cx, cy);
                    gBattle.unk3 = 1;
                    gBattle.hits[b->slot]++;
                    if (a->character <= 7)
                        PlaySound(gCharacters[a->character]->voice);
                    PlaySound(0xCD);
                    return;
                }
                b->power = 0;
                b->flags |= 0x80;
                a->flags |= 0x800;
                if (!(boxB->flags & 0x400)) {
                    gBattle.unk16 = 7;
                }
                PlaySound(0xD3);
                func_080B8CA8(3, a->unkA8, cx, cy);
                a->unk14 = 1;
                a->unk15 = 0xA;
                return;
            }
            cx = boxA->left + boxA->right + boxB->left + boxB->right;
            cy = boxA->top + boxA->bottom + boxB->top + boxB->bottom;
            cx = cx >> 2;
            cy = cy >> 2;
            if (a->guard > 0) {
                if (boxB->flags & 0x200) {
                    a->guard -= b->power >> 1;
                } else {
                    a->guard -= b->power;
                }
                if (a->guard <= 0) {
                    a->health -= b->power;
                    b->power = 0;
                    b->unk48 = 0;
                    a->guard = 0;
                    a->flags |= 4;
                    b->flags |= 0x1000;
                    gBattle.unk16 = 0x23;
                    func_080B64E8(2);
                    a->unk14 = 2;
                    a->unk15 = 0xD;
                    func_080B8CA8(4, b->unkA8, cx, cy);
                    gBattle.unk3 = 1;
                    gBattle.hits[b->slot]++;
                    if (a->character <= 7)
                        PlaySound(gCharacters[a->character]->voice);
                    PlaySound(0xCD);
                    return;
                }
                b->power = 0;
                a->flags |= 2;
                b->flags |= 0x80;
                func_080B8CA8(2, b->unkA8, cx, cy);
                PlaySound(0xD5);
                if (!(boxB->flags & 0x400)) {
                    gBattle.unk16 = 0xC;
                }
                a->unk14 = 3;
                a->unk15 = 0xA;
                return;
            }
            a->health -= b->power;
            b->power = 0;
            a->flags |= 4 | (boxB->flags & 0x78);
            b->flags |= 0x100;
            gBattle.hits[1 - side]++;
            if (boxB->flags & 8) {
                func_080B8CA8(0x10, b->unkA8, cx, cy);
            } else if (boxB->flags & 0x10) {
                func_080B8CA8(0x11, b->unkA8, cx, cy);
            } else if (boxB->flags & 0x20) {
                func_080B8CA8(0x11, b->unkA8 | 0x800, cx, cy);
            } else {
                func_080B8CA8(1, b->unkA8, cx, cy);
            }
            if (boxB->flags & 0x38) {
                PlaySound(0xCE);
            } else {
                PlaySound(0xCC);
            }
            if (boxB->flags & 0x38) {
                gBattle.unk16 = 5;
            } else if (boxB->flags & 0x400) {
                gBattle.unk16 = 2;
            } else {
                gBattle.unk16 = 0xA;
            }
            a->unk14 = 0;
            a->unk15 = 0xA;
            return;
    next3:
            boxB++;
        }
    }

    boxA = gHitBoxes[side];
    boxB = &gBodyBoxes[1 - side];
    if (boxB->left != boxB->right) {
        while (boxA->flags != 0) {
            if (!(boxA->flags & 2)) {
                if ((boxA->flags & 1) && Overlap(boxA, boxB)) {
                    b->flags |= 0x40000;
                }
                boxA++;
                continue;
            }
            if (!Overlap(boxA, boxB)) {
                goto next4;
            }
            if (boxA->flags & 0x800) {
                b->flags |= 0x2004;
                a->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                gBattle.hits[side]++;
                return;
            }
            if (boxA->flags & 0x1000) {
                b->flags |= 0x10004;
                a->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                return;
            }
            if (boxA->flags & 0x2000) {
                b->flags |= 0x20000;
                a->flags |= 0x100;
                func_080B8CA8(4, a->unkA8, cx, cy);
                return;
            }
            if (b->unk4C == 2 && b->guard > 0) {
                b->unk94 = boxA->unkC;
                if (boxA->flags & 0x600) {
                    b->guard -= a->power >> 2;
                } else {
                    b->guard -= a->power >> 1;
                }
                if (b->guard <= 0) {
                    b->health -= a->power;
                    a->power = 0;
                    a->unk48 = 0;
                    b->guard = 0;
                    b->flags |= 4;
                    a->flags |= 0x1000;
                    gBattle.unk16 = 0x23;
                    func_080B64E8(2);
                    b->unk14 = 2;
                    b->unk15 = 0xD;
                    func_080B8CA8(4, a->unkA8, cx, cy);
                    gBattle.unk3 = 1;
                    gBattle.hits[a->slot]++;
                    if (b->character <= 7)
                        PlaySound(gCharacters[b->character]->voice);
                    PlaySound(0xCD);
                    return;
                }
                a->power = 0;
                a->flags |= 0x80;
                b->flags |= 0x800;
                if (!(boxA->flags & 0x400)) {
                    gBattle.unk16 = 7;
                }
                PlaySound(0xD3);
                func_080B8CA8(3, b->unkA8, cx, cy);
                b->unk14 = 1;
                b->unk15 = 0xA;
                return;
            }
            cx = boxA->left + boxA->right + boxB->left + boxB->right;
            cy = boxA->top + boxA->bottom + boxB->top + boxB->bottom;
            cx = cx >> 2;
            cy = cy >> 2;
            if (b->guard > 0) {
                if (boxA->flags & 0x200) {
                    b->guard -= a->power >> 1;
                } else {
                    b->guard -= a->power;
                }
                if (b->guard <= 0) {
                    b->health -= a->power;
                    a->power = 0;
                    a->unk48 = 0;
                    b->guard = 0;
                    b->flags |= 4;
                    a->flags |= 0x1000;
                    gBattle.unk16 = 0x23;
                    func_080B64E8(2);
                    b->unk14 = 2;
                    b->unk15 = 0xD;
                    func_080B8CA8(4, a->unkA8, cx, cy);
                    gBattle.unk3 = 1;
                    gBattle.hits[a->slot]++;
                    if (b->character <= 7)
                        PlaySound(gCharacters[b->character]->voice);
                    PlaySound(0xCD);
                    return;
                }
                a->power = 0;
                b->flags |= 2;
                a->flags |= 0x80;
                if (!(boxA->flags & 0x400)) {
                    gBattle.unk16 = 0xC;
                }
                b->unk14 = 3;
                b->unk15 = 0xA;
                func_080B8CA8(2, b->unkA8, cx, cy);
                PlaySound(0xD5);
                return;
            }
            b->health -= a->power;
            a->power = 0;
            b->flags |= 4 | (boxA->flags & 0x78);
            a->flags |= 0x100;
            gBattle.hits[side]++;
            if (boxA->flags & 0x38) {
                gBattle.unk16 = 5;
            } else if (boxA->flags & 0x400) {
                gBattle.unk16 = 2;
            } else {
                gBattle.unk16 = 0xA;
            }
            b->unk14 = 0;
            b->unk15 = 0xA;
            if (boxA->flags & 8) {
                func_080B8CA8(0x10, a->unkA8, cx, cy);
            } else if (boxA->flags & 0x10) {
                func_080B8CA8(0x11, a->unkA8, cx, cy);
            } else if (boxA->flags & 0x20) {
                func_080B8CA8(0x11, a->unkA8 | 0x800, cx, cy);
            } else {
                func_080B8CA8(1, a->unkA8, cx, cy);
            }
            if (boxA->flags & 0x38) {
                PlaySound(0xCE);
            } else {
                PlaySound(0xCC);
            }
            return;
    next4:
            boxA++;
        }
    }
}
