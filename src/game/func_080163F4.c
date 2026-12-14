typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
struct Src
{
  u8 pad0[0x90];
  u8 b90;
  u8 pad1[0xa4 - 0x91];
  u16 h_a4;
  u8 pad2[0xca - 0xa6];
  u8 bca;
  u8 pad3[2];
  u8 bcd;
};
struct Obj
{
  u8 pad0[8];
  u32 flags;
  u8 pad1[0x60 - 0xc];
  struct Src *src;
  u8 pad2[0x74 - 0x64];
  u32 v74;
  u8 pad3[0x80 - 0x78];
  u16 h80;
  u8 pad4[0x8e - 0x82];
  u8 b8e;
  u8 b8f;
  u8 b90;
};
void func_080163F4(struct Obj *o)
{
  struct Src *s = o->src;
  int t;
  t = s->bca;
  if (t != 8)
  {
    o->flags |= 0x8000;
    o->flags |= 0x400;
    o->flags |= 0x200;
    return;
  }
  o->b90 = s->b90;
  if (s->bcd != 0)
    o->flags = o->flags | t;
  switch ((s16) (s->h_a4 - 0x10))
  {
    case 0:
      o->h80 = 0x83;
      o->b8e = 0x18;
      break;

    case 2:
      o->h80 = 0x83;
      o->b8e = 0x1b;
      break;

    case 4:

    case 5:
      o->h80 = 0x83;
      o->b8e = 0xb;
      break;

    case 6:
      o->h80 = 0x83;
      o->b8e = 0xc;
      break;

    case 7:
      o->h80 = 0x83;
      o->b8e = 0xd;
      break;

    case 8:
      o->h80 = 0x83;
      o->b8e = 0xe;
      break;

    default:
      o->h80 = 0;
      o->b8e = 0;
      break;

  }

  if ((o->h80 == 0) && (o->b8e == 0))
  {
    o->flags |= 0x400;
    o->b8f = 0xff;
  }
  else
  {
    o->flags &= ~0x400;
    o->v74 = 0x06010600;
  }
}

