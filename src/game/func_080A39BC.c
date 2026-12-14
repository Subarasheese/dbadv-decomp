typedef unsigned char u8;
typedef unsigned short u16;
struct G
{
  int **p;
  int pad[1];
  int c[4];
  u16 pad2[2];
  u16 fl;
  u8 sx;
  u8 sy;
};
extern struct G gG;
void func_080A39BC(void)
{
  u8 sx = gG.sx;
  u8 sy = gG.sy;
  if (!(gG.fl & 0x8000))
  {
    int *t = (*(&gG)->p) + 2;
    int *c = (&gG)->c;
    gG.fl |= 1;
    if ((((t[0] == c[0]) && (t[2] == c[2])) && (t[1] == c[1])) && (t[3] == c[3]))
    {
      gG.fl &= 0xFFFE;
      if (gG.fl & 2)
      {
        gG.fl |= 1; gG.fl &= 0xFFFD;
      }
    }
    else
    {
      gG.fl |= 2;
      if (t[0] != c[0])
      {
        int d = t[0] - c[0];
        if (!((d < 0) ? (c[0] == t[0]) : (d <= sx)))
        {
          if (t[0] < c[0])
          {
            c[0] = c[0] - sx;
          }
          else
            if (t[0] > c[0])
          {
            c[0] = c[0] + sx;
          }
        }
        else
        {
          c[0] = t[0];
        }
      }
      if (t[2] != c[2])
      {
        int d = t[2] - c[2];
        if (!((d < 0) ? (c[2] == t[2]) : (d <= sx)))
        {
          if (t[2] < c[2])
          {
            c[2] = c[2] - sx;
          }
          else
            if (t[2] > c[2])
          {
            c[2] = c[2] + sx;
          }
        }
        else
        {
          c[2] = t[2];
        }
      }
      if (t[1] != c[1])
      {
        int d = t[1] - c[1];
        if (!((d < 0) ? (c[1] == t[1]) : (d <= sy)))
        {
          if (t[1] < c[1])
          {
            c[1] = c[1] - sy;
          }
          else
            if (t[1] > c[1])
          {
            c[1] = c[1] + sy;
          }
        }
        else
        {
          c[1] = t[1];
        }
      }
      if (t[3] != c[3])
      {
        int d = t[3] - c[3];
        if (!((d < 0) ? (c[3] == t[3]) : (d <= sy)))
        {
          if (t[3] < c[3])
          {
            c[3] = c[3] - sy;
          }
          else
            if (t[3] > c[3])
          {
            c[3] = c[3] + sy;
          }
        }
        else
        {
          c[3] = t[3];
        }
      }
    }
  }
}

