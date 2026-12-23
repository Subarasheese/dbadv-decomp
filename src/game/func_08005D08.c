/* Actor versus tile map collision: floor, ceiling, walls, then ground snapping. */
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
    u8 unk58[0x10];
    s8 unk68, unk69, unk6A, unk6B;
    u16 unk6C, unk6E, unk70, unk72;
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

typedef struct { s8 left, top, right, bottom; } Box;

extern u16 gUnknown_02027FE0[4];

void func_08005ADC(Player *);
void func_0800741C(Player *);
u32 func_08005C30(s32 x, s32 y);
u32 func_080A60C8(s32 x, s32 y);

#define Tile func_08005C30

/* Tile attribute under a point last frame; out of bounds counts as type 0x40. */
static inline u32 Prev(s32 x, s32 y)
{
    u32 r;

    if (x < 0 || y < 0)
        r = 0x40;
    else
        r = func_080A60C8(x, y) & 0xF0;
    return r;
}

/* These keep a tile only if it is newly entered in the blocking direction. */
static inline u32 Floor(Player *p, u32 tile, s32 x, s32 y)
{
    u32 prev;

    tile &= 0xF0;
    if (tile != 0 && tile != 0x40) {
        prev = Prev(x, y);
        if (p->y < p->prevY)
            tile = 0;
        else if (p->flags & 0x100000) {
            if (!(tile == 0x10 && prev != 0x10))
                tile = 0;
        } else if (!((tile == 0x10 && prev != 0x10) || (tile == 0x30 && prev != 0x30)))
            tile = 0;
    }
    return tile;
}

static inline u32 Ceiling(Player *p, u32 tile, s32 x, s32 y)
{
    u32 prev;

    tile &= 0xF0;
    if (tile != 0 && tile != 0x40) {
        prev = Prev(x, y);
        if (p->y < p->prevY) {
            if (!(tile == 0x20 && prev != 0x20))
                tile = 0;
        } else
            tile = 0;
    }
    return tile;
}

static inline u32 Wall(u32 tile)
{
    tile &= 0xF0;
    if (tile != 0 && tile != 0x40)
        tile = 0;
    return tile;
}

/* Variants with an extra offset, always 0 here; needed to match. */
static inline u32 PrevOffset(s32 x, s32 y, s32 offset)
{
    u32 r;

    offset += y;
    if (x < 0 || y < 0)
        r = 0x40;
    else
        r = func_080A60C8(x, offset) & 0xF0;
    return r;
}

static inline u32 FloorOffset(Player *p, u32 tile, s32 x, s32 y, s32 offset)
{
    u32 prev;
    s32 total = y + offset;

    tile &= 0xF0;
    if (tile != 0 && tile != 0x40) {
        prev = PrevOffset(x, y, total - y);
        if (p->y < p->prevY)
            tile = 0;
        else if (p->flags & 0x100000) {
            if (!(tile == 0x10 && prev != 0x10))
                tile = 0;
        } else if (!((tile == 0x10 && prev != 0x10) || (tile == 0x30 && prev != 0x30)))
            tile = 0;
    }
    return tile;
}

static inline u32 CeilingOffset(Player *p, u32 tile, s32 x, s32 y, s32 offset)
{
    u32 prev;
    s32 total = y + offset;

    tile &= 0xF0;
    if (tile != 0 && tile != 0x40) {
        prev = PrevOffset(x, y, total - y);
        if (p->y < p->prevY) {
            if (!(tile == 0x20 && prev != 0x20))
                tile = 0;
        } else
            tile = 0;
    }
    return tile;
}

void func_08005D08(Player *p)
{
    s8 box[4];
    s32 prevCy;
    s32 startX, startY;
    s32 n;
    u32 old = p->unk1;
    s32 cx, cy;
    u8 i;
    u32 tile;
    u32 t;
    s32 kind;
    s32 offset;

    if ((p->flags & 0x900) == 0x900)
        return;
    func_08005ADC(p);

    cx = (p->x >> 8) + p->unk68 + ((p->unk6A - p->unk68) >> 1);
    cy = (p->y >> 8) + p->unk69 + ((p->unk6B - p->unk69) >> 1);
    p->unk1 = 0;
    offset = 0;
    func_0800741C(p);
    gUnknown_02027FE0[0] = p->unk6C;
    gUnknown_02027FE0[1] = p->unk6E;
    gUnknown_02027FE0[2] = p->unk70;
    gUnknown_02027FE0[3] = p->unk72;

    if ((p->flags & 0x100) || ((p->flags & 0x800) && p->unk0)) {
        t = Tile(cx, cy);
        if ((t & 0xF0) != 0x40) {
            if (t == 0)
                return;
            if (p->prevY >= p->y)
                return;
            cx = (p->prevX >> 8) + p->unk68 + ((p->unk6A - p->unk68) >> 1);
            cy = (p->prevY >> 8) + p->unk69 + ((p->unk6B - p->unk69) >> 1);
            if (Tile(cx, cy) != 0)
                return;
        }
        p->unk1 = 0xFF;
        return;
    }

    box[0] = -((p->unk6A - p->unk68) >> 1);
    box[1] = -((p->unk6B - p->unk69) >> 1);
    box[2] = p->unk6A - p->unk68 + box[0];
    box[3] = p->unk6B - p->unk69 + box[1];
    prevCy = (p->prevY >> 8) + p->unk69 + ((p->unk6B - p->unk69) >> 1);
    startX = cx;
    startY = cy;

    if ((tile = Floor(p, Tile(cx, cy + box[3] + 1), cx, prevCy + box[3] + 1)) != 0) {
        p->unk1 |= 1;
        if ((tile = Floor(p, Tile(cx, cy + box[3]), cx, prevCy + box[3])) != 0) {
            for (i = 1; ; i++) {
                tile = Tile(cx, cy + box[3] - i); {
                    s32 q = prevCy;
                    q += box[3]; q -= i;
                    tile = FloorOffset(p, tile, cx, q, offset);
                }
                if (tile == 0 || i > 8)
                    break;
            }
            cy -= i;
        }
    }
    if ((tile = Ceiling(p, Tile(cx, cy + box[1] - 1), cx, prevCy + box[1] - 1)) != 0) {
        p->unk1 |= 2;
        if ((tile = Ceiling(p, Tile(cx, cy + box[1]), cx, prevCy + box[1])) != 0) {
            for (i = 1; ; i++) {
                tile = Tile(cx, cy + box[1] + i); {
                    s32 q = prevCy;
                    q += box[1]; q -= i;
                    tile = CeilingOffset(p, tile, cx, q, offset);
                }
                if (tile == 0 || i > 8)
                    break;
            }
            cy += i;
        }
    }
    if ((tile = Ceiling(p, Tile(cx + box[2], cy + box[1] - 1), cx + box[2], prevCy + box[1] - 1)) != 0) {
        if ((t = Tile(cx + box[2], cy + box[1] + 6)) == 0) {
            p->unk1 |= 2;
            if ((tile = Ceiling(p, Tile(cx + box[2], cy + box[1]), cx + box[2], prevCy + box[1])) != 0) {
                for (i = 1; ; i++) {
                    tile = Ceiling(p, Tile(cx + box[2], cy + box[1] + i), cx + box[2], prevCy + box[1] - i);
                    if (tile == 0 || i > 8)
                        break;
                }
                cy += i;
            }
        }
    } else if ((tile = Ceiling(p, Tile(cx + box[0], cy + box[1] - 1), cx + box[0], prevCy + box[1] - 1)) != 0) {
        if ((t = Tile(cx + box[0], cy + box[1] + 6)) == 0) {
            p->unk1 |= 2;
            if ((tile = Ceiling(p, Tile(cx + box[0], cy + box[1]), cx + box[0], prevCy + box[1])) != 0) {
                for (i = 1; ; i++) {
                    tile = Ceiling(p, Tile(cx + box[0], cy + box[1] + i), cx + box[0], prevCy + box[1] - i);
                    if (tile == 0 || i > 8)
                        break;
                }
                cy += i;
            }
        }
    }
    if (p->prevY <= p->y) {
        if ((tile = Floor(p, Tile(cx + box[0], cy + box[3] + 1), cx + box[0], prevCy + box[3] - 5)) != 0) {
            t = Tile(cx + box[0], cy + box[3] - 6);
            kind = 0xF0;
            kind &= t;
            if (kind != 0x40) {
                p->unk1 |= 1;
                if ((tile = Floor(p, Tile(cx + box[0], cy + box[3]), cx + box[0], prevCy + box[3] - 6)) != 0) {
                    for (i = 1; ; i++) {
                        tile = Floor(p, Tile(cx + box[0], cy + box[3] - i), cx + box[0], prevCy + box[3] - i - 6);
                        if (tile == 0 || i > 8)
                            break;
                    }
                    cy -= i;
                }
            }
        }
        if ((tile = Floor(p, Tile(cx + box[2], cy + box[3] + 1), cx + box[2], prevCy + box[3] - 5)) != 0) {
            t = Tile(cx + box[2], cy + box[3] - 6);
            kind = 0xF0;
            kind &= t;
            if (kind != 0x40) {
                p->unk1 |= 1;
                if ((tile = Floor(p, Tile(cx + box[2], cy + box[3]), cx + box[2], prevCy + box[3] - 6)) != 0) {
                    for (i = 1; ; i++) {
                        tile = Floor(p, Tile(cx + box[2], cy + box[3] - i), cx + box[2], prevCy + box[3] - i - 6);
                        if (tile == 0 || i > 8)
                            break;
                    }
                    cy -= i;
                }
            }
        }
    }

    old &= 1;
    n = 2;
    if (old)
        n = 8;
    if ((tile = Wall(Tile(cx + box[0] - 1, cy + box[3] - n))) != 0) {
        if (p->flags & 1)
            p->unk1 |= 4;
        else
            p->unk1 |= 8;
        if ((tile = Wall(Tile(cx + box[0], cy + box[3] - n))) != 0) {
            for (i = 1; ; i++) {
                tile = Wall(Tile(cx + box[0] + i, cy + box[3] - n));
                if (tile == 0 || i > 8)
                    break;
            }
            cx += i;
        }
    } else if ((tile = Wall(Tile(cx + box[0] - 1, cy + box[1] + 1))) != 0) {
        if (p->flags & 1)
            p->unk1 |= 4;
        else
            p->unk1 |= 8;
        if ((tile = Wall(Tile(cx + box[0], cy + box[1]))) != 0) {
            for (i = 1; ; i++) {
                tile = Wall(Tile(cx + box[0] + i, cy + box[1]));
                if (tile == 0 || i > 8)
                    break;
            }
            cx += i;
        }
    }
    if ((tile = Wall(Tile(cx + box[2] + 1, cy + box[3] - n))) != 0) {
        if (p->flags & 1)
            p->unk1 |= 8;
        else
            p->unk1 |= 4;
        if ((tile = Wall(Tile(cx + box[2], cy + box[3] - n))) != 0) {
            for (i = 1; ; i++) {
                tile = Wall(Tile(cx + box[2] - i, cy + box[3] - n));
                if (tile == 0 || i > 8)
                    break;
            }
            cx -= i;
        }
    } else if ((tile = Wall(Tile(cx + box[2] + 1, cy + box[1] + 1))) != 0) {
        if (p->flags & 1)
            p->unk1 |= 8;
        else
            p->unk1 |= 4;
        if ((tile = Wall(Tile(cx + box[2], cy + box[1]))) != 0) {
            for (i = 1; ; i++) {
                tile = Wall(Tile(cx + box[2] - i, cy + box[1]));
                if (tile == 0 || i > 8)
                    break;
            }
            cx -= i;
        }
    }

    if (!(p->unk1 & 1)) {
        s8 a = 0;
        s8 b = 0;

        if (!(p->flags & 0x60)) {
            n = 6;
            if (p->x < p->prevX || startX >= cx) {
                if ((tile = Floor(p, Tile(cx + box[2], cy + box[3] + 1 + n), cx + box[2], n + (prevCy + box[3]) - 5)) != 0) {
                    p->unk1 |= 1;
                    if ((tile = Floor(p, Tile(cx + box[2], cy + box[3] + n), cx + box[2], prevCy + box[3] + n - 6)) != 0) {
                        for (i = 1; ; i++) {
                            tile = Floor(p, Tile(cx + box[2], cy + box[3] - i + n), cx + box[2], prevCy + box[3] - i + n - 6);
                            if (tile == 0 || i > 8)
                                break;
                        }
                        a = i - n;
                    }
                }
            }
            if (p->x > p->prevX || startX <= cx) {
                if ((tile = Floor(p, Tile(cx + box[0], cy + box[3] + 1 + n), cx + box[0], n + (prevCy + box[3]) - 5)) != 0) {
                    p->unk1 |= 1;
                    if ((tile = Floor(p, Tile(cx + box[0], cy + box[3] + n), cx + box[0], prevCy + box[3] + n - 6)) != 0) {
                        for (i = 1; ; i++) {
                            tile = Floor(p, Tile(cx + box[0], cy + box[3] - i + n), cx + box[0], prevCy + box[3] - i + n - 6);
                            if (tile == 0 || i > 8)
                                break;
                        }
                        b = i - n;
                    }
                }
            }
            if (a != 0 && b != 0) {
                if (a < b)
                    cy -= b;
                else
                    cy -= a;
            } else {
                if (a != 0)
                    cy -= a;
                if (b != 0)
                    cy -= b;
            }
        }
    }

    p->x += (cx - startX) << 8;
    p->y += (cy - startY) << 8;
    if (p->flags & 0x100000) {
        if ((t = Tile((p->x >> 8) + p->unk68, (p->y >> 8) + p->unk6B + 1)) == 0
            && (t = Tile((p->x >> 8) + p->unk6A, (p->y >> 8) + p->unk6B + 1)) == 0)
            p->flags &= ~0x100000;
    }
    if (p->unk1 & 1)
        p->flags &= ~0x20;
    else if (!(p->flags & 0x40))
        p->flags |= 0x20;
}
