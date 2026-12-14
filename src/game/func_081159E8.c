extern unsigned int func_081157C4(unsigned int, unsigned int);
unsigned int func_081159E8(unsigned int r0, unsigned int r1, unsigned int r2, unsigned int r3)
{
  unsigned int r4;
  unsigned int r5;
  volatile unsigned int frame[2];
  r4 = r1;
  r0 = r0 << 16u;
  r1 = r0 >> 16u;
  r5 = 0x0u;
  if (r1 < (*((unsigned short *) ((*((unsigned int *) 0x3006FE4u)) + 4u))))
    goto L_08115A0C;
  r0 = 0x80FFu;
  goto L_08115A36;
  L_08115A0C:
  ;

  r0 = func_081157C4(r1, (unsigned int) (&frame[0]));
  r2 = (unsigned int) (&frame[0]);
  r3 = 0x0u;
  goto L_08115A24;
  L_08115A1A:
  ;

  r3 = ((r3 + 0x1u) << 24u) >> 24u;
  if (r3 > 0x3u)
    goto L_08115A34;
  L_08115A24:
  r1 = *((unsigned short *) r4);

  r0 = *((unsigned short *) r2);
  r2 = r2 + 0x2u;
  r4 = r4 + 0x2u;
  if (r1 == r0)
    goto L_08115A1A;
  r5 = 0x80u << 8u;
  L_08115A34:
  r0 = r5;

  L_08115A36:
  ;

  return r0;
}

