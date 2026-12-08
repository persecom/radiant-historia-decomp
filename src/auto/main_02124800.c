/* 45 functions from 0x021241A4 to 0x021251A0 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 a, b; } Pair_02124800;

typedef struct { u32 f[6]; } Row24;
extern Row24 data_0215617c[];
extern u32 data_02156160[];
extern u16 data_02173170;
extern u32 data_02156150;
extern u32 data_02156154;
extern void func_021205ec(u32, void *, s32);
extern void (*data_02156130[8])(s32 *, u8 *);
extern void (*data_02156110[8])(s32 *, u8 *);

extern void func_02003c78(void);
extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
extern void func_02124c78(void);
extern u32 func_02124cf8();
extern Row24 data_02156194, data_021561ac;
extern Row24 *data_02156168[];

extern int func_02124e60(void);

#pragma push
#pragma opt_strength_reduction off

#pragma pop

#pragma scheduling off

#pragma scheduling on

#pragma push
#pragma scheduling off

#pragma push
#pragma optimization_level 1

void func_02124800(s32 *arg0, u8 *arg1)
{
  u32 new_var2[2];
  register u32 tx;
  short new_var;
  register u32 w;
  register u32 s;
  register u32 t;
  register u32 nh;
  new_var2[0] += 0;
  new_var2[0] = *((u16 *) (arg1 + 0x2e));
  new_var2[1] = (u32) (*((s32 *) (arg1 + 0x28)));
  tx = (u32) (*((s32 *) (arg1 + 0x24)));
  w = *((u16 *) (arg1 + 0x2c));
  tx = 0u - tx;
  new_var = !arg1;
  new_var2[1] = 0u - new_var2[1];
  s <<= 4;
  s = ((u32) w) * tx;
  nh = 0u - ((u32) new_var2[0]);
  t = nh * new_var2[1];
  {
    register s32 one = 0x1000;
    register s32 zero = 0;
    arg0[5] = one;
    arg0[0] = one;
    arg0[1] = zero;
    t <<= 4;
    if (new_var)
    {
    }
    arg0[12] = (s32) s;
    arg0[13] = (s32) t;
    arg0[4] = zero;
  }
}
#pragma push
#pragma optimization_level 4
#pragma opt_coalescing off
void func_02124850(s32 *__restrict matrix, u8 *__restrict textureSrt) {
    /* Build a scaled, rotated texture matrix with texture aspect correction. */
    s32 widthFx = *(u16 *)(textureSrt + TEX_SRT_WIDTH) << 12;
    s32 heightFx = *(u16 *)(textureSrt + TEX_SRT_HEIGHT) << 12;
    s32 cosine, sine, scaleS, scaledCosS, scaledSinS, scaledCosT;
    s32 scaleT;
    func_02002058(heightFx, widthFx);
    cosine = *(s16 *)(textureSrt + TEX_SRT_COS);
    scaleS = *(s32 *)(textureSrt + TEX_SRT_SCALE_S);
    sine = *(s16 *)(textureSrt + TEX_SRT_SIN);
    scaleT = *(s32 *)(textureSrt + TEX_SRT_SCALE_T);
    scaledCosS = ((s64)scaleS * cosine) >> 12;
    scaledSinS = ((s64)scaleS * sine) >> 12;
    scaledCosT = ((s64)scaleT * cosine) >> 12;
    matrix[0] = scaledCosS;
    matrix[5] = scaledCosT;
    matrix[1] = (((s32)(((s64)scaleT * sine) >> 12)) * func_02001ff4()) >> 12;
    func_02002058(widthFx, heightFx);
    matrix[12] = (*(u16 *)(textureSrt + TEX_SRT_WIDTH) * scaledSinS) << 4;
    matrix[13] = (-(s32)*(u16 *)(textureSrt + TEX_SRT_HEIGHT) * (scaledCosT - TEXTURE_SRT_UNIT_SCALE)) << 4;
    matrix[4] = (-scaledSinS * func_02001ff4()) >> 12;
}
#pragma pop
#pragma optimization_level 3
#pragma opt_propagation off
#pragma scheduling off
#pragma opt_coalescing on
void func_0212491c(s32 *matrix, u8 *textureSrt) {
    /* Build the rotation-only texture matrix, correcting for the texture aspect ratio. */
    s32 widthFx = *(u16 *)(textureSrt + TEX_SRT_WIDTH) << 12;
    s32 heightFx = *(u16 *)(textureSrt + TEX_SRT_HEIGHT) << 12;
    s32 cosine;

    func_02002058(heightFx, widthFx);
    cosine = *(s16 *)(textureSrt + TEX_SRT_COS);
    matrix[0] = cosine;
    matrix[5] = cosine;
    matrix[1] = (*(s16 *)(textureSrt + TEX_SRT_SIN) * func_02001ff4()) >> 12;
    func_02002058(widthFx, heightFx);
    {
        u16 height = *(u16 *)(textureSrt + TEX_SRT_HEIGHT);
        s16 rotationCosine = *(s16 *)(textureSrt + TEX_SRT_COS);
        u16 width = *(u16 *)(textureSrt + TEX_SRT_WIDTH);
        s16 sine = *(s16 *)(textureSrt + TEX_SRT_SIN);
        matrix[12] = (width * sine) << 4;
        matrix[13] = (-height * (rotationCosine - TEXTURE_SRT_UNIT_SCALE)) << 4;
    }
    matrix[4] = (-*(s16 *)(textureSrt + TEX_SRT_SIN) * func_02001ff4()) >> 12;
}

#pragma opt_propagation off
/* Build the scale-only texture matrix, keeping the T origin at the texture edge. */
void func_021249bc(s32 *__restrict matrix, u8 *__restrict textureSrt) {
    s32 scaleS = *(s32 *)(textureSrt + TEX_SRT_SCALE_S);
    s32 scaleT = *(s32 *)(textureSrt + TEX_SRT_SCALE_T);
    matrix[5] = scaleT;
    matrix[0] = scaleS;
    matrix[1] = 0;
    matrix[12] = 0;
    matrix[13] = (-(*(u16 *)(textureSrt + TEX_SRT_HEIGHT)) * (scaleT - TEXTURE_SRT_UNIT_SCALE)) << 4;
    matrix[4] = 0;
}
#pragma opt_propagation on
/* Reset the texture matrix's S/T transform to unit scale with no translation. */
void func_021249f8(s32 *matrix) {
    matrix[0] = TEXTURE_SRT_UNIT_SCALE;
    matrix[1] = 0;
    matrix[4] = 0;
    matrix[5] = TEXTURE_SRT_UNIT_SCALE;
    matrix[12] = 0;
    matrix[13] = 0;
}

#pragma opt_propagation off
