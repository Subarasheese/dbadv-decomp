typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned char vu8;

#define REG_SIOMULTI0 (*(vu16 *)0x4000120)
#define REG_SIOMULTI1 (*(vu16 *)0x4000122)
#define REG_SIOMULTI2 (*(vu16 *)0x4000124)
#define REG_SIOMULTI3 (*(vu16 *)0x4000126)
#define REG_SIOCNT    (*(vu16 *)0x4000128)
#define REG_SIOCNT_L8 (*(vu8 *)0x4000128)

u32 func_080F3D64(void)
{
    u16 m2, m3;

    m2 = REG_SIOMULTI2;
    if (m2 != 0xFFFF)
        return 0;
    m3 = REG_SIOMULTI3;
    if (m3 != m2)
        return 0;
    if (REG_SIOCNT_L8 & 0x30) {
        if (REG_SIOMULTI0 == m3)
            return 0;
    } else {
        if (REG_SIOMULTI1 == m3)
            return 0;
    }
    if ((REG_SIOCNT >> 6) & 1)
        return 0;
    return 1;
}
