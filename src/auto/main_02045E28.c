/* 6 functions from 0x020451FC to 0x02045E60 (main), found by ds-decomp. */
#include "common.h"
extern void func_020be650(void),func_020be678(void);
extern u8 *data_021600bc;
extern char data_02146488[],data_02146490[],data_0214649c[],data_021464a4[];
extern s32 data_02162834[],data_02162830,data_0216281c,data_02162820;
extern u8 *func_02046f90(s32,s32),*func_020e9fe8(s32,s32),*func_02047820(s32);
extern void func_02052240(void *),func_020477dc(void *,s32,s32),func_02047490(void *);
extern void func_0204680c(void *,s32),func_02066eac(s32),func_02107168(s32,s32,s32,s32,s32);
extern u8 *func_020a8604(s32,s32),*func_020a94b8(void *);
extern void func_020a8810(void *,s32),func_020a9830(void *,void *,s32,s32,s32,s32);
extern void func_020a9610(void *,void *,s32,void *,s32,s32),func_020468b0(s32);
extern u32 data_02155c3c;
extern u8 *data_0216020c;
static inline void set_xyz_02045800(s32 x,s32 y,s32 z) {
u8 *dest=data_0216020c;
*(s32 *)(dest+0xa0)=x;*(s32 *)(dest+0xa4)=y;*(s32 *)(dest+0xa8)=z;
}
extern u8 *func_0210c594(s32,u32);
extern void func_02045e60(void),func_020be6a0(void),func_020be704(void),func_02046238(void),func_02046370(void),func_020be764(void),func_020be774(void);
extern u32 func_02045e28(void);
extern void func_0210d9e4(void *),func_0210dab0(void *),func_0210db70(void *),func_0210dbd0(void *),func_0210dae0(void *),func_0210db40(void *),func_021167ac(void *,s32),func_020a5d68(void *,s32),func_020a033c(void *),func_020a6cdc(void *);
extern void func_0209e78c(void),func_020a2850(void),func_020a28e0(void),func_020a2a08(void),func_020a2a98(void);
extern void *func_0209decc(void);
extern u32 data_02162858[2],data_02162854,data_02162850;
extern u8 data_0216242c[20];
extern void *data_02155984;
extern void func_020eec70(void),func_020be844(void),func_020f4144(void),func_020a3b84(void),func_0203e6bc(void),func_020e9f44(void),func_020ec218(void),func_02107104(void),func_0210b894(void),func_02066f9c(void),func_020789ec(void),func_020f5798(void),func_02046bcc(void),func_02046600(void),func_0210f138(void);
extern void func_0210829c(s32,s32,s32),func_020f0090(s32),func_0203ef0c(s32),func_020eaa10(s32),func_020eb344(s32,s32),func_020bf414(s32),func_0210e290(s32);
extern void func_021168f8(void *,void *),func_0203be4c(void *),func_0210c5dc(void *),func_02046794(void *);
extern u8 *func_02044f70(void);

extern u8 *data_02160204;
extern u8 *data_021600ac;
extern void func_020a2c20(void), func_02002fb0(s32,s32,s32,s32), func_020f40a4(void), func_020be784(void), func_020be874(void), func_02120524(s32), func_020eff5c(s32), func_020bed54(s32,s32), func_0210f6d4(void), func_020eb180(s32,s32), func_020ec12c(void), func_020e9eb0(void), func_020ec98c(s32), func_0203e61c(void), func_0203ee20(s32), func_0210b750(s32), func_020f5760(void), func_021070c4(void), func_02046594(void), func_020469f4(void), func_02046b6c(void), func_020a31c8(s32);
extern u8 *data_021600b0;
extern void func_020a62d8(void *arg0);
extern void func_020a5ed4(void *arg0);
extern void func_020a0da8(void);
extern void func_020a0dc8(void *arg0);
extern void func_0210da14(void *arg0);
extern void func_0210dac8(void *arg0);
extern void func_0210dba0(void *arg0);
extern void func_0210dbe8(void *arg0);
extern void func_0210db10(void *arg0);
extern void func_0210db58(void *arg0);
extern void func_0209e85c(void);
extern void func_020a2898(void);
extern void func_020a2a50(void);
extern void func_0209df60(void *arg0);
extern u8 *data_021600ac;
extern void func_020a9544(void *arg0);
extern void func_020a994c(void *arg0);
extern void func_020a98a0(void *arg0);

void func_02045d84(void);

#pragma optimization_level 3

#pragma push
#pragma optimization_level 2
u32 func_02045e28(void) {
    u8 *p = data_02160204;
    u32 ret = p[0x7e];
    if (ret == 0) {
        u8 *q = data_021600ac;
        ret = *(u32 *)(q + 0x10);
        *(volatile u32 *)(q + 0x68);
        if (ret == 0) {
            ret = p[0x85];
            if (*(volatile u8 *)(p + 0x85) == 0) { }
        }
    }
    return ret;
}
#pragma pop
