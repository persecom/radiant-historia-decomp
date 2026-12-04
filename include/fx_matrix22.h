#ifndef FX_MATRIX22_H
#define FX_MATRIX22_H
#include "common.h"
/* Row-major 2x2 matrices with twelve fractional bits.
 * Separate operand types preserve the original compiler's alias assumptions. */
typedef struct FxMatrix22 { s32 v[4]; } FxMatrix22;
typedef struct FxMatrix22Left { s32 v[4]; } FxMatrix22Left;
enum FxMatrix22Constants { FX_MATRIX22_FRACTION_BITS = 12 };
#endif
