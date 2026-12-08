/* 55 functions from 0x02004CD4 to 0x02005C90 (main), found by ds-decomp. */
#include "common.h"


extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];
extern u8 data_0215cd7c[];
extern u16 data_02145ba8[];
extern u8 data_0215cd84[];
extern u8 data_0215cd80[];
extern u32 func_020059e4(u32);
extern u32 func_020059b4(u32);
typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} UnkCD;
extern UnkCD data_0215cdac[];
extern UnkCD data_0215cdb0[];
extern UnkCD data_0215cdb4[];

extern u16 data_0215cd68;
extern u16 data_0215cd70;
extern u16 data_0215cd76;
extern u16 data_0215cd78;
extern u16 data_0215cd60[];
extern u16 data_0215cd22;
extern void func_02008390(u16, u16);
extern void func_02005bb0(s32, s32, s32, s32);
extern s32 func_02005398(u16 *);
extern void func_02004810(s32);
extern void func_020056c8(s32);
extern s32 func_0200a6e4(s32, u32, s32);
extern u16 data_0215cddc;
extern void func_02008414(void);
extern s32 func_02005c90(s32, s32, s32, s32);
extern void WaitByLoop(s32);

#pragma optimization_level 2

#pragma optimization_level 4

#pragma opt_common_subs on

extern u16 data_0215cd6e;

extern u16 data_0215cd6a;

extern u16 data_0215cd6c;

extern u16 data_0215cd72;

extern u16 data_0215cd74;

extern void func_020056c8(s32);

extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];
extern u8 data_0215cd7c[];
extern u16 data_02145ba8[];
extern u8 data_0215cd84[];
extern u8 data_0215cd80[];

#pragma push
#pragma scheduling off

#pragma pop

#pragma optimization_level 4

extern u8 SDK_IRQ_STACKSIZE[];

extern u16 data_0215cddc;

extern s32 data_0215cde0;
typedef struct { u32 f0; u16 f4; u16 f6; } Poll_02005ae0;
extern void func_02005bfc(s32, s32, s32);
extern void func_02008e24(s32, void *, s32);
extern void func_02005c80(s32, s32, s32);

#pragma push
#pragma opt_propagation off
void func_02005ae0(void)
{
  u8 *p;
  if (data_0215cde0 != 0)
  {
    return;
  }
  p = (u8 *) 0x02fffff0;
  *((u32 *) p) = 0;
  data_0215cde0 = 1;
  func_02005bfc(0x7e, (s32) p, 0);
  ;
  while ((*((volatile u16 *) (((u8 *) 0x02fffff0) + 6))) != 0)
  {
    WaitByLoop(0x400);
  }

  p = (u8 *) 0x02ffffb0;
  *((u32 *) p) = 0xffffffff;
  *((u32 *) (p + 4)) = 0xffff0000;
  func_02008e24(0, p + 0x10, 0x28);
  *((volatile u16 *) 0x04000204) |= 0x800;
  *((volatile u16 *) 0x04000204) |= 0x80;
  func_02005c80(0x7e, (s32) (p + 0x40), 0);
  func_02005bfc(0x7f, (s32) (p + 0x40), 0);
}
#pragma pop
