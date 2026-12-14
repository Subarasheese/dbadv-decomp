extern unsigned int func_08115874(unsigned int, unsigned int);
extern unsigned int func_081159E8(unsigned int, unsigned int);
unsigned int func_08115A40(unsigned int r0, unsigned int r1, unsigned int r2, unsigned int r3)
{
  unsigned int r4;
  unsigned int r5;
  unsigned int r6;
  r5 = r1;
  r0 = r0 << 16u;
  r4 = r0 >> 16u;
  r6 = 0x0u;
  for (;; r6 = ((r6 + 0x1u) << 24u) >> 24u)
  {
    if (r6 > 0x2u)
      break;
    r0 = func_08115874(r4, r5);
    r0 = r0 << 16u;
    r2 = r0 >> 16u;
    if (r2 != 0x0u)
      continue;
    r0 = func_081159E8(r4, r5);
    r0 = r0 << 16u;
    r2 = r0 >> 16u;
    if (r2 == 0x0u)
      break;
  }

  return r2;
}

