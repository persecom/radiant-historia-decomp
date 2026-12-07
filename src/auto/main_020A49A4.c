/* 15 functions from 0x020A47C8 to 0x020A56CC (main), found by ds-decomp. */
#include "common.h"
#include "textured_quad.h"
extern s32 data_02162884;
extern s32 data_02162814;
extern void func_0210d27c(s32);
typedef struct { s16 v[11]; } Rec11_020a4c98;
typedef struct { Rec11_020a4c98 rec[10]; } Buf220_020a4c98;
typedef struct { s16 v[110]; } Flat110_020a4c98;
extern const Buf220_020a4c98 data_021434a0;
extern const Buf220_020a4c98 data_021433c4;
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);

typedef struct UnkStruct_020a4f04 {
    u8 unk00[0x48];
    void *unk48;
} UnkStruct_020a4f04;

typedef struct UnkStruct_02160134 {
    UnkStruct_020a4f04 *unk00;
    void *unk04;
} UnkStruct_02160134;

typedef struct UnkStruct_02160200 {
    u8 unk00[0x15c];
    s32 unk15c;
    s32 unk160;
} UnkStruct_02160200;

extern UnkStruct_02160134 data_02160134;
extern u8 *data_02160130;
extern u32 data_02155c3c;
extern UnkStruct_02160200 *data_02160200;
extern void func_0210c5dc(void *);
extern void *func_0210c594(s32, u32);
typedef struct UnkStruct_020a48d0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unka;
    s16 unkc;
    s16 unke;
} UnkStruct_020a48d0;

typedef struct Unk20 {
    u16 unk[10];
} Unk20;

typedef struct Unk18 {
    u16 unk[9];
} Unk18;

typedef struct S16x10_020a49a4 { s16 m[10]; } S16x10_020a49a4;

extern const Unk20 data_02143388;
extern const Unk20 data_0214339c;
extern const S16x10_020a49a4 data_02143360;
extern u8 *gFieldMgr;
extern s32 func_02109754(s32);
extern void func_02109840(void),func_020a56cc(void);
extern void func_02109884(s32,s32),func_02108cc8(s32);

extern const Unk18 data_02143374;
extern const UnkStruct_020a48d0 data_02143350;
extern void func_021098ac(void *);
extern void linked_list_remove(void *, void *);

extern u32 (*data_02156150)(u32, s32, s32);
extern u32 (*data_02156158)(u32, s32, s32);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, u32);
extern void func_0200462c(void);
extern void func_020a4898(u32);

#pragma push
#pragma opt_reorder off

void func_020a49a4(s16 depth, s16 sourceX, s16 sourceY, s16 sourceWidth, s16 sourceHeight, s16 screenX, s16 screenY, s16 screenWidth, s16 screenHeight)
{
  /* Draw a nine-slice atlas panel with fixed-size borders. */
  S16x10_020a49a4 quad = *((const S16x10_020a49a4 *) (&data_02143360));
  s16 borderWidth = sourceWidth / 3;
  s16 borderHeight;
  s16 centerWidth;
  s16 centerHeight;
  s32 centerSourceX;
  s32 centerSourceY;
  s32 centerScreenX;
  s32 centerScreenY;
  s32 rightScreenX;
  s32 wideScreenHeight;
  s32 wideScreenWidth;
  s32 wideSourceHeight;
  wideSourceHeight = sourceHeight;
  borderHeight = wideSourceHeight / 3;
  if (sourceWidth > screenWidth)
  {
    borderWidth = screenWidth / 3;
  }
  wideScreenWidth = screenWidth;
  wideScreenHeight = screenHeight;
  centerWidth = wideScreenWidth - (borderWidth * 2);
  centerHeight = wideScreenHeight - (borderHeight * 2);
  quad.m[QUAD_SOURCE_Y] = sourceY;
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_Y] = screenY;
  quad.m[QUAD_SOURCE_X] = sourceX;
  quad.m[QUAD_X] = screenX;
  quad.m[QUAD_WIDTH] = borderWidth;
  quad.m[QUAD_HEIGHT] = borderHeight;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
  quad.m[QUAD_SOURCE_Y] = sourceY;
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  centerSourceX = sourceX + borderWidth;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_Y] = screenY;
  quad.m[QUAD_WIDTH] = centerWidth;
  quad.m[QUAD_SOURCE_X] = centerSourceX;
  centerScreenX = screenX + borderWidth;
  quad.m[QUAD_X] = centerScreenX;
  quad.m[QUAD_HEIGHT] = borderHeight;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
  quad.m[QUAD_SOURCE_X] = (sourceX + sourceWidth) - borderWidth;
  rightScreenX = (screenX + wideScreenWidth) - borderWidth;
  quad.m[QUAD_X] = rightScreenX;
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_Y] = sourceY;
  quad.m[QUAD_Y] = screenY;
  quad.m[QUAD_HEIGHT] = borderHeight;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
  quad.m[QUAD_SOURCE_X] = sourceX;
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_X] = screenX;
  quad.m[QUAD_WIDTH] = borderWidth;
  quad.m[QUAD_HEIGHT] = centerHeight;
  centerSourceY = sourceY + borderHeight;
  quad.m[QUAD_SOURCE_Y] = centerSourceY;
  centerScreenY = screenY + borderHeight;
  quad.m[QUAD_Y] = centerScreenY;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_X] = centerSourceX;
  quad.m[QUAD_SOURCE_Y] = centerSourceY;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_X] = centerScreenX;
  quad.m[QUAD_Y] = centerScreenY;
  quad.m[QUAD_WIDTH] = centerWidth;
  quad.m[QUAD_HEIGHT] = centerHeight;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
  quad.m[QUAD_SOURCE_Y] = centerSourceY;
  quad.m[QUAD_Y] = centerScreenY;
  quad.m[QUAD_HEIGHT] = centerHeight;
  quad.m[QUAD_SOURCE_X] = (sourceX + sourceWidth) - borderWidth;
  quad.m[QUAD_X] = rightScreenX;
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_WIDTH] = borderWidth;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
  quad.m[QUAD_SOURCE_X] = sourceX;
  quad.m[QUAD_X] = screenX;
  quad.m[QUAD_SOURCE_Y] = (sourceY + wideSourceHeight) - borderHeight;
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_Y] = (screenY + wideScreenHeight) - borderHeight;
  quad.m[QUAD_WIDTH] = borderWidth;
  quad.m[QUAD_HEIGHT] = borderHeight;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
  quad.m[QUAD_SOURCE_Y] = (sourceY + wideSourceHeight) - borderHeight;
  quad.m[QUAD_SOURCE_X] = centerSourceX;
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_Y] = (screenY + wideScreenHeight) - borderHeight;
  quad.m[QUAD_X] = centerScreenX;
  quad.m[QUAD_WIDTH] = centerWidth;
  quad.m[QUAD_HEIGHT] = borderHeight;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
  quad.m[QUAD_SOURCE_X] = (sourceX + sourceWidth) - borderWidth;
  quad.m[QUAD_SOURCE_Y] = (sourceY + wideSourceHeight) - borderHeight;
  quad.m[QUAD_SOURCE_WIDTH] = borderWidth;
  quad.m[QUAD_SOURCE_HEIGHT] = borderHeight;
  quad.m[QUAD_X] = rightScreenX;
  quad.m[QUAD_Y] = (screenY + wideScreenHeight) - borderHeight;
  quad.m[QUAD_WIDTH] = borderWidth;
  quad.m[QUAD_HEIGHT] = borderHeight;
  quad.m[QUAD_Z] = depth;
  func_021098ac(&quad);
}
#pragma pop
