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

#pragma push
#pragma peephole off
#pragma scheduling off

#pragma opt_lifetimes off

#pragma opt_lifetimes off

void func_02123da4(const u8 *transform)
{
  /* Submit a texture scale/translation matrix, then restore position/vector matrix mode. */
  u32 commands[15];
  s32 textureScaleX;
  s32 textureScaleY;
  if ((*((u32 *) transform)) & 8)
  {
    commands[0] = 0x101710;
  }
  else
  {
    commands[0] = 0x101910;
  }
  commands[1] = 3;
  commands[14] = 2;
  commands[13] = 0;
  commands[10] = 0;
  commands[9] = 0;
  commands[8] = 0;
  commands[7] = 0;
  commands[5] = 0;
  commands[4] = 0;
  commands[3] = 0;
  if ((*((u32 *) transform)) & 4)
  {
    commands[11] = 0;
    commands[12] = 0;
    if ((*((u32 *) transform)) & 1)
    {
      commands[2] = 4096;
      commands[6] = 4096;
    }
    else
    {
      commands[2] = *((const s32 *) (transform + 24));
      commands[6] = *((const s32 *) (transform + 28));
    }
  }
  else if ((*((u32 *) transform)) & 1)
  {
    commands[11] = -((*((const s32 *) (transform + 36))) << 4) * (*((const u16 *) (transform + 44)));
    commands[12] = -((*((const s32 *) (transform + 40))) << 4) * (*((const u16 *) (transform + 46)));
    commands[2] = 4096;
    commands[6] = 4096;
  }
  else
  {
    commands[11] = -((s32)((((s64) *((const s32 *) (transform + 24))) * (*((const s32 *) (transform + 36)))) >> 8)) * (*((const u16 *) (transform + 44)));
    commands[12] = -((s32)((((s64) *((const s32 *) (transform + 28))) * (*((const s32 *) (transform + 40)))) >> 8)) * (*((const u16 *) (transform + 46)));
    commands[2] = *((const s32 *) (transform + 24));
    commands[6] = *((const s32 *) (transform + 28));
  }
  textureScaleX = *((const s32 *) (transform + 48));
  if (textureScaleX != 4096)
  {
    commands[2] = (((s64) textureScaleX) * ((s32) commands[2])) >> 12;
    commands[11] = (((s64) textureScaleX) * ((s32) commands[11])) >> 12;
  }
  textureScaleY = *((const s32 *) (transform + 52));
  if (textureScaleY != 4096)
  {
    commands[6] = (((s64) textureScaleY) * ((s32) commands[6])) >> 12;
    commands[12] = (((s64) textureScaleY) * ((s32) commands[12])) >> 12;
  }
  func_021205ec(commands[0], (void *) (((u32) commands) + 4), 14);
}

void func_02123f54(s32 *matrix, u8 *transform)
{
    /* Build a centered texture SRT matrix with aspect-ratio-corrected rotation. */
    s32 widthFx = *(u16 *)(transform + TEX_SRT_WIDTH) << 12, heightFx = *(u16 *)(transform + TEX_SRT_HEIGHT) << 12;
    s32 cosine, sine, scaleS, scaleT, scaleSCos, scaleSSin, scaleTCos, scaleTSin;
    func_02002058(heightFx, widthFx);
    cosine = *(s16 *)(transform + TEX_SRT_COS); scaleS = *(s32 *)(transform + TEX_SRT_SCALE_S); sine = *(s16 *)(transform + TEX_SRT_SIN); scaleT = *(s32 *)(transform + TEX_SRT_SCALE_T);
    scaleSCos = ((s64)scaleS * cosine) >> 12; scaleSSin = ((s64)scaleS * sine) >> 12;
    scaleTCos = ((s64)scaleT * cosine) >> 12; scaleTSin = ((s64)scaleT * sine) >> 12;
    matrix[0] = scaleSCos; matrix[5] = scaleTCos;
    matrix[1] = (scaleTSin * func_02001ff4()) >> 12;
    func_02002058(widthFx, heightFx);
    {
        s32 width = *(u16 *)(transform + TEX_SRT_WIDTH), height = *(u16 *)(transform + TEX_SRT_HEIGHT);
        s32 centeredT = *(s32 *)(transform + TEX_SRT_TRANSLATE_T) * height + ((-height) << 11);
        s32 centeredS = ((-width) << 11) - *(s32 *)(transform + TEX_SRT_TRANSLATE_S) * width;
        matrix[12] = (s32)(((s64)scaleSCos * centeredS - (s64)scaleSSin * centeredT) >> 8) + (width << 15);
        matrix[13] = (s32)(((s64)scaleTSin * centeredS + (s64)scaleTCos * centeredT) >> 8) + (height << 15);
    }
    matrix[4] = (-scaleSSin * func_02001ff4()) >> 12;
}

#pragma push
#pragma opt_schedule off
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
#pragma optimization_level 2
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
