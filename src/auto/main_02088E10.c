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
#pragma peephole off

#pragma pop

/* Compare menu tricks by ascending sort key. */
s32 func_02088e10(const void *left, const void *right) {
    UserTrickMenuEntry leftEntry, rightEntry;
    leftEntry = *(const UserTrickMenuEntry *)left;
    rightEntry = *(const UserTrickMenuEntry *)right;
    if (leftEntry.sortKey < rightEntry.sortKey) {
        return -1;
    }
    if (leftEntry.sortKey > rightEntry.sortKey) {
        return 1;
    }
    return 0;
}
