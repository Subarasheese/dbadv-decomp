extern unsigned int func_080FAD24(unsigned int);
void func_080FAF18(unsigned int r0, unsigned int r1, unsigned int r2, unsigned int r3)
{
  unsigned short tmp1;
  register unsigned int r4;
  r2 = *((unsigned int *) 0x3003B40u);
  if ((0x10u & (*((unsigned short *) ((unsigned int) (18u + r2))))) == 0x0u)
  {
    goto L_080FAF38;
  }
  r0 = (0x80u << 18u) + ((*((unsigned short *) (6u + r2))) << 2u);
  goto L_080FAF40;
  L_080FAF38:
  ;

  r0 = *((unsigned short *) (r2 + 6u));
  r0 = (0xC0u << 18u) + ((unsigned short) r0);
  L_080FAF40:
  r4 = r0;

  if ((*((unsigned char *) (r4 + 22u))) > 0x1u)
  {
    goto L_080FAF4E;
  }
  r0 = 0x84u << 8u;
  goto L_080FAF52;
  L_080FAF4E:
  ;

  tmp1 = 8u;
  r0 = 0x8Cu << tmp1;
  L_080FAF52:
  *((unsigned int *) (32u + r4)) = r0;

  if (0x0u == (0x1u & (*((unsigned char *) (r4 + 22u)))))
  {
    goto L_080FAF64;
  }
  r0 = 0xB4u;
  r0 = r0 << 9u;
  goto L_080FAF66;
  L_080FAF64:
  r0 = 0xFFFF8800u;

  L_080FAF66:
  *((unsigned int *) (28u + r4)) = r0;

  *((unsigned int *) (40u + r4)) = *((unsigned int *) (r4 + 36u));
  r0 = func_080FAD24(r4);
  *((unsigned char *) (r4 + 23u)) = *((unsigned char *) (*((unsigned int *) (4u + r4))));
  *((unsigned int *) ((*((unsigned int *) 0x3003B40u)) + 8u)) = 0x80FAF95u;
  return;
}

