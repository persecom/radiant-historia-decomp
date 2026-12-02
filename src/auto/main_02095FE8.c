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
#pragma scheduling off
void func_02095fe8(u8 *arg0) {
    u8 *obj = *(u8 **)arg0;
    u8 **gp = &data_02160110;
    u8 *parent = *(u8 **)(arg0 + 0x14);
    u8 *p = *(u8 **)(parent + 8);
    s16 r8, r9;

    *(u16 *)(*gp + 0xce) = *(u16 *)p;
    (*gp)[0xd0] = obj[0x114];
    (*gp)[0xd1] = ((u8 (*)(u8 *))func_020329d8)(arg0);
    func_02093510(p, 0xd);
    func_02093510(p, 6);
    func_02093510(p, 2);
    func_0209353c(0x1e, 0, (s16)(*(s16 *)(p + 0xe) - 2));
    p = func_02093658(0x1e);
    r8 = *(s16 *)(p + 0xc);
    r9 = *(s16 *)(p + 0xe);
    func_02093424(p, 1);
    func_02093510(p, 0x7b);
    func_020938b0(func_020936f8((u16)(*(u16 *)(obj + 0x90) + 7), 0x1e, r8, r9, 0, 4, 0x7b), 0xf, 0x7b);
}
#pragma pop
