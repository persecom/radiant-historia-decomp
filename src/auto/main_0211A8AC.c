/* 28 functions from 0x0211A178 to 0x0211B0E8 (main), found by ds-decomp. */
#include "common.h"
typedef union {
 u32 word[2];
 struct { u32 unused0:13; u32 format:1; u32 unused1:14; u32 flipX:1; u32 flipY:1; u32 size:2;
 u32 tile:10; u32 unused2:2; u32 palette:4; u32 unused3:16; } bits;
} SpriteOam_1a8ac;
typedef struct { s32 width,height,format,palette,transparent,mapping; } SpriteTex_1a8ac;
static inline void set_tex_1a8ac(s32 format, u32 address, s32 width, s32 height, s32 transparent) {
 *(volatile u32 *)0x40004a8 = (format<<26)|(address>>3)|0x40000000|(width<<20)|(height<<23)|(transparent<<29);
}
extern u16 data_02144d84[][4];
extern u16 data_02144d6c[][4];
extern s32 data_02144db8[8];
extern s32 data_02144dd8[][4];
extern s32 data_02144e08[][4];
extern s32 data_02144db0[2];
extern u32 data_02145ba4;
void func_02006dc4(void *, u32);
void func_02008690(u32, void *, void *, u32, s32);
void func_02008e08(void *, void *, u32);
typedef struct { s32 v[6]; } Mtx23;

extern s32 data_0216f234[4];
extern u16 data_02155eb0[];
extern u16 data_0216f2c4[][4];
static inline s32 Active0211a3ac(void) {
 if(data_0216f234[1]==0 && data_02155eb0[0]!=0xfffe) return 1;
 return 0;
}
extern s32 data_0216f3d4[];
extern s32 data_0216f3d8[];
extern s32 data_0216f244[];
extern s32 data_0216f3c4[][6];
extern s32 data_0216f6c4[][6];
void func_0211a4e0(void *, void *, void *);
extern u32 data_02144d9c[5];
extern u32 data_021701d8[4];
extern u32 data_021701cc[3];
extern u16 data_02144e48[8];

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} U32x3;

extern u32 data_02155ed0[4];


extern void func_0211c5fc(void);

s32 func_02001fc0(s32);

extern void func_0211c52c(void);

extern void func_02118e68(void *);
extern void func_02118e84(void *, s32, s32);
extern s32 func_0200283c(s32);
extern s32 func_020027d4(s32, s32, s32);

#pragma push
#pragma opt_propagation off

#pragma opt_propagation off

#pragma opt_propagation on

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off

#pragma push
#pragma opt_register_coloring off
void func_0211a8ac(void *oam0, void *tex0, void *image, void *palette, s32 *uv)
{
  SpriteTex_1a8ac *tex = tex0;
  SpriteOam_1a8ac *oam = oam0;
  u16 tile = oam->bits.tile;
  u32 attr = oam->word[0] & 0xc000c000;
  int new_var4;
  u32 new_var3;
  u32 size;
  s32 *new_var5;
  u32 mapping = tex->mapping;
  s32 shape = ((s32) (attr & 0xc000)) >> 14;
  u32 address = (u32) image;
  u32 fx;
  u32 fy;
  u16 index;
  s32 *new_var2;
  u32 new_var;
  s32 format;
  {
    u16 w = data_02144d84[shape][(attr & 0xc0000000) >> 30];
    u16 h = data_02144d6c[shape][(attr & 0xc0000000) >> 30];
    uv[4] = w;
    uv[5] = h;
  }
  if (mapping == 0)
  {
    s32 fmt = tex->format;
    new_var = address >> 3;
    *((volatile u32 *) 0x40004a8) = ((((((((u32) fmt) << 26) | new_var) | 0x40000000) | (tex->width << 20)) | (tex->height << 23)) | (tex->transparent << 29));
    if (fmt == 4)
    {
      tile >>= 1;
    }
    address = (s32) tile;
    {
      s32 width = tex->width;
      s32 v = ((s32)address >> width) << 15;
      s32 u = (tile & (data_02144db8[width] - 1)) << 15;
      uv[0] = u;
      uv[1] = v;
    }
  }
  else
  {
    size = ((s32)(mapping & 0x700000)) >> 20;
    address += tile << (size + 5);
    new_var4 = (tex->format << 26) | (address >> 3);
    *((volatile u32 *) 0x40004a8) = (((new_var4 | 0x40000000) | (data_02144dd8[(u16) shape][(u16) ((attr & 0xc0000000) >> 30)] << 20)) | (data_02144e08[(u16) shape][(u16) ((attr & 0xc0000000) >> 30)] << 23)) | (tex->transparent << 29);
    uv[0] = 0;
    uv[1] = 0;
  }
  uv[2] = uv[0, 0] + (uv[4] << 12);
  fy = oam->bits.flipY;
  fx = oam->bits.flipX;
  uv[3] = uv[5] << 12;
  uv[3] = (*(new_var5 = &uv[1])) + uv[3];
  if (fx)
  {
    s32 tmp = uv[0];
    uv[0] = uv[2];
    uv[2] = tmp;
  }
  if (fy)
  {
    s32 tmp = uv[1];
    if (1)
    {
      uv[1] = uv[3];
      uv[3] = tmp;
    }
  }
  if (data_021701d8[0] != 0)
  {
    ((void (*)(s32 *, s32 *, s32 *, s32 *, u32, u32)) data_021701d8[0])(uv, uv + 1, uv + 2, uv + 3, fx, fy);
  }
  new_var3 = oam->bits.format;
  new_var2 = &data_02144db0[new_var3];
  index = oam->bits.palette;
  format = *new_var2;
  if (tex->palette)
  {
    address = index << 9;
  }
  else
    if (format == 4)
  {
    address = 0;
  }
  else
  {
    address = index << 5;
  }
  *((volatile u32 *) 0x40004ac) = (((u32) palette) + address) >> (4 - (2 == format));
}
#pragma pop
