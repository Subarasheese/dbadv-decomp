// SYMBOL gLink 0x03000870
// SYMBOL gUnk_0300087C 0x0300087C
// SYMBOL gUnk_03000880 0x03000880
// SYMBOL gLinkState 0x03006FE0
// SYMBOL gHandshakeTable 0x08D271D8

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef volatile u32 vu32;
typedef volatile u16 vu16;

struct LinkData {
    u8 role;
    u8 pad1;
    u16 step;
    u16 tx;
    u16 expected;
    u16 pad8;
    u16 done;
};

extern struct LinkData gLink;
extern u32 gUnk_0300087C;
extern u32 gUnk_03000880;
extern u8 gLinkState;
extern const u16 gHandshakeTable[];

extern int func_0811509C(u8);
extern u32 func_08115144(u8);
extern void func_08115A88(const void *, void *, u32);

#define REG_TM3CNT_L (*(vu16 *)0x0400010C)
#define REG_TM3CNT_H (*(vu16 *)0x0400010E)
#define REG_SIODATA32 (*(vu32 *)0x04000120)
#define REG_SIOCNT (*(vu16 *)0x04000128)
#define REG_IE (*(vu16 *)0x04000200)
#define REG_IME (*(vu16 *)0x04000208)

void func_08114E6C(void)
{
    gUnk_03000880 = REG_SIODATA32;
    REG_TM3CNT_H = 0;
    REG_TM3CNT_L = 0x8000;

    switch (gLinkState) {
    case 0: {
        u32 data = REG_SIODATA32;
        u32 a = (data << (gLink.role << 4)) >> 16;
        data = (data << ((1 - gLink.role) << 4)) >> 16;

        if (gLink.done == 0) {
            if ((u16)a == gLink.expected) {
                if (gLink.step <= 3) {
                    if ((u16)a == (u16)~gLink.tx && (u16)data == (u16)~gLink.expected) {
                        gLink.step++;
                    }
                } else {
                    gLink.done = data;
                    if (data == 0x8002) {
                        gLinkState = 1;
                        gUnk_0300087C = func_08115144(1);
                        REG_SIODATA32 = gUnk_0300087C;
                        gLink.step = 0;
                        break;
                    }
                    gLink.done = 0;
                    gLink.step = 0;
                }
            } else {
                gLink.step = 0;
            }
        }

        {
            u16 tx;
            if (gLink.step <= 3)
                tx = *((int)gLink.step + gHandshakeTable);
            else
                tx = 0x8000;
            gLink.tx = tx;
        }
        gLink.expected = ~data;
        REG_SIODATA32 = (gLink.tx << ((1 - gLink.role) << 4)) + (gLink.expected << (gLink.role << 4));
        break;
    }
    case 1:
        if (func_0811509C(gLinkState) != 0) {
            vu32 zero;
            gLink.step = 0;
            zero = 0;
            func_08115A88((const void *)&zero, &gLink, 0x05000003);
            gLinkState = 0;
        } else {
            gLinkState = 2;
        }
        gUnk_0300087C = func_08115144(gLinkState);
        REG_SIODATA32 = gUnk_0300087C;
        break;
    case 2:
        if (func_0811509C(gLinkState) != 0) {
            vu32 zero;
            gLink.step = 0;
            zero = 0;
            func_08115A88((const void *)&zero, &gLink, 0x05000003);
            gLinkState = 0;
        } else {
            gLinkState = 3;
        }
        gUnk_0300087C = func_08115144(gLinkState);
        REG_SIODATA32 = gUnk_0300087C;
        break;
    case 3:
        if (func_0811509C(gLinkState) != 0) {
            vu32 zero;
            gLink.step = 0;
            zero = 0;
            func_08115A88((const void *)&zero, &gLink, 0x05000003);
            gLinkState = 0;
        }
        gUnk_0300087C = func_08115144(gLinkState);
        REG_SIODATA32 = gUnk_0300087C;
        break;
    case 4:
    case 5:
    default:
        REG_IME = 0;
        REG_IE &= 0xFF7F;
        REG_IME = 1;
        return;
    }

    REG_SIOCNT |= 0x80;
    REG_TM3CNT_H = 0xC1;
}
