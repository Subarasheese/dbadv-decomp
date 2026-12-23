struct Obj5498
{
  unsigned char type;
  unsigned char pad1[7];
  unsigned int flags;
  unsigned char pad2[8];
  void (*cb)(struct Obj5498 *, struct Obj5498 *);
  unsigned char pad3[0x34];
  unsigned int arr4c[2];
  unsigned int arr54[2];
  unsigned char pad4[0x62];
  unsigned char field_be;
  unsigned char pad5[0x0E];
  unsigned char field_cd;
};
int func_08005498(struct Obj5498 *a, struct Obj5498 *b)
{
  int n0 = 0x1FDF8;
  int ia = 0;
  int ib = 0;
  if (a == b)
  {
    return 0;
  }
  if (a->flags & 0x40000)
  {
    if (b->flags & 0x20000)
    {
      return 0;
    }
  }
  if (a->flags & 0x10000000)
  {
    ia = 1;
  }
  if (b->flags & 0x10000000)
  {
    ib = 1;
  }
  if ((a->arr54[ia] & (n0 & (~(b->arr4c[ib] & (~7))))) == 0)
  {
    return 0;
  }
  if ((a->arr54[ia] & 7) < (b->arr4c[ib] & 7))
  {
    return 0;
  }
  if ((!(a->arr54[ia] & 0x20000)) || (b->arr54[ib] & 0x20))
  {
    a->flags = a->flags | 0x80000;
  }
  if (b->cb != 0)
  {
    b->cb(b, a);
  }
  if (((((short) a->type) <= 1) && (a->arr54[ia] & 0x20000000)) && (!(b->arr4c[ib] & 0x20000000)))
  {
    switch (a->type)
    {
      case 0:
        a->field_cd = 5;
        break;

      case 1:
        a->field_be = 5;
        break;

    }

  }
  if (a->arr54[ia] & 0x40000000)
  {
    return 0;
  }
  return 1;
}

