/* 15 functions from 0x020A47C8 to 0x020A56CC (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02162884;
extern s32 data_02162814;
extern void func_0210d27c(s32);
typedef struct { s16 v[11]; } Rec11_020a4c98;
typedef struct { Rec11_020a4c98 rec[10]; } Buf220_020a4c98;
typedef struct { s16 v[110]; } Flat110_020a4c98;
extern const Buf220_020a4c98 data_021434a0;
extern const Buf220_020a4c98 data_021433c4;
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);

typedef struct UnkStruct_020a4f04 {
    u8 unk00[0x48];
    void *unk48;
} UnkStruct_020a4f04;

typedef struct UnkStruct_02160134 {
    UnkStruct_020a4f04 *unk00;
    void *unk04;
} UnkStruct_02160134;

typedef struct UnkStruct_02160200 {
    u8 unk00[0x15c];
    s32 unk15c;
    s32 unk160;
} UnkStruct_02160200;

extern UnkStruct_02160134 data_02160134;
extern u8 *data_02160130;
extern u32 data_02155c3c;
extern UnkStruct_02160200 *data_02160200;
extern void func_0210c5dc(void *);
extern void *func_0210c594(s32, u32);
typedef struct UnkStruct_020a48d0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unka;
    s16 unkc;
    s16 unke;
} UnkStruct_020a48d0;

typedef struct Unk20 {
    u16 unk[10];
} Unk20;

typedef struct Unk18 {
    u16 unk[9];
} Unk18;

typedef struct S16x10_020a49a4 { s16 m[10]; } S16x10_020a49a4;

extern const Unk20 data_02143388;
extern const Unk20 data_0214339c;
extern const S16x10_020a49a4 data_02143360;
extern u8 *gFieldMgr;
extern s32 func_02109754(s32);
extern void func_02109840(void),func_020a56cc(void);
extern void func_02109884(s32,s32),func_02108cc8(s32);

extern const Unk18 data_02143374;
extern const UnkStruct_020a48d0 data_02143350;
extern void func_021098ac(void *);
extern void linked_list_remove(void *, void *);

extern u32 (*data_02156150)(u32, s32, s32);
extern u32 (*data_02156158)(u32, s32, s32);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, u32);
extern void func_0200462c(void);
extern void func_020a4898(u32);

#pragma push
#pragma opt_reorder off

void func_020a49a4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8)
{
  S16x10_020a49a4 buf = *((const S16x10_020a49a4 *) (&data_02143360));
  s16 dx = arg3 / 3;
  s16 dy;
  s16 wl;
  s16 hl;
  s32 xv;
  s32 yv;
  s32 wv;
  s32 hv;
  s32 qv;
  s32 a8;
  s32 a7;
  s32 a4;
  a4 = arg4;
  dy = a4 / 3;
  if (arg3 > arg7)
  {
    dx = arg7 / 3;
  }
  a7 = arg7;
  a8 = arg8;
  wl = a7 - (dx * 2);
  hl = a8 - (dy * 2);
  buf.m[2] = arg2;
  buf.m[3] = dx;
  buf.m[4] = dy;
  buf.m[6] = arg6;
  buf.m[1] = arg1;
  buf.m[5] = arg5;
  buf.m[8] = dx;
  buf.m[9] = dy;
  buf.m[7] = arg0;
  func_021098ac(&buf);
  buf.m[2] = arg2;
  buf.m[3] = dx;
  xv = arg1 + dx;
  buf.m[4] = dy;
  buf.m[6] = arg6;
  buf.m[8] = wl;
  buf.m[1] = xv;
  wv = arg5 + dx;
  buf.m[5] = wv;
  buf.m[9] = dy;
  buf.m[7] = arg0;
  func_021098ac(&buf);
  buf.m[1] = (arg1 + arg3) - dx;
  qv = (arg5 + a7) - dx;
  buf.m[5] = qv;
  buf.m[3] = dx;
  buf.m[4] = dy;
  buf.m[8] = dx;
  buf.m[2] = arg2;
  buf.m[6] = arg6;
  buf.m[9] = dy;
  buf.m[7] = arg0;
  func_021098ac(&buf);
  buf.m[1] = arg1;
  buf.m[3] = dx;
  buf.m[4] = dy;
  buf.m[5] = arg5;
  buf.m[8] = dx;
  buf.m[9] = hl;
  yv = arg2 + dy;
  buf.m[2] = yv;
  hv = arg6 + dy;
  buf.m[6] = hv;
  buf.m[7] = arg0;
  func_021098ac(&buf);
  buf.m[3] = dx;
  buf.m[1] = xv;
  buf.m[2] = yv;
  buf.m[4] = dy;
  buf.m[5] = wv;
  buf.m[6] = hv;
  buf.m[8] = wl;
  buf.m[9] = hl;
  buf.m[7] = arg0;
  func_021098ac(&buf);
  buf.m[2] = yv;
  buf.m[6] = hv;
  buf.m[9] = hl;
  buf.m[1] = (arg1 + arg3) - dx;
  buf.m[5] = qv;
  buf.m[3] = dx;
  buf.m[4] = dy;
  buf.m[8] = dx;
  buf.m[7] = arg0;
  func_021098ac(&buf);
  buf.m[1] = arg1;
  buf.m[5] = arg5;
  buf.m[2] = (arg2 + a4) - dy;
  buf.m[3] = dx;
  buf.m[4] = dy;
  buf.m[6] = (arg6 + a8) - dy;
  buf.m[8] = dx;
  buf.m[9] = dy;
  buf.m[7] = arg0;
  func_021098ac(&buf);
  buf.m[2] = (arg2 + a4) - dy;
  buf.m[1] = xv;
  buf.m[3] = dx;
  buf.m[4] = dy;
  buf.m[6] = (arg6 + a8) - dy;
  buf.m[5] = wv;
  buf.m[8] = wl;
  buf.m[9] = dy;
  buf.m[7] = arg0;
  func_021098ac(&buf);
  buf.m[1] = (arg1 + arg3) - dx;
  buf.m[2] = (arg2 + a4) - dy;
  buf.m[3] = dx;
  buf.m[4] = dy;
  buf.m[5] = qv;
  buf.m[6] = (arg6 + a8) - dy;
  buf.m[8] = dx;
  buf.m[9] = dy;
  buf.m[7] = arg0;
  func_021098ac(&buf);
}
#pragma pop
