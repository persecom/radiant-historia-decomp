#ifndef FX_MATRIX44_H
#define FX_MATRIX44_H
#include "common.h"
/* Row-major 4 by 4 matrix with signed 20.12 fixed-point elements. */
enum FxProjectionConstants { FX_PROJECTION_ONE = 0x1000 };
#define FX_DIV_NUMERATOR (*(volatile u64 *)0x04000290)
#define FX_DIV_DENOMINATOR (*(volatile u64 *)0x04000298)
typedef struct { s32 v[16]; } Mtx44;
#endif
