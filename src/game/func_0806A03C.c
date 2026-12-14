typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;
struct B
{
  u8 pad[0x1c];
  s32 x;
};
struct A
{
  u8 p0;
  u8 f1;
  u8 p2[6];
  u32 flags;
  u8 p3[0x10];
  s32 x;
  u8 p4[0xa6 - 0x20];
  u8 f_a6;
  u8 p5[0xd4 - 0xa7];
  struct B *o;
};
extern u32 gRng;
extern s32 func_08005A58(struct B *, struct A *, s32, s32, s32, s32);
extern void func_0806A728(struct A *);
extern void func_0806A1F0(struct A *);
extern void func_0806AC6C(struct A *, s32);
extern void func_0806ACC0(struct A *, s32);
extern void func_0806A994(struct A *);
void func_0806A03C(struct A *p)
{
  short n0 = 0;
  s8 r;
  s32 d;
  s32 a;
  s32 c;
  s32 b;
  s32 e;
  s32 f;
  signed char g;
  s32 h;
  s32 t;
  s32 y;
  s32 x;
  gRng = (gRng * 0x196225) + 0x3C6EF35F;
  r = (gRng >> 16) & ((short) 15);
  y = p->o->x;
  x = p->x;
  d = y - x;
  if (d < 0)
    d = x - y;
  f = 4;
  if (y > x)
    p->flags &= ~1;
  else
    p->flags |= 1;
  if (d <= 0x2FFF)
  {
    a = 3;
    b = 0;
    c = 2;
    f = 1;
    g = 1;
    e = 3;
    h = 5;
    t = 1;
    if (p->f1 & 8)
    {
      e = h;
      c = 0;
    }
  }
  else
    if (d <= 0x47FF)
  {
    a = 4;
    b = 1;
    c = 1;
    g = 2;
    f = 3;
    e = 4;
    h = 1;
    t = 0;
  }
  else
  {
    a = 1;
    b = 5;
    c = 0;
    g = 4;
    e = 4;
    h = 1;
    t = 1;
  }
  if (func_08005A58(p->o, p, -8, -0x18, 0x30, 0x30) << 16)
  {
    h = 6;
    if (p->f_a6)
      h = 8;
  }
  {
    r -= h;
    if (r < 0)
    {
      func_0806A728(p);
      return;
    }
    r = r - a;
    if (r < 0)
    {
      func_0806A1F0(p);
      return;
    }
    r = r - b;
    if (r < 0)
    {
      func_0806AC6C(p, 3);
      return;
    }
    r = r - c;
    if (r < 0)
    {
      func_0806AC6C(p, -3);
      return;
    }
    r = r - g;
    if (r < n0)
    {
      func_0806ACC0(p, 0);
      return;
    }
    r = r - e;
    if (r < 0)
    {
      func_0806ACC0(p, 1);
      return;
    }
    r -= f;
    if (r < 0)
    {
      func_0806ACC0(p, 2);
      return;
    }
    r = r - t;
    if (r < 0)
      func_0806A994(p);
  }
}

