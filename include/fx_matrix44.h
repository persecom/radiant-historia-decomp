#ifndef FX_MATRIX44_H
#define FX_MATRIX44_H
#include "common.h"
/* Row-major 4 by 4 matrix with signed 20.12 fixed-point elements. */
enum FxProjectionConstants { FX_PROJECTION_ONE = 0x1000 };
#define FX_PROJECTION_ROUND_12 0x800
#define FX_PROJECTION_ROUND_32 0x80000000LL
/* Integer divider control and low signed quotient register. */
#define FX_DIV_CONTROL (*(volatile u16 *)0x04000280)
#define FX_DIV_NUMERATOR_32 (*(volatile s32 *)0x04000290)
#define FX_DIV_QUOTIENT_32 (*(volatile s32 *)0x040002a0)
#define FX_DIV_REMAINDER_32 (*(volatile s32 *)0x040002a8)
enum { FX_DIV_MODE_32_32 = 0, FX_DIV_MODE_64_32 = 1, FX_DIV_BUSY = 0x8000 };
/* Q32 quotient to Q12 conversion rounds away the low twenty bits. */
#define FX_DIV_QUOTIENT_ADDRESS 0x040002a0
enum { FX_DIV_RESULT_SHIFT = 20, FX_DIV_RESULT_ROUND = 0x80000 };
#define FX_DIV_NUMERATOR_ADDRESS 0x04000290
#define FX_DIV_DENOMINATOR_ADDRESS 0x04000298
#define FX_DIV_NUMERATOR (*(volatile u64 *)0x04000290)
#define FX_DIV_DENOMINATOR (*(volatile u64 *)0x04000298)
typedef struct { s32 v[16]; } Mtx44;
/* Binary angles: one full turn is 0x10000. */
enum FxAngleConstants {
    FX_ANGLE_45 = 0x2000,
    FX_ANGLE_90 = 0x4000,
    FX_ANGLE_135 = 0x6000,
    FX_ANGLE_180 = 0x8000,
    FX_ANGLE_225 = 0xA000,
    FX_ANGLE_270 = 0xC000,
    FX_ANGLE_315 = 0xE000
};
#endif
