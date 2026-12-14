extern unsigned int gRng;
extern int func_08005A58(void *, void *, int, int, int, int);
extern void func_0806A03C(void *);
extern void func_0806A1F0(void *, int);
extern void func_0806A728(void *);
extern void func_0806AC6C(void *, int);
extern void func_0806ACC0(void *, int);
typedef struct Obj
{
  unsigned char pad0[8];
  unsigned int flags;
  unsigned int f12;
  unsigned char pad10[12];
  int x;
  unsigned char pad20[0x1b];
  signed char cnt;
  unsigned char pad3c[0x84 - 0x3c];
  unsigned short id;
  unsigned char pad86[0xa6 - 0x86];
  unsigned char a6;
  unsigned char pada7[0xd4 - 0xa7];
  struct Obj *other;
} Obj;
void func_08069EDC(Obj *t)
{
  unsigned char *p;
  int r6;
  int r7;
  int x;
  int d;
  int one;
  char tmp0;
  gRng = (gRng * 0x196225) + 0x3C6EF35F;
  r6 = gRng >> 16;
  r6 &= 0xf;
  one = 1;
  r7 = 1;
  if (t->other->x > t->x)
    t->flags &= ~1;
  else
    t->flags |= one;
  if (((unsigned short) (t->id - 0x21)) <= 0xae)
  {
    d = t->x - t->other->x;
    if (d >= 0)
    {
      if (d <= 0x47ff)
        goto L76;
    }
    else
    {
      if ((t->other->x - t->x) <= 0x47ff)
        goto L76;
    }
    t->cnt++;
    if (t->cnt > 0x10)
    {
      L76:
      t->f12 |= 0x10000000;

      func_0806A03C(t);
      return;
    }
  }
  p = &t->a6;
  tmp0 = *p;
  if (((tmp0 != 0) || ((gRng = (gRng * 0x196225) + 0x3C6EF35F, (gRng >> 16) & 1))) && ((short) func_08005A58(t->other, t, -8, -0x18, 0x30, 0x30)))
  {
    r7 = 4;
    if (*p)
      r7 = 6;
  }
  x = (signed char) r6;
  x = (signed char) (x - r7);
  if (x < 0)
  {
    func_0806A728(t);
    return;
  }
  x = (signed char) (x - one);
  if (x < 0)
  {
    func_0806A1F0(t, one);
    return;
  }
  x = (signed char) (x - 10);
  if (x < 0)
  {
    func_0806AC6C(t, 3);
    return;
  }
  if (((x - 4) << 24) < 0)
  {
    func_0806ACC0(t, 0);
  }
}

