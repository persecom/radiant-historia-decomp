/* 32 functions from 0x020C93F4 to 0x020CA10C (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160a80;
extern u8 *data_0216020c;
extern u16 gCameraYaw;
extern u32 data_02162830,data_02162834[],data_0216281c,data_02162820[];
extern u8 *func_020ea100(void);
extern void func_020ea188(void *,s32,s32);
extern void func_02108680(void *,s32,s32);
extern void func_021167f0(void *,void *);
extern void func_02002fb0(s32,s32,s32,s32,s32);
extern void func_020ca10c(void);
extern void func_020be6a0(void);
extern void func_020be704(void);
extern void func_020cb1f4(void);
extern void func_020cb1f8(void);
extern void func_020be764(void);
extern void func_020be774(void);
extern void func_020be650(void);
extern void func_020be678(void);
extern void func_0210f6d4(void);
extern void func_0210b894(void);
extern void func_020f40a4(void);
extern void func_020be784(void);
extern void func_020be874(void);
extern void func_020e9eb0(void);
extern void func_021070c4(void);
extern void func_0210d9e4(void *);
extern void func_0210dab0(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_0210dae0(void *);
extern void func_0210db40(void *);
extern void func_0210b750(s32);
extern void func_020bf414(s32);
extern void func_02120524(s32);
extern void func_020eff5c(s32);

extern u8 *data_02160234;
extern u32 data_02162858[], data_02162854, data_02162850;
extern u8 data_0216242c[];
extern void *data_02155984;

extern void func_020c9980();
extern void func_020c9404(u8 *, u16);
extern void func_020c94dc(u8 *);
extern void func_020c9348(u8 *, s32);
extern u8 *ui_child_list_get(void *, s32);
extern void func_020c9590(u8 *);
extern u16 func_020c9808(u8 *);
extern s32 func_020c9888(u8 *);
extern s32 func_0201f884(s32);
extern s32 func_02020604(s32, s32);
extern s32 func_02020888(s32, s32);
extern u16 data_021445f8[];
extern u16 data_02162908[];
extern s32 func_0201f8cc(u32);
extern s32 func_020201f4(s32, s32);
extern s32 func_0201ff0c(void);
extern void ui_widget_layout_slices(void *);
extern void func_020c9680(u8 *, s16 *, s16 *);
extern s32 func_020c992c(u8 *);
extern u16 func_020c9924(u8 *);

#pragma push
#pragma optimization_level 4
#pragma opt_coalesce on
#pragma opt_common_subs off
u16 func_020c9744(u8 *arg0, u8 *arg1) {
    s16 x = 0, y = 0;
    s32 scale;
    u16 result;
    u8 *p = arg0;
    func_020c9680(arg0, &x, &y);
    arg0 = (u8 *)(*(s16 *)(arg1 + 0x3c) - y);
    func_020201f4(0x447a0000, func_020c9888(p));
    scale = func_0201ff0c();
    arg0 = (u8 *)((s16)(s32)arg0 * (s16)1000);
    result = (u16)(s16)((s32)arg0 / scale);
    if ((s16)(((s32)arg0 % scale) / 1000) > (scale / 1000) / 2)
        result++;
    return result;
}
#pragma pop
