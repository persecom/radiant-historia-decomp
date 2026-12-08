/* 57 functions from 0x02129A6C to 0x0212A9FC (main), found by ds-decomp. */
#include "common.h"
extern char data_02156a84[], data_02156aa4[], data_02156ac4[], data_02156ae4[];
extern void func_0212be08(void *,void *);
extern s32 func_0212b5ac(void *,s32,void *,void *,void *,void *,void *,void *,void *,void *);
extern s32 func_0212b72c(void *,s32,void *,void *);
extern s32 func_0212b69c(void *,s32,void *);
extern s32 func_0212b7ac(void *,s32,void *,void *);
extern s32 func_0212b8e0(void *,s32,void *,void *,void *,void *,void *,void *,void *);
extern s32 func_0212bad8(void *,s32,void *,void *,void *,void *);
extern void func_02129708(void *,s32,s32);
extern void func_0212bda8(char *);
extern s32 data_02156a80;
extern char data_02156b30[];
extern char data_02156b38[];
extern void func_02132c40(void *,s32,const char *,...);
extern s16 data_02145088[];

extern void func_021297c0(void *, u32, u32, u32, u32);
extern void func_021297f8(void *, u32, u32, u32, u32);
extern void func_02129830(void *);
extern void func_0212a71c(u16 *, s16 *, s32);

extern void func_0213807c(void);
extern void func_02129624(void);
extern void func_02129a50(void);
extern void func_02129798(void *);
extern void func_02013878(void *, s32, u32);
extern void func_0212a0e4();
extern void *memset(void *, int, unsigned long);
extern u32 data_021735a4[244];
extern u8 data_0217358c[12];
extern volatile u32 data_02173974[2];
extern s32 func_02129db4(void *, void *, u32);

#pragma intrinsics on

#pragma intrinsics off

#pragma opt_propagation off

#pragma opt_propagation on
void *func_0212965c(void);
void func_02129d80(u8 *);

void func_02129724(void *,void *,void *);
void func_0212976c(void *,s32,s32,s32);
s32 func_0212a2dc(u8 *,u32,s16 *,s16 *,s16 *);

extern void func_02129624(void);
extern void func_02129a50(void);

extern char data_02156b08[];
extern void func_0212bda8(char *);
extern void func_02129748(void *, void *, void *);
extern void func_0212977c(void *, void *, void *, void *);
extern void func_02129724(void *, void *, void *);
extern void func_0212976c(void *, s32, s32, s32);

extern u64 _s32_div_f(s32, s32);

extern u64 _s32_div_f(s32, s32);
extern void func_0212984c(void *);
extern void func_02129878(void *);

#pragma scheduling off

#pragma scheduling on

#pragma scheduling off

#pragma push
#pragma optimization_level 2
#pragma opt_lifetimes off
#pragma opt_cse off
#pragma opt_coalescing off
#pragma opt_scheduling on
void func_0212a61c(u8 *p) {
    register s32 rounded, length, blocks, unit, start, count;
    s32 remaining, end, format, limit, span, max;
    format = *(s32 *)(p + 0x50);
    count = *(s32 *)(p + 0x4c) / format;
    remaining = *(s32 *)(p + 0x70);
    start = *(s32 *)(p + 0x58);
    unit = *(s32 *)(p + 0x68);
    length = *(s32 *)(p + 0x6c);
    rounded = remaining + start - 1;
    limit = rounded / start;
    rounded = start - 1 - rounded % start;
    end = *(s32 *)(p + 0x60);
    blocks = (start + (end - unit) - 1) / start;
    span = blocks * start;
    if (limit < blocks) {
        unit += span;
        if (unit - rounded < end) blocks++;
    }
    if (remaining < length) length += rounded;
    max = length / start;
    if (count > max) count = max;
    if (count > limit) count = limit;
    if (count > blocks) count = blocks;
    if (format == 2) func_0212a5d4(p, count);
    else func_0212a594(p, count);
}
#pragma pop
