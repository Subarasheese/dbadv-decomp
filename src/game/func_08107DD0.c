extern unsigned short gBufferA[];
extern unsigned short gBufferB[];
extern unsigned int gFlags;
extern unsigned short gScroll[3];
extern void *gScreen;
extern unsigned char gFrameNext;
extern unsigned char gFrame;
extern unsigned char gPending;
extern unsigned char gModeCopy;
extern unsigned char gMode;

extern void bios_cpu_set(const void *src, void *dst, unsigned int control);
extern void func_0810D894(void *screen);
extern void func_0810DBF8(int a, int b);
extern void func_080F28B0(int a);

#define CpuFill16(value, dest, control) \
    { volatile unsigned short tmp = (volatile unsigned short)(value); bios_cpu_set((void *)&tmp, dest, control); }

void func_08107DD0(void)
{
    CpuFill16(0, gBufferA, 0x01000100);
    CpuFill16(0, gBufferB, 0x01000100);
    gFlags |= 3;
    gScroll[0] = 0;
    gScroll[1] = 0;
    gScroll[2] = 0;
    func_0810D894(gScreen);
    func_0810DBF8(0, 0xFFFF);
    gFrameNext = gFrame;
    gPending = 0;
    gModeCopy = gMode;
    CpuFill16(0, (void *)0x06000000, 0x0100C000);
    func_080F28B0(0);
}
