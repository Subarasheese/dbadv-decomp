extern void bios_cpu_set(const void *source, void *destination, unsigned int control);

extern volatile unsigned short gVideoState;
extern volatile unsigned int gVideoWord0;
extern volatile unsigned int gVideoWord1;

enum { CPU_SET_FILL_32 = (1u << 24) | (1u << 26) };

void init_video_memory(void)
{
    unsigned int vram_zero;
    unsigned int palette_zero;

    gVideoState = 0x1140;
    gVideoWord0 = 0x0811855C;
    gVideoWord1 = 0x0882323C;

    vram_zero = 0;
    bios_cpu_set(&vram_zero, (void *)0x06000000, CPU_SET_FILL_32 | (0x18000 / 4));
    palette_zero = 0;
    bios_cpu_set(&palette_zero, (void *)0x05000000, CPU_SET_FILL_32 | (0x400 / 4));
}
