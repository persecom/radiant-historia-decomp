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

void func_02000dbc(volatile s32 *p, s32 a, s32 b)
{
  p[0] = b;
  p[8] = b;
  p[1] = 0;
  p[3] = 0;
  p[5] = 0;
  p[7] = 0;
  s32 n = -a;
  s32 one = 4096;
  p[6] = a;
  p[4] = one;
  p[2] = n;
}
#pragma pop
#pragma thumb off
void func_02000dd8(s32 *p, s32 a, s32 b) {
    p[0] = b;
    p[1] = a;
    p[2] = 0;
    p[3] = -a;
    p[4] = b;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0x1000;
}

#pragma optimization_level 4
#pragma opt_propagation off
void func_02000df0(MtxFields *m, const MtxFields *v, s32 sn, s32 cs) {
    s64 t = 4096 - cs;
    s64 x = v->a0, y = v->a1, z = v->a2;
    s32 a, b;
    { s32 d = (t * (x * x)) >> 24; d += cs; m->a0 = d; }
    { s32 d = (t * (y * y)) >> 24; d += cs; m->a4 = d; }
    { s32 d = (t * (z * z)) >> 24; d += cs; m->a8 = d; }
    a = (t * x * y) >> 24;
    b = (sn * z) >> 12;
    m->a1 = a + b;
    m->a3 = a - b;
    a = (t * x * z) >> 24;
    b = (sn * y) >> 12;
    m->a2 = a - b;
    m->a6 = a + b;
    a = (t * y * z) >> 24;
    b = (sn * x) >> 12;
    m->a5 = a + b;
    m->a7 = a - b;
}
#pragma opt_propagation on
