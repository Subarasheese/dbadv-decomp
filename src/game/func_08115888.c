typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

struct EepromConfig {
    u32 size;
    u16 maxBlocks;
    u16 waitcnt;
    u8 addressWidth;
};

extern const struct EepromConfig *gEepromConfig;
extern void func_08115744(u16 *src, u16 *dst, u16 count);

#define REG_VCOUNT (*(vu16 *)0x04000006)
#define EEPROM_ADDR ((vu16 *)0x0D000000)

u16 func_08115888(u16 address, const u16 *data, u8 wait)
{
    u16 buffer[0x52];
    vu16 status;
    vu16 prevVcount;
    vu16 vcount;
    volatile u32 elapsed;
    u16 *dst;
    u8 i, j;
    u16 val;
    u16 ret;
    u32 tmp;

    if (address >= gEepromConfig->maxBlocks)
        return 0x80FF;

    tmp = gEepromConfig->addressWidth;
    dst = (u16 *)(tmp * 2 + (u32)buffer) + 0x42;
    *dst-- = 0;

    for (i = 0; i < 4; i++) {
        val = *data++;
        for (j = 0; j < 16; j++) {
            *dst-- = val;
            val >>= 1;
        }
    }

    for (i = 0; i < gEepromConfig->addressWidth; i++) {
        *dst-- = address;
        address >>= 1;
    }

    *dst-- = 0;
    *dst = 1;

    func_08115744(buffer, (u16 *)0x0D000000, gEepromConfig->addressWidth + 0x43);

    ret = 0;
    status = 0;
    prevVcount = REG_VCOUNT;
    elapsed = 0;

    while (1) {
        if (status == 0 && (*EEPROM_ADDR & 1)) {
            status++;
            if (!wait)
                break;
        }
        vcount = REG_VCOUNT;
        if (vcount != prevVcount) {
            if (vcount > prevVcount) {
                elapsed += vcount - prevVcount;
            } else {
                elapsed += vcount + (228 - prevVcount);
            }
            if (elapsed > 0x88) {
                if (status == 0 && !(*EEPROM_ADDR & 1)) {
                    ret = 0xC001;
                }
                break;
            }
            prevVcount = vcount;
        }
    }

    return ret;
}
