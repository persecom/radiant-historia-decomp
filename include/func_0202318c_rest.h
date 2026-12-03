    case 0x67:case 0xa2: {
        u8 * node; s32 value; s32 cap;
        if(!(func_02022fb0((u8 *)arg1)&&active))break;
        value=((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)(src)+(0x2c)))/50+(*(s16 *)((u8 *)(src)+(0x34)))/10)*((s32)((u16)((((gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2])>>16)*(4))>>16))+98)/100;cap=(*(s16 *)((u8 *)(arg1)+(8)));
        if(value>=cap)value=cap*((s32)((u16)((((gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2])>>16)*(4))>>16))+98)/100;else value=value*((s32)((u16)((((gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2])>>16)*(4))>>16))+98)/100;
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
        value=((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)(src)+(0x2c)))/50+(*(s16 *)((u8 *)(src)+(0x34)))/10)*((s32)((u16)((((gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2])>>16)*(4))>>16))+98)/100;cap=(*(s16 *)((u8 *)(arg1)+(8)));
        if(value>=cap)value=cap*((s32)((u16)((((gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2])>>16)*(4))>>16))+98)/100;else value=value*((s32)((u16)((((gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2])>>16)*(4))>>16))+98)/100;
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
        chance=(s16)((*(s16 *)((u8 *)(arg1)+(0xa)))+(*(s16 *)((u8 *)(src)+(0x2c)))/20);if(chance>100)chance=100;bits=0;if((s32)((u16)((((gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2])>>16)*(100))>>16))<chance)bits|=1;
        if(bits&1){value=(*(s16 *)((u8 *)(arg1)+(6)));(*(s16 *)((u8 *)(dst)+(0x5a)))=(*(s16 *)((u8 *)(dst)+(0x5a)))>value?(*(s16 *)((u8 *)(dst)+(0x5a)))-value:0;if(mode==0)func_020bfd78(0x80,0x60,0,1,value,b,(*(u16 *)((u8 *)(b)+(0x90))),2);}break;
    }
    case 0x6c: {
        s32 chance; s32 bits;
        if(!(func_02022fb0((u8 *)arg1)&&active))break;
        chance=(s16)((*(s16 *)((u8 *)(arg1)+(8)))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(a)+(0x118))))+(0x2c)))/20);if(chance>100)chance=100;bits=0;if(chance>(s32)((u16)((((gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2])>>16)*(100))>>16)))bits|=1;if(bits&1){if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0 && ((*(u32 *)((u8 *)(b)+(0x80)))&0x20000)){(*(u32 *)((u8 *)(b)+(0x80)))&=~0x20000;(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xbc)))=0;}if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0)func_02060328(b);if(!((*(u32 *)((u8 *)(b)+(0x80)))&0x800))(*(s32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x70)))=0;func_020c3020(b);};break;
    }
/*REST2*/
