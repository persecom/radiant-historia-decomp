/* 6 functions from 0x020CB1F4 to 0x020CC09C (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 _[0x5a6]; } SaveWork1698;

extern u32 data_02155c3c;
extern u8 *data_02160078;
extern u32 data_02162858[2];
extern u32 data_02162854;
extern u8 *data_02160204;
extern u8 data_021512f0;
extern char data_021512f8[];
extern char data_02151304[];
extern char data_02151318[];
extern char data_02151334[];
extern char data_02151340[];
extern char data_02151350[];
extern char data_02151368[];

extern void func_02089550(void);
extern void func_02089578(void);
extern void func_020cd0ac(void);
extern void func_020cd0b0(void);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_020cda64(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_020ccd34(s32);

extern void *func_0210c594(u32, s32);
extern void func_0210c5dc(void *);
extern void func_020a2c20(void);
extern void func_021070c4(void);
extern void func_0210f6d4(void);
extern void func_020a31c8(s32);
extern void func_021167ac(void *, u16);
extern void *func_020a94b8(s32);
extern void *func_020a8604(s32, s32);
extern void *func_020a84b8(s32, s32);
extern void func_020a8810(void *, u32);
extern void func_020a9830(void *, void *, u32, u32, u32, u32);
extern void func_020a9610(u32 *, void **, u32, u32, u32, u32);
extern s32 func_020bdf24(const char *, ...);
extern void *func_020c6d5c(u32);
extern s32 func_020c8344(void *, s32, s32);
extern void func_020c8640(void *, u32);
extern void func_020c83f4(void *, s32, s32, s32);
extern void func_020c738c(void *, s32, s32);
extern s32 func_0210e600(void);
extern void func_0210e620(s32);
extern void func_02021a3c(void);
extern u32 func_02021a50(void);
extern void func_0210dc88(void);
extern void func_020cea74(void *);
extern void func_020cdf18(void);
extern u8 *func_020cda08(u32, u16);
extern u8 *func_020cdbc4(u16, u32, u16, u16, s16, s8, u16, u8, u8);
extern void func_020cc09c(void);
extern void func_020ce8d4(void);
extern u8 *data_02160238;

extern u8 *data_02160234;
extern u8 *data_0216020c;
extern s32 data_02162884;
extern s32 data_02162814;
extern void func_020bec04(u16);
extern void func_020bebc8(u16);

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma scheduling off

#pragma pop
extern u8 *data_02160200;
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_020c6d4c(void *);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a957c(void *);
extern void func_020a9544(void *);
extern void func_020a3b84(void);
extern void func_02107104(void);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210f138(void);

void func_020cbd20(void) {
    u8 *node;
    u8 i;
    u8 j;
    u8 k;
    s32 off;

    while ((node = *(u8 **)(data_02160238 + 0x740)) != NULL) {
        linked_list_remove(data_02160238 + 0x740, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }

    while ((node = *(u8 **)(data_02160238 + 0x74c)) != NULL) {
        linked_list_remove(data_02160238 + 0x74c, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }

    while ((node = *(u8 **)(data_02160238 + 0x758)) != NULL) {
        linked_list_remove(data_02160238 + 0x758, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }

    while ((node = *(u8 **)(data_02160238 + 0x764)) != NULL) {
        linked_list_remove(data_02160238 + 0x764, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }

    for (j = 0; j < 4; j++) {
        func_020c6d4c(*(void **)(data_02160238 + j * 4 + 0x6f0));
        *(void **)(data_02160238 + j * 4 + 0x6f0) = NULL;
    }

    for (i = 0; i < 16; i++) {
        off = i * 0x50;
        func_020a994c(data_02160238 + 0x64 + off);
        func_020a98a0(data_02160238 + 0x64 + off);
        {
            u8 *obj = *(u8 **)(data_02160238 + off + 0x60);
            ((void (*)(void *))(*(void **)(obj + 0xc)))(obj);
        }
    }

    for (i = 0; i < 8; i++) {
        u8 *p = *(u8 **)(data_02160238 + i * 4 + 0x40);
        if (p != NULL && *(void **)p != NULL) {
            func_020a957c(data_02160238 + 0x40 + i * 4);
        }
    }

    for (k = 0; k < 4; k++) {
        off = k * 0x64;
        {
            u8 *obj = *(u8 **)(data_02160238 + off + 0x560);
            ((void (*)(void *))(*(void **)(obj + 0xc)))(obj);
        }
        func_020a98a0(data_02160238 + 0x564 + off);
    }

    func_020a9544(*(void **)(data_02160238 + 0x700));
    func_020a9544(*(void **)(data_02160238 + 0x704));

    if (*(u32 *)(data_02160200 + 0x160) & 0x80) {
        *(u32 *)(data_02160200 + 0x160) &= ~0x80;
    }

    func_020a3b84();
    func_02107104();

    if (data_02160238 != NULL) {
        func_0210da14(data_02160238 + 0x4);
        func_0210dba0(data_02160238 + 0x18);
        func_0210dbe8(data_02160238 + 0x2c);
        if (data_02160238 != NULL) {
            func_0210c5dc(data_02160238);
            data_02160238 = NULL;
        }
    }

    func_0210f138();
}

extern u32 data_02162868;
extern u8 data_0215137c[16];
extern u8 *data_02160238;
extern u8 *data_02160204;
extern u8 data_021512f0;
extern void func_02108e54(s32);
extern void func_020cb320(void);
extern s32 func_020bdf24(const char *, ...);
extern void func_0210968c(s32, s32, s32);
extern void func_02109790(s32);
extern void func_020cbd20(void);
extern void func_0210dc88(void);
extern void func_02008250(u32);
s32 func_020cbfa8(void) {
 s32 zero=0, one=1;
 data_02162868=one;
 func_02108e54(zero);func_02108e54(one);
 func_020cb320();
 func_020bdf24(data_0215137c);
 func_0210968c(3,zero,10);
 again:
 if(*(u8 *)(data_02160238+0x771)==0){func_0210dc88();goto again;}
 {
 s32 mode=3;
 func_0210968c(mode,-16,20);
 func_02109790(mode);
 }
 func_020cbd20();
 func_0210dc88();
 data_02162868=0;
 if(*(u8 *)(data_02160204+0xd6)==0x1f){
 if(data_021512f0==0)func_02008250(*(u32 *)0x02fffc20+1);
 else return 2;
 }
 return *(u8 *)(data_02160204+0xd6);
}

