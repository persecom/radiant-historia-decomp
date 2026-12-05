/* 12 functions from 0x02000F44 to 0x02001D9C (main), found by ds-decomp. */
#include "common.h"
;
typedef FxMatrix33 Mtx33;
typedef FxAffineMatrix43 Mtx43;
#include "fx_matrix44.h"

typedef struct Mtx9 {
    u32 a00, a01, a02;
    u32 a10, a11, a12;
    u32 a20, a21, a22;
    u32 pad0, pad1, pad2;
} Mtx9;

extern void func_02000cd8(void *, void *, u32, u32, u32);
/* Concatenate Q20.12 3 by 3 matrices, allowing either input to be the destination. */
void func_02000f44(const Mtx33 *left, const Mtx33 *right, Mtx33 *destination)
{
  Mtx33 in_place_result;
  Mtx33 *result = destination;
  s32 *left_elements;
  s32 row_x;
  s32 row_y;
  s32 row_z;
  s32 pending_element;
  s32 next_element;
  if (destination == right)
  {
    result = &in_place_result;
  }
  row_x = left->v[0];
  row_y = left->v[1];
  row_z = left->v[2];
  result->v[0] = (((((s64) row_x) * right->v[0]) + (((s64) row_y) * right->v[3])) + (((s64) row_z) * right->v[6])) >> FX_MATRIX_FRACTION_BITS;
  result->v[1] = (((((s64) row_x) * right->v[1]) + (((s64) row_y) * right->v[4])) + (((s64) row_z) * right->v[7])) >> FX_MATRIX_FRACTION_BITS;
  pending_element = (((((s64) row_x) * right->v[2]) + (((s64) row_y) * right->v[5])) + (((s64) row_z) * right->v[8])) >> FX_MATRIX_FRACTION_BITS;
  row_x = left->v[3];
  row_y = left->v[4];
  row_z = left->v[5];
  next_element = (((((s64) row_x) * right->v[2]) + (((s64) row_y) * right->v[5])) + (((s64) row_z) * right->v[8])) >> FX_MATRIX_FRACTION_BITS;
  result->v[2] = pending_element;
  result->v[5] = next_element;
  result->v[4] = (((((s64) row_x) * right->v[1]) + (((s64) row_y) * right->v[4])) + (((s64) row_z) * right->v[7])) >> FX_MATRIX_FRACTION_BITS;
  row_z = (((((s64) row_x) * right->v[0]) + (((s64) row_y) * right->v[3])) + (((s64) row_z) * right->v[6])) >> FX_MATRIX_FRACTION_BITS;
  pending_element = row_z;
  row_x = left->v[6];
  row_y = left->v[7];
  left_elements = left->v;
  row_z = left_elements[8];
  next_element = (((((s64) row_x) * right->v[0]) + (((s64) row_y) * right->v[3])) + (((s64) row_z) * right->v[6])) >> FX_MATRIX_FRACTION_BITS;
  result->v[3] = pending_element;
  result->v[6] = next_element;
  result->v[7] = (((((s64) row_x) * right->v[1]) + (((s64) row_y) * right->v[4])) + (((s64) row_z) * right->v[7])) >> FX_MATRIX_FRACTION_BITS;
  result->v[8] = (((((s64) row_x) * right->v[2]) + (((s64) row_y) * right->v[5])) + (((s64) row_z) * right->v[8])) >> FX_MATRIX_FRACTION_BITS;
  if (result == (&in_place_result))
  {
    *destination = in_place_result;
  }
}

void func_020010d8(u32 *p)
{
    u64 *q = (u64 *)p;

    *q++ = 0x1000ULL;
    *q++ = 0ULL;
    *q++ = 0x1000ULL;
    *q++ = 0ULL;
    *q++ = 0x1000ULL;
    *q++ = 0ULL;
}

void func_02001134(const u32 *in, u32 *out)
{
    typedef struct {
        u32 x, y, z;
    } Row;

    register u32 a = in[0];
    register u32 b = in[1];
    register u32 c = in[2];
    register u32 d = in[3];
    register u32 e = in[4];
    register u32 f = in[5];
    register u32 g = in[6];
    register u32 h = in[7];
    register u32 i = in[8];

    Row r0 = {a, d, g};
    Row r1 = {b, e, h};
    Row r2 = {c, f, i};

    Row *dst = (Row *)out;

    *dst++ = r0;
    *dst++ = r1;
    *dst++ = r2;

    dst->x = 0;
    dst->y = 0;
    dst->z = 0;
}

/* Scale the affine matrix's three basis rows while preserving its translation. */
void func_02001160(const FxAffineMatrix43 *source, FxAffineMatrix43 *destination, s32 scaleX, s32 scaleY, s32 scaleZ) {
    func_02000cd8((void *)source, destination, scaleX, scaleY, scaleZ);
    destination->v[9] = source->v[9];
    destination->v[10] = source->v[10];
    destination->v[11] = source->v[11];
}

extern void func_02002028(s32);
extern s32 func_02001ff4(void);
extern void func_02008f24(const Mtx43 *, Mtx43 *);
/* Invert a Q20.12 affine matrix, returning -1 if its basis is singular. */
s32 func_02001194(const Mtx43 *source, Mtx43 *destination)
{
    Mtx43 inPlaceResult;
    Mtx43 *inverse;
    s32 determinant;
    s32 det00, det01, det02;
    s32 c10, c20, c11, c21, c12, c22;
    s32 reciprocalDeterminant;

    if (source == destination) {
        inverse = &inPlaceResult;
    } else {
        inverse = destination;
    }

    det00 = (((s64)source->v[4] * source->v[8] - (s64)source->v[5] * source->v[7]) + FX_MATRIX_ROUND) >> FX_MATRIX_FRACTION_BITS;
    det01 = (((s64)source->v[3] * source->v[8] - (s64)source->v[5] * source->v[6]) + FX_MATRIX_ROUND) >> FX_MATRIX_FRACTION_BITS;
    det02 = (((s64)source->v[3] * source->v[7] - (s64)source->v[4] * source->v[6]) + FX_MATRIX_ROUND) >> FX_MATRIX_FRACTION_BITS;

    determinant = (((s64)source->v[0] * det00 - (s64)source->v[1] * det01 + (s64)source->v[2] * det02) + FX_MATRIX_ROUND) >> FX_MATRIX_FRACTION_BITS;
    if (determinant == 0) {
        return -1;
    }

    func_02002028(determinant);

    c10 = ((s64)source->v[1] * source->v[8] - (s64)source->v[7] * source->v[2]) >> FX_MATRIX_FRACTION_BITS;
    c20 = ((s64)source->v[1] * source->v[5] - (s64)source->v[4] * source->v[2]) >> FX_MATRIX_FRACTION_BITS;
    c11 = ((s64)source->v[0] * source->v[8] - (s64)source->v[6] * source->v[2]) >> FX_MATRIX_FRACTION_BITS;
    c21 = ((s64)source->v[0] * source->v[5] - (s64)source->v[3] * source->v[2]) >> FX_MATRIX_FRACTION_BITS;

    reciprocalDeterminant = func_02001ff4();

    inverse->v[0] = (s32)(((s64)reciprocalDeterminant * (s64)det00) >> FX_MATRIX_FRACTION_BITS);
    inverse->v[1] = -(s32)(((s64)reciprocalDeterminant * c10) >> FX_MATRIX_FRACTION_BITS);
    inverse->v[2] = (s32)(((s64)reciprocalDeterminant * c20) >> FX_MATRIX_FRACTION_BITS);
    inverse->v[3] = -(s32)(((s64)reciprocalDeterminant * (s64)det01) >> FX_MATRIX_FRACTION_BITS);
    inverse->v[4] = (s32)(((s64)reciprocalDeterminant * c11) >> FX_MATRIX_FRACTION_BITS);
    inverse->v[5] = -(s32)(((s64)reciprocalDeterminant * c21) >> FX_MATRIX_FRACTION_BITS);
    inverse->v[6] = (s32)(((s64)reciprocalDeterminant * (s64)det02) >> FX_MATRIX_FRACTION_BITS);

    c12 = ((s64)source->v[0] * source->v[7] - (s64)source->v[6] * source->v[1]) >> FX_MATRIX_FRACTION_BITS;
    inverse->v[7] = -(s32)(((s64)reciprocalDeterminant * c12) >> FX_MATRIX_FRACTION_BITS);

    c22 = ((s64)source->v[0] * source->v[4] - (s64)source->v[3] * source->v[1]) >> FX_MATRIX_FRACTION_BITS;
    inverse->v[8] = (s32)(((s64)reciprocalDeterminant * c22) >> FX_MATRIX_FRACTION_BITS);

    inverse->v[9]  = -(s32)(((s64)inverse->v[0] * source->v[9] + (s64)inverse->v[3] * source->v[10] + (s64)inverse->v[6] * source->v[11]) >> FX_MATRIX_FRACTION_BITS);
    inverse->v[10] = -(s32)(((s64)inverse->v[1] * source->v[9] + (s64)inverse->v[4] * source->v[10] + (s64)inverse->v[7] * source->v[11]) >> FX_MATRIX_FRACTION_BITS);
    inverse->v[11] = -(s32)(((s64)inverse->v[2] * source->v[9] + (s64)inverse->v[5] * source->v[10] + (s64)inverse->v[8] * source->v[11]) >> FX_MATRIX_FRACTION_BITS);

    if (inverse == &inPlaceResult) {
        func_02008f24(&inPlaceResult, destination);
    }

    return 0;
}

#pragma opt_propagation off
/* Concatenate Q20.12 affine matrices, allowing either input to be the destination. */
void func_02001508(const Mtx43 *left, const Mtx43 *right, Mtx43 *destination)
{
  Mtx43 inPlaceResult;
  Mtx43 *result = destination;
  s32 rowX;
  s32 rowY;
  s32 rowZ;
  s32 pendingElement;
  s32 nextElement;
  s32 columnX;
  s32 columnY;
  s32 columnZ;
  if (destination == right)
  {
    result = &inPlaceResult;
  }
  rowX = left->v[0];
  rowY = left->v[1];
  rowZ = left->v[2];
  result->v[0] = (((((s64) rowX) * right->v[0]) + (((s64) rowY) * right->v[3])) + (((s64) rowZ) * right->v[6])) >> 12;
  result->v[1] = (((((s64) rowX) * right->v[1]) + (((s64) rowY) * right->v[4])) + (((s64) rowZ) * right->v[7])) >> 12;
  columnX = right->v[2];
  columnY = right->v[5];
  columnZ = right->v[8];
  pendingElement = (((((s64) rowX) * columnX) + (((s64) rowY) * columnY)) + (((s64) rowZ) * columnZ)) >> 12;
  rowX = left->v[3];
  rowY = left->v[4];
  rowZ = left->v[5];
  nextElement = (((((s64) rowX) * columnX) + (((s64) rowY) * columnY)) + (((s64) rowZ) * columnZ)) >> 12;
  result->v[2] = pendingElement;
  result->v[5] = nextElement;
  result->v[4] = (((((s64) rowX) * right->v[1]) + (((s64) rowY) * right->v[4])) + (((s64) rowZ) * right->v[7])) >> 12;
  columnX = right->v[0];
  columnY = right->v[3];
  columnZ = right->v[6];
  pendingElement = (((((s64) rowX) * columnX) + (((s64) rowY) * columnY)) + (((s64) rowZ) * columnZ)) >> 12;
  rowX = left->v[6];
  rowY = left->v[7];
  rowZ = left->v[8];
  nextElement = (((((s64) rowX) * columnX) + (((s64) rowY) * columnY)) + (((s64) rowZ) * columnZ)) >> 12;
  result->v[3] = pendingElement;
  result->v[6] = nextElement;
  result->v[7] = (((((s64) rowX) * right->v[1]) + (((s64) rowY) * right->v[4])) + (((s64) rowZ) * right->v[7])) >> 12;
  pendingElement = (((((s64) rowX) * right->v[2]) + (((s64) rowY) * right->v[5])) + (((s64) rowZ) * right->v[8])) >> 12;
  rowY = left->v[10];
  rowX = left->v[9];
  rowZ = left->v[11];
  {
    s64 translationDot;
    translationDot = ((((s64) rowX) * right->v[2]) + (((s64) rowY) * right->v[5])) + (((s64) rowZ) * right->v[8]);
    result->v[8] = pendingElement;
    result->v[11] = (s32)((s64)(u32)right->v[11] + (translationDot >> 12));
  }
  result->v[10] = right->v[10] + ((((((s64) rowX) * right->v[1]) + (((s64) rowY) * right->v[4])) + (((s64) rowZ) * right->v[7])) >> 12);
  result->v[9] = right->v[9] + ((((((s64) rowX) * right->v[0]) + (((s64) rowY) * right->v[3])) + (((s64) rowZ) * right->v[6])) >> 12);
  if (result == (&inPlaceResult))
  {
    *destination = inPlaceResult;
  }
}
#pragma opt_propagation on
extern void func_02002274(const s32 *, s32 *);
extern void func_02002194(const s32 *, const s32 *, s32 *);
extern s32 func_02002158(const s32 *, const s32 *);
void func_02001720(const s32 *cameraPosition, const s32 *cameraUp, const s32 *target, FxAffineMatrix43 *viewMatrix) {
    /* Build a Q20.12 look-at view matrix from the camera position, up vector, and target. */
    s32 backward[3];
    s32 right[3];
    s32 up[3];

    backward[0] = cameraPosition[0] - target[0];
    backward[1] = cameraPosition[1] - target[1];
    backward[2] = cameraPosition[2] - target[2];
    func_02002274(backward, backward);

    func_02002194(cameraUp, backward, right);
    func_02002274(right, right);

    func_02002194(backward, right, up);

    viewMatrix->v[0] = right[0];
    viewMatrix->v[1] = up[0];
    viewMatrix->v[2] = backward[0];
    viewMatrix->v[3] = right[1];
    viewMatrix->v[4] = up[1];
    viewMatrix->v[5] = backward[1];
    viewMatrix->v[6] = right[2];
    viewMatrix->v[7] = up[2];
    viewMatrix->v[8] = backward[2];

    viewMatrix->v[9] = -func_02002158(cameraPosition, right);
    viewMatrix->v[10] = -func_02002158(cameraPosition, up);
    viewMatrix->v[11] = -func_02002158(cameraPosition, backward);
}

void func_02001834(u32 *p) {
    u32 i;
    for (i = 0; i < 16; i++) p[i] = 0;
    p[0] = 0x1000;
    p[5] = 0x1000;
    p[10] = 0x1000;
    p[15] = 0x1000;
}

void func_02001860(const s32 (*src)[4], s32 (*dst)[3]) {
    s32 i;
    for (i = 0; i < 4; i++) {
        dst[i][0] = src[i][0];
        dst[i][1] = src[i][1];
        dst[i][2] = src[i][2];
    }
}

#pragma push
#pragma scheduling off
/* Multiply two 20.12 fixed-point matrices, preserving aliased right-hand input. */
void func_02001894(const Mtx44 *left, const Mtx44 *right, Mtx44 *result)
{
  Mtx44 aliasBuffer;
  Mtx44 *destination = &aliasBuffer;
  s32 x;
  s32 y;
  s32 z;
  s32 w;
  s32 previousRowElement;
  s32 currentRowElement;
  s32 columnX;
  s32 columnY;
  s32 columnZ;
  if (result != right)
  {
    destination = result;
  }
  x = left->v[0];
  y = left->v[1];
  z = left->v[2];
  w = left->v[3];
  destination->v[0] = ((((((s64) x) * right->v[0]) + (((s64) y) * right->v[4])) + (((s64) z) * right->v[8])) + (((s64) w) * right->v[12])) >> 12;
  destination->v[1] = ((((((s64) x) * right->v[1]) + (((s64) y) * right->v[5])) + (((s64) z) * right->v[9])) + (((s64) w) * right->v[13])) >> 12;
  destination->v[3] = ((((((s64) x) * right->v[3]) + (((s64) y) * right->v[7])) + (((s64) z) * right->v[11])) + (((s64) w) * right->v[15])) >> 12;
  columnX = right->v[2];
  columnY = right->v[6];
  columnZ = right->v[10];
  previousRowElement = ((((((s64) x) * columnX) + (((s64) y) * columnY)) + (((s64) z) * columnZ)) + (((s64) w) * right->v[14])) >> 12;
  x = left->v[4];
  y = left->v[5];
  z = left->v[6];
  w = left->v[7];
  currentRowElement = ((((((s64) x) * columnX) + (((s64) y) * columnY)) + (((s64) z) * columnZ)) + (((s64) w) * right->v[14])) >> 12;
  destination->v[2] = previousRowElement;
  destination->v[6] = currentRowElement;
  destination->v[5] = ((((((s64) x) * right->v[1]) + (((s64) y) * right->v[5])) + (((s64) z) * right->v[9])) + (((s64) w) * right->v[13])) >> 12;
  destination->v[7] = ((((((s64) x) * right->v[3]) + (((s64) y) * right->v[7])) + (((s64) z) * right->v[11])) + (((s64) w) * right->v[15])) >> 12;
  columnX = right->v[0];
  columnY = right->v[4];
  columnZ = right->v[8];
  previousRowElement = ((((((s64) x) * columnX) + (((s64) y) * columnY)) + (((s64) z) * columnZ)) + (((s64) w) * right->v[12])) >> 12;
  x = left->v[8];
  y = left->v[9];
  z = left->v[10];
  w = left->v[11];
  currentRowElement = ((((((s64) x) * columnX) + (((s64) y) * columnY)) + (((s64) z) * columnZ)) + (((s64) w) * right->v[12])) >> 12;
  destination->v[4] = previousRowElement;
  destination->v[8] = currentRowElement;
  destination->v[9] = ((((((s64) x) * right->v[1]) + (((s64) y) * right->v[5])) + (((s64) z) * right->v[9])) + (((s64) w) * right->v[13])) >> 12;
  destination->v[11] = ((((((s64) x) * right->v[3]) + (((s64) y) * right->v[7])) + (((s64) z) * right->v[11])) + (((s64) w) * right->v[15])) >> 12;
  columnX = right->v[2];
  columnY = right->v[6];
  columnZ = right->v[10];
  previousRowElement = ((((((s64) x) * columnX) + (((s64) (y & 0xFFFFFFFFFFFFFFFFu)) * columnY)) + (((s64) z) * columnZ)) + (((s64) w) * right->v[14])) >> 12;
  x = left->v[12];
  y = left->v[13];
  z = left->v[14];
  w = left->v[15];
  currentRowElement = ((((((s64) x) * columnX) + (((s64) y) * columnY)) + (((s64) z) * columnZ)) + (((s64) w) * right->v[14])) >> 12;
  destination->v[10] = previousRowElement;
  destination->v[14] = currentRowElement;
  destination->v[13] = ((((((s64) x) * right->v[1]) + (((s64) y) * right->v[5])) + (((s64) z) * right->v[9])) + (((s64) w) * right->v[13])) >> 12;
  destination->v[12] = ((((((s64) x) * right->v[0]) + (((s64) y) * right->v[4])) + (((s64) z) * right->v[8])) + (((s64) w) * right->v[12])) >> 12;
  destination->v[15] = ((((((s64) x) * right->v[3]) + (((s64) y) * right->v[7])) + (((s64) z) * right->v[11])) + (((s64) w) * right->v[15])) >> 12;
  if (destination == (&aliasBuffer))
  {
    *result = aliasBuffer;
  }
}
#pragma pop
s32 func_02001fb0(s32, s32);
s64 func_02001fd0(void);
s32 func_02001ff4(void);
/* Build a fixed-point perspective matrix with a configurable homogeneous W scale. */
void func_02001c50(s32 sinHalfFov, s32 cosHalfFov, s32 aspectRatio, s32 nearPlane, s32 farPlane, s32 wScale, s32 *matrix) {
    s32 cotHalfFov = func_02001fb0(cosHalfFov,sinHalfFov);
    s64 inverseDepthRange;
    s32 twiceNear;
    *(u64 *)FX_DIV_NUMERATOR_ADDRESS = (u64)FX_PROJECTION_ONE << 32;
    *(s64 *)FX_DIV_DENOMINATOR_ADDRESS = (u32)(nearPlane-farPlane);
    if(wScale != FX_PROJECTION_ONE) cotHalfFov = cotHalfFov * wScale / FX_PROJECTION_ONE;
    matrix[1]=0;matrix[2]=0;matrix[3]=0;matrix[4]=0;
    matrix[5]=cotHalfFov;
    matrix[6]=0;matrix[7]=0;matrix[8]=0;matrix[9]=0;
    matrix[11]=-wScale;
    matrix[12]=0;matrix[13]=0;matrix[15]=0;
    inverseDepthRange=func_02001fd0();
    *(s64 *)FX_DIV_NUMERATOR_ADDRESS = (s64)cotHalfFov << 32;
    *(s64 *)FX_DIV_DENOMINATOR_ADDRESS = (u32)aspectRatio;
    if(wScale != FX_PROJECTION_ONE) inverseDepthRange=inverseDepthRange*wScale/FX_PROJECTION_ONE;
    twiceNear=nearPlane+nearPlane;
    matrix[10]=(inverseDepthRange*(farPlane+nearPlane)+FX_PROJECTION_ROUND_32)>>32;
    matrix[14]=(inverseDepthRange*(s32)(((s64)twiceNear*farPlane+FX_PROJECTION_ROUND_12)>>12)+FX_PROJECTION_ROUND_32)>>32;
    matrix[0]=func_02001ff4();
}

