/* 14 functions from 0x02095874 to 0x02096740 (main), found by ds-decomp. */
#include "common.h"
extern void func_02094990(s32,s32);
extern void func_0209491c(s32,s32,s32);
extern u8 *data_02160090;

extern u8 *data_02160110;
extern void *func_02093658(u16);
extern void func_02093424(void *, s32);
extern u8 *func_02095198(void);
extern void func_02093358(u16, s32, s32);
extern void func_02093510(void *, s32);
extern u8 func_020329d8(void);
extern void func_0209353c(s32, s32, s16);
extern void *func_020936f8(s32, s32, s32, s32, s32, s32, s32);
extern void func_020938b0(void *, s32, s32);

void func_0209368c(u16,s32,s32);

#pragma opt_propagation off

#pragma opt_propagation on
extern void func_02094990(s32,s32);
extern void func_0209491c(s32,s32,s32);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma opt_lifetimes off

#pragma push
#pragma optimization_level 4
void func_02095fe8(u8 *arg0) {
    s32 zero = 0;
    s32 mode = 0x1e;
    u8 *p1 = *(u8 **)arg0;
    u8 *p2 = *(u8 **)(*(u8 **)(arg0 + 0x14) + 8);
    s16 x, y;

    *(u16 *)(data_02160110 + 0xce) = *(u16 *)p2;
    data_02160110[0xd0] = p1[0x114];
    data_02160110[0xd1] = ((u8 (*)(u8 *))func_020329d8)(arg0);
    func_02093510(p2, 0xd);
    func_02093510(p2, 6);
    func_02093510(p2, 2);
    func_0209353c(mode, zero, (s16)(*(s16 *)(p2 + 0xe) - 2));
    p2 = func_02093658(mode);
    x = *(s16 *)(p2 + 0xc);
    y = *(s16 *)(p2 + 0xe);
    func_02093424(p2, 1);
    func_02093510(p2, 0x7b);
    func_020938b0(func_020936f8((u16)(*(u16 *)(p1 + 0x90) + 7), mode, x, y, zero, 4, 0x7b), 0xf, 0x7b);
}
#pragma pop
