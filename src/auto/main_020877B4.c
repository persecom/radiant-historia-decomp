/* 5 functions from 0x02087754 to 0x02087F70 (main), found by ds-decomp. */
#include "common.h"
extern u32 gLcgState[3];

extern const u16 data_02140d10[10],data_02140cfc[10],data_02140ce8[10],data_02140d24[10];
extern void func_0210d27c(s32);


typedef struct {
    u8 pad[0x44];
    void *field_44;
    void *field_48;
    void *field_4c;
    u8 pad2[8];
    void *field_58;
} G_02085f50;

extern G_02085f50 *data_0216010c;
extern u32 func_02085110(u32);
extern void *func_02021f10(u32);

extern void func_02087f70(void);

#pragma push
#pragma opt_loop_invariants off
#pragma scheduling off

#pragma push
#pragma optimization_level 4
s32 func_020877b4(s32 arg, s16 who) {
    u8 *actor;
    s32 all = 1;
    s32 amount;
    s32 cost;
    u8 *entry;
    s16 kind;
    s16 i;
    s32 count;
    u8 *base;

    base = (u8 *)data_0216010c;
    cost = *(s16 *)(base + arg * 64 + 0x4890);
    actor = func_02021f10(func_02085110(base[0x50dc]));
    base = (u8 *)data_0216010c;
    entry = base + arg * 64 + 0x4800;
    kind = *(s16 *)(entry + 0x78);
    if (kind == 101) {
        u8 *entry = base + arg * 64 + 0x4800;
        amount = ((actor[0x43] * 5 + (data_02140d10[*(s16 *)(entry + 0x76) - 1] + ((*(u16 *)(actor + 0x1c) + *(s16 *)(actor + 0x28)) * 150) / 100)) * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 98)) / 100;
        if (amount >= data_02140cfc[*(s16 *)(entry + 0x76) - 1])
            amount = (data_02140cfc[*(s16 *)(entry + 0x76) - 1] * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 98)) / 100;
        else
            amount = (amount * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 98)) / 100;
        if (who == -1) {
            for (i = 0; i < (count = ((u8 *)data_0216010c)[0x614]); i++) {
                u8 *p = func_02021f10(func_02085110((u8)i));
                if (*(u16 *)(p + 16) != *(u16 *)(p + 18) + *(s16 *)(p + 36))
                    all = 0;
            }
            if (all == 1)
                return 0;
            for (i = 0; i < count; i++, count = ((u8 *)data_0216010c)[0x614]) {
                u8 *p = func_02021f10(func_02085110((u8)i));
                *(u16 *)(p + 16) += (u16)amount;
                if (*(volatile u16 *)(p + 16) > *(u16 *)(p + 18) + *(s16 *)(p + 36))
                    *(u16 *)(p + 16) = *(u16 *)(p + 18) + *(s16 *)(p + 36);
            }
        } else {
            u8 *p = func_02021f10(func_02085110(((u8 *)data_0216010c)[0x50de]));
            if (*(u16 *)(p + 16) == *(u16 *)(p + 18) + *(s16 *)(p + 36))
                return 0;
            *(u16 *)(p + 16) += (u16)amount;
            if (*(volatile u16 *)(p + 16) > *(u16 *)(p + 18) + *(s16 *)(p + 36))
                *(u16 *)(p + 16) = *(u16 *)(p + 18) + *(s16 *)(p + 36);
        }
    } else if (kind == 102) {
        u8 *entry = base + arg * 64 + 0x4800;
        amount = ((actor[0x43] / 5 + (data_02140ce8[*(s16 *)(entry + 0x76) - 1] + (*(u16 *)(actor + 0x1c) + *(s16 *)(actor + 0x28)) / 20)) * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 98)) / 100;
        if (amount >= data_02140d24[*(s16 *)(entry + 0x76) - 1])
            amount = (data_02140d24[*(s16 *)(entry + 0x76) - 1] * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 98)) / 100;
        else
            amount = (amount * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 98)) / 100;
        if (who == -1) {
            for (i = 0; i < (count = ((u8 *)data_0216010c)[0x614]); i++) {
                u8 *p = func_02021f10(func_02085110((u8)i));
                if (*(u16 *)(p + 20) != *(u16 *)(p + 22) + *(s16 *)(p + 38))
                    all = 0;
            }
            if (all == 1)
                return 0;
            for (i = 0; i < count; i++, count = ((u8 *)data_0216010c)[0x614]) {
                u8 *p = func_02021f10(func_02085110((u8)i));
                *(u16 *)(p + 20) += (u16)amount;
                if (*(volatile u16 *)(p + 20) > *(u16 *)(p + 22) + *(s16 *)(p + 38))
                    *(u16 *)(p + 20) = *(u16 *)(p + 22) + *(s16 *)(p + 38);
            }
        } else {
            u8 *p = func_02021f10(func_02085110(((u8 *)data_0216010c)[0x50de]));
            if (*(u16 *)(p + 20) == *(u16 *)(p + 22) + *(s16 *)(p + 38))
                return 0;
            *(u16 *)(p + 20) += (u16)amount;
            if (*(volatile u16 *)(p + 20) > *(u16 *)(p + 22) + *(s16 *)(p + 38))
                *(u16 *)(p + 20) = *(u16 *)(p + 22) + *(s16 *)(p + 38);
        }
    }
    *(u16 *)(actor + 0x14) -= (u16)cost;
    func_0210d27c(16);
    return 1;
}
#pragma pop
