extern unsigned int func_080015D0(void);
extern unsigned int func_080016AC(unsigned int);
extern unsigned int func_080017A0(void);
extern unsigned int func_08001D00(unsigned int);
extern unsigned int func_08002100(void);
unsigned int func_08001538(unsigned int r0, unsigned int r1, unsigned int r2, unsigned int r3)
{
  unsigned int n0;
  register int r5;
  unsigned int r4;
  unsigned int r6;
  unsigned int r8;
  unsigned int r7;
  volatile unsigned int frame[1];
  register int tmp0;
  register int tmp1;
  short tmp2;
  unsigned int tmp3;
  n0 = 0;
  r5 = 0x0u;
  r8 = r5;
  r7 = 0x0u;
  r0 = func_080016AC(frame);
  r6 = r0;
  tmp3 = frame[n0];
  if (0x9547424Cu == tmp3)
  {
    goto L_0800159C;
  }
  r0 = func_080015D0();
  r7 = r0;
  r0 = func_080017A0();
  r8 = r0;
  r0 = func_08001D00(0x2u);
  r4 = 0x2029F30u;
  tmp0 = 3u + r4;
  tmp1 = r4 + 28u;
  *((unsigned char *) tmp1) = r5;
  *((unsigned char *) tmp0) = 0x2u;
  r0 = func_08002100();
  r0 = func_08001D00(0x1u);
  *((unsigned char *) (28u + r4)) = r5;
  *((unsigned char *) (r4 + 3u)) = 0x1u;
  r0 = func_08002100();
  r0 = func_08001D00(0x0u);
  *((unsigned char *) tmp1) = r5;
  *((unsigned char *) tmp0) = r5;
  r0 = func_08002100();
  goto L_080015A4;
  L_0800159C:
  ;

  tmp2 = (unsigned int) 20u;
  if (0x1u != (*((unsigned short *) (tmp2 + 0x202A070u))))
  {
    goto L_080015A6;
  }
  L_080015A4:
  r5 = 0x2u;

  L_080015A6:
  ;

  if (r6 == 0x0u)
  {
    goto L_080015B4;
  }
  if (0x0u == r7)
  {
    goto L_080015B4;
  }
  if (0x0u != r8)
  {
    goto L_080015BC;
  }
  L_080015B4:
  r5 = 0x1u;

  goto L_080015C2;
  L_080015BC:
  ;

  if (0x2u == r5)
  {
    goto L_080015C2;
  }
  r5 = 0x0u;
  L_080015C2:
  ;

  return r5;
}

