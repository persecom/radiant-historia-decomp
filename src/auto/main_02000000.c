/* 35 functions from 0x02000000 to 0x02000F44 (main), found by ds-decomp. */
#include "common.h"

extern u32 data_02160204;

typedef struct { u32 v; } OneWord;
typedef struct { u32 a, b, c, d; } FourWords;
#include "fx_matrix22.h"
typedef FxMatrix22 Mat4;
typedef FxMatrix22Left MatA;
typedef struct { s32 v[9]; } Mtx9;
typedef struct { s32 a0; s32 a1, a2; s32 a3, a4; s32 a5, a6, a7, a8; } MtxFields;
typedef struct { u32 x, y; } Pair;
typedef union { u32 u; struct { u32 pad : 12; u32 val : 20; } b; } FX;

void func_02110000(void);
void func_021100d8(void);
void func_02008414(void);
void func_0200093c(u32 data, void *dest, u32 size) {
    u32 *p = (u32 *)dest;
    u32 *end = (u32 *)((u8 *)dest + size);
    while (p < end) {
        *p++ = data;
    }
}

void AutoloadCallback(void) {
}

void func_02000b60(void) {
}

void func_02000b64(void) {
}

/* Initialize the game runtime if needed, run its mode loop, then terminate. */
void main(void) {
    if (data_02160204 == 0) {
        func_02110000();
    }
    func_021100d8();
    func_02008414();
}

#pragma opt_propagation off
void func_02000bec(u32 *p) { p[2]=0; p[1]=0; p[3]=0x1000; p[0]=0x1000; }
#pragma opt_propagation on
/* Multiply two fixed-point 2x2 matrices, allowing the destination to alias the right operand. */
void func_02000c04(const FxMatrix22Left *left, FxMatrix22 *right, FxMatrix22 *result) {
    FxMatrix22 temporary;
    FxMatrix22 *destination;
    s32 rowX, rowY;
    if (result == right) {
        destination = &temporary;
    } else {
        destination = result;
    }
    rowX = left->v[0];
    rowY = left->v[1];
    destination->v[0] = (s32)(((s64)rowX * right->v[0] + (s64)rowY * right->v[2]) >> FX_MATRIX22_FRACTION_BITS);
    destination->v[1] = (s32)(((s64)rowX * right->v[1] + (s64)rowY * right->v[3]) >> FX_MATRIX22_FRACTION_BITS);
    rowX = left->v[2];
    rowY = left->v[3];
    destination->v[2] = (s32)(((s64)rowX * right->v[0] + (s64)rowY * right->v[2]) >> FX_MATRIX22_FRACTION_BITS);
    destination->v[3] = (s32)(((s64)rowX * right->v[1] + (s64)rowY * right->v[3]) >> FX_MATRIX22_FRACTION_BITS);
    if (destination == &temporary) {
        *result = temporary;
    }
}

void func_02000cb4(u64 *p) {
    p[4] = 0x1000ULL;
    p[0] = 0x0000000000001000ULL;
    p[1] = 0;
    p[2] = 0x0000000000001000ULL;
    p[3] = 0;
}

/* Scale each row of a 20.12 fixed-point matrix by its corresponding axis factor. */
void func_02000cd8(const Matrix33Fx *source, Matrix33Fx *destination, s32 scaleX, s32 scaleY, s32 scaleZ) {
    destination->m00 = (s64)scaleX * source->m00 >> MATRIX33_FRACTION_BITS;
    destination->m01 = (s64)scaleX * source->m01 >> MATRIX33_FRACTION_BITS;
    destination->m02 = (s64)scaleX * source->m02 >> MATRIX33_FRACTION_BITS;
    destination->m10 = (s64)scaleY * source->m10 >> MATRIX33_FRACTION_BITS;
    destination->m11 = (s64)scaleY * source->m11 >> MATRIX33_FRACTION_BITS;
    destination->m12 = (s64)scaleY * source->m12 >> MATRIX33_FRACTION_BITS;
    destination->m20 = (s64)scaleZ * source->m20 >> MATRIX33_FRACTION_BITS;
    destination->m21 = (s64)scaleZ * source->m21 >> MATRIX33_FRACTION_BITS;
    destination->m22 = (s64)scaleZ * source->m22 >> MATRIX33_FRACTION_BITS;
}

#pragma thumb on
#pragma optimization_level 1
void func_02000da0(volatile s32 *p,s32 a,s32 b) {
p[0]=4096; p[1]=0; p[2]=0; p[3]=0; p[4]=b; p[5]=a;
p[6]=0; p[7]=-a; p[8]=b;
}
#pragma thumb on
