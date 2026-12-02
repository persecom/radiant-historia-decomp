    case 0x87:case 0x88:case 0x89:case 0x8a:case 0x9b:case 0x9c:case 0x9d:case 0x9e:case 0x1a3: {
        u32 mask; u16 id; s32 index; s32 bits; u8 * list; u8 * node; s32 chance; s32 resist;
        switch(op){case 0x87:case 0x9b:index=3;mask=4;id=0x87;break;case 0x88:case 0x9c:index=4;mask=8;id=0x88;break;case 0x89:case 0x9d:case 0x1a3:index=5;mask=0x10;id=0x89;break;case 0x8a:case 0x9e:index=6;mask=0x20;id=0x8a;break;}
        if(!func_02022fb0((u8 *)arg1))break;
        list=(*(u8 **)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x60)));bits=0;{chance=(s16)((*(s16 *)((u8 *)(arg1)+(8)))+func_020db864(a,0,1)/5);resist=(s16)((*(s8 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x37+(index))))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xaa+2*(index))))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x84)))-(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x86))));if(chance>100)chance=100;chance=(s16)(chance-(resist*10+func_020db864(b,0,3)/5));if((s32)((u16)((((data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2])>>16)*(100))>>16))<chance)bits|=1;if((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78)))&0x20)bits=0;};{if(bits&1){if(((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78))))&mask){node=func_02022558(list,id);if(node && (*(s8 *)((u8 *)(node)+(2)))<=(*(s16 *)((u8 *)(arg1)+(2)))){func_02025f84(b,id);bits|=2;}}else bits|=2;}};
        if(bits==3){{func_02025f38(b,arg1,id);(*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x78)))|=mask;func_020226ec(b,mask);};if(mask==0x20&&((u8 *)(b))[(0x104)]!=0x13){if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==1||((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0){func_020da8c0(b,9);func_02060560(b);}}else if(mask==0x10){if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==1||((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0)func_020da8c0(b,9);}else if(mask==8)(*(s16 *)((u8 *)(b)+(0x1c4)))=0;}
        switch(op){case 0x9b:case 0x9c:case 0x9d:case 0x9e:{(*(u32 *)((u8 *)(src)+(0x8c)))|=0x1000;(*(s32 *)((u8 *)(src)+(4)))=0;};break;}break;
    }
    case 0x1f5: {
        s32 cap;
        if((func_02022fb0((u8 *)arg1)&&active)){result=(*(s16 *)((u8 *)(arg1)+(6)));if(mode==0){(*(s32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(4)))+=result;if((*(s32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(8)))<(*(s32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(4))))(*(s32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(4)))=(*(s32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(8)));if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0&&a!=b)func_020de0a8(b);func_020bfd78(0x80,0x60,1,7,result,b,(*(u16 *)((u8 *)(b)+(0x90))),0);}else if(mode==1){(*(u16 *)((u8 *)(other)+(0x10)))+=(u16)result;{u16 cur=(*(u16 *)((u8 *)(other)+(0x10)));cap=(*(s16 *)((u8 *)(other)+(0x24)))+(*(u16 *)((u8 *)(other)+(0x12)));if(cap<cur){(*(u16 *)((u8 *)(other)+(0x10)))=cap;result-=cur-cap;}}}}return result;
    }
    case 0x1f6: {
        s32 cap;
        if((func_02022fb0((u8 *)arg1)&&active)){result=(*(s16 *)((u8 *)(arg1)+(6)));if(mode==0){(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xc)))+=(s16)result;if((*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xe)))<(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xc))))(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xc)))=(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0xe)));if(((u8 *)((*(u8 **)((u8 *)(b)+(0x118)))))[(0)]==0&&a!=b)func_020de0a8(b);func_020bfd78(0x80,0x60,1,8,result,b,(*(u16 *)((u8 *)(b)+(0x90))),0);}else if(mode==1){(*(u16 *)((u8 *)(other)+(0x14)))+=(u16)result;{u16 cur=(*(u16 *)((u8 *)(other)+(0x14)));cap=(*(s16 *)((u8 *)(other)+(0x26)))+(*(u16 *)((u8 *)(other)+(0x16)));if(cap<cur){(*(u16 *)((u8 *)(other)+(0x14)))=cap;result-=cur-cap;}}}}return result;
    }
    case 0x6d: {
        s32 value;
        if(func_02022fb0((u8 *)arg1)&&!active){value=(*(s32 *)((u8 *)(dst)+(8)))*((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)(src)+(0x34)))/2)/100;(*(s32 *)((u8 *)(dst)+(4)))+=value;if((*(s32 *)((u8 *)(dst)+(8)))<(*(s32 *)((u8 *)(dst)+(4)))){value-=(*(s32 *)((u8 *)(dst)+(4)))-(*(s32 *)((u8 *)(dst)+(8)));(*(s32 *)((u8 *)(dst)+(4)))=(*(s32 *)((u8 *)(dst)+(8)));}{(*(s32 *)((u8 *)(dst)+(0x70)))=1;func_020dd810(b,0,0);func_0202bfa8(b,(u8)((*(u16 *)((u8 *)(b)+(0x90)))+9));func_02032ff8(b,1);};func_020bfd78(0x80,0x60,1,7,value,b,(*(u16 *)((u8 *)(b)+(0x90))),0);return value;}break;
    }
    case 0x1f7: {
        s32 value;
        if(func_02022fb0((u8 *)arg1)&&!active){value=(*(s16 *)((u8 *)(arg1)+(6)));(*(s32 *)((u8 *)(dst)+(4)))=value;if((*(s32 *)((u8 *)(dst)+(8)))<(*(s32 *)((u8 *)(dst)+(4))))(*(s32 *)((u8 *)(dst)+(4)))=(*(s32 *)((u8 *)(dst)+(8)));{(*(s32 *)((u8 *)(dst)+(0x70)))=1;func_020dd810(b,0,0);func_0202bfa8(b,(u8)((*(u16 *)((u8 *)(b)+(0x90)))+9));func_02032ff8(b,1);};func_020bfd78(0x80,0x60,1,7,value,b,(*(u16 *)((u8 *)(b)+(0x90))),0);return value;}break;
    }
    case 0x6b:case 0x1f8: {
        if((func_02022fb0((u8 *)arg1)&&active)&&mode==0){func_02025f84(b,0x85);func_02025f84(b,0x86);func_02025f84(b,0x87);func_02025f84(b,0x88);func_02025f84(b,0x89);func_02025f84(b,0x8a);func_02025f84(b,0x8b);func_02025f84(b,0x8d);func_02025f84(b,0x8f);func_02025f84(b,0x91);func_02025f84(b,0x93);func_02025f84(b,0x95);func_02025f84(b,0x97);func_02025f84(b,0x9b);if(a!=b){(*(u16 *)((u8 *)(b)+(0x8a)))=0x7fff;func_020de0a8(b);(*(s32 *)((u8 *)(b)+(0xf8)))=0;}}break;
    }
    case 0x1f9: {
 if((func_02022fb0((u8 *)arg1)&&active)&&mode==0)func_02025f84(b,0x85);break;
    }
    case 0x1fa: {
 if((func_02022fb0((u8 *)arg1)&&active)&&mode==0)func_02025f84(b,0x86);break;
    }
    case 0x1fb: {
 if((func_02022fb0((u8 *)arg1)&&active)&&mode==0)func_02025f84(b,0x87);break;
    }
    case 0x1fc: {
 if((func_02022fb0((u8 *)arg1)&&active)&&mode==0)func_02025f84(b,0x88);break;
    }
    case 0x1fd: {
 if((func_02022fb0((u8 *)arg1)&&active)&&mode==0){func_02025f84(b,0x89);func_020de0a8(b);if(b)func_020da8a4(b);}break;
    }
    case 0x1fe: {
 if((func_02022fb0((u8 *)arg1)&&active)&&mode==0){func_02025f84(b,0x8a);(*(u16 *)((u8 *)(b)+(0x8a)))=0x7fff;func_020de0a8(b);if(b)func_020da8a4(b);}break;
    }
/*B2*/
