/* 13 functions from 0x0211DDAC to 0x0211EA84 (main), found by ds-decomp. */
#include "common.h"
typedef struct {u32 x,y;} Pair_0211e3ec;
extern u8 data_02170464[];
extern const u32 data_02144f08[];
extern u8 data_021701fc[];
extern void *data_02170460;

extern void func_02008e24(u32, void *, u32);
extern void func_02008e68(void *, u32, u32);
extern u32 data_02155f54[];
extern u32 data_02155f48[];
extern u32 data_02155f60[];
extern void func_0211de7c(void *, void *);

extern void (*data_02156070[])(void *, u32);
extern void (*data_02155f80[])(void *);
extern void (*data_02155f90[])(void *);

extern void func_021205ec(u32, void *, u32);
static inline u8 *dict_entry_0211e3ec(u8 *dict,u32 index) {
if(dict && index<dict[1]){
u16 offset=*(u16 *)(dict+6);
u16 unit=*(u16 *)(dict+offset);
return dict+offset+4+unit*index;
}
return 0;
}
static inline u8 *material_0211e3ec(u8 *base,u32 index) {
if(base){u32 *entry=(u32 *)dict_entry_0211e3ec(base+4,index);if(entry)return base+*entry;}
return 0;
}

#pragma push
#pragma opt_lifetimes off

#pragma push
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_register_coloring off
#pragma opt_scheduling off
void func_0211e3ec(u8 *__restrict ctx,u32 command,u8 *__restrict mat,u32 idx) {
u32 stage,handled;
u32 zero=0;
u8 *out;
u32 packets[7];
*(u32 *)(ctx+8)|=8;
if(*(void **)(ctx+0x1c)!=0) stage=ctx[0x90];
else stage=zero;
ctx[0xad]=idx;
*(u8 **)(ctx+0xb0)=ctx+0xf4;
if(stage==1) {
*(u32 *)(ctx+8)&=~0x40;
(*(void (**)(void *))(ctx+0x1c))(ctx);
stage=*(void **)(ctx+0x1c)?ctx[0x90]:0;
handled=*(u32 *)(ctx+8)&0x40;
} else handled=0;
if(!handled) {
u8 *cache=*(u8 **)(*(u8 **)(ctx+4)+0x38);
if(cache && !(*(u32 *)(ctx+8)&0x80)) out=cache+idx*0x38;
else if((command==0x20 || command==0x40) && (*(u32 *)(ctx+0xbc+(idx>>5)*4)&(1<<(idx&31)))) {
if(cache) out=cache+idx*0x38;
else out=data_02170464+idx*0x38;
} else {
u8 *tbl,*entry,*source;
u16 flags;
u32 maska,maskb,a,b;
if(cache) {
*(u32 *)(ctx+0xbc+(idx>>5)*4)|=1<<(idx&31);
out=*(u8 **)(*(u8 **)(ctx+4)+0x38)+idx*0x38;
} else if(command==0x40) {
*(u32 *)(ctx+0xbc+(idx>>5)*4)|=1<<(idx&31);
out=data_02170464+idx*0x38;
} else out=ctx+0xf4;
*(u32 *)out=zero;
tbl=*(u8 **)(ctx+0xd8);
if(tbl) {
u8 *dict=tbl+4;
if(dict && idx<tbl[5]) {
register unsigned long offset=*(u16 *)(tbl+10);
register unsigned long size=*(u16 *)(dict+offset);
entry=dict+offset+4+size*idx;
} else entry=0;
if(entry) { source=tbl+*(u32 *)entry; goto source_ready; }
}
source=0;
source_ready:
flags=*(u16 *)(mat+0x1e);
if(*(u16 *)(source+0x1e)&0x20) *(u32 *)out|=0x20;
const u32 *masks=data_02144f08;
maska=masks[(flags>>6)&7];
a=*(u32 *)(mat+4);
maskb=masks[(flags>>9)&7];
b=*(u32 *)(mat+8);
*(u32 *)(out+4)=(a&maska)|(*(u32 *)(data_021701fc+0x94)&~maska);
*(u32 *)(out+8)=(b&maskb)|(*(u32 *)(data_021701fc+0x98)&~maskb);
*(u32 *)(out+12)=(*(u32 *)(data_021701fc+0x9c)&~*(u32 *)(mat+16))|(*(u32 *)(mat+12)&*(u32 *)(mat+16));
*(u32 *)(out+16)=*(u32 *)(mat+20);
*(u32 *)(out+20)=*(u16 *)(mat+28);
if(flags&1) {
u8 *p=mat+0x2c;
if(!(flags&2)) {*(Pair_0211e3ec *)(out+24)=*(Pair_0211e3ec *)p; p+=8;}
else *(u32 *)out|=1;
if(!(*(u16 *)(mat+30)&4)) {s32 a=*(s16 *)p,b=*(s16 *)(p+2); p+=4; *(s16 *)(out+32)=a; *(s16 *)(out+34)=b;}
else *(u32 *)out|=2;
if(!(*(u16 *)(mat+30)&8)) {*(Pair_0211e3ec *)(out+36)=*(Pair_0211e3ec *)p;}
else *(u32 *)out|=4;
*(u32 *)out|=8;
}
{
u8 *obj=*(u8 **)(ctx+4);
void *anim=*(void **)(obj+8);
if(anim && (*(u32 *)(obj+0x3c+(idx>>5)*4)&(1<<(idx&31))))
(*(void (**)(void *,void *,u32))(obj+12))(out,anim,idx);
}
if(*(u32 *)out&0x18) {
u16 a=*(u16 *)(mat+32),b=*(u16 *)(mat+34);
u32 c=*(u32 *)(mat+36),d=*(u32 *)(mat+40);
*(u16 *)(out+44)=a; *(u16 *)(out+46)=b;
*(u32 *)(out+48)=c; *(u32 *)(out+52)=d;
}
}
*(u8 **)(ctx+0xb0)=out;
}
if(stage==2) {
*(u32 *)(ctx+8)&=~0x40;
(*(void (**)(void *))(ctx+0x1c))(ctx);
stage=*(void **)(ctx+0x1c)?ctx[0x90]:0;
handled=*(u32 *)(ctx+8)&0x40;
} else handled=0;
if(!handled) {
out=*(u8 **)(ctx+0xb0);
if(*(u32 *)(out+12)&0x1f0000) {
if(*(u32 *)out&0x20) *(u32 *)(out+12)&=~0x1f0000;
*(u32 *)(ctx+8)&=~2;
if(!(*(u32 *)(ctx+8)&0x100)) {
packets[0]=0x293130;
packets[1]=*(u32 *)(out+4);
packets[2]=*(u32 *)(out+8);
packets[3]=*(u32 *)(out+12);
packets[4]=0x2b2a;
packets[5]=*(u32 *)(out+16);
packets[6]=*(u32 *)(out+20);
func_021205ec(packets[0],packets+1,6);
if(*(u32 *)out&0x18) (*(void (**)(void *))(ctx+0xf0))(out);
}
} else *(u32 *)(ctx+8)|=2;
}
if(stage==3) {
*(u32 *)(ctx+8)&=~0x40;
(*(void (**)(void *))(ctx+0x1c))(ctx);
}
}
#pragma pop
