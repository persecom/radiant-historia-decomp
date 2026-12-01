/* 2 functions from 0x02087F70 to 0x02088E90 (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_0216010c;
extern u16 data_02162908[4];
extern u16 data_021626a8;
extern u16 data_021626a6;
extern s32 func_02085110(u8);
extern void func_020895a0(u16, s32, s32, s32, s32, u16, s32, s32, s32);
extern void func_02080c68(void);
extern s32 func_02089ae4(s32, s16, s32, s32);
extern void func_0210d27c(s32);
extern s32 func_02085128(u8);
extern void func_02080b58(u8);
extern void func_02086030(void);
extern void func_02092010(s32, u16);
extern u8 func_020851bc(u8, s32, s16, s32, s32);
extern u8 func_020851f8(u8, s32, s32, s16, s32);
extern void func_02089284(s8, s32);
extern void func_020a994c(void *);
#pragma push
#pragma scheduling off
#pragma opt_strength_reduction off
void func_02087f70(void) {
    s32 sound = 2;
    u8 *g = data_0216010c;
    s32 one = 1;
    u8 *st = *(u8 **)(data_0216010c + 0x44);
    s32 handled = 0;
    s32 six = 6;
    s32 i;

    switch (*st) {
    case 0:
        st[0] = one;
        data_0216010c[0x50dc] = handled;
        for (i = 0; i < data_0216010c[0x614]; i = (s16)(i + 1))
            func_020895a0((u16)i, 0xc000, (i * 19 + 34) << 12, 90, 4,
                          (u16)(func_02085110((u8)i) + 1), 0, 0, 0);
        break;

    case 1:
        func_02080c68();
        if (data_02162908[2] != 0) {
            *(s16 *)(data_0216010c + 0x5382) &= ~2;
            if (func_02089ae4(197, 137, 52, 16) == 1) {
                handled = one;
                *(s16 *)(data_0216010c + 0x5382) |= 2;
            }
            if (handled == 0) {
                for (i = 0; i < data_0216010c[0x614]; i = (s16)(i + 1)) {
                    if (func_02089ae4(8, (s16)(i * 19 + 33), 127, 17) == 1) {
                        s16 diff;
                        g = data_0216010c;
                        diff = (s16)(g[0x50dc] - i);
                        if (diff == 0) {
                            if (*(s16 *)(g + 0x52e6) & 2) {
                                *(s16 *)(g + 0x5382) |= 2;
                            }
                        } else {
                            g[0x50dc] -= (u8)diff;
                            *(s16 *)(data_0216010c + 0x52e6) &= ~2;
                            func_0210d27c(sound);
                            func_02080b58((u8)func_02085128(data_0216010c[0x50dc]));
                        }
                        handled = one;
                    }
                }
            }
            *(s16 *)(data_0216010c + 0x51ae) &= ~2;
            if (handled == 0 && func_02089ae4(232, 2, 20, 20) == 1) {
                *(s16 *)(data_0216010c + 0x51ae) |= 2;
            }
        } else {
            *(s16 *)(data_0216010c + 0x52e6) |= 2;
            if ((data_021626a8 & 1) || (*(s16 *)(data_0216010c + 0x5382) & 2)) {
                func_0210d27c(11);
                st[0] = sound;
                *(s16 *)(data_0216010c + 0x5382) |= 4;
                return;
            }
            if ((data_021626a8 & 2) || (*(s16 *)(data_0216010c + 0x51ae) & 2)) {
                func_02086030();
                func_0210d27c(5);
                func_02092010(2, (u16)((s8)data_0216010c[0x50d2] + ((s8)data_0216010c[0x50d1] << 1)));
                *(s16 *)(data_0216010c + 0x51ae) |= 4;
                *(s16 *)(data_0216010c + 0x51ae) &= ~2;
                return;
            }
            {
                u8 prev = (u8)func_02085128(data_0216010c[0x50dc]);
                if (data_021626a6 & 0x80) {
                    data_0216010c[0x50dc] = func_020851bc(data_0216010c[0x50dc], one, (s16)(data_0216010c[0x614] - 1), 0, sound);
                    if (prev != func_02085128(data_0216010c[0x50dc])) {
                        func_02080b58((u8)func_02085128(data_0216010c[0x50dc]));
                        func_0210d27c(sound);
                    }
                    return;
                }
                if (data_021626a6 & 0x40) {
                    data_0216010c[0x50dc] = func_020851f8(data_0216010c[0x50dc], one, 0, (s16)(data_0216010c[0x614] - 1), sound);
                    if (prev != func_02085128(data_0216010c[0x50dc])) {
                        func_02080b58((u8)func_02085128(data_0216010c[0x50dc]));
                        func_0210d27c(sound);
                    }
                    return;
                }
            }
        }
        break;

    case 2:
        func_02089284((s8)func_02085110(data_0216010c[0x50dc]), handled);
        data_0216010c[0x50d6] = handled;
        data_0216010c[0x50d7] = handled;
        *(s16 *)(data_0216010c + 0x5382) &= ~2;
        *(s16 *)(data_0216010c + 0x5382) &= ~4;
        func_020a994c(data_0216010c + 0x254);
        st[0] = 4;
        break;

    case 4:
        i = 0;
        func_02080c68();
        if (data_02162908[2] != 0) {
            if (*(s16 *)(data_0216010c + 0x50d4) < 6)
                six = (u8)*(s16 *)(data_0216010c + 0x50d4);
            for (i = 0; i < 6; i = (s16)(i + 1)) {
                if (i < six && func_02089ae4(8, (s16)(i * 22 + 37), 156, 18) == 1) {
                    s16 diff;
                    g = data_0216010c;
                    diff = (s16)(g[0x50d6] - i);
                    if (diff != 0) {
                        g[0x50d6] -= (u8)diff;
                        data_0216010c[0x50d7] -= (u8)diff;
                        *(s16 *)(data_0216010c + 0x52e6) &= ~2;
                        func_0210d27c(sound);
                    }
                    handled = one;
                }
            }
            *(s16 *)(data_0216010c + 0x534e) &= ~2;
            if (handled == 0 && func_02089ae4(10, 15, 14, 14) == 1) {
                if (data_0216010c[0x614] == 1) return;
                *(s16 *)(data_0216010c + 0x534e) |= 2;
                handled = one;
            }
            *(s16 *)(data_0216010c + 0x531a) &= ~2;
            if (handled == 0 && func_02089ae4(87, 15, 14, 14) == 1) {
                if (data_0216010c[0x614] == 1) return;
                *(s16 *)(data_0216010c + 0x531a) |= 2;
                handled = one;
            }
            *(s16 *)(data_0216010c + 0x5300) &= ~2;
            if (handled == 0) {
                if (func_02089ae4(168, 37, 14, 14) == 1) {
                    if (*(s16 *)(data_0216010c + 0x50d4) <= 5) return;
                    if (data_0216010c[0x50d7] - data_0216010c[0x50d6] == 0) return;
                    handled = one;
                    *(s16 *)(data_0216010c + 0x5300) |= 2;
                    data_0216010c[0x50d7] = func_020851f8(data_0216010c[0x50d7], one, data_0216010c[0x50d6], (s16)(*(s16 *)(data_0216010c + 0x50d4) - 6), 1);
                    func_0210d27c(2);
                }
            } else {
                *(s16 *)(data_0216010c + 0x5300) &= ~2;
            }
            *(s16 *)(data_0216010c + 0x5334) &= ~2;
            if (handled == 0) {
                if (func_02089ae4(168, 150, 14, 14) == 1) {
                    if (*(s16 *)(data_0216010c + 0x50d4) <= 5) return;
                    if (data_0216010c[0x50d7] >= *(s16 *)(data_0216010c + 0x50d4) - 6 + data_0216010c[0x50d6]) return;
                    handled = one;
                    *(s16 *)(data_0216010c + 0x5334) |= 2;
                    data_0216010c[0x50d7] = func_020851bc(data_0216010c[0x50d7], one, (s16)(*(s16 *)(data_0216010c + 0x50d4) - 6 + data_0216010c[0x50d6]), 0, 1);
                    func_0210d27c(2);
                }
            } else {
                *(s16 *)(data_0216010c + 0x5334) &= ~2;
            }
            *(s16 *)(data_0216010c + 0x5368) &= ~2;
            if (handled == 0) {
                if (func_02089ae4(170, 52, 14, (s16)(*(s16 *)(data_0216010c + 0x50da) - 52)) == 1) {
                    if (*(s16 *)(data_0216010c + 0x50d4) <= 5) return;
                    handled = one;
                    data_0216010c[0x50d7] = func_020851f8(data_0216010c[0x50d7], one, data_0216010c[0x50d6], (s16)(*(s16 *)(data_0216010c + 0x50d4) - 6), 1);
                    func_0210d27c(2);
                    *(s16 *)(data_0216010c + 0x5368) |= 2;
                } else if (func_02089ae4(170, (s16)(*(s16 *)(data_0216010c + 0x50da) + data_0216010c[0x50d8]), 14, (s16)(147 - (*(s16 *)(data_0216010c + 0x50da) + data_0216010c[0x50d8]))) == 1) {
                    if (*(s16 *)(data_0216010c + 0x50d4) <= 5) return;
                    handled = one;
                    data_0216010c[0x50d7] = func_020851bc(data_0216010c[0x50d7], one, (s16)(*(s16 *)(data_0216010c + 0x50d4) - 6 + data_0216010c[0x50d6]), 0, 1);
                    func_0210d27c(2);
                    *(s16 *)(data_0216010c + 0x5368) |= 2;
                } else if (func_02089ae4(170, 68, 14, 146) == 1) {
                    if (*(s16 *)(data_0216010c + 0x50d4) <= 5) return;
                    handled = one;
                    *(s16 *)(data_0216010c + 0x5368) |= 2;
                }
            }
            *(s16 *)(data_0216010c + 0x51ae) &= ~2;
            if (handled != 0) return;
            if (func_02089ae4(232, 2, 20, 20) != 1) return;
            *(s16 *)(data_0216010c + 0x51ae) |= 2;
        } else {
            *(s16 *)(data_0216010c + 0x5300) &= ~2;
            *(s16 *)(data_0216010c + 0x5334) &= ~2;
            *(s16 *)(data_0216010c + 0x5368) &= ~2;
            if (data_021626a6 & 0x40) {
                s32 count;
                g = data_0216010c;
                count = *(s16 *)(g + 0x50d4);
                if (count <= 1) return;
                if (g[0x50d7] == 0) {
                    if (count > 5) {
                        g[0x50d7] = (u8)(count - 1);
                        data_0216010c[0x50d6] = 5;
                    } else {
                        g[0x50d7] = (u8)(count - 1);
                        g = data_0216010c;
                        g[0x50d6] = (u8)(*(s16 *)(g + 0x50d4) - 1);
                    }
                } else {
                    if (g[0x50d6] != 0) g[0x50d6]--;
                    data_0216010c[0x50d7]--;
                }
                func_0210d27c(2);
            } else if (data_021626a6 & 0x80) {
                g = data_0216010c;
                if (*(s16 *)(g + 0x50d4) <= 1) return;
                if ((u32)g[0x50d6] < (u32)5) g[0x50d6]++;
                data_0216010c[0x50d7]++;
                g = data_0216010c;
                if (*(s16 *)(g + 0x50d4) == g[0x50d7]) {
                    g[0x50d6] = 0;
                    g = data_0216010c;
                    g[0x50d7] = g[0x50d6];
                }
                func_0210d27c(2);
            } else if ((data_021626a8 & 2) || (*(s16 *)(data_0216010c + 0x51ae) & 2)) {
                st[0] = 6;
                func_0210d27c(5);
                *(s16 *)(data_0216010c + 0x51ae) |= 4;
            } else {
                u8 prev = (u8)func_02085128(data_0216010c[0x50dc]);
                if ((data_021626a6 & 0x100) || (data_021626a6 & 0x10) || (*(s16 *)(data_0216010c + 0x531a) & 2)) {
                    data_0216010c[0x50dc] = func_020851bc(data_0216010c[0x50dc], one, (s16)(data_0216010c[0x614] - 1), 0, sound);
                    if (prev != func_02085128(data_0216010c[0x50dc])) {
                        func_02080b58((u8)func_02085128(data_0216010c[0x50dc]));
                        func_02089284((s8)func_02085110(data_0216010c[0x50dc]), handled);
                        data_0216010c[0x50d6] = 0;
                        data_0216010c[0x50d7] = data_0216010c[0x50d6];
                        func_0210d27c(sound);
                        *(s16 *)(data_0216010c + 0x531a) |= 4;
                    }
                } else if ((data_021626a6 & 0x200) || (data_021626a6 & 0x20) || (*(s16 *)(data_0216010c + 0x534e) & 2)) {
                    data_0216010c[0x50dc] = func_020851f8(data_0216010c[0x50dc], one, 0, (s16)(data_0216010c[0x614] - 1), sound);
                    if (prev != func_02085128(data_0216010c[0x50dc])) {
                        func_02080b58((u8)func_02085128(data_0216010c[0x50dc]));
                        func_02089284((s8)func_02085110(data_0216010c[0x50dc]), handled);
                        data_0216010c[0x50d6] = 0;
                        data_0216010c[0x50d7] = data_0216010c[0x50d6];
                        func_0210d27c(sound);
                        *(s16 *)(data_0216010c + 0x534e) |= 4;
                    }
                }
            }
            *(s16 *)(data_0216010c + 0x531a) &= ~2;
            *(s16 *)(data_0216010c + 0x534e) &= ~2;
        }
        break;

    case 6:
        for (i = 0; i < 10; i = (s16)(i + 1)) {
            if (data_0216010c[0x614] > i) {
                func_020895a0((u16)i, 0xc000, (i * 19 + 34) << 12, 90, 4,
                              (u16)(func_02085110((u8)i) + 1), 0, 0, 0);
            } else {
                func_020a994c(data_0216010c + 0x74 + (s16)i * (s16)0x50);
            }
        }
        st[0] = one;
        *(s16 *)(data_0216010c + 0x51ae) &= ~4;
        *(s16 *)(data_0216010c + 0x51ae) &= ~2;
        break;
    }
}
#pragma pop
