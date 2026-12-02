/* 5 functions from 0x02087754 to 0x02087F70 (main), found by ds-decomp. */
#include "common.h"
extern u32 data_0216263c[3];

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
s32 func_02087754(s32 arg) {
    G_02085f50 **gp = &data_0216010c;
    void *p = func_02021f10(func_02085110(*(u8 *)((u8 *)*gp + 0x50dc)));
    u8 *elem = (u8 *)*gp + (arg << 6);
    if (elem[0x487b] == 5) {
        s16 a = *(s16 *)(elem + 0x4890);
        u16 b = *(u16 *)((u8 *)p + 0x14);
        return a > b ? 2 : 0;
    }
    return 2;
}

#pragma push
#pragma opt_loop_invariants off
#pragma scheduling off
