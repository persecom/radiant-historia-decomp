/* 35 functions from 0x02000000 to 0x02000F44 (main), found by ds-decomp. */
#include "common.h"

extern u32 data_02160204;

typedef struct { u32 v; } OneWord;
typedef struct { u32 a, b, c, d; } FourWords;
typedef struct { s32 v[4]; } Mat4;
typedef struct { s32 v[4]; } MatA;
typedef struct { s32 v[9]; } Mtx9;
typedef struct { s32 a0; s32 a1, a2; s32 a3, a4; s32 a5, a6, a7, a8; } MtxFields;
typedef struct { u32 x, y; } Pair;
typedef union { u32 u; struct { u32 pad : 12; u32 val : 20; } b; } FX;

void func_02110000(void);
void func_021100d8(void);
void func_02008414(void);

#pragma opt_propagation off

#pragma opt_propagation on

#pragma thumb on
#pragma optimization_level 1

#pragma thumb on
#pragma push
#pragma scheduling off

#pragma thumb off

#pragma optimization_level 4
#pragma opt_propagation off

/* Build a fixed-point rotation matrix from a unit axis and the angle's sine and cosine. */
void func_02000df0(RotationMatrixFx12 *matrix, const RotationMatrixFx12 *axis, s32 sine, s32 cosine) {
    s64 oneMinusCosine = ROTATION_FX12_ONE - cosine;
    s64 x = axis->_00, y = axis->_01, z = axis->_02;
    s32 symmetric, skew;
    { s32 diagonal = (oneMinusCosine * (x * x)) >> 24; diagonal += cosine; matrix->_00 = diagonal; }
    { s32 diagonal = (oneMinusCosine * (y * y)) >> 24; diagonal += cosine; matrix->_11 = diagonal; }
    { s32 diagonal = (oneMinusCosine * (z * z)) >> 24; diagonal += cosine; matrix->_22 = diagonal; }
    symmetric = (oneMinusCosine * x * y) >> 24;
    skew = (sine * z) >> 12;
    matrix->_01 = symmetric + skew;
    matrix->_10 = symmetric - skew;
    symmetric = (oneMinusCosine * x * z) >> 24;
    skew = (sine * y) >> 12;
    matrix->_02 = symmetric - skew;
    matrix->_20 = symmetric + skew;
    symmetric = (oneMinusCosine * y * z) >> 24;
    skew = (sine * x) >> 12;
    matrix->_12 = symmetric + skew;
    matrix->_21 = symmetric - skew;
}
#pragma opt_propagation on
