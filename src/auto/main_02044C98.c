/* 16 functions from 0x020447A4 to 0x020451FC (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 lo; s32 hi; } Bounds_02044c98;
extern u32 gLcgState[3];
extern u8 *data_0216009c;
extern u8 *data_02155984;
extern void func_02108c24(s32,s32);
extern void func_02077688(void);
extern void func_02044cfc(void);
extern void func_020a4c98(s32);
extern void func_020468b0(s32);
extern void func_02052904(s32);
extern void func_0207c124(void);
extern void func_0203d970(void *);
extern void func_0203df40(void *);
 static inline u16 random_4487c(u16 max) {
 u32 seed=gLcgState[1]*gLcgState[0]+gLcgState[2];
 u32 value;
 gLcgState[0]=seed;
   value=seed>>16;
  if(max) value=(value*max)>>16;
  return value;
 }
extern s32 data_02162870[2], data_02162868[2], data_02162814[2], data_02162884[2];
static inline s32 abs_4487c(s32 x) { return x < 0 ? -x : x; }
static inline s32 random_signed_4487c(u8 **obj) {
 if((*obj)[13]) return (s32)random_4487c((*obj)[13]*2)-(*obj)[13];
 return 0;
}
extern u8 *data_021600ac;
extern u8 *func_020f52dc(void *, s32, s32);
extern void func_020f5364(void *, void *);

extern u32 data_021600b0[3];
extern void *data_021600b8;
extern u8 *data_021600a8[2];

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
} S_02044a98;

extern S_02044a98 data_0213f2d0;
extern void func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
extern void func_020a9610(void *, u32, u32, u32, u32, u32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void *func_02044aec(void *, u16);
extern u8 *data_02160200;
extern void *data_02155c3c;
extern void func_0205a3cc(void *);
extern void *func_0210c594(u32, void *);
extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_020ecaa4(void *);
extern void *func_020eca60(void);
extern void func_020ecd10(void *, u32, u32);
extern s16 data_02162908[2];
typedef struct { s32 x; s32 y; } XY_02044c98;
typedef struct { s32 a; s32 b; } AB_02044c98;
extern u8 *data_021600f0;
extern u32 data_0216bf84;
extern u8 *data_02160204;
extern u8 *gFieldMgr;
extern u32 func_02109754(u32);
extern void func_02059888(void);

extern u8 data_02146334[];

#pragma push
#pragma opt_lifetimes off

#pragma pop

#pragma push
#pragma optimization_level 4

#pragma push
#pragma optimization_level 4
#pragma opt_scheduling off
#pragma opt_lifetimes off
#pragma opt_propagation off
u8 func_02044c98(void)
{
  u8 *p = data_021600a8[1];
  u8 *q = *((u8 **) (p + 0x68));
  s32 y = data_02162908[1];
  s32 a = *((s32 *) (q + 0xfc));
  s32 b = *((s32 *) (q + 0x100));
  s32 xmin = a - 0x10;
  s32 xmax = a + 0x10;
  s32 x = data_02162908[0];
  s32 ymin = b - 0x20;
  return (((x >= xmin) && (x <= xmax)) && (y >= ymin)) && (y <= b);
}
#pragma pop
extern void func_020544d8(void *, s32);
extern void func_020a4c98(s32);
