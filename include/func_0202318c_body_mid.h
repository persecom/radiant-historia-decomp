      case 0x65:case 0x199:case 0x1a1: {
          s32 value; s32 cap;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          value=((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)(src)+(0x2c)))*150/100+(*(s16 *)((u8 *)(src)+(0x34)))*5)*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;cap=(*(s16 *)((u8 *)(arg1)+(8)));
          if(value>=cap)value=cap*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;else value=value*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;
          (*(s32 *)((u8 *)(dst)+(4)))+=value;if((*(s32 *)((u8 *)(dst)+(8)))<(*(s32 *)((u8 *)(dst)+(4))))(*(s32 *)((u8 *)(dst)+(4)))=(*(s32 *)((u8 *)(dst)+(8)));
                      if(mode==0){if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0&&b!=a)func_020de0a8(b);func_020bfd78(0x80,0x60,1,7,value,b,(*(u16 *)((u8 *)(b)+(0x90))),0);}break;
        }
      case 0x66: {
          s32 value; s32 cap;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          value=((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)(src)+(0x2c)))/20+(*(s16 *)((u8 *)(src)+(0x34)))/5)*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;cap=(*(s16 *)((u8 *)(arg1)+(8)));
          if(value>=cap)value=cap*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;else value=value*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;
          (*(s16 *)((u8 *)(dst)+(0xc)))+=(s16)value;if((*(s16 *)((u8 *)(dst)+(0xe)))<(*(s16 *)((u8 *)(dst)+(0xc))))(*(s16 *)((u8 *)(dst)+(0xc)))=(*(s16 *)((u8 *)(dst)+(0xe)));func_020bfd78(0x80,0x60,1,8,value,b,(*(u16 *)((u8 *)(b)+(0x90))),0);break;
      }
      case 0x67:case 0xa2: {
          u8 * node; s32 value; s32 cap;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          value=((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)(src)+(0x2c)))/50+(*(s16 *)((u8 *)(src)+(0x34)))/10)*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;cap=(*(s16 *)((u8 *)(arg1)+(8)));
          if(value>=cap)value=cap*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;else value=value*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;
          if(op==0x67){func_02025f84(b,0x89);func_020da8a4(b);if(!((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78)))&0x800000)){if((*(s32 *)((u8 *)(dst)+(4)))<=value){value=(*(s32 *)((u8 *)(dst)+(4)))-1;(*(s32 *)((u8 *)(dst)+(4)))=1;}else (*(s32 *)((u8 *)(dst)+(4)))-=value;}else goto hp_immune;}
          else if(op==0xa2){func_02025f84(b,0x89);func_020da8a4(b);if(!((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78)))&0x800000)){if((*(s32 *)((u8 *)(dst)+(4)))<=value){value=(*(s32 *)((u8 *)(dst)+(4)));(*(s32 *)((u8 *)(dst)+(4)))=0;if((*(u32 *)((u8 *)(b)+(0x80)))&0x800){if((*(s32 *)((u8 *)(dst)+(4)))<=0)(*(s32 *)((u8 *)(dst)+(4)))=1;}if((*(s32 *)((u8 *)(dst)+(4)))<=0){if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0 && ((*(u32 *)((u8 *)(b)+(0x80)))&0x20000)){(*(u32 *)((u8 *)(b)+(0x80)))&=~0x20000;(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xbc)))=0;}if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0)func_02060328(b);if(!((*(u32 *)((u8 *)(b)+(0x80)))&0x800))(*(s32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x70)))=0;func_020c3020(b);};}else (*(s32 *)((u8 *)(dst)+(4)))-=value;}else goto hp_immune;}
          goto hp_transfer;
      hp_immune:
          func_0205b710(b,0x9c);func_020db7ec(b);value=0;
      hp_transfer:
          func_020bfd78(0x80,0x60,0,1,value,b,(*(u16 *)((u8 *)(b)+(0x90))),2);(*(s32 *)((u8 *)(src)+(4)))+=value;if((*(s32 *)((u8 *)(src)+(8)))<(*(s32 *)((u8 *)(src)+(4))))(*(s32 *)((u8 *)(src)+(4)))=(*(s32 *)((u8 *)(src)+(8)));node=func_020bff74((*(u16 *)((u8 *)(a)+(0x90))),0);if(node)(*(s32 *)((u8 *)(node)+(0x14)))+=value;else func_020bfd78(0x80,0x60,1,7,value,a,(*(u16 *)((u8 *)(a)+(0x90))),0);break;
      }
      case 0x68: {
          s32 value; s32 cap;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          value=((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)(src)+(0x2c)))/50+(*(s16 *)((u8 *)(src)+(0x34)))/10)*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;cap=(*(s16 *)((u8 *)(arg1)+(8)));
          if(value>=cap)value=cap*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;else value=value*((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(4))>>16))+98)/100;
          func_02025f84(b,0x89);func_020da8a4(b);if(!((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78)))&0x800000)){if((*(s16 *)((u8 *)(dst)+(0xc)))<=value){value=(*(s16 *)((u8 *)(dst)+(0xc)));(*(s16 *)((u8 *)(dst)+(0xc)))=0;}else (*(s16 *)((u8 *)(dst)+(0xc)))-=(s16)value;}else{func_0205b710(b,0x9c);func_020db7ec(b);value=0;}
          func_020bfd78(0x80,0x60,0,2,value,b,(*(u16 *)((u8 *)(b)+(0x90))),2);(*(s16 *)((u8 *)(src)+(0xc)))+=(s16)value;if((*(s16 *)((u8 *)(src)+(0xe)))<(*(s16 *)((u8 *)(src)+(0xc))))(*(s16 *)((u8 *)(src)+(0xc)))=(*(s16 *)((u8 *)(src)+(0xe)));func_020bfd78(0x80,0x60,1,8,value,a,(*(u16 *)((u8 *)(a)+(0x90))),0);break;
      }
      case 0x69: {
          u8 * node; s32 value;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          value=(*(s16 *)((u8 *)(arg1)+(6)));node=func_020d3fac((u8)(*(u16 *)((u8 *)(b)+(0x90))));((u8 *)(node))[(7)]=1;(*(s16 *)((u8 *)(node)+(2)))=(*(s16 *)((u8 *)(dst)+(0x5a)));(*(s16 *)((u8 *)(node)+(4)))=(*(s16 *)((u8 *)(arg1)+(6)));(*(s16 *)((u8 *)(node)+(0)))=0;func_020bfd78(0x80,0x60,1,9,value,b,(*(u16 *)((u8 *)(b)+(0x90))),0);break;
      }
      case 0x6a: {
          s32 value; s32 chance; s32 bits;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          chance=(s16)((*(s16 *)((u8 *)(arg1)+(0xa)))+(*(s16 *)((u8 *)(src)+(0x2c)))/20);if(chance>100)chance=100;bits=0;if((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(100))>>16))<chance)bits|=1;
          if(bits&1){value=(*(s16 *)((u8 *)(arg1)+(6)));(*(s16 *)((u8 *)(dst)+(0x5a)))=(*(s16 *)((u8 *)(dst)+(0x5a)))>value?(*(s16 *)((u8 *)(dst)+(0x5a)))-value:0;if(mode==0)func_020bfd78(0x80,0x60,0,1,value,b,(*(u16 *)((u8 *)(b)+(0x90))),2);}break;
      }
      case 0x6c: {
          s32 chance; s32 bits;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          chance=(s16)((*(s16 *)((u8 *)(arg1)+(8)))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(a)+(0x118))))+(0x2c)))/20);if(chance>100)chance=100;bits=0;if(chance>(s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(100))>>16)))bits|=1;if(bits&1){if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0 && ((*(u32 *)((u8 *)(b)+(0x80)))&0x20000)){(*(u32 *)((u8 *)(b)+(0x80)))&=~0x20000;(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xbc)))=0;}if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0)func_02060328(b);if(!((*(u32 *)((u8 *)(b)+(0x80)))&0x800))(*(s32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x70)))=0;func_020c3020(b);};break;
      }
      case 0x85:case 0x86:case 0x99:case 0x9a:case 0x192: {
          u32 mask; u16 id; s32 bits; u8 * list; u8 * node; s32 chance; s32 resist;
          switch(op){case 0x85:case 0x99:case 0x192:mask=1;id=0x85;break;case 0x86:case 0x9a:mask=2;id=0x86;break;}
          if(!func_02022fb0((u8 *)arg1))break;
          list=(*(u8 **)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x60)));bits=0;{chance=(s16)((*(s16 *)((u8 *)(arg1)+(8)))+func_020db864(a,0,1)/5);resist=(s16)((*(s8 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x37+(mask))))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xaa+2*(mask))))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x84)))-(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x86))));if(chance>100)chance=100;chance=(s16)(chance-(resist*10+func_020db864(b,0,3)/5));if((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(100))>>16))<chance)bits|=1;if((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78)))&0x20)bits=0;};{if(bits&1){if(((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78))))&mask){node=func_02022558(list,id);if(node && (*(s8 *)((u8 *)(node)+(2)))<=(*(s16 *)((u8 *)(arg1)+(2)))){func_02025f84(b,id);bits|=2;}}else bits|=2;}};
          if(bits==3){{func_02025f38(b,arg1,id);(*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78)))|=mask;func_020226ec(b,mask);};node=func_02022558(list,id);(*(s16 *)((u8 *)(node)+(0xc)))=(*(s16 *)((u8 *)((*(u8 **)((u8 *)(a)+(0x118))))+(0x2c)));}
          if((u16)(op+0x67)<=1){(*(u32 *)((u8 *)(src)+(0x8c)))|=0x1000;(*(s32 *)((u8 *)(src)+(4)))=0;};break;
      }
#include "func_0202318c_body.h"

