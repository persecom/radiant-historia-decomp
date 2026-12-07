/* 20 functions from 0x021231B0 to 0x021241A4 (main), found by ds-decomp. */
#include "common.h"
#include "texture_matrix_commands.h"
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

#pragma push
#pragma opt_lifetimes on
typedef struct { u8 pad[0x18]; s32 s, t; u8 pad2[4]; s32 a, b; u16 w, h; } S_02123684;
#pragma push
#pragma opt_lifetimes on
#pragma optimization_level 3

#pragma pop

/* Build the translation-only texture matrix from normalized material S/T offsets. */
void func_021236f8(s32 *__restrict matrix, u8 *__restrict material) {
    matrix[0] = MATERIAL_TEXMTX_ONE; matrix[5] = MATERIAL_TEXMTX_ONE; matrix[1] = 0;
    matrix[12] = (-(*(s32 *)(material + MATERIAL_TEXMTX_TRANSLATE_S) * *(u16 *)(material + MATERIAL_TEXMTX_WIDTH))) << MATERIAL_TEXMTX_TRANSLATION_SHIFT;
    matrix[13] = (*(s32 *)(material + MATERIAL_TEXMTX_TRANSLATE_T) * *(u16 *)(material + MATERIAL_TEXMTX_HEIGHT)) << MATERIAL_TEXMTX_TRANSLATION_SHIFT;
    matrix[4] = 0;
}

/* Build a texture matrix with scale and rotation about the texture center. */
void func_02123744(s32 *__restrict matrix, u8 *material) {
    s32 widthFx = *(u16 *)(material + TEX_SRT_WIDTH) << 12;
    s32 heightFx = *(u16 *)(material + TEX_SRT_HEIGHT) << 12;
    s32 sinAngle, cosAngle, scaleS, scaleT, scaledSinS, scaledCosS, scaledSinT, scaledCosT;

    func_02002058(heightFx, widthFx);
    sinAngle = *(s16 *)(material + TEX_SRT_SIN);
    scaleS = *(s32 *)(material + TEX_SRT_SCALE_S);
    cosAngle = *(s16 *)(material + TEX_SRT_COS);
    scaleT = *(s32 *)(material + TEX_SRT_SCALE_T);
    scaledSinS = ((s64)scaleS * sinAngle) >> 12;
    scaledCosS = ((s64)scaleS * cosAngle) >> 12;
    scaledSinT = ((s64)scaleT * sinAngle) >> 12;
    scaledCosT = ((s64)scaleT * cosAngle) >> 12;
    matrix[0] = scaledCosS;
    matrix[5] = scaledCosT;
    matrix[1] = (-scaledSinT * func_02001ff4()) >> 12;
    func_02002058(widthFx, heightFx);
    {
        s32 rotationOffsetT = scaledSinT - scaledCosT;
        s32 rotationOffsetS = scaledSinS + scaledCosS;
        matrix[12] = (*(u16 *)(material + TEX_SRT_WIDTH) * (*(s32 *)(material + TEX_SRT_SCALE_S) - rotationOffsetS)) << 3;
        matrix[13] = (*(u16 *)(material + TEX_SRT_HEIGHT) * ((rotationOffsetT - *(s32 *)(material + TEX_SRT_SCALE_T)) + MATERIAL_TEXMTX_TWO)) << 3;
    }
    matrix[4] = (scaledSinS * func_02001ff4()) >> 12;
}

#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void func_02123824(s32 *arg0, u8 *arg1)
{
  s32 w = *(u16 *)(arg1 + 0x2c) << 12;
  s32 h = *(u16 *)(arg1 + 0x2e) << 12;
  s32 val;
  func_02002058(h, w);
  val = *(s16 *)(arg1 + 0x22);
  arg0[0] = val;
  arg0[5] = val;
  arg0[1] = ((-*(s16 *)(arg1 + 0x20)) * func_02001ff4()) >> 12;
  func_02002058(w, h);
  {
    u16 w2 = *(volatile u16 *)(arg1 + 0x2c);
    s32 s1 = *(s16 *)(arg1 + 0x20);
    s32 s2 = *(s16 *)(arg1 + 0x22);
    u16 h2 = *(u16 *)(arg1 + 0x2e);
    u32 sum = (u32)s1 + (u32)s2;
    u32 diff = (u32)s1 - (u32)s2;
    s32 neg = (s32)(0u - (u32)sum);
    s32 a = (w2 * (neg + 0x1000)) << 3;
    s32 b = (h2 * (diff + 0x1000)) << 3;
    arg0[12] = a;
    arg0[13] = b;
    w = a;
  }
  arg0[4] = (*(s16 *)(arg1 + 0x20) * func_02001ff4()) >> 12;
}
#pragma pop
/* Build the scale-only texture matrix, compensating for the inverted T coordinate. */
void func_021238d0(s32 *__restrict matrix, u8 *__restrict material) {
    s32 scaleS = *(s32 *)(material + TEX_SRT_SCALE_S);
    s32 scaleT = *(s32 *)(material + TEX_SRT_SCALE_T);
    matrix[5] = scaleT;
    matrix[0] = scaleS;
    matrix[1] = 0;
    matrix[12] = 0;
    matrix[13] = (*(u16 *)(material + MATERIAL_TEXMTX_HEIGHT) * ((-(scaleT << 1)) + (u32)MATERIAL_TEXMTX_TWO)) << MATERIAL_TEXMTX_CENTERED_SCALE_SHIFT;
    matrix[4] = 0;
}

/* Set the texture matrix's S/T transform to identity. */
void func_02123910(s32 *matrix) {
    matrix[0] = MATERIAL_TEXMTX_ONE;
    matrix[1] = 0;
    matrix[4] = 0;
    matrix[5] = MATERIAL_TEXMTX_ONE;
    matrix[12] = 0;
    matrix[13] = 0;
}

typedef struct { u32 f; } Flags_02123934;
