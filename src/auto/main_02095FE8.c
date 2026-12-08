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

void func_02095fe8(u8 *arg0) {
    u8 **gptr = (u8 **)&data_02160110;
    u8 *group; u8 *sprite;
    u8 *actor;
    s16 x, y;
    s32 n;
    s32 z;
    s32 tag;

    group = *(u8 **)(*(u8 **)(arg0 + 0x14) + 8);
    actor = *(u8 **)arg0;
    *(u16 *)(*gptr + 0xce) = *(u16 *)group;
    (*gptr)[0xd0] = actor[0x114];
    (*gptr)[0xd1] = ((u8 (*)(u8 *))func_020329d8)(arg0);
    func_02093510(group, 0xd);
    func_02093510(group, 6);
    func_02093510(group, 2);
    n = 0x1e;
    z = 0;
    func_0209353c(n, z, (s16)(*(s16 *)(group + 0xe) - 2));
    sprite = (u8 *)func_02093658(n);
    x = *(s16 *)(sprite + 0xc);
    y = *(s16 *)(sprite + 0xe);
    func_02093424(sprite, 1);
    tag = 0x7b;
    func_02093510(sprite, tag);
    func_020938b0(func_020936f8((u16)(*(u16 *)(actor + 0x90) + 7), n, x, y, z, 4, tag), 0xf, tag);
}
