/* 1 function from 0x020E5968 to 0x020E8358 (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_02160260;
extern u8 *data_02160a74;
extern u8 *data_02160110;
extern u16 data_021626a8;
extern s32 func_02064b84(s32, s32, s32, s32);
extern void func_0210d27c(s32);
extern s32 func_020df38c(s32, s32);
#pragma push
#pragma optimization_level 3
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_schedule off
void func_020e5968(void) {
extern u8 *data_02160a74,*data_02160110,*data_02160260,*data_0216011c,*data_02160204,*data_02160a6c,*data_02160244;
extern u16 data_021626a8,data_021626a6,data_021628f8,data_021628fa,data_02162908[];
extern u8 * func_0202c920();
extern void func_0202e5d8();
extern void func_0202eac4();
extern u8 * func_02032254();
extern void func_02032cf4();
extern void func_02032d74();
extern void func_0203305c();
extern void func_0203bae4();
extern void func_0203c2b8();
extern void func_0203c994();
extern void func_0203c998();
extern void func_0203cc60();
extern void func_0203d1d4();
extern void func_0203d2d4();
extern void func_0205a6d4();
extern void func_0205a810();
extern s32 func_02064b3c();
extern s32 func_02064b84();
extern void func_020958f8();
extern void func_02095a9c();
extern void func_02095cb8();
extern void func_020960dc();
extern void func_020960f4();
extern void func_02096360();
extern s32 func_020981fc();
extern void func_0209cca0();
extern void func_0209cf68();
extern void func_0209d0f0();
extern void func_0209d550();
extern void func_0209da34();
extern void func_020a5ce4();
extern void func_020a8810();
extern void func_020a9544();
extern void func_020d0a40();
extern void func_020d3c98();
extern void func_020d61b8();
extern void func_020d907c();
extern void func_020d9090();
extern void func_020d91bc();
extern u8 * func_020dda2c();
extern void func_020de0a8();
extern u8 * func_020de56c();
extern s32 func_020df03c();
extern void func_020df0c0();
extern void func_020df260();
extern s32 func_020df2ec();
extern s32 func_020df38c();
extern void func_020df3f4();
extern void func_020df9c8();
extern void func_020df9dc();
extern u8 * func_020e1ccc();
extern void func_020e1ec8();
extern void func_020e24bc();
extern void func_020e25fc();
extern void func_020e26f0();
extern void func_020e2be4();
extern s32 func_020e4ad4();
extern void func_020e4bc8();
extern void func_020e4c38();
extern void func_020e4c80();
extern s32 func_020e4d40();
extern u8 * func_020e5630();
extern u8 * func_020e57e8();
extern s32 func_020e580c();
extern u8 * func_020e5910();
extern void func_020e8410();
extern void func_020e8504();
extern s32 func_020e85a0();
extern s32 func_020e861c();
extern void func_020e86c0();
extern void func_020e9354();
extern void func_020e9d64();
extern void func_0210d27c();
s32 zero=0;
u8 *p=data_02160a74;
s32 mode=(*(u8 *)((u8 *)(data_02160260)+(0x95)));
u8 *ui=data_02160110;
s32 tw=2;
s32 one=1;
s32 count=zero;
  if(mode==1) return;
  if(mode==2) return;
  s32 e=0xe;
  if(!((*(u8 *)((u8 *)(p)+(0x1c0)))&4)){if(((*(u8 *)((u8 *)(p)+(0x1c0)))&1)&&!((*(u8 *)((u8 *)(p)+(0x1c0)))&2)){if(func_02064b84(6,5,0x22,e)||(data_021626a8&(0x810-e))){(*(u8 *)((u8 *)(data_02160a74)+(0x1c0)))|=2;func_0210d27c(5);}}if((*(u8 *)((u8 *)(data_02160a74)+(0x1c0)))&2){++(*(u8 *)((u8 *)(data_02160a74)+(0x1c1)));if((*(u8 *)((u8 *)(data_02160a74)+(0x1c1)))>5){(*(u8 *)((u8 *)(data_02160a74)+(0x1c1)))=zero;(*(u8 *)((u8 *)(data_02160a74)+(0x1c0)))&=0xfe;(*(u8 *)((u8 *)(data_02160a74)+(0x1c0)))&=0xfd;}}}switch((*(u16 *)((u8 *)(p)+(0x9c)))){case 24:if(++(*(s16 *)((u8 *)(p)+(0x148)))>2){func_020df38c(0,0);(*(s16 *)((u8 *)(p)+(0x148)))=0;{func_020e86c0((*(u16 *)((u8 *)(p)+(0x14a))));goto tail;}}break;case 1:{u8 *a,*u,*item;++(*(s16 *)((u8 *)(ui)+(0xb6)));if((*(u32 *)((u8 *)(p)+(0xc4)))){a=(*(u8 **)((u8 *)((*(u8 **)((u8 *)(p)+(0xa0))))+(0)));u=(*(u8 **)((u8 *)(a)+(0)));func_020960dc();(*(u8 *)((u8 *)(a)+(0x41)))|=8;item=func_020e5630(0,u,0);(*(u8 **)((u8 *)(a)+(4)))=func_020de56c(u);(*(u8 **)((u8 *)(a)+(8)))=item;(*(u16 *)((u8 *)(data_02160110)+(0xb4)))=1;func_020e580c(a,item,1);func_0203305c(a);if((*(u32 *)((u8 *)((*(u8 **)((u8 *)(u)+(0x118))))+(0x78)))&0x30){(*(u16 *)((u8 *)(a)+(0xe)))|=0x200;func_02095cb8((*(u8 **)((u8 *)(a)+(0x14))),(u16)((*(s16 *)((u8 *)(data_02160110)+(0xb8)))+(*(s16 *)((u8 *)(p)+(0xc8)))),10);}else func_02095a9c((*(u8 **)((u8 *)(a)+(0x14))),item,(u16)((*(s16 *)((u8 *)(data_02160110)+(0xb8)))+(*(s16 *)((u8 *)(p)+(0xc8)))),0);func_020960f4();++(*(s16 *)((u8 *)(p)+(0xc8)));if(u){(*(u32 *)((u8 *)((*(u8 **)((u8 *)(u)+(0x128))))+(0x18)))&=~2u;func_020de0a8(u);}{func_020e86c0(13);goto tail;}}mode=(*(u8 *)((u8 *)((*(u8 **)((u8 *)((*(u8 **)((u8 *)(func_02032254((u16)((*(s16 *)((u8 *)(ui)+(0xb6)))-1)))+(0))))+(0x118))))+(0)));if(mode==0){(*(s16 *)((u8 *)(p)+(0xbc)))=0;{func_020e86c0(2);goto tail;}}if(mode==1){func_020e86c0(13);goto tail;}break;}case 9:{u8 *a,*u,*slot;(*(u32 *)((u8 *)(p)+(0x58)))&=~2u;(*(u32 *)((u8 *)(p)+(0x58)))&=~0x10000u;func_020e4c38();func_020df9dc(p+0x4c,(*(u8 **)((u8 *)(p)+(0xa0))));func_020df9c8((*(u8 **)((u8 *)(p)+(0x50))));--(*(s16 *)((u8 *)(ui)+(0xb6)));--(*(s16 *)((u8 *)(p)+(0xc8)));slot=(*(u8 **)((u8 *)(p+(*(s16 *)((u8 *)(p)+(0xc8)))*4)+(0x110)));a=(*(u8 **)((u8 *)((*(u8 **)((u8 *)(p)+(0xa0))))+(0)));u=(*(u8 **)((u8 *)(a)+(0)));if((*(u16 *)((u8 *)(slot)+(0)))&2){(*(u16 *)((u8 *)(slot)+(0)))&=0xfffd;(*(s16 *)((u8 *)(p)+(0xbc)))=(*(s16 *)((u8 *)((*(u8 **)((u8 *)(p+(*(s16 *)((u8 *)(p)+(0xc8)))*4)+(0x110))))+(2)));(*(s16 *)((u8 *)(p)+(0xce)))=(*(s16 *)((u8 *)((*(u8 **)((u8 *)(p+(*(s16 *)((u8 *)(p)+(0xc8)))*4)+(0x110))))+(4)));(*(s16 *)((u8 *)(p)+(0xb2)))=(*(s16 *)((u8 *)((*(u8 **)((u8 *)(p+(*(s16 *)((u8 *)(p)+(0xc8)))*4)+(0x110))))+(6)));}func_020df260(u,(*(u8 **)((u8 *)(a)+(8))));(*(u8 *)((u8 *)(a)+(0x12)))=0;(*(u8 *)((u8 *)(a)+(0x44)))=0;func_020e26f0(7,0,999);if((*(s16 *)((u8 *)(data_02160110)+(0xe2))))--(*(s16 *)((u8 *)(data_02160110)+(0xe2)));{func_020e86c0(2);goto tail;}}case 2:{s32 changed;u16 i;u8 *a,*u,*item,*q;(*(u32 *)((u8 *)(data_02160260)+(0x60)))|=0x80;if(func_020981fc(1)){{(*(u16 *)((u8 *)(data_0216011c)+(0x28)))|=8;};goto delay2;}if((*(u32 *)((u8 *)(p)+(0x19c))))goto delay2;changed=0;if((*(s16 *)((u8 *)(p)+(0xc8)))>=1&&!func_020df38c(3,(0x24000))&&((data_021626a8&2)||func_02064b84(4,0x83,0x12,0x12))&&((*(u16 *)((u8 *)(p)+(0x1b0)))&0x100)){func_020df38c(1,(0x8000));(*(u32 *)((u8 *)(p)+(0x58)))|=0x10000;func_020e9354(9);func_0210d27c(5);}if(!((*(u32 *)((u8 *)(p)+(0x58)))&0x10000)){if(!func_020df38c(3,(0x24000))){count=(*(u8 *)((u8 *)(data_02160204)+(0x11c)))?7:6;for(i=0;i<count;i++){if(func_02064b84(4,17*i+4,0x4f,0x10)&&(*(s16 *)((u8 *)(p)+(0xbc)))!=i){func_020df38c(1,(0x10000));(*(u32 *)((u8 *)(p)+(0x19c)))=0x10000;(*(s16 *)((u8 *)(p)+(0xbc)))=i;func_0210d27c(2);}}}if(!func_020df38c(3,(0x24000))&&(data_021626a6&0x40)){if(--(*(s16 *)((u8 *)(p)+(0xbc)))<0)(*(s16 *)((u8 *)(p)+(0xbc)))=count-1;func_0210d27c(2);}if(!func_020df38c(3,(0x24000))&&(data_021626a6&0x80)){if(++(*(s16 *)((u8 *)(p)+(0xbc)))>count-1)(*(s16 *)((u8 *)(p)+(0xbc)))=0;func_0210d27c(2);}if(!func_020df38c(3,(0x14000))){s32 hit=func_02064b84(4,17*(*(s16 *)((u8 *)(p)+(0xbc)))+4,0x4f,0x10)!=0;if((data_021626a8&1)||hit){if((*(u16 *)((u8 *)(p)+(0x1b0)))&(u16)(1u<<(*(s16 *)((u8 *)(p)+(0xbc))))){func_020df38c(1,(0x20000));func_0210d27c(11);(*(u32 *)((u8 *)(p)+(0x19c)))=0x20000;u=(*(u8 **)((u8 *)((*(u8 **)((u8 *)((*(u8 **)((u8 *)(p)+(0xa0))))+(0))))+(0)));q=func_020e1ccc(u);if((*(s16 *)((u8 *)(q)+(4)))!=(*(s16 *)((u8 *)(p)+(0xbc)))){(*(s16 *)((u8 *)(q)+(6)))=0;(*(s16 *)((u8 *)(q)+(8)))=0;}(*(s16 *)((u8 *)(q)+(4)))=(*(s16 *)((u8 *)(p)+(0xbc)));(*(u8 **)((u8 *)(p)+(0x1c4)))=u;switch((*(s16 *)((u8 *)(p)+(0xbc)))){case 0:(*(u8 *)((u8 *)(p)+(0x1c2)))=0x10;func_020a9544((*(u8 **)((u8 *)((*(u8 **)((u8 *)(p)+(0x7c))))+(0))));func_020e1ec8((*(u8 **)((u8 *)(p)+(0x7c))),0);func_020e9354(3);break;case 1:case 3:case 6:func_020e9354(3);break;case 2:if((*(s16 *)((u8 *)(p)+(0xc8)))<=8){(*(u8 *)((u8 *)(p)+(0x1c2)))=4;func_0203c994();func_020e9354(3);}break;case 4:case 5:(*(u8 *)((u8 *)(p)+(0x1c2)))=8;func_020e9354(4);break;}}else{func_020df38c(1,(0x20000));(*(u32 *)((u8 *)(p)+(0x19c)))=0x20000;func_0210d27c(7);}}}if(!func_020df38c(3,(0x30000))&&((data_021626a8&0x400)||func_02064b84(0xcf,4,0x2d,0xe))&&((*(u16 *)((u8 *)(p)+(0x1b0)))&0x200)){func_020df38c(1,(0x4000));(*(u32 *)((u8 *)(p)+(0x19c)))=0x4000;if((*(u32 *)((u8 *)(p)+(0x58)))&0x4000){(*(u32 *)((u8 *)(p)+(0x58)))&=~0x4000u;func_020e8410(1,1,0);}else{(*(u32 *)((u8 *)(p)+(0x58)))|=0x4000;func_020e8410(1,1,1);}changed=1;func_0210d27c(1);}if(!func_020df38c(3,(0x30000))&&((data_021626a8&0x800)||func_02064b84(0x76,4,0x54,0xe))&&((*(u16 *)((u8 *)(p)+(0x1b0)))&0x80)){func_020df38c(1,(2));(*(u32 *)((u8 *)(p)+(0x19c)))=2;func_020960dc();(*(u32 *)((u8 *)(p)+(0xc4)))=1;a=(*(u8 **)((u8 *)((*(u8 **)((u8 *)(p)+(0xa0))))+(0)));u=(*(u8 **)((u8 *)(a)+(0)));item=func_020e5630(0,u,0);(*(u8 **)((u8 *)(a)+(4)))=func_020de56c(u);(*(u8 **)((u8 *)(a)+(8)))=item;(*(u8 *)((u8 *)(a)+(0x41)))|=8;(*(u8 *)((u8 *)(data_02160a74)+(0x1c0)))|=1;(*(u8 *)((u8 *)(data_02160a74)+(0x1c2)))|=2;(*(u16 *)((u8 *)(data_02160110)+(0xb4)))=1;func_020e580c(a,item,1);func_0203305c(a);if((*(u32 *)((u8 *)((*(u8 **)((u8 *)(u)+(0x118))))+(0x78)))&0x30){(*(u16 *)((u8 *)(a)+(0xe)))|=0x200;func_02095cb8((*(u8 **)((u8 *)(a)+(0x14))),(u16)((*(s16 *)((u8 *)(data_02160110)+(0xb8)))+(*(s16 *)((u8 *)(p)+(0xc8)))),10);}else func_02095a9c((*(u8 **)((u8 *)(a)+(0x14))),item,(u16)((*(s16 *)((u8 *)(data_02160110)+(0xb8)))+(*(s16 *)((u8 *)(p)+(0xc8)))),0);func_020960f4();++(*(s16 *)((u8 *)(p)+(0xc8)));func_020e9354(3);(*(u32 *)((u8 *)(p)+(0x58)))&=~0x4000u;func_020e25fc(8,(u16)((*(s16 *)((u8 *)(p)+(0xbc)))+1),0);func_0210d27c(11);}}if(changed)func_020e8504((u16)((*(s16 *)((u8 *)(p)+(0xbc)))+1));if((*(s16 *)((u8 *)(p)+(0x1a2)))!=(*(s16 *)((u8 *)(p)+(0xbc)))){if((*(u32 *)((u8 *)(p)+(0x58)))&0x4000)func_020e25fc(8,(u16)((*(s16 *)((u8 *)(p)+(0xbc)))+1),1);(*(s16 *)((u8 *)(p)+(0x1a2)))=(*(s16 *)((u8 *)(p)+(0xbc)));}delay2:{if((*(u32 *)((u8 *)(p)+(0x19c)))){++(*(s16 *)((u8 *)(p)+(0x1a0)));if((*(s16 *)((u8 *)(p)+(0x1a0)))>(2)){(*(s16 *)((u8 *)(p)+(0x1a0)))=0;func_020df38c(2,((*(u32 *)((u8 *)(p)+(0x19c)))));(*(u32 *)((u8 *)(p)+(0x19c)))=0;}}};break;}case 3:case 4:mode=(*(u8 *)((u8 *)(data_02160a74)+(0x1c2)));if(mode&2){func_020960f4();func_0205a810();}else if(mode&4){func_020960f4();func_0203c998();}else if(mode&8){func_020960f4();(*(u16 *)((u8 *)(data_02160110)+(0xb4)))=1;func_0203bae4();}else if(mode&0x10){func_020960f4();(*(u16 *)((u8 *)(data_02160110)+(0xb4)))=1;(*(u32 *)((u8 *)(data_02160a6c)+(0x100)))=0;func_0205a6d4();}else func_0203c2b8();break;
#include "../../scratch_agent/body_tail.h"
#include "../../scratch_agent/body_tail_b.h"
}
#pragma pop
