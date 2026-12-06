/* 4 functions from 0x020416D4 to 0x02042634 (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02162870[];
extern u8 *data_021600b8;
extern char data_02146384[],data_021463b0[],data_021463c8[],data_021463f0[];
extern s32 func_02044dd0(void),func_02052520(void *),func_02043964(u16),func_02052350(u16);
extern s32 func_0210c2f4(void *,void *);
extern void func_0204487c(void *),func_02044428(u16),func_0207af60(void);
extern char *func_0210eb98(const char *,...);
extern u8 *func_020f57e8(const char *);
extern void func_021167f0(void *,void *);
extern s32 func_020bdba0(u16);
extern void func_020477dc(void *,s32,s32),func_020bdb30(u16,s32),func_020f5714(s32,s32),func_02047490(void *);
extern u8 *data_02160204,*data_021600a8[2],*data_02160aec;
extern u16 data_02162908[4];
extern s32 data_02160144;
extern void func_02077684(void),func_02044618(void),func_02055fb8(void),func_02079874(void),func_020a4f04(void),field_update_node_warp(void),func_02056618(void),func_02056ac0(void);
extern s32 func_02042118(void);
extern s32 func_0203d960(s32),func_020a4f70(void);
extern u8 *func_02047820(u16);
extern void func_0203d970(void *),func_0203df40(void *);

extern u8 *data_02160200;
extern u16 data_021628f8;
extern u16 data_021626a8;
extern u8 *data_0216009c;
extern u8 *data_02155984;
extern s32 data_02146324[4];
extern void *data_02160c74[2];
extern u16 data_021626aa;
extern void func_02043b28(void);
extern s32 func_02043c10(void);
extern s32 func_020439a8(void);
extern void func_020441bc(void);
extern void func_02043de4(void);
extern void func_0207c17c(void);
extern void func_02044568(u16);
extern void func_020468b0(s32);
extern void func_0210d27c(s32);
extern void func_0210d6f4(void *);
extern void func_020522d4(void *, s32, s32);
extern void func_0207c5d8(void);
extern void func_0207c70c(void);
extern void func_0207c200(void);
extern void func_0207c3bc(void);
extern void func_02041a58(void);
extern s32 func_0207c578(void);
extern void func_0207b398(void);
extern u16 data_021628fa;
extern u8 *data_021600a8[2];
static inline s32 one_val(void) { return 1; }
extern u8 *data_021600f0;
extern u8 *data_02160204;
extern s32 func_02109754(s32);
extern s32 func_0207b32c(void);
extern s32 func_02044c98(void);
extern s32 func_0207ae24(void);
extern void func_0207c640(void);
extern void func_0207adbc(u8 *);
extern void func_0207c528(void);
extern void func_0207b2c0(void);
extern void func_0207c328(void);
extern void func_0207ace8(u8 *);
extern s32 func_0207ab34(u8 *);

#pragma push
#pragma optimization_level 4
void func_02041a58(void) {
u8 *screen;
s32 one;
u16 id;
s32 done;
u8 *player,*obj;
u16 kind;
s32 zero=0;
screen=data_021600a8[1];
one=1;
player=*(u8 **)(data_021600a8[1]+0x68);
done=zero;
if(!func_02044dd0()) return;
id=*(u16 *)(*(u8 **)(player+0xb0)+4);
obj=func_02047820(id);
if(id && obj) {
kind=*(u16 *)(obj+0x8e);
if(kind>0x2af8 && kind<0x2b01) {
if(!((data_021626a8&1)||func_02052520(player))) goto end;
if(screen[0x368] || func_0207b32c()) goto end;
screen[0x368]=2;
*(u16 *)(screen+0x36a)=kind;
*(u32 *)(player+0xac)|=0x800;
screen[0x8de]=one;
func_02044568(*(u16 *)(screen+0x36a));
func_0210d27c(51);
}else if(kind && kind<=5000) {
u8 *info=*(u8 **)(obj+0xd0);
if(func_02043964(id) && !screen[0x8de] && !(*(u32 *)(player+0xac)&0x2000) && !(*(u32 *)(player+0xac)&0x4000) && !(*(u32 *)(obj+0xac)&0x4000) && info[1]!=7) {
if(*(u32 *)(data_02160200+0x160)&0x100) goto end;
if(func_0207c578()) goto end;
if((func_0210c2f4(obj,player)>>12)>30) goto end;
*(u32 *)(player+0xac)|=0x800;
*(u32 *)(player+0xac)&=~0x40;
*(u32 *)(player+0xac)&=~0x80;
*(u8 **)(screen+0x900)=obj;
data_02162870[0]=one;
if(info[1]==8) data_02160204[0x8d]=one;
else data_02160204[0x8d]=zero;
screen[0x904]=zero;
func_0204487c(*(u8 **)(screen+0x900));
*(u32 *)(screen+0x900)=zero;
func_0210d27c(18);
return;
}else {
u8 *event;
if(!*(u16 *)(*(u8 **)(player+0xb0)+10)) goto end;
if(func_0207b32c()) goto end;
if(!((data_021626a8&1)||func_02052350(id))) goto end;
func_02044428(id);
event=func_020f57e8(func_0210eb98(data_02146384,(*(u16 *)(data_02160204+0x72)-1)/20+1,*(u16 *)(data_02160204+0x72),*(u16 *)(*(u8 **)(player+0xb0)+10)));
event[0x1c1]=2;func_021167f0(data_021600b8,event);
done=1;data_02160204[0x7e]=done;
func_0207af60();
*(u32 *)(data_02160200+0x15c)&=~0x8000000;
*(u32 *)(data_02160200+0x160)&=~2;
*(u32 *)(data_02160200+0x160)&=~4;
*(u32 *)(data_02160200+0x160)&=~8;
*(u32 *)(data_02160200+0x160)&=~16;
*(u32 *)(data_02160200+0x160)&=~32;
}
}else if(kind==5001) {
u8 *target,*event;
if(func_0207b32c()) goto end;
if(!((data_021626a8&1)||func_02052350(id))) goto end;
target=func_02047820(id);
if(func_020bdba0(*(u16 *)(*(u8 **)(target+0xb0)+0x22))) goto end;
func_020477dc(target,2,0);
done=1;
func_020bdb30(*(u16 *)(*(u8 **)(target+0xb0)+0x22),done);
func_02044428(id);
event=func_020f57e8(data_021463b0);event[0x1c1]=2;func_021167f0(data_021600b8,event);
}else if(kind==5301 || kind==5321) {
register u16 count;
if(func_0207b32c()) goto end;
if(!((data_021626a8&1)||func_02052350(id))) goto end;
if(func_0210c2f4(obj,player)>=0x20000) goto end;
if(func_020bdba0(*(u16 *)(*(u8 **)(obj+0xb0)+0x22))) goto end;
func_020f5714(0,*(s16 *)(*(u8 **)(obj+0xb0)+14));
func_020f5714(one,*(s16 *)(*(u8 **)(obj+0xb0)+16));
func_020f5714(2,*(s16 *)(*(u8 **)(obj+0xb0)+18));
{
u32 *flags=(u32 *)data_02160200;
if(flags) {s32 bit=*(s16 *)(*(u8 **)(obj+0xb0)+0x22);flags[bit/32]|=one<<(bit%32);}
}
count=*(u16 *)(*(u8 **)(obj+0xb0)+10);
if(count) {
u8 *event;
func_02044428(*(u16 *)(obj+0x90));
if(*(u16 *)(obj+0x8e)==5321) {
event=func_020f57e8(func_0210eb98(data_021463c8,(*(u16 *)(data_02160204+0x72)-1)/20+1,*(u16 *)(data_02160204+0x72),count));
func_02047490(obj);
}else {event=func_020f57e8(data_021463f0);func_020477dc(obj,2,0);}
event[0x1c1]=2;func_021167f0(data_021600b8,event);
}
done=1;
}else {
u8 *info,*status;
status=*(u8 **)(data_021600f0+8);
info=*(u8 **)(func_02047820(id)+0xb0);
if(func_0207c578()) goto end;
if((info[0x26]&0x40)||(info[0x26]&0x80)) {
if(*(u32 *)(data_02160200+0x34)&4) {
if(!*(u32 *)(data_021600a8[1]+0x840) && !*(u32 *)(data_021600a8[1]+0x83c)) {
*(u16 *)(data_021600a8[1]+0x834)=zero;*(u16 *)(data_021600a8[1]+0x836)=zero;
}
*(u32 *)(data_021600a8[1]+0x83c)=one;
*(u32 *)(data_021600a8[1]+0x840)=one;
*(u32 *)(data_021600a8[1]+0x844)=zero;
*(s32 *)(data_021600a8[1]+0x82c)=(s16)((*(u16 *)(data_021600a8[1]+0x834)*120)/4-120);
if(*(u16 *)(data_021600a8[1]+0x834)<4) ++*(u16 *)(data_021600a8[1]+0x834);
else *(u32 *)(data_021600a8[1]+0x844)=one;
}
}
if((kind==5061 || kind==5311) && (info[0x26]&1) && (*(u32 *)(data_02160200+0x34)&8) && !status[0]) {
if(!*(u32 *)(data_021600a8[1]+0x880) && !*(u32 *)(data_021600a8[1]+0x87c)) {
*(u16 *)(data_021600a8[1]+0x874)=0;*(u16 *)(data_021600a8[1]+0x876)=0;
}
*(u32 *)(data_021600a8[1]+0x87c)=1;
*(u32 *)(data_021600a8[1]+0x880)=1;
data_021600a8[1][0x879]=0;
}
}
}
end:
if(!done) func_020416d4(obj);
}
#pragma pop
