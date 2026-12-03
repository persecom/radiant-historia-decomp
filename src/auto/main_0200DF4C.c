/* 25 functions from 0x0200D63C to 0x0200E5E8 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 pad0[4]; void (*callback)(s32,s32,s32); u8 pad8[8]; u16 f10, f12; u8 *entries; u16 count; u8 pad1a[0x1a]; u16 f34, f36; volatile u16 f38, f3a; } State0200dcd4;

extern u8 data_0215f000[];
extern s32 data_0215f01c[];
typedef struct { u16 x,y,z,w; } Coord0200e138;
extern s32 func_0200a6e4(s32,u32,s32);
static inline s32 Send0200dcd4(u32 a, u32 b) {
 if(func_0200a6e4(6,(b&255)|0x02000100,0)<0) return 0;
 if(func_0200a6e4(6,a|0x01010000,0)<0) return 0;
 return 1;
}
extern u8 data_0215efa0[];
extern u32 data_0215effc;
extern void func_0200b988(void *, void *, u32, u32, u32);
extern void func_0200d63c();
extern void func_0200bc24(void);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_0200d868(s32, u32, s32);
extern s32 func_0200df4c(s16 *, u16, u16, u16, u16, u16, u16, u16, u16);
typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData0200dddc;
extern void func_0200dddc();
extern void func_0200e138(u32, u32);
extern u32 data_0215f068;
extern u32 data_02145c18;
extern s32 func_0200818c(void);
extern s32 func_02008180(void);
extern void func_0200a75c(void);
extern u8 data_0215f03c[];
extern void func_0200e320(u32);
extern void func_0200e418(u32, u32, u32);
extern s32 func_02008128(void);
extern void func_0200813c();
extern void func_0200e974(u32);

extern u32 data_0215ef98[];
extern u8 data_02145c0c[];
extern u8 data_02145c10[];
extern void func_0200f858(void);
extern u32 func_02005df8(void);
extern void func_0200b594(void *);
extern void func_0200b5b8(void *, void *, s32);
extern s32 func_020081e0(void);
extern u8 *func_0200f9a4(void);
extern void func_0200d4e0(void *, void *, s32);
extern void func_0200d3f4(void *, u32, u32, u32, u32, u32, void *, void *);
extern void func_0200d634(void *);
extern void func_0200b178(void *);
extern void func_0200d5a0(void);
extern void func_0200d558(void);
extern void func_0200d610(void);
extern void func_0200d624(void);
extern void func_0200d62c(void);

extern void func_02008414(void);

#pragma optimization_level 3

s32 func_0200a6e4(s32,u32,s32);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma push
#pragma opt_strength_reduction off

#pragma opt_lifetimes off
/* Compute touch calibration offsets and pixel scales from two reference points. */
s32 func_0200df4c(s16 *calibration, u16 rawX1, u16 rawY1, u16 screenX1, u16 screenY1, u16 rawX2, u16 rawY2, u16 screenX2, u16 screenY2)
{
  s32 xDotSize;
  s32 yDotSize;
  s32 xOrigin;
  s32 yOrigin;
  s32 rawDeltaY;
  s32 screenDeltaY;
  s32 interruptState;
  if ((((rawX1 >= TP_RAW_COORD_LIMIT) || (rawY1 >= TP_RAW_COORD_LIMIT)) || (rawX2 >= TP_RAW_COORD_LIMIT)) || (rawY2 >= TP_RAW_COORD_LIMIT))
  {
    return 1;
  }
  if ((((screenX1 >= TP_SCREEN_WIDTH) || (screenX2 >= TP_SCREEN_WIDTH)) || (screenY1 >= TP_SCREEN_HEIGHT)) || (screenY2 >= TP_SCREEN_HEIGHT))
  {
    return 1;
  }
  if ((((screenX1 == screenX2) || (screenY1 == screenY2)) || (rawX1 == rawX2)) || (rawY1 == rawY2))
  {
    return 1;
  }
  interruptState = func_02008128();
  *((volatile u16 *) TP_DIV_CONTROL) = 0;
  *((volatile s32 *) TP_DIV_NUMERATOR) = (rawX1 - rawX2) << 8;
  *((volatile u64 *) TP_DIV_DENOMINATOR) = (u32) (screenX1 - screenX2);
  rawDeltaY = rawY1 - rawY2;
  screenDeltaY = screenY1 - screenY2;
  while ((*((volatile u16 *) TP_DIV_CONTROL)) & 0x8000)
  {
  }

  xDotSize = *((volatile s32 *) TP_DIV_QUOTIENT);
  *((volatile u16 *) TP_DIV_CONTROL) = 0;
  *((volatile s32 *) TP_DIV_NUMERATOR) = rawDeltaY << 8;
  *((u64 *) TP_DIV_DENOMINATOR) = (u32) screenDeltaY;
  if ((xDotSize >= 0x8000) || (xDotSize < (-0x8000)))
  {
    func_0200813c(interruptState);
    return 1;
  }
  calibration[TP_CALIBRATE_X_DOT_SIZE] = (s16) xDotSize;
  xOrigin = ((((rawX1 + rawX2) << 8) - (((s32) ((volatile s16 *) calibration)[TP_CALIBRATE_X_DOT_SIZE]) * (screenX1 + screenX2))) << 9) >> 16;
  if ((xOrigin >= 0x8000) || (xOrigin < (-0x8000)))
  {
    func_0200813c(interruptState);
    return 1;
  }
  calibration[TP_CALIBRATE_X_ORIGIN] = (s16) xOrigin;
  while ((*((volatile u16 *) TP_DIV_CONTROL)) & 0x8000)
  {
  }

  yDotSize = *((volatile s32 *) TP_DIV_QUOTIENT);
  func_0200813c(interruptState);
  if ((yDotSize >= 0x8000) || (yDotSize < (-0x8000)))
  {
    return 1;
  }
  calibration[TP_CALIBRATE_Y_DOT_SIZE] = (s16) yDotSize;
  yOrigin = (s16) ((((rawY1 + rawY2) << 8) - (((s32) calibration[TP_CALIBRATE_Y_DOT_SIZE]) * (screenY1 + screenY2))) >> 7);
  if ((yOrigin >= 0x8000) || (yOrigin < (-0x8000)))
  {
    return 1;
  }
  calibration[TP_CALIBRATE_Y_ORIGIN] = (s16) yOrigin;
  return 0;
}
