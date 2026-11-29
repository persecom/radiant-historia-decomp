/* 35 functions from 0x02134F44 to 0x02135F40 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 pad[0x26]; u16 a; u16 b; u8 tail[0xc]; } Entry_02135d4c;

extern u8 data_021759b4[256];
extern u32 data_021759ac[2];
extern void func_02013878(void *, s32, u32);
extern void func_0213689c(void *);
extern s32 func_02134c94(u8 *);
extern void func_02134f44(u8 *);
extern s32 func_02134edc(u8 *);
extern s32 func_02136930(void *);
extern void func_02134cb4(u8 *, s32, s32);
extern s32 func_02135920();
extern s32 func_02135960(u8 *, s32, s32);
extern void func_02135984(u8 *, s32, s32);
extern u32 data_02175ab8[104];
typedef struct { u8 pad[0x26]; u16 f26; u16 f28; u8 tail[0xa]; } Rec02135d4c;
extern void func_021147e8(void *, s32, s32);
extern void func_0211470c(void *);
extern void func_02135f0c(void *, u16 *, u16 *);

typedef struct {
    s8 field_0;
    u8 field_1[0xab];
} Unk_021756d8;
extern Unk_021756d8 data_021756d8[4];

extern void func_0213807c(void);
void func_02013858(void *,void *,s32);
void func_0212761c(s16 *,s32,s16 *,s32);
u16 func_02135f7c(u8 *,u32,u16 *);
void func_02136138(void *,void *,u16);
void func_02135abc(u8 *,s16 *,s32);
void func_02135b1c(u8 *,s16 *,s32,s16 **);
void func_02137f80(void *,s32,void *,void *);
#pragma push
#pragma optimization_level 3

#pragma pop

extern u8 data_0215be8c[];
extern s16 func_02135d94(u8 *);
extern void func_02135c8c(void *);
extern s32 func_02135e18(void *, s32);

extern void func_0212a9dc(void);
extern void func_0212a9e8(void);
extern void func_02114728(u8 *, s16);

#pragma opt_lifetimes off

extern void func_02114794(u8 *, s32, s32);

#pragma opt_common_subs off

#pragma opt_common_subs on

#pragma push
#pragma scheduling off

#pragma pop

extern void func_0213808c(void);

extern void func_02016e88(void *, void *, s32);
extern void func_02135d4c(s32, u16);
extern void func_02135d24(u16);
extern s32 data_02175ab4;

extern void *memset(void *, int, unsigned long);

#pragma push
#pragma opt_propagation off

#pragma push
#pragma opt_schedule off
void func_02135d4c(s32 arg0, u16 arg1)
{
  u16 eight = 8;
  u8 *new_var2;
  s32 stride;
  s32 i;
  if (arg0 == 0)
  {
    new_var2 = data_02175ab8;
    i = 0;
    stride = 0x34;
    do
    {
      u8 *entry = new_var2 + (i * stride);
      *((u16 *) (entry + 0x26)) = arg1;
      *((u16 *) (entry + 0x28)) = eight;
      i++;
    }
    while (i < 8);
    return;
  }
  *((u16 *) (((u8 *) arg0) + 0x26)) = arg1;
  *((u16 *) (((u8 *) arg0) + 0x28)) = eight;
}
#pragma pop
