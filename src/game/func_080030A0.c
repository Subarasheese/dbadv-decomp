extern unsigned int func_08002328(void);
void func_080030A0(unsigned int r0, unsigned int r1, unsigned int r2, unsigned int r3)
{
  unsigned int r4;
  unsigned int r5;
  r4 = 0x0u;
  goto L_080030AC;
  L_080030A6:
  ;

  r4 = ((r4 + 0x1u) << 24u) >> 24u;
  L_080030AC:
  ;

  if (r4 > 0x2u)
    goto L_080030C2;
  r5 = 0x2029F30u;
  *((unsigned char *) (r5 + 3u)) = r4;
  r0 = func_08002328();
  if (r0 != 0x0u)
    goto L_080030C2;
  if (r4 != 0x2u)
    goto L_080030A6;
  *((unsigned char *) (r5 + 8u)) = r4;
  L_080030C2:
  ;

  return;
}

