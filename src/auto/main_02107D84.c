/* 38 functions from 0x021078D0 to 0x021088CC (main), found by ds-decomp. */
#include "common.h"

extern void func_021190bc(void *, void *);
extern void func_021190d4(void *, void *);
extern s32 func_021083d8(void *, u32, u32, u32, u32);
extern void *func_02117630(void *, s32);
extern void *func_0210c518(u32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_021086f8(void);
extern void func_02119000(void *, void *, void *);
extern void func_02108680(void *, s32, s32);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_0210c5dc(void *);
extern u32 data_02162860;
extern const s16 gSinCosTable[];

static inline s16 FX_SinIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2];
}

static inline s16 FX_CosIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2 + 1];
}

static inline s32 FX_Mul12(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VecFx32;

extern u32 gLcgState[3];

static inline u16 rand_range_02107e4c(u16 max) {
    u32 x = gLcgState[1] * gLcgState[0] + gLcgState[2];
    gLcgState[0] = x;
    if (max == 0) {
        return (u16)(x >> 16);
    }
    return (u16)(((x >> 16) * max) >> 16);
}

extern void func_02107d84(u32, s32, s32, s32);
extern void func_02107e4c(void *);
extern void func_02002128(void *, void *, void *);
extern void func_02002274(void *, void *);
extern u32 data_02155984;
extern void func_02008f74(void *, s32, u32);
extern void func_02107cf4(void);
extern u8 data_0215599c[];
extern u8 data_02155988[];
extern u8 data_0216242c[];
extern u8 data_02162360[];
extern void func_0210dae0(void *);
extern void func_0210db40(void *);

extern void func_021254a8(void);
extern u8 data_02161088[28];
extern void func_02118178(void *, s32);
extern u8 data_021610a4[28];
extern void func_0211809c(void *, s32, s32);
extern void func_02119d48(void *);
extern void func_02119c80(void *);
extern void func_02119d38(void *, void *);
extern void func_02107860(void);

#pragma push
#pragma optimization_level 3
void func_02107d84(u32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  u8 *p = (u8 *) arg0;
  s32 idxA;
  s32 a1 = gSinCosTable[((arg2 >> 4) * 2) + 1];
  s32 idxB = (arg3 >> 4) * ((0, 2));
  s32 a0 = gSinCosTable[(arg2 >> 4) * 2];
  s32 b0;
  u8 *new_var;
  s32 b1 = gSinCosTable[idxB + 1];
  s32 a = (s32) (((a1 * ((s64) arg1)) + 0x800) >> 12);
  s32 dx = (s32) (((((s64) gSinCosTable[idxB]) * a) + 0x800) >> 12);
  u8 *new_var2;
  s32 dy = (s32) (((((s64) arg1) * a0) + 0x800) >> 12);
  s32 dz = (s32) (((((s64) b1) * a) + 0x800) >> 12);
  s32 x = (*((s32 *) (((u8 *) arg0) + 0x20))) - dx;
  s32 y = (*((s32 *) (p + 0x24))) + dy;
  unsigned char z = (*((s32 *) (p + 0x28))) + dz;
  *((s32 *) (p + 0x14)) = x;
  if ((arg2 >> 4) * 2)
  {
  }
  new_var = p;
  *((s32 *) (new_var + 0x18)) = y;
  do
  {
    *((s32 *) (new_var + 0x90)) = arg2;
    *((s32 *) (p + 0x1c)) = z;
    new_var2 = p + 0x94;
    *((s32 *) new_var2) = arg3;
    func_02108240();
  }
  while (0);
}
#pragma pop
extern u32 data_02162834[];
extern u8 data_02170204[];
extern u32 data_021701fc[];
extern VecFx32 data_0217043c;
extern VecFx32 data_02170448;
extern u8 data_02170248[];
extern VecFx32 data_02170454;
extern void func_0210c398(void *);
extern void func_021205ec(s32, void *, s32);
extern void func_02001c50(s32, s32, s32, s32, s32, s32, void *);
extern void func_02108258(void *);
extern void func_02001720(VecFx32 *, VecFx32 *, VecFx32 *, void *);
extern void func_0211d7a4(void);
extern void func_02001134(void *, void *);
