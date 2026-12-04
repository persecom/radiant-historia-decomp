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

#pragma optimization_level reset

#pragma push
#pragma opt_common_subs off

#pragma pop

typedef struct { u32 f; } Flags_02123934;

#pragma push
#pragma peephole off
/* Build the material's scaled texture matrix and submit it between matrix-mode commands. */
void func_02123934(const u8 *material)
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
  ((void (*)(s32 *, u8 *)) data_021560f0[(*((const u32 *) material)) & MATERIAL_TEXMTX_VARIANT_MASK])(&packet[2], (u8 *) material);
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
#pragma opt_lifetimes off
