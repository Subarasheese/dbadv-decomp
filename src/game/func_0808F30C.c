typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
struct S
{
  u8 pad0[4];
  s16 f4;
  u8 pad6[2];
  u32 f8;
  u32 fc;
  u8 pad10[0x1c];
  s16 f2c;
  s16 f2e;
  u8 pad30[0x54];
  s16 f84;
  s16 f86;
  u8 pad88[0x1d];
  u8 fa5;
};
extern void func_080909B4(struct S *);
extern void func_0808F4EC(struct S *);
extern u32 gRng;
void func_0808F30C(struct S *p)
{
  signed char r;
  if (p->fa5 != 0x10)
  {
    return;
  }
  if (p->f86 > 0x40)
  {
    p->f2e = 0;
  }
  if (((short) p->f84) <= 0x7b)
  {
    if (1 & p->f8)
    {
      p->f2c -= 0x20;
      if ((-0x120) > p->f2c)
      {
        p->f2c = -0x120;
      }
      else
        if (p->f2c > 0x120)
      {
        p->f2c = 0x120;
      }
    }
    else
    {
      p->f2c = p->f2c + 0x20;
      if (0x120 < p->f2c)
      {
        p->f2c = 0x120;
      }
      else
        if ((-0x120) > p->f2c)
      {
        p->f2c = -0x120;
      }
    }
  }
  else
    if (0x8c < p->f84)
  {
    if (p->f8 & 1)
    {
      p->f2c = p->f2c + ((unsigned int) 0x20);
      if (p->f2c < (-0x120))
      {
        p->f2c = -0x120;
      }
      else
        if (0x120 < p->f2c)
      {
        p->f2c = 0x120;
      }
    }
    else
    {
      p->f2c = p->f2c - 0x20;
      if (0x120 < p->f2c)
      {
        p->f2c = 0x120;
      }
      else
        if ((-0x120) > p->f2c)
      {
        p->f2c = -0x120;
      }
    }
  }
  else
  {
    if (0 > p->f2c)
    {
      p->f2c += 0x40;
      if (p->f2c > 0)
      {
        p->f2c = 0;
      }
    }
    else
    {
      p->f2c -= 0x40;
      if (p->f2c < 0)
      {
        p->f2c = 0;
      }
    }
  }
  if (p->f84 <= 0x37)
  {
    if (1 & p->f8)
    {
      p->f2c -= 0x20;
      if ((-0x120) > p->f2c)
      {
        p->f2c = -0x120;
      }
      else
        if (p->f2c > 0x120)
      {
        p->f2c = 0x120;
      }
    }
    else
    {
      p->f2c = p->f2c + 0x20;
      if (p->f2c > ((int) 0x120))
      {
        p->f2c = 0x120;
      }
      else
        if (p->f2c < (-0x120))
      {
        p->f2c = -0x120;
      }
    }
  }
  else
    if (p->f84 > 0x48)
  {
    if (p->f8 & 1)
    {
      p->f2c = 0x20 + p->f2c;
      if ((-0x120) > p->f2c)
      {
        p->f2c = -0x120;
      }
      else
        if (0x120 < p->f2c)
      {
        p->f2c = 0x120;
      }
    }
    else
    {
      p->f2c = p->f2c - 0x20;
      if (0x120 < p->f2c)
      {
        p->f2c = 0x120;
      }
      else
        if (p->f2c < (-0x120))
      {
        p->f2c = -0x120;
      }
    }
  }
  else
  {
    if (0 > p->f2c)
    {
      p->f2c = p->f2c + 0x40;
      if (0 < p->f2c)
      {
        p->f2c = 0;
      }
    }
    else
    {
      p->f2c = p->f2c - 0x40;
      if (0 > p->f2c)
      {
        p->f2c = 0;
      }
    }
  }
  if ((((u16) (p->f84 - 0x21)) <= 0xae) && (0 > (--p->f4)))
  {
    p->f2c = 0;
    p->f2e = 0;
    gRng = 0x3C6EF35F + (0x196225 * gRng);
    r = 0xf & (gRng >> ((int) 16));
    if (p->fc & 0x20000000)
    {
      if ((r << 24) <= (9 * 16777216))
      {
        func_080909B4(p);
      }
      else
      {
        func_0808F4EC(p);
      }
    }
    else
    {
      if ((9 << 24) >= ((int) (r << 24)))
      {
        func_0808F4EC(p);
      }
      else
      {
        func_080909B4(p);
      }
    }
  }
}

