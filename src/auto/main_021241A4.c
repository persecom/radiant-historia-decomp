/* 45 functions from 0x021241A4 to 0x021251A0 (main), found by ds-decomp. */
#include "common.h"
#include "texture_matrix_commands.h"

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
void func_021241a4(s32 *__restrict matrix, u8 *__restrict material) {
    /* Build the translation-only texture matrix from normalized material offsets. */
    matrix[0] = MATERIAL_TEXMTX_ONE;
    matrix[5] = MATERIAL_TEXMTX_ONE;
    matrix[1] = 0;
    matrix[12] = (-*(s32 *)(material + MATERIAL_TEXMTX_TRANSLATE_S) * *(u16 *)(material + MATERIAL_TEXMTX_WIDTH)) << MATERIAL_TEXMTX_TRANSLATION_SHIFT;
    matrix[13] = (*(s32 *)(material + MATERIAL_TEXMTX_TRANSLATE_T) * *(u16 *)(material + MATERIAL_TEXMTX_HEIGHT)) << MATERIAL_TEXMTX_TRANSLATION_SHIFT;
    matrix[4] = 0;
}

#pragma push
#pragma opt_lifetimes off
#pragma push
#pragma opt_coalescing off
void func_021241f0(s32 *out, u8 *p) {
  s32 w = (*((u16 *) (p + 0x2c))) << 12;
  s32 h = (*((u16 *) (p + 0x2e))) << 12;
  s32 c;
  s32 s;
  s32 sx;
  s32 sy;
  s32 cx;
  s32 ss;
  s32 cy;
  s32 ys;
  func_02002058(h, w);
  c = *((s16 *) (p + 0x22));
  sx = *((s32 *) (p + 0x18));
  s = *((s16 *) (p + 0x20));
  sy = *((s32 *) (p + 0x1c));
  cx = (((s64) sx) * c) >> 12;
  ss = (((s64) sx) * s) >> 12;
  cy = (((s64) sy) * c) >> 12;
  ys = (((s64) sy) * s) >> 12;
  out[0] = cx;
  out[5] = cy;
  out[1] = (ys * func_02001ff4()) >> 12;
  func_02002058(w, h);
  {
    s32 w2 = *((u16 *) (p + 0x2c));
    s32 h2 = *((u16 *) (p + 0x2e));
    s32 x = (-w2) << 11;
    s32 y = (-h2) << 11;
    s64 a = ((s64) cx) * x;
    out[12] = ((s32) ((a - (((s64) ss) * y)) >> 8)) + (w2 << 15);
    out[13] = ((s32) (((((s64) ys) * x) + (((s64) cy) * y)) >> 8)) + (h2 << 15);
  }
     out[4] = ((-ss) * func_02001ff4()) >> 12;
 }
 #pragma pop
 #pragma push
 #pragma opt_lifetimes on
#pragma opt_coalescing on
void func_021242e4(s32 *arg0, u8 *arg1)
{
s32 w=*(u16 *)(arg1+0x2c)<<12;
s32 h=*(u16 *)(arg1+0x2e)<<12;
s32 val;
func_02002058(h,w);
val=*(s16 *)(arg1+0x22); arg0[0]=val; arg0[5]=val;
arg0[1]=(*(s16 *)(arg1+0x20)*func_02001ff4())>>12;
func_02002058(w,h);
{
u16 h2=*(u16 *)(arg1+0x2e);
s32 w2=*(u16 *)(arg1+0x2c);
s16 c=*(s16 *)(arg1+0x22);
u32 y=-h2<<11;
s16 s=*(s16 *)(arg1+0x20);
s32 x=-w2<<11;
s64 a=(s64)c*x;
s64 b=(s64)s*x+(s64)c*(s32)y;
a-=(s32)y*(s64)s;
arg0[12]=(s32)(a>>8)+(w2<<15);
arg0[13]=(s32)(b>>8)+(h2<<15);
}
arg0[4]=(-*(s16 *)(arg1+0x20)*func_02001ff4())>>12;
}
#pragma pop
/* Build a texture scale matrix that keeps the center of the texture fixed. */
void func_021243ac(s32 *__restrict matrix, u8 *__restrict material) {
    s32 scaleS = *(s32 *)(material + TEX_SRT_SCALE_S);
    s32 scaleT = *(s32 *)(material + TEX_SRT_SCALE_T);
    matrix[5] = scaleT;
    matrix[0] = scaleS;
    matrix[1] = 0;
    matrix[12] = ((MATERIAL_TEXMTX_ONE - scaleS) * *(u16 *)(material + MATERIAL_TEXMTX_WIDTH)) << MATERIAL_TEXMTX_CENTERED_SCALE_SHIFT;
    matrix[13] = ((MATERIAL_TEXMTX_ONE - scaleT) * *(u16 *)(material + MATERIAL_TEXMTX_HEIGHT)) << MATERIAL_TEXMTX_CENTERED_SCALE_SHIFT;
    matrix[4] = 0;
}

/* Set the texture matrix's S/T transform to identity. */
void func_021243f4(s32 *matrix) {
    matrix[0] = MATERIAL_TEXMTX_ONE;
    matrix[1] = 0;
    matrix[4] = 0;
    matrix[5] = MATERIAL_TEXMTX_ONE;
    matrix[12] = 0;
    matrix[13] = 0;
}

/* Build the material's scaled texture matrix and submit it between matrix-mode commands. */
void func_02124418(const u8 *material)
{
  s32 packet[MATERIAL_TEXMTX_PACKET_WORDS];
  u32 flags = *((const u32 *) material);
  unsigned int zeroCopy;
  u32 zero = 0;
  s32 scale;
  if (flags & MATERIAL_TEXMTX_LOAD)
  {
    packet[0] = TEXMTX_CMD_MODE | (TEXMTX_CMD_LOAD_4X4 << 8) | (TEXMTX_CMD_MODE << 16);
  }
  else
  {
    packet[0] = TEXMTX_CMD_MODE | (TEXMTX_CMD_MULT_4X4 << 8) | (TEXMTX_CMD_MODE << 16);
  }
  packet[1] = TEXMTX_MODE_TEXTURE;
  packet[18] = TEXMTX_MODE_POSITION_VECTOR;
  packet[16] = zero;
  packet[13] = zero;
  packet[12] = (zeroCopy = zero);
  packet[11] = zeroCopy;
  packet[10] = zero;
  packet[9] = zero;
  packet[8] = zero;
  packet[5] = zero;
  packet[4] = zeroCopy;
  packet[17] = MATERIAL_TEXMTX_ONE;
  ((void (*)(s32 *, u8 *)) data_02156110[(*((const u32 *) material)) & MATERIAL_TEXMTX_VARIANT_MASK])(&packet[2], (u8 *) material);
  scale = *((const s32 *) (material + MATERIAL_TEXMTX_OUTPUT_SCALE_S));
  if (scale != MATERIAL_TEXMTX_ONE)
  {
    packet[2] = (s32) ((((s64) scale) * packet[2]) >> 12);
    packet[3] = (s32) ((((s64) scale) * packet[3]) >> 12);
    packet[14] = (s32) ((((s64) scale) * packet[14]) >> 12);
  }
  scale = *((const s32 *) (material + MATERIAL_TEXMTX_OUTPUT_SCALE_T));
  if (scale != MATERIAL_TEXMTX_ONE)
  {
    packet[6] = (s32) ((((s64) scale) * packet[6]) >> 12);
    packet[7] = (s32) ((((s64) scale) * packet[7]) >> 12);
    packet[15] = (s32) ((((s64) scale) * packet[15]) >> 12);
  }
  func_021205ec(packet[0], (s32 *) (((u8 *) packet) + 4), MATERIAL_TEXMTX_PARAMETER_WORDS);
}
#pragma push
#pragma opt_loads off
void func_02124550(s32 *__restrict arg0, u8 *__restrict arg1) {
    u32 w = *(u16 *)(arg1 + 0x2c) << 12;
    u32 h = *(u16 *)(arg1 + 0x2e) << 12;
    s32 c, s, sx, sy, ss, cy;

    func_02002058(h, w);
    c = *(s16 *)(arg1 + 0x22);
    sx = *(s32 *)(arg1 + 0x18);
    sy = *(s32 *)(arg1 + 0x1c);
    arg0[0] = ((s64)sx * c) >> 12;
    cy = ((s64)sy * c) >> 12;
    arg0[5] = cy;
    s = *(s16 *)(arg1 + 0x20);
    ss = ((s64)sx * s) >> 12;
    arg0[1] = ((s32)(((s64)sy * s) >> 12) * func_02001ff4()) >> 12;
    func_02002058(w, h);
    {
        s64 a = ((s64)*(s32 *)(arg1 + 0x24) * s - (s64)*(s32 *)(arg1 + 0x28) * *(s16 *)(arg1 + 0x22)) >> 12;
        s64 b = ((s64)*(s32 *)(arg1 + 0x24) * *(s16 *)(arg1 + 0x22) + (s64)*(s32 *)(arg1 + 0x28) * s) >> 12;
        arg0[13] = (-*(u16 *)(arg1 + 0x2e) * ((cy - 0x1000) + (s32)((a * (s64)sy) >> 12))) << 4;
        arg0[12] = (*(u16 *)(arg1 + 0x2c) * (ss - (s32)((b * *(s32 *)(arg1 + 0x18)) >> 12))) << 4;
    }
    arg0[4] = (-ss * func_02001ff4()) >> 12;
}
#pragma pop
/* Build a texture matrix from rotation and translation, correcting for texture aspect ratio. */
void func_021246b0(s32 *matrix, u8 *srt) {
    s32 widthFixed = *(u16 *)(srt + TEX_SRT_WIDTH) << 12;
    s32 heightFixed = *(u16 *)(srt + TEX_SRT_HEIGHT) << 12;
    s32 cosine;

    func_02002058(heightFixed, widthFixed);
    cosine = *(s16 *)(srt + TEX_SRT_COS);
    matrix[0] = cosine;
    matrix[5] = cosine;
    matrix[1] = (*(s16 *)(srt + TEX_SRT_SIN) * func_02001ff4()) >> 12;
    func_02002058(widthFixed, heightFixed);
    {
        s32 translateS = *(s16 *)(srt + TEX_SRT_SIN) - (s32)(((s64)*(s32 *)(srt + TEX_SRT_TRANSLATE_S) * *(s16 *)(srt + TEX_SRT_COS) + (s64)*(s32 *)(srt + TEX_SRT_TRANSLATE_T) * *(s16 *)(srt + TEX_SRT_SIN)) >> 12);
        s32 translateT = *(s16 *)(srt + TEX_SRT_COS) + (s32)(((s64)*(s32 *)(srt + TEX_SRT_TRANSLATE_S) * *(s16 *)(srt + TEX_SRT_SIN) - (s64)*(s32 *)(srt + TEX_SRT_TRANSLATE_T) * *(s16 *)(srt + TEX_SRT_COS)) >> 12) - 0x1000;
        u16 height = *(u16 *)(srt + TEX_SRT_HEIGHT);
        u16 width = *(u16 *)(srt + TEX_SRT_WIDTH);
        matrix[12] = (width * translateS) << 4;
        matrix[13] = (-height * translateT) << 4;
    }
    matrix[4] = (-*(s16 *)(srt + TEX_SRT_SIN) * func_02001ff4()) >> 12;
}

#pragma push
#pragma scheduling off
