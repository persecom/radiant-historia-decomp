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
void func_02123934(const u8 *arg0)
{
  s32 data[19];
  u32 flags = *((const u32 *) arg0);
  unsigned int new_var;
  u32 zero = 0;
  s32 scale;
  if (flags & 8)
  {
    data[0] = 0x101610;
  }
  else
  {
    data[0] = 0x101810;
  }
  data[1] = 3;
  data[18] = 2;
  data[16] = zero;
  data[13] = zero;
  data[12] = (new_var = zero);
  data[11] = new_var;
  data[10] = zero;
  data[9] = zero;
  data[8] = zero;
  data[5] = zero;
  data[4] = new_var;
  data[17] = 0x1000;
  ((void (*)(s32 *, u8 *)) data_021560f0[(*((const u32 *) arg0)) & 7])(&data[2], (u8 *) arg0);
  scale = *((const s32 *) (arg0 + 0x30));
  if (scale != 0x1000)
  {
    data[2] = (s32) ((((s64) scale) * data[2]) >> 12);
    data[3] = (s32) ((((s64) scale) * data[3]) >> 12);
    data[14] = (s32) ((((s64) scale) * data[14]) >> 12);
  }
  scale = *((const s32 *) (arg0 + 0x34));
  if (scale != 0x1000)
  {
    data[6] = (s32) ((((s64) scale) * data[6]) >> 12);
    data[7] = (s32) ((((s64) scale) * data[7]) >> 12);
    data[15] = (s32) ((((s64) scale) * data[15]) >> 12);
  }
  func_021205ec(data[0], (s32 *) (((u8 *) data) + 4), 0x12);
}
#pragma pop

#pragma push
#pragma peephole off
#pragma scheduling off
void func_02123a6c(u8 *arg0)
{
  s32 sendTrans = 0;
  u32 flags = (*((u32 *) arg0)) & 0x18;
  if (!flags)
  {
    func_021205ec(0x1b, arg0 + 0x1c, 3);
  }
  if (!((*((u32 *) arg0)) & 4))
  {
    if (flags)
    {
      sendTrans = 1;
    }
    else
    {
      s32 v[3];
      s32 y = (u64)(((s64) (*((s32 *) (arg0 + 0x50)))) * (*((s32 *) (arg0 + 0x14)))) >> 12;
      u32 x = (u64)(((s64) (*((s32 *) (arg0 + 0x4c)))) * (*((s32 *) (arg0 + 0x10))));
      x = x >> 12;
      {
        s32 az = *((s32 *) (arg0 + 0x54));
        s32 bz = *((s32 *) (arg0 + 0x18));
        v[0] = x;
        v[1] = y;
        v[2] = (u64)(((s64) az) * bz) >> 12;
      }
      func_021205ec(0x1c, v, 3);
    }
  }
  if (!((*((u32 *) arg0)) & 2))
  {
    if (sendTrans)
    {
      func_021205ec(0x19, arg0 + 0x28, 12);
    }
    else
    {
      func_021205ec(0x1a, arg0 + 0x28, 9);
    }
  }
  else if (sendTrans)
  {
    func_021205ec(0x1c, arg0 + 0x4c, 3);
  }
  if (!flags)
  {
    func_021205ec(0x1b, arg0 + 0x10, 3);
  }
  if (!((*((u32 *) arg0)) & 1))
  {
    func_021205ec(0x1b, arg0 + 4, 3);
  }
}
#pragma pop
#pragma push
#pragma opt_lifetimes off
void func_02123b90(u32 *out, s32 *in, u8 *p, u32 flags)
{
  u32 dst = p[1];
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
    *((volatile s32 *) (((u8 *) data_02171270) - (-(dst * 24)))) = (((s64) in[3]) * (*((volatile s32 *) (((u8 *) data_02171270) + (src * 24))))) >> 12;
    {
      s32 b = in[4];
      s32 c = in[5];
      *((volatile s32 *) (((u8 *) data_02171274) + (dst * 24))) = (((s64) b) * (*((volatile s32 *) (((u8 *) data_02171274) + (src * 24))))) >> 12;
      *((volatile s32 *) (((u8 *) data_02171278) + (dst * 24))) = (((s64) c) * (*((volatile s32 *) (((u8 *) data_02171278) + (src * 24))))) >> 12;
    }
    func_02008e38(((u8 *) data_02171264) + (src * 24), out + 4, 24);
  }
}
#pragma pop
void func_02123da4(const u8 *p)
{
  u32 v[15];
  s32 sx;
  s32 sy;
  if ((*((u32 *) p)) & 8)
  {
    v[0] = 0x101710;
  }
  else
  {
    v[0] = 0x101910;
  }
  v[1] = 3;
  v[14] = 2;
  v[13] = 0;
  v[10] = 0;
  v[9] = 0;
  v[8] = 0;
  v[7] = 0;
  v[5] = 0;
  v[4] = 0;
  v[3] = 0;
  if ((*((u32 *) p)) & 4)
  {
    v[11] = 0;
    v[12] = 0;
    if ((*((u32 *) p)) & 1)
    {
      v[2] = 4096;
      v[6] = 4096;
    }
    else
    {
      v[2] = *((const s32 *) (p + 24));
      v[6] = *((const s32 *) (p + 28));
    }
  }
  else if ((*((u32 *) p)) & 1)
  {
    v[11] = -((*((const s32 *) (p + 36))) << 4) * (*((const u16 *) (p + 44)));
    v[12] = -((*((const s32 *) (p + 40))) << 4) * (*((const u16 *) (p + 46)));
    v[2] = 4096;
    v[6] = 4096;
  }
  else
  {
    v[11] = -((s32)((((s64) *((const s32 *) (p + 24))) * (*((const s32 *) (p + 36)))) >> 8)) * (*((const u16 *) (p + 44)));
    v[12] = -((s32)((((s64) *((const s32 *) (p + 28))) * (*((const s32 *) (p + 40)))) >> 8)) * (*((const u16 *) (p + 46)));
    v[2] = *((const s32 *) (p + 24));
    v[6] = *((const s32 *) (p + 28));
  }
  sx = *((const s32 *) (p + 48));
  if (sx != 4096)
  {
    v[2] = (((s64) sx) * ((s32) v[2])) >> 12;
    v[11] = (((s64) sx) * ((s32) v[11])) >> 12;
  }
  sy = *((const s32 *) (p + 52));
  if (sy != 4096)
  {
    v[6] = (((s64) sy) * ((s32) v[6])) >> 12;
    v[12] = (((s64) sy) * ((s32) v[12])) >> 12;
  }
  func_021205ec(v[0], (void *) (((u32) v) + 4), 14);
}

void func_02123f54(s32 *out,u8 *p) {
s32 w=*(u16 *)(p+0x2c)<<12,h=*(u16 *)(p+0x2e)<<12;
s32 c,s,sx,sy,cx,ss,cy,ys;
func_02002058(h,w);
c=*(s16 *)(p+0x22);sx=*(s32 *)(p+0x18);s=*(s16 *)(p+0x20);sy=*(s32 *)(p+0x1c);
cx=((s64)sx*c)>>12;ss=((s64)sx*s)>>12;
cy=((s64)sy*c)>>12;ys=((s64)sy*s)>>12;
out[0]=cx;out[5]=cy;
out[1]=(ys*func_02001ff4())>>12;
func_02002058(w,h);
{
s32 w2=*(u16 *)(p+0x2c),h2=*(u16 *)(p+0x2e);
s32 y=*(s32 *)(p+0x28)*h2+((-h2)<<11);
s32 x=((-w2)<<11)-*(s32 *)(p+0x24)*w2;
out[12]=(s32)(((s64)cx*x-(s64)ss*y)>>8)+(w2<<15);
out[13]=(s32)(((s64)ys*x+(s64)cy*y)>>8)+(h2<<15);
}
out[4]=(-ss*func_02001ff4())>>12;
}

#pragma push
#pragma opt_schedule off
#pragma opt_common_subs off
void func_02124058(s32 *arg0, u8 *arg1)
{
  s32 w = (*((u16 *) (arg1 + 0x2c))) << 12;
  s32 h = (*((u16 *) (arg1 + 0x2e))) << 12;
  s32 val;
  func_02002058(h, w);
  val = *((s16 *) (arg1 + 0x22));
  arg0[0] = val;
  arg0[5] = val;
  arg0[1] = ((*((s16 *) (arg1 + 0x20))) * func_02001ff4()) >> 12;
  func_02002058(w, h);
  {
    u16 h2 = *((u16 *) (arg1 + 0x2e));
    unsigned int w2 = *((u16 *) (arg1 + 0x2c));
    s16 c = *((s16 *) (arg1 + 0x22));
    s32 y = ((-h2) << 11) + ((*((s32 *) (arg1 + 0x28))) * h2);
    s16 s = *((s16 *) (arg1 + 0x20));
    s32 x = ((-w2) << 11) - ((*((s32 *) (arg1 + 0x24))) * w2);
    s64 a = x * ((s64) c);
    s64 b = (((s64) s) * x) + (((s64) c) * y);
    a -= y * ((s64) s);
    arg0[12] = ((s32) (a >> 8)) + (w2 << 15);
    arg0[13] = ((s32) (b >> 8)) + (h2 << 15);
  }
  arg0[4] = ((-(*((s16 *) (arg1 + 0x20)))) * func_02001ff4()) >> 12;
}
#pragma pop
extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
#pragma push
#pragma optimization_level 4
void func_02124130(s32 *__restrict arg0, u8 *__restrict arg1) {
    s32 a = *(s32 *)(arg1 + 0x18);
    s32 b = *(s32 *)(arg1 + 0x1c);
    s32 y = *(s32 *)(arg1 + 0x28);
    s32 x = *(s32 *)(arg1 + 0x24);
    s32 h = *(u16 *)(arg1 + 0x2e);
    s32 w = *(u16 *)(arg1 + 0x2c);
    arg0[0] = a;
    arg0[5] = b;
    arg0[1] = 0;
    w = (s32)(((s64)a * (((-w) << 11) - (w * x))) >> 8) + (w << 15);
    h = (s32)(((s64)b * ((h * y) + ((-h) << 11))) >> 8) + (h << 15);
    arg0[12] = w;
    arg0[13] = h;
    arg0[4] = 0;
}
#pragma pop
