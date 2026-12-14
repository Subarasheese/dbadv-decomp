typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct E
{
  u8 p0[4];
  int f4;
  u8 p8;
  u8 f9;
} E;
typedef struct S
{
  u8 type;
  u8 pad1[3];
  u16 f4;
  u8 pad2[2];
  u32 flags;
  u8 pad3[4];
  u32 f10;
  u8 pad4[0x8];
  int f1c;
  u8 pad5[0x86];
  u8 a6;
  u8 a7;
  u8 pad6[0x14];
  u8 bc;
  u8 bd;
  u8 pad7[0x16];
  struct S *d4;
} S;
extern void func_0805ED00(S *a, int b, int c);
extern void func_08072630(S *a);
extern void func_0810ADB8(int a);
extern u32 gRng;
extern E *gTable[];
extern u8 gBase[];
extern u32 gFlags[];
void func_080727D0(S *s)
{
  int n0;
  short tmp1;
  func_0805ED00(s, 9, 0x08072921);
  n0 = 0x644;
  if (s->d4->f1c > s->f1c)
    s->flags &= ~1;
  else
    s->flags = 1 | s->flags;
  func_08072630(s);
  if (s->type != 1)
  {
    l12:
    s->f4 = 12;

  }
  else
  {
    switch (s->a6)
    {
      case 0:
        goto l12;

      case 1:
        s->f4 = 8;
        break;

      case 2:
        s->f4 = 4;
        break;

      default:
        s->f4 = 2;
        break;

    }

  }
  gRng = 0x3C6EF35F + (gRng * 0x196225);
  s->bc = (gRng >> 16) & 1;
  if ((0 == s->a7) && (s->a6 != 0))
  {
    register unsigned char v;
    gRng = (gRng * 0x196225) + 0x3C6EF35F;
    if ((gRng >> 16) <= 0x5554)
      v = 0;
    else
      if (0xAAA9 >= (gRng >> 16))
      v = 1;
    else
      v = 2;
    s->bd = v;
    tmp1 = s->a6;
    if (0 != tmp1)
    {
      gRng = (gRng * 0x196225) + 0x3C6EF35F;
      if ((gRng >> 16) & 1)
        s->f10 = 0x08072B15;
    }
  }
  if (gTable[*((u16 *) (n0 + gBase))]->f4 >= 0)
  {
    if ((*((*((u16 *) (n0 + gBase))) + gTable))->f9 > (*(2 + (*((u8 **) (gBase + 0x640))))))
      return;
  }
  if (((*((u16 *) (n0 + gBase))) != 0) && (gFlags[1] & 0x400))
    return;
  func_0810ADB8(0xC8);
}

