// SYMBOL __modsi3 0x08116C39
// SYMBOL _call_via_r1 0x08116A21
// SYMBOL gTbl 0x08A671D8
// SYMBOL gSlotMaskLo 0x02028B50
// SYMBOL gSlotMaskHi 0x02028140
// SYMBOL gEnts 0x02028150
// SYMBOL gRng 0x03006C50
// SYMBOL gInitTbl 0x08A43FAC

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct Spawner {
    u32 flags;
    s32 timer;
};

struct Ent {
    u8 f0;
    u8 f1;
    u16 f2;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u32 f8;
    u32 fc;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
    u32 f1c;
    u32 f20;
    u32 f24;
};

struct Obj {
    u8 pad0[0x88];
    u16 f88;
};

extern s16 gTbl[];
extern u32 gSlotMaskLo;
extern u32 gSlotMaskHi;
extern struct Ent gEnts[];
extern u32 gRng;
extern struct Obj *(*gInitTbl[])(struct Ent *);

void func_08104BB4(struct Spawner *p)
{
    struct Obj *obj;
    u8 i;

    if (!(p->flags & 2)) {
        if ((p->timer % gTbl[1]) != 0)
            return;

        obj = 0;
        for (i = 0; i < 64; i++) {
            if (i < 32) {
                if (!(gSlotMaskLo & (1 << i))) {
                    gSlotMaskLo |= (1 << i);
                    break;
                }
            } else {
                if (!(gSlotMaskHi & (1 << (i - 32)))) {
                    gSlotMaskHi |= (1 << (i - 32));
                    break;
                }
            }
        }
        if (i < 64) {
            gEnts[i].f0 = 0xFF;
            gEnts[i].f2 = 0xB3;
            gEnts[i].f4 = 0xFF;
            gEnts[i].f5 = 0;
            gEnts[i].f6 = 0;
            gEnts[i].f10 = 0;
            gEnts[i].f7 = 0;
            gEnts[i].f1c = 0;
            gEnts[i].f8 = ((gRng = gRng * 0x196225 + 0x3C6EF35F) & 0xFF) + 0x40;
            gEnts[i].fc = 0x50;
            gEnts[i].f14 = 0;
            gEnts[i].f16 = 0;
            gEnts[i].f18 = 0;
            gEnts[i].f1a = 0;
            gEnts[i].f20 = 0;
            gEnts[i].f24 = 0;
            obj = gInitTbl[0xB3](&gEnts[i]);
        }
        obj->f88 = 0x4C0;
    } else {
        if ((p->timer % gTbl[2]) != 0)
            return;

        obj = 0;
        for (i = 0; i < 64; i++) {
            if (i < 32) {
                if (!(gSlotMaskLo & (1 << i))) {
                    gSlotMaskLo |= (1 << i);
                    break;
                }
            } else {
                if (!(gSlotMaskHi & (1 << (i - 32)))) {
                    gSlotMaskHi |= (1 << (i - 32));
                    break;
                }
            }
        }
        if (i < 64) {
            gEnts[i].f0 = 0xFF;
            gEnts[i].f2 = 0xB3;
            gEnts[i].f4 = 0xFF;
            gEnts[i].f5 = 0;
            gEnts[i].f6 = 1;
            gEnts[i].f10 = 0;
            gEnts[i].f7 = 0;
            gEnts[i].f1c = 0;
            gEnts[i].f8 = ((gRng = gRng * 0x196225 + 0x3C6EF35F) & 0xFF) + 0x40;
            gEnts[i].fc = 0x50;
            gEnts[i].f14 = 0;
            gEnts[i].f16 = 0;
            gEnts[i].f18 = 0;
            gEnts[i].f1a = 0;
            gEnts[i].f20 = 0;
            gEnts[i].f24 = 0;
            obj = gInitTbl[0xB3](&gEnts[i]);
        }
        obj->f88 = 0x4C0;
    }
}
