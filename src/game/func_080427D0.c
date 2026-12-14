extern void func_0800CF78(int);
struct B
{
  int p0;
  int p4;
  int p8;
  int fc;
  char pad[0xc];
  int f1c;
  int f20;
};
struct A
{
  short f0;
  short f2;
  short f4;
  short f6;
  unsigned int f8;
  char pad0[0x10];
  int f1c;
  int f20;
  char pad1[0x8];
  unsigned short f2c;
  short f2e;
  char pad2[0xb];
  signed char f3b;
  char pad3[0x24];
  struct B *f60;
  char pad4[0x38];
  unsigned int f9c;
  unsigned char fa0;
  unsigned char fa1;
  unsigned char fa2;
  unsigned char fa3;
  char pad5[0x1a];
  unsigned char fbe;
  char pad6[0x2f];
  unsigned char fee;
  char pad7[0x2f];
  unsigned char f11e;
  char pad8[0x15];
  short f134;
  short f136;
};
void func_080427D0(struct A *a)
{
  struct B *o = a->f60;
  struct A *b = a;
  short lo;
  unsigned short hi;
  unsigned int f;
  if ((o == 0) || ((o->fc & 0x100) == 0))
  {
    f = a->f8 | 0x8000;
    a->f8 = f | 0x400;
    return;
  }
  if ((b->fbe == 3) && ((f = a->f8) & 2))
  {
    f |= 0x8000;
    f |= 0x400;
    a->f8 = f;
    return;
  }
  if (a->f4 > 1)
  {
    if (a->f4 >= (a->f6 + 8))
    {
      a->f8 &= ~2;
      b->fbe = 3;
      b->fee = 4;
      b->f11e = 5;
      a->f8 &= ~4;
    }
    if (a->f4 > 1)
    {
      unsigned short n = b->f134;
      if ((b->f134 <= 7) && ((!(a->f4 & 1)) || (a->f3b <= 1)))
      {
        b->f134 = n + 1;
        lo = (-16) - ((n + 1) * 16);
        hi = ((n + 1) * 16) - 16;
        if (((int) (lo << 16)) < ((-125) << 16))
          lo = 0xFF83;
        if (((short) hi) > 125)
          hi = 125;
        if (((short) lo) < ((short) hi))
        {
          a->fa0 = lo;
          a->fa2 = hi;
        }
        else
        {
          a->fa0 = hi;
          a->fa2 = lo;
        }
        a->fa1 = 0xF0;
        a->fa3 = 0x10;
        a->f9c = 0;
      }
    }
  }
  b->f136 = (o->f1c >> 8) + a->f2c;
  a->f20 = o->f20 + (a->f2e << 8);
  if (1 & a->f8)
    a->f1c = (b->f136 - ((b->f134 + 1) * 16)) << 8;
  else
    a->f1c = (b->f136 + ((b->f134 + 1) * 16)) << 8;
  a->f4++;
  if ((a->f4 & 7) == 0)
  {
    if (a->f3b > 2)
    {
      func_0800CF78(4);
    }
    else
    {
      func_0800CF78(3);
      if (b->fbe == 0x16)
        return;
    }
    a->f8 &= 0xFFFBFFFF;
  }
}

