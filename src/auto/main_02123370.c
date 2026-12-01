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
#pragma optimization_level 2
void func_02123370(u32 *out, const u32 *in, const u8 *p, u32 flags)
{
  u8 bits = p[3];
  if (flags & 4)
  {
    out[0] |= 1;
    if (bits & 2)
    {
      u32 index = p[1];
      u32 *map = (u32 *) (data_02170460 + 0xc4);
      map[index >> 5] |= 1 << (index & 31);
    }
  }
  else
  {
    u32 x = ((volatile u32 *) in)[0];
    u32 y = ((volatile u32 *) in)[1];
    u32 z = ((volatile u32 *) in)[2];
    out[1] = x;
    out[2] = y;
    out[3] = z;
    if (bits & 2)
    {
      u32 index = p[1];
      u32 *map = (u32 *) (data_02170460 + 0xc4);
      map[index >> 5] &= ~(1 << (index & 31));
      *((volatile u32 *)((u8 *)data_02171270 + (s16)index * 24)) = in[3];
      *((volatile u32 *)((u8 *)data_02171274 + (s16)index * 24)) = ((volatile u32 *)in)[4];
      *((volatile u32 *)((u8 *)data_02171278 + (s16)index * 24)) = in[5];
    }
  }
  if (bits & 1)
  {
    {
      u32 index = p[2];
      out[0] |= 0x20;
      if (((u32 *) (data_02170460 + 0xc4))[index >> 5] & (1 << (index & 31)))
      {
        out[0] |= 8;
      }
      else
      {
        *((Vec_02123a6c *) (out + 4)) = *((Vec_02123a6c *) (((u8 *) data_02171270) + (index * 24)));
      }
    }
  }
  out[0] |= 0x10;
}
#pragma pop
void func_021234b8(s32 *out,u8 *p) {
s32 w=*(u16 *)(p+0x2c)<<12,h=*(u16 *)(p+0x2e)<<12;
s32 s,c,sx,sy,ss,cx,ys,cy;
func_02002058(h,w);
s=*(s16 *)(p+0x20);sx=*(s32 *)(p+0x18);c=*(s16 *)(p+0x22);sy=*(s32 *)(p+0x1c);
ss=((s64)sx*s)>>12;cx=((s64)sx*c)>>12;
ys=((s64)sy*s)>>12;cy=((s64)sy*c)>>12;
out[0]=cx;out[5]=cy;
out[1]=(-ys*func_02001ff4())>>12;
func_02002058(w,h);
{
s32 a=ys-cy,b=ss+cx;
s32 sx2=*(s32 *)(p+0x18),w2=*(u16 *)(p+0x2c);
out[12]=((w2*(sx2-b))<<3)-w2*(s32)(((s64)sx2**(s32 *)(p+0x24))>>8);
{
s32 sy2=*(s32 *)(p+0x1c),h2=*(u16 *)(p+0x2e);
out[13]=h2*(s32)(((s64)sy2**(s32 *)(p+0x28))>>8)+((h2*(a-sy2+0x2000))<<3);
}
}
out[4]=(ss*func_02001ff4())>>12;
}

#pragma push
#pragma scheduling off
