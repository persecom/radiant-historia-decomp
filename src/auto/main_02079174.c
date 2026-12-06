/* 9 functions from 0x020783E8 to 0x02079374 (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02170248[], data_02170204[];
extern void func_02002028(s32);
extern s64 func_02001fd0(void);
extern const s16 gSinCosTable[];
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void *func_02046f90(u32, u16);
extern void func_020477dc(void *, u32, u32);
extern void func_021167f0(void *, void *);
extern u64 data_02162658[3];
static inline u32 random_02078e1c(u32 limit) {
    u64 value = data_02162658[1] * data_02162658[0] + data_02162658[2];
    data_02162658[0] = value;
    return (u32)(((u64)(u32)(value >> 32) * limit) >> 32);
}
extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);
extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);

typedef struct Vec3_02078d8c {
    s32 x;
    s32 y;
    s32 z;
} Vec3_02078d8c;

typedef struct Obj_02078d8c {
    Vec3_02078d8c pos;
    u8 pad_0c[0x91];
    u8 unk_9d;
} Obj_02078d8c;

typedef struct Mgr_02078d8c {
    u8 pad_00[0x68];
    Obj_02078d8c *unk_68;
} Mgr_02078d8c;

typedef struct Node_020789ec {
    u8 pad_00[0x28];
    void *unk_28;
} Node_020789ec;

typedef struct Mgr_020789ec {
    u8 pad_00[0x7c];
    Node_020789ec *unk_7c;
} Mgr_020789ec;

extern Mgr_020789ec *gFieldMgr;
extern Mgr_02078d8c *data_021600ac;

void linked_list_remove(Node_020789ec **, Node_020789ec *);
void func_02047490(void *);
void func_0210c5dc(void *);
s32 func_0210c2f4(Obj_02078d8c *, Vec3_02078d8c *);

extern u16 data_02162908[];
extern u8 *data_02160200;
extern u16 data_021628fa[];
extern s32 func_02044c98(void);
extern void func_02002128(void *, void *, void *);
extern void func_020020f8(void *, void *, void *);
#pragma push
#pragma optimization_level 2

#pragma pop

extern u32 data_0216242c[];
void func_0210d27c(s32);
u32 func_02052a54(void *, s32);
s32 func_02078d8c(Obj_02078d8c *, s32);
void func_0207ae48(s32, s32);

extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);

#pragma push
#pragma optimization_level 3

#pragma push
#pragma optimization_level 4
#pragma opt_register_coloring off
void func_02079174(void)
{
  u32 seed = (gLcgState[1] * gLcgState[0]) + gLcgState[2];
  u16 r;
  Vec3_02078d8c pos;
  s32 x;
  s32 y;
  s32 z;
  s32 sx;
  s32 sy;
  s64 inv;
  const s32 *m;
  const long *p;
  gLcgState[0] = seed;
  r = ((seed >> 16) * 16) >> 16;
  if (r != 0)
  {
    return;
  }
  pos = *((Vec3_02078d8c *) data_0216244c);
  m = data_02170248;
  x = m[9] + ((s32) ((((((s64) pos.x) * ((volatile s32 *)m)[0]) + (((s64) pos.y) * m[3])) + (((s64) pos.z) * m[6])) >> 12));
  y = m[10] + ((s32) ((((((s64) pos.x) * m[1]) + (((s64) pos.y) * m[4])) + (((s64) pos.z) * m[7])) >> 12));
  z = m[11] + ((s32) ((((((s64) pos.x) * m[2]) + (((s64) pos.y) * m[5])) + (((s64) pos.z) * m[8])) >> 12));
  p = data_02170204;
  func_02002028(p[15] + ((s32) ((((((s64) x) * p[3]) + (((s64) y) * p[7])) + (((s64) z) * p[11])) >> 12)));
  sx = p[12] + ((s32) ((((((s64) x) * p[0]) + (((s64) y) * p[4])) + (((s64) z) * p[8])) >> 12));
  sy = p[13] + ((s32) ((((((s64) x) * p[1]) + (((s64) y) * p[5])) + (((s64) z) * p[9])) >> 12));
  inv = func_02001fd0();
  pos.z = 0;
  sy = (((s32) (((inv * sy) + 0x80000000LL) >> 32)) + 4096) >> 1;
  sy = (sy << 7) + (sy << 6);
  pos.y = ((192 - ((sy + (2048 & 0xFFFFu)) >> 12)) / 2) << 13;
  pos.x = ((((((((s32) (((inv * sx) + 0x80000000LL) >> 32)) + 4096) >> 1) * 256) + 2048) >> 12) / 2) << 13;
  func_0206e8f0(126, &pos, 3);
}
#pragma pop
