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

extern void func_02109264(s32);
extern void func_021089e8(s32,s32,s32);
extern void func_0210d6a4(s32,s32);
#pragma push
#pragma opt_loop_invariants off

#pragma push
#pragma opt_strength_reduction off
s32 func_020dbd0c(void){
s32 one=1,zero=0;
data_02162870[0]=zero;
data_02160204[0x123]=zero;
data_02160204[0x137]|=1;
func_020bd608();
if(*(void **)(data_02160204+0x10c)){func_020de29c(*(void **)(data_02160204+0x10c));*(void **)(data_02160204+0x10c)=0;}
*(u16 *)(data_02160204+0x144)=zero;
*(u16 *)(data_02160204+0x142)=zero;
*(volatile u32 *)(data_02160204+0x108)=zero;
*(volatile u32 *)(data_02160204+0x13c)=zero;
*(volatile u32 *)&data_02162868[0]=one;*(volatile u32 *)&data_0216bf84=zero;
data_0216025c[0]=9;
func_0200781c();
data_0216025c[2]=zero;
data_02160668[0]=((u32)func_02007904()<<6)/33514;
data_02160268[0]=data_021514bc;
data_0216025c[2]=data_0216025c[2]+1U;
if(data_02160204[0x117] || data_02160204[0x118]){
s32 flags=3;
if(data_02160204[0x117])flags&=~2;
if(data_02160204[0x118])flags&=~1;
if(data_02160204[0x117]+data_02160204[0x118]<=1)func_0210968c(flags,-16,2);
}else func_0210968c(3,-16,2);
{u32 i=data_0216025c[2];data_02160668[i]=((u32)func_02007904()<<6)/33514;data_02160268[i]=data_021514cc;data_0216025c[2]=data_0216025c[2]+1U;}
func_02109790(3);
func_0210dc88();
{u32 i=data_0216025c[2];data_02160668[i]=((u32)func_02007904()<<6)/33514;data_02160268[i]=data_021514d8;data_0216025c[2]=data_0216025c[2]+1U;}
func_020212ec();
{u32 i=data_0216025c[2];data_02160668[i]=((u32)func_02007904()<<6)/33514;data_02160268[i]=data_021514e4;data_0216025c[2]=data_0216025c[2]+1U;}
func_020dc170();
{u32 i=data_0216025c[2];u32 ticks=((u32)func_02007904()<<6)/33514;data_02160268[i]=data_021514f8;data_02160668[i]=ticks;data_0216025c[2]=data_0216025c[2]+1U;}
func_02108d34(one,1.0f);
func_0210d6a4(127,one);
if(data_02160204[0x89]==0 || data_02160204[0x89]==2){func_02109264(one);
func_021089e8(one,5,3);}
func_020a2c38(*(u16 *)((u8 *)data_0216025c[1]+0x48),0);
{u32 i=data_0216025c[2];data_02160668[i]=((u32)func_02007904()<<6)/33514;data_02160268[i]=data_0215150c;data_0216025c[2]=data_0216025c[2]+1U;}
{
s32 done=0;
while(1) {
u32 flags=*(u32 *)((u8 *)data_0216025c[1]+0x60);
if(flags&4){done=one;data_0216025c[0]=9;}
else if(flags&8){if(data_02160204[0x7a])func_020414b0();done=one;data_0216025c[0]=15;}
else if(flags&64){if(data_02160204[0x7a])func_020414b0();done=one;}
if(*(u32 *)((u8 *)data_0216025c[1]+0x60)&16){done=one;data_0216025c[0]=2;}
if(done)break;
func_0210dc88();
}
}
data_02160204[0x117]=0;data_02160204[0x118]=0;
while(1){
if(*(s8 *)((u8 *)data_0216025c[1]+0x94)!=0)break;
data_02162814-=2;
if(data_02162814 < -16)data_02162814=-16;
data_02162884-=2;
if(data_02162884 < -16)data_02162884=-16;
if(data_02162814 == -16 && data_02162884 == -16) break;
func_0210dc88();
}
func_020a2c20();
func_02108eec(1,1000);
func_020dc7ec();
data_02160204[0xe0]=0;
func_0210dc88();
data_02162868[0]=0;
func_0205295c();
if(data_02162814==16){
while(1){data_02162814-=2;
if(data_02162814 < -16)data_02162814=-16;
data_02162884-=2;
if(data_02162884 < -16)data_02162884=-16;
if(data_02162814 == -16 && data_02162884 == -16) break;
func_0210dc88();}
}
return data_0216025c[0];
}
#pragma pop
void func_020dc4b8(void);
