/* 38 functions from 0x021078D0 to 0x021088CC (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 x, y, z; } Vec_02108258;
typedef struct { u32 a, b; } Pair_02108258;
typedef struct { u32 a, pad, b; } Pair8_02108258;
typedef struct { u8 _0[0x48]; volatile u32 x; u32 _4c; volatile u32 z; u32 dx; u32 _58; u32 dz; } S02108258;
extern void func_02002274(void *, void *);
static inline void setvec_02108258(Vec_02108258 *v, Vec_02108258 *w, s32 z, s32 x) { v->x=x; v->z=z; func_02002274(v,w); }
static inline void copynorm_02108258(void *d, void *d2, u32 x, u32 z) { *(u32 *)d = x; *(u32 *)((u8 *)d + 8) = z; func_02002274(d, d2); }
extern char data_021559b0[], data_021559b8[];
extern u8 data_02161198[], data_021612c8[], data_02161230[];
extern u32 data_02162834[];
typedef struct { unsigned char bit0:1; unsigned char flip:1; unsigned char visible:1; unsigned char rest:5; } RenderFlags;

extern void func_021190bc(void *, void *);
extern void func_021190d4(void *, void *);
extern s32 func_021083d8(void *, u32, u32, u32, u32);
extern void *func_02117630(void *, s32);
extern void *func_0210c518(u32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_021086f8(u8 *);
extern void func_02119000(void *, void *, void *);
extern void func_02108680(void *, s32, s32);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_0210c5dc(void *);
extern u32 data_02162860;
extern s16 gSinCosTable[];

static inline s16 FX_SinIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2];
}

static inline s16 FX_CosIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2 + 1];
}

static inline s32 FX_Mul12(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern void func_02107d84(u32, u32, u32, u32);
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

extern u32 data_02155984;
extern s32 func_02108258(u32);

#pragma push
#pragma optimization_level 4

#pragma opt_register_coloring off
#pragma opt_dead_code off
s32 func_02108258(u32 arg0) {
    u8 *p = (u8 *)arg0;
    u32 x;
    u32 z;
    u32 *out;
    func_02002128(p + 0x20, p + 0x14, p + 0x48);
    func_02002274(p + 0x48, p + 0x48);
    x = *(volatile u32 *)(p + 0x48);
    z = *(volatile u32 *)(p + 0x50);
    out = (u32 *)(p + 0x54);
    out[0] = x;
    out[2] = z;
    func_02002274(out, out);
}
extern void func_0210c35c(void *, u32, u32, u32);
extern void func_0210a76c(void *);
extern void func_0210aa14(void *);
