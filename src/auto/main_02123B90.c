/* 20 functions from 0x021231B0 to 0x021241A4 (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02171264[], data_02171268[], data_0217126c[];
extern void func_02008e38(const void *, void *, u32);
static inline void ScalePair_02123da4(s32 scale, u32 *a, u32 *b) {
 s32 x=((s64)scale*(s32)*a)>>12;
 s32 y=((s64)scale*(s32)*b)>>12;
 *a=x;*b=y;
}
extern u8 *data_02170460;
extern s32 data_02171270[],data_02171274[],data_02171278[];

typedef struct { s32 x, y, z; } Vec_02123a6c;
static inline void mul_02123a6c(Vec_02123a6c *a, Vec_02123a6c *b, Vec_02123a6c *v) {
s32 x=((s64)a->x*b->x)>>12;
s32 y=((s64)a->y*b->y)>>12;
s32 z=((s64)a->z*b->z)>>12;
v->x=x;v->y=y;v->z=z;
}

extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
extern void func_021205ec(s32, void *, s32);
static inline void G3dGeTranslate_02123a6c(s32 x, s32 y, s32 z) {
    s32 v[3];
    v[0] = x;
    v[1] = y;
    v[2] = z;
    func_021205ec(0x1c, v, 3);
}
extern void (*data_021560f0[8])(s32 *, u8 *);

#pragma push
#pragma optimization_level 3

#pragma pop

#pragma optimization_level reset

#pragma push
#pragma opt_common_subs off

#pragma pop

typedef struct { u32 f; } Flags_02123934;

#pragma push
#pragma peephole off

#pragma pop

static inline void ScaleTail_02123b90(s32 b, s32 c, u32 src, unsigned long dst) {
  u8 *next = (u8 *)data_02171274;
  s64 product = (s64)b * *((volatile s32 *)(next + src * 24));
  *((volatile s32 *)(next + dst * 24)) = product >> 12;
  *((volatile s32 *) (((u8 *) data_02171278) + (dst * 24))) = (((s64) c) * (*((volatile s32 *) (((u8 *) data_02171278) + (src * 24))))) >> 12;
}

#pragma push
#pragma peephole off
#pragma push
#pragma optimization_level 4
void func_02123b90(u32 *out, s32 *in, u8 *p, u32 flags)
{
  unsigned long dst = p[1];
  u32 src = p[2];
  u32 *bits;
  if (flags & 4)
  {
    out[0] |= 1;
    if ((*((u32 *) ((data_02170460 + ((src >> 5) * 4)) + 0xc4))) & (1u << (src & 31)))
    {
      bits = (u32 *) (data_02170460 + 0xc4);
      bits[dst >> 5] |= 1u << (dst & 31);
      out[0] |= 0x18;
      return;
    }
    {
      u32 offset = src * 24;
      func_02008e38(((u8 *) data_02171264) + offset, ((u8 *) data_02171264) + (dst * 24), 24);
      func_02008e38(((u8 *) data_02171264) + offset, out + 4, 24);
    }
  }
  else
  {
    s32 c;
    s32 b;
    s32 x = in[0];
    s32 y = in[1];
    s32 z = in[2];
    out[1] = x;
    out[2] = y;
    out[3] = z;
    if ((*((u32 *) ((data_02170460 + ((src >> 5) * 4)) + 0xc4))) & (1u << (src & 31)))
    {
      func_02008e38(in, ((u8 *) data_02171264) + (dst * 24), 24);
      bits = (u32 *) (data_02170460 + 0xc4);
      bits[dst >> 5] &= ~(1u << (dst & 31));
      out[0] |= 0x18;
      return;
    }
    bits = (u32 *) (data_02170460 + 0xc4);
    bits[dst >> 5] &= ~(1u << (dst & 31));
    *((volatile s32 *) (((u8 *) data_02171264) + (dst * 24))) = (((s64) x) * (*((volatile s32 *) (((u8 *) data_02171264) + (src * 24))))) >> 12;
    *((volatile s32 *) (((u8 *) data_02171268) + (dst * 24))) = (((s64) y) * (*((volatile s32 *) (((u8 *) data_02171268) + (src * 24))))) >> 12;
    *((volatile s32 *) (((u8 *) data_0217126c) + (dst * 24))) = (((s64) z) * (*((volatile s32 *) (((u8 *) data_0217126c) + (src * 24))))) >> 12;
    s32 w = in[3];
    u8 *next = (u8 *)data_02171274;
    *((volatile s32 *) (((u8 *) data_02171270) + (dst * 24))) = (((s64) w) * (*((volatile s32 *) (((u8 *) data_02171270) + (src * 24))))) >> 12;
    {
      b = in[4];
      c = in[5];
      s64 product;
      product = (s64)b * *((volatile s32 *)(next + src * 24));
      *((volatile s32 *)(next + dst * 24)) = product >> 12;
      u32 *o4 = out + 4;
      *((volatile s32 *) (((u8 *) data_02171278) + (dst * 24))) = (((s64) c) * (*((volatile s32 *) (((u8 *) data_02171278) + (src * 24))))) >> 12;
      func_02008e38(((u8 *) data_02171264) + (src * 24), o4, 24);
    }
  }
}
#pragma pop
