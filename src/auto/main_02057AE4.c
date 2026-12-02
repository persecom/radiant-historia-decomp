/* 4 functions from 0x02057AE4 to 0x02058A08 (main), found by ds-decomp. */
#include "common.h"
extern u8 *func_020bd438(u32);
extern u8 *func_02021f10(u8);
extern void func_02057a18(u16,u32,s32);
extern void *func_020f4d40(s32);
extern f32 func_0201f884(s32),func_0201f8cc(u32);
extern f32 func_020201f4(f32,f32),func_02020888(f32,f32),func_02020604(f32,f32);
extern s32 func_0201ff0c(f32);
void *func_0205817c(u32);


extern u8 *data_021600ac;
extern u8 *data_02160078;
extern u8 *data_0216020c;
extern u8 *data_02160204;
extern s32 data_02162884[], data_02162814[];
extern u32 data_0216263c[];
extern void func_020477dc(void *, s32, s32);
extern void func_020468e0(u8);
extern u8 *func_02044f70(void);
extern void func_0208c788(u8, u8, s32 *, s32 *);
#pragma optimization_level 4
#pragma optimizewith strength_reduction off
void func_02057ae4(void) {
    u8 i;
    u16 j;
    u8 *slot;
    u8 *widget;
    u8 *bar;
    u8 *actor;
    f32 ratio;
    s32 sp2c;
    s32 sp28;
    s32 one = 1;
    s32 zero = 0;

    func_02057a18(999, *(u32 *)(data_02160078 + 0x28), zero);

    for (i = 0; i < 3; i++) {
        slot = func_020bd438(i);
        if (slot != NULL && (*(u16 *)slot & 1)) {
            s32 base;
            actor = func_02021f10(slot[2]);
            base = i * 100;
            func_02057a18((u16)(base + 201), *(u8 *)(actor + 0x43), one);
            func_02057a18((u16)(base + 202), *(u16 *)(actor + 0x10), one);
            func_02057a18((u16)(base + 203), *(u16 *)(actor + 0x14), one);
        }
    }

    for (i = 0; i < 3; i++) {
        slot = func_020bd438(i);
        if (slot == NULL || !(*(u16 *)slot & 1)) {
            continue;
        }
        for (j = 0; j < 23; j++) {
            actor = func_02021f10(slot[2]);
            widget = func_0205817c((u16)(j + i * 23));
            if (widget == NULL || actor == NULL) {
                continue;
            }
            switch (j) {
                case 7:
                    bar = func_020f4d40(i + 1);
                    if (*(u16 *)(actor + 0x10) != 0) {
                        ratio = (f32)*(u16 *)(actor + 0x10) / (f32)(*(u16 *)(actor + 0x12) + *(s16 *)(actor + 0x24));
                        *(s32 *)(bar + 0x20) = (s32)(4096.0f * ratio);
                        *(s32 *)(widget + 0x8) = (s32)((f32)(i * 81 + 52) - (32.0f - 32.0f * ratio) / 2.0f);
                        *(s32 *)(bar + 0x28) = one;
                        *(s32 *)(widget + 0x20) = one;
                    } else {
                        *(s32 *)(widget + 0x20) = zero;
                    }
                    break;
                case 8:
                    bar = func_020f4d40(i + 4);
                    if (*(u16 *)(actor + 0x14) != 0) {
                        ratio = (f32)*(u16 *)(actor + 0x14) / (f32)(*(u16 *)(actor + 0x16) + *(s16 *)(actor + 0x26));
                        *(s32 *)(bar + 0x20) = (s32)(4096.0f * ratio);
                        *(s32 *)(widget + 0x8) = (s32)((f32)(i * 81 + 52) - (32.0f - 32.0f * ratio) / 2.0f);
                        *(s32 *)(bar + 0x28) = one;
                        *(s32 *)(widget + 0x20) = one;
                    } else {
                        *(s32 *)(widget + 0x20) = zero;
                    }
                    break;
                case 20:
                    bar = func_020f4d40(i + 7);
                    sp2c = zero;
                    sp28 = zero;
                    func_0208c788(*(u8 *)(actor + 0x42), *(u8 *)(actor + 0x43), &sp2c, &sp28);
                    if (*(u32 *)(actor + 0x4) != 0) {
                        ratio = (f32)(*(u32 *)(actor + 0x4) - sp28) / (f32)sp2c;
                        if (*(u8 *)(actor + 0x43) == 99) {
                            ratio = 1.0f;
                        }
                        if (0.0f == ratio) {
                            *(s32 *)(widget + 0x20) = zero;
                        } else {
                            *(s32 *)(bar + 0x20) = (s32)(4096.0f * ratio);
                            *(s32 *)(widget + 0x8) = (s32)((f32)(i * 81 + 29) - (64.0f - 64.0f * ratio) / 2.0f);
                            *(s32 *)(widget + 0x20) = one;
                        }
                    } else {
                        *(s32 *)(widget + 0x20) = zero;
                    }
                    *(s32 *)(bar + 0x28) = one;
                    break;
                case 21:
                case 22:
                    break;
            }
            if (j >= 9 && j <= 19) {
                if (*(u8 *)(data_02160204 + 0x11c) != 0) {
                    u16 val = *(u16 *)(actor + 0x34);
                    if (val == 100) {
                        *(s32 *)(widget + 0x20) = one;
                    } else if ((s32)(j - 9) < (val % 100) / 9) {
                        *(s32 *)(widget + 0x20) = one;
                    } else {
                        *(s32 *)(widget + 0x20) = zero;
                    }
                } else {
                    *(s32 *)(widget + 0x20) = zero;
                }
            }
            if (*(u8 *)(data_02160204 + 0x11c) == 0) {
                if (j == 21) {
                    *(s32 *)(widget + 0x20) = one;
                }
                if (j == 22) {
                    *(s32 *)(widget + 0x20) = one;
                }
            } else {
                if (j == 21) {
                    *(s32 *)(widget + 0x20) = zero;
                }
                if (j == 22) {
                    *(s32 *)(widget + 0x20) = zero;
                }
            }
        }
    }
}
