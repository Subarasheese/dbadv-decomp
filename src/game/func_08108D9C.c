typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
struct S
{
  u32 flags;
  u32 pad4;
  void (*fn)();
  u16 w0c;
  u8 pad0e[10];
  s32 f18;
  s32 f1c;
  s32 f20;
  u8 pad24[4];
  s32 f28;
  u8 pad2c[0x2c];
  u16 f58;
  s16 f5a;
  s16 f5c;
  u8 f5e;
};
extern int func_08116AF0(int, int);
extern int func_08116A58(int, int);
extern void func_08108F10();
extern s16 gSinTable[];
extern u16 gTimerTable[];
extern u32 gRng;
void func_08108D9C(struct S *p)
{
  unsigned short n1 = 0x20;
  unsigned int n0;
  char n3;
  register s32 v;
  register short tmp0;
  short tmp1;
  unsigned int tmp2;
  n3 = 7;
  p->f58 = func_08116AF0(p->f58 + 1, 0xb4);
  n0 = 0x200;
  tmp0 = gSinTable[func_08116A58(p->f58 << 10, 0xb4)];
  p->f1c = 0x3e0000 + (12 * tmp0);
  p->f5a = 1 + p->f5a;
  tmp1 = p->f5c;
  if (p->f5a >= tmp1)
  {
    tmp2 = p->f5e;
    p->f5e = (tmp2 + 1) & 7;
    p->f5a = 0;
    p->f5c = gTimerTable[p->f5e];
    switch (p->f5e)
    {
      case 1:
        p->f28 = -0x180;
        break;

      case 7:
        p->f28 = -0xc0;
        break;

      case 2:

      case 6:
        p->f28 = 0;
        gRng = (gRng * 0x196225) + 0x3C6EF35F;
        v = p->f5c;
        p->f5c = (v - n3) + (0xf & gRng);
        break;

      case 3:
        p->f28 = 0xc0;
        break;

      case 5:
        p->f28 = 0x180;
        break;

      case 0:

      case 4:
        p->f28 = 0;
        p->f20 = 0;
        gRng = (gRng * 0x196225) + 0x3C6EF35F;
        v = p->f5c;
        p->f5c = (v - n0) + (0x3ff & gRng);
        break;

    }

  }
  p->f20 = p->f20 + p->f28;
  p->f18 += p->f20;
  if (n1 & p->flags)
  {
    if (0 < p->f20)
      p->f28 = -0x200;
    else
      if (0 > p->f20)
      p->f28 = 0x200;
    p->w0c = 0;
    p->fn = func_08108F10;
  }
}

