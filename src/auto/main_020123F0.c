/* 14 functions from 0x02011EF4 to 0x02012E3C (main), found by ds-decomp. */
#include "common.h"

extern s32 func_02012634(s32, const char *, char *);
extern int strlen(const char *);
extern int strcmp(const char *, const char *);

int func_02012348(const char *);

#pragma optimization_level 3

#pragma push
#pragma optimization_level 3
#pragma scheduling off
int func_020123f0(const u8 *a, const u8 *b)
{
  register u32 aa = ((u32) a) & 3;
  u32 ba = ((u32) b) & 3;
  u32 i = 0;
  u32 mask = 0x7f7f7f7f;
  if ((aa ^ ba) != 0)
  {
    goto bytes;
  }
  if (aa == 0)
  {
    goto words;
  }
  if (aa >= 4)
  {
    goto words;
  }
  do
  {
    u8 x = a[i];
    u8 y = b[i];
    if ((x != y) || (x == 0))
    {
      return x - y;
    }
    i++;
  }
  while ((i + aa) < 4);
  words:
  for (;;)
  {
    u32 x = *((const u32 *) (a + i));
    u32 y = *((const u32 *) (b + i));
    u32 t;
    u32 z;
    if (x != y)
    {
      break;
    }
    t = (u32)((u64)((((((((x & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & mask) + (u64)mask);
    t |= x;
    t |= mask;
    z = ~t;
    if (z == 0)
    {
      i += 4;
    }
    else
    {
      break;
    }
  }


  bytes:
  for (;;)
  {
    u8 x = a[i];
    u8 y = b[i];
    if ((x != y) || (x == 0))
    {
      return x - y;
    }
    i++;
  }


}
#pragma pop
