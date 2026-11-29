/* 35 functions from 0x02134F44 to 0x02135F40 (main), found by ds-decomp. */
#include "common.h"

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
typedef struct {
    u8 field_0[0x26];
    u16 field_26;
    u16 field_28;
    u8 field_2a[0xa];
} Unk_02175ab8;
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
s16 func_02135d94(u8 *arg0) {
    return *(s16 *)(arg0 + 0x26);
}

u8 *func_02135d9c(s32 arg0, s32 arg1, u16 arg2) {
    s32 i;
    u8 *entry;
    for (i = 0; i < 8; i++) {
        if (*(u16 *)((u8 *)data_02175ab8 + i * 0x34) == 0) {
            break;
        }
    }
    if (i == 8) {
        return NULL;
    }
    entry = (u8 *)data_02175ab8 + i * 0x34;
    *(u32 *)(entry + 4) = arg0 * 0x1800 + arg1;
    *(u32 *)(entry + 8) = 0x10;
    *(u16 *)(entry + 0x18) = 0x1800;
    *(u16 *)(entry + 0) = 1;
    *(u16 *)(entry + 2) = arg2;
    *(u32 *)(entry + 0x14) = 0;
    return entry;
}

s32 func_0201f884(s32);
s32 func_02020888(s32,s32);
s32 func_020203d4(s32,s32);
s32 func_0201ff0c(s32);
s32 func_02135e18(void *arg0, s32 rate) {
u8 *p = arg0;
if (p == NULL) return 0;
if (*(s16 *)(p+0x26)) {
if (rate == 4091) { *(s16 *)(p+0x28)=1; rate=32728; }
else if (rate == 8182) { *(s16 *)(p+0x28)=2; rate=32728; }
else if (rate == 12273) { *(s16 *)(p+0x28)=3; rate=32728; }
else if (rate == 16364) { *(s16 *)(p+0x28)=4; rate=32728; }
else if (rate == 20455) { *(s16 *)(p+0x28)=5; rate=32728; }
else if (rate == 24546) { *(s16 *)(p+0x28)=6; rate=32728; }
else *(s16 *)(p+0x28)=8;
} else *(s16 *)(p+0x28)=8;
*(s32 *)(p+8)=func_0201ff0c(func_020203d4(0x3f000000,func_02020888(0x48ffb0e0,func_0201f884(rate))));
return rate;
}

void func_02135f0c(void *arg0, u16 *arg1, u16 *arg2) {
    u16 ime = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    *arg1 = *(u16 *)((u8 *)arg0 + 0x1e);
    *arg2 = *(u16 *)((u8 *)arg0 + 0x1c);
    (void)*(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = ime;
}

