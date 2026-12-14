extern unsigned int func_080FB6C4(unsigned int);
extern unsigned int func_080FBE30(unsigned int);
void func_080FB898(unsigned int r0, unsigned int r1, unsigned int r2, unsigned int r3)
{
  unsigned int r4;
  r2 = *((unsigned int *) 0x3003B40u);
  if ((0x10u & (*((unsigned short *) (r2 + 18u)))) == 0x0u)
    goto L_080FB8B8;
  r0 = ((*((unsigned short *) (r2 + 6u))) << 2u) + (0x80u << 18u);
  goto L_080FB8C0;
  L_080FB8B8:
  ;

  r0 = (*((unsigned short *) (r2 + 6u))) + (0xC0u << 18u);
  L_080FB8C0:
  r4 = r0;

  r0 = *((unsigned char *) (r4 + 9u));
  if (r0 != 0x0u)
    goto L_080FB8D6;
  r0 = func_080FB6C4(r4);
  *((unsigned char *) (r4 + 9u)) = (*((unsigned char *) (r4 + 9u))) + 0x1u;
  goto L_080FB8F2;
  L_080FB8D6:
  ;

  if (r0 != 0x1u)
    goto L_080FB8F2;
  r0 = func_080FB6C4(r4);
  r0 = func_080FBE30(r4);
  *((unsigned char *) (r4 + 9u)) = 0x0u;
  *((unsigned int *) ((*((unsigned int *) 0x3003B40u)) + 8u)) = 0x80FBDDDu;
  L_080FB8F2:
  ;

  return;
}

