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
#pragma opt_propagation off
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
      u32 old=map[index >> 5];
 u32 mask=~(1 << (index & 31));
 s32 offset=(s16)index*24;
 u32 cacheX=((const volatile u32 *)in)[3]; const u32 *cacheBase=(const u32 *)data_02171270;
 map[index >> 5]=old&mask;
      *((volatile u32 *)((u8 *)cacheBase + offset)) = cacheX;
      *((volatile u32 *)((u8 *)data_02171274 + offset)) = ((volatile u32 *)in)[4];
      *((volatile u32 *)((u8 *)data_02171278 + offset)) = in[5];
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
/* Build the scaled, rotated texture matrix with centered texture translation. */
void func_021234b8(s32 *matrix, u8 *srt) {
    s32 widthFx = *(u16 *)(srt + TEX_SRT_WIDTH) << 12, heightFx = *(u16 *)(srt + TEX_SRT_HEIGHT) << 12;
    s32 sinAngle, cosAngle, scaleS, scaleT, scaledSinS, scaledCosS, scaledSinT, scaledCosT;
    func_02002058(heightFx, widthFx);
    sinAngle = *(s16 *)(srt + TEX_SRT_SIN); scaleS = *(s32 *)(srt + TEX_SRT_SCALE_S); cosAngle = *(s16 *)(srt + TEX_SRT_COS); scaleT = *(s32 *)(srt + TEX_SRT_SCALE_T);
    scaledSinS = ((s64)scaleS * sinAngle) >> 12; scaledCosS = ((s64)scaleS * cosAngle) >> 12;
    scaledSinT = ((s64)scaleT * sinAngle) >> 12; scaledCosT = ((s64)scaleT * cosAngle) >> 12;
    matrix[0] = scaledCosS; matrix[5] = scaledCosT;
    matrix[1] = (-scaledSinT * func_02001ff4()) >> 12;
    func_02002058(widthFx, heightFx);
    {
        s32 rotatedT = scaledSinT - scaledCosT, rotatedS = scaledSinS + scaledCosS;
        s32 scaleSReload = *(s32 *)(srt + TEX_SRT_SCALE_S), width = *(u16 *)(srt + TEX_SRT_WIDTH);
        matrix[12] = ((width * (scaleSReload - rotatedS)) << 3) - width * (s32)(((s64)scaleSReload * *(s32 *)(srt + TEX_SRT_TRANSLATE_S)) >> 8);
        {
            s32 scaleTReload = *(s32 *)(srt + TEX_SRT_SCALE_T), height = *(u16 *)(srt + TEX_SRT_HEIGHT);
            matrix[13] = height * (s32)(((s64)scaleTReload * *(s32 *)(srt + TEX_SRT_TRANSLATE_T)) >> 8) + ((height * (rotatedT - scaleTReload + 0x2000)) << 3);
        }
    }
    matrix[4] = (scaledSinS * func_02001ff4()) >> 12;
}

#pragma push
#pragma scheduling off
