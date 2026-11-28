/* 55 functions from 0x02004CD4 to 0x02005C90 (main), found by ds-decomp. */
#include "common.h"


extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];
extern u8 data_0215cd7c[];
extern u16 data_02145ba8[];
extern u8 data_0215cd84[];
extern u8 data_0215cd80[];
extern u32 func_020059e4(u32);
extern u32 func_020059b4(u32);
typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} UnkCD;
extern UnkCD data_0215cdac[];
extern UnkCD data_0215cdb0[];
extern UnkCD data_0215cdb4[];

extern u16 data_0215cd68;
extern u16 data_0215cd70;
extern u16 data_0215cd76;
extern u16 data_0215cd78;
extern u16 data_0215cd60[];
extern u16 data_0215cd22;
extern void func_02008390(u16, u16);
extern void func_02005bb0(s32, s32, s32, s32);
extern s32 func_02005398(u16 *);
extern void func_02004810(s32);
extern void func_020056c8(s32);
extern s32 func_0200a6e4(s32, u32, s32);
extern u16 data_0215cddc;
extern void func_02008414(void);
extern s32 func_02005c90(s32, s32, s32, s32);
extern void WaitByLoop(s32);

#pragma optimization_level 2

#pragma optimization_level 4

#pragma opt_common_subs on

extern u16 data_0215cd6e;

extern u16 data_0215cd6a;

extern u16 data_0215cd6c;

extern u16 data_0215cd72;

extern u16 data_0215cd74;

extern void func_020056c8(s32);

extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];
extern u8 data_0215cd7c[];
extern u16 data_02145ba8[];
extern u8 data_0215cd84[];
extern u8 data_0215cd80[];

#pragma push
#pragma scheduling off

#pragma pop

#pragma optimization_level 4

extern u8 SDK_IRQ_STACKSIZE[];

extern u16 data_0215cddc;

extern s32 data_0215cde0;
extern void func_02005bfc(s32, s32, s32);
extern void func_02008e24(s32, void *, s32);
extern void func_02005c80(s32, s32, s32);

void func_02005bb0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    while (func_02005c90(arg0, arg1, arg2, arg3) > 0) {
        WaitByLoop(0x400);
    }
}

void func_02005bfc(s32 arg0, s32 arg1, s32 arg2) {
    func_02005bb0(arg0, arg1, arg2, 0);
}

extern u32 func_02008154(void);
extern void func_02008168(u32);
s32 func_02005c0c(u32 arg0, void *arg1, void (*arg2)(void), BOOL arg3) {
    u32 r4;
    if (arg0 != *(u16 *)((u8 *)arg1 + 4)) {
        return -2;
    }
    if (arg3) {
        r4 = func_02008154();
    } else {
        r4 = func_02008128();
    }
    *(u16 *)((u8 *)arg1 + 4) = 0;
    if (arg2 != NULL) {
        arg2();
    }
    *(u32 *)arg1 = 0;
    if (arg3) {
        func_02008168(r4);
    } else {
        func_0200813c(r4);
    }
    return 0;
}

extern s32 func_02005c0c();
void func_02005c80(s32 arg0, s32 arg1, s32 arg2) {
    func_02005c0c(arg0, arg1, arg2, 0);
}

