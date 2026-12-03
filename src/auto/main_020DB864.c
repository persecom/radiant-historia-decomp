/* 4 functions from 0x020DB864 to 0x020DC7EC (main), found by ds-decomp. */
#include "common.h"
extern volatile u32 data_02162870[],data_02162868[],data_02160668[];
extern char * volatile data_02160268[];
extern char data_021514bc[],data_021514cc[],data_021514d8[],data_021514e4[],data_021514f8[],data_0215150c[];
extern s32 data_02162814,data_02162884;
extern u64 func_02007904(void);
extern void func_02108d34(s32,f32);
extern void func_020a2c20(void);
extern void func_020dc170(void);

extern u32 data_02155c3c, data_02162830, data_02162834[], data_0216281c, data_02162820[], data_0216bf84;
extern void func_020dc994(void), func_020dc998(void), func_020dc99c(void);
extern u8 *func_0210c594(s32, u32);
extern u8 *func_020bb034(s32);
extern u8 *data_02160204, *data_02160258, *data_02160a6c, *data_02160244;
extern volatile u32 data_0216025c[];
extern u8 *func_020f0a5c(u16);
extern u8 *func_020ddb90(u16);
extern u8 *func_020bf4dc(s32);
extern void *func_020de270(void);

extern u8 *func_02030698(void *, s32);

/* Compute actor ATK/MAG/DEF/MDF after buffs, optional skill multiplier; min 1. */
s32 func_020db864(u8 *actor, u8 *skill, s32 stat) {
    u8 *buff;
    switch (stat) {
    case BATTLE_STAT_ATK: {
        s32 mult;
        s16 pct = 0;
        s16 flat = 0;
        s32 val;
        buff = func_02030698(*(void **)(actor + 0x118), 0xe);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 0);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 0xa);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        pct += *(s16 *)(*(u8 **)(actor + 0x118) + 0x94);
        flat += *(s16 *)(*(u8 **)(actor + 0x118) + 0x96);
        mult = 100;
        if (skill != NULL) {
            mult = *(s16 *)(skill + 2);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 1);
        if (buff != NULL) {
            pct -= *(s16 *)(buff + 2);
            flat -= *(s16 *)(buff + 4);
        }
        val = (*(s16 *)(*(u8 **)(actor + 0x118) + 0x28) * (pct + 100)) / 100;
        val = (mult * val) / 100 + flat;
        if (val <= 1) {
            val = 1;
        }
        return val;
    }
    case BATTLE_STAT_MAG: {
        s16 pct = *(s16 *)(*(u8 **)(actor + 0x118) + 0x98);
        s16 flat = *(s16 *)(*(u8 **)(actor + 0x118) + 0x9a);
        s32 mult;
        s32 val;
        buff = func_02030698(*(void **)(actor + 0x118), 0x10);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 4);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 5);
        if (buff != NULL) {
            pct -= *(s16 *)(buff + 2);
            flat -= *(s16 *)(buff + 4);
        }
        mult = 100;
        if (skill != NULL) {
            mult = *(s16 *)(skill + 2);
        }
        val = (*(s16 *)(*(u8 **)(actor + 0x118) + 0x2c) * (pct + 100)) / 100;
        val = (mult * val) / 100 + flat;
        if (val <= 1) {
            val = 1;
        }
        return val;
    }
    case BATTLE_STAT_DEF: {
        s16 pct = 0;
        s16 flat = 0;
        s16 val;
        buff = func_02030698(*(void **)(actor + 0x118), 0xf);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 0xb);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 2);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 3);
        if (buff != NULL) {
            pct -= *(s16 *)(buff + 2);
            flat -= *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 0xa);
        if (buff != NULL) {
            pct -= *(s16 *)(buff + 6);
        }
        val = (*(s16 *)(*(u8 **)(actor + 0x118) + 0x2a) * (pct + 100)) / 100 + flat;
        if (val <= 1) {
            val = 1;
        }
        return val;
    }
    case BATTLE_STAT_MDF: {
        s16 pct = 0;
        s16 flat = 0;
        s16 val;
        buff = func_02030698(*(void **)(actor + 0x118), 0x11);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 0xc);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 6);
        if (buff != NULL) {
            pct += *(s16 *)(buff + 2);
            flat += *(s16 *)(buff + 4);
        }
        buff = func_02030698(*(void **)(actor + 0x118), 7);
        if (buff != NULL) {
            pct -= *(s16 *)(buff + 2);
            flat -= *(s16 *)(buff + 4);
        }
        val = (*(s16 *)(*(u8 **)(actor + 0x118) + 0x2e) * (pct + 100)) / 100 + flat;
        if (val <= 1) {
            val = 1;
        }
        return val;
    }
    }
    return 0;
}

extern void func_02109264(s32);
extern void func_021089e8(s32,s32,s32);
extern void func_0210d6a4(s32,s32);
#pragma push
#pragma opt_loop_invariants off
