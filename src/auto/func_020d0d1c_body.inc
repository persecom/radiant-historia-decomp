/* retired; body restored into main_020D0D1C.c */
/*CUT1*/
            {u16 mask=(*(u16 *)((u8 *)(st)+(0x76)));if(mask!=0) {for(i=0;i<9;++i)if(mask&(one<<i)) {func_020e24bc(ui,0,7,i+1,one);(*(u16 *)((u8 *)(st)+(0x76)))&=(u16)~(one<<i);break;}}else {(*(u16 *)((u8 *)(st)+(0x78)))=10;func_020e24bc(ui,0,7,10,one);}}
        }
        ++(*(s16 *)((u8 *)(st)+(0x82)));
        if((*(s16 *)((u8 *)(st)+(0x82)))>24) {if((data_021626a8&1)||data_021628f8)ready=one;else if((*(s16 *)((u8 *)(st)+(0x82)))>80)ready=one;}
        if(ready==one) {
            if((*(u16 *)((u8 *)(st)+(0x76)))>=1) {for(i=0;i<9;++i)if((*(u16 *)((u8 *)(st)+(0x76)))&(one<<i)) {func_020a5ce4(ui);func_020e24bc(ui,zero,7,i+1,one);(*(u16 *)((u8 *)(st)+(0x76)))&=(u16)~(one<<i);(*(u16 *)((u8 *)(st)+(0x82)))=zero;break;}}
            else {func_020b52f4(0);func_020a5ce4(ui);if((*(u16 *)((u8 *)(st)+(0)))!=(*(u16 *)((u8 *)(st)+(0x6e))))(*(u16 *)((u8 *)(st)+(0)))=(*(u16 *)((u8 *)(st)+(0x6e)));else {(*(u16 *)((u8 *)(st)+(0x6e)))=8;(*(u16 *)((u8 *)(st)+(0)))=(*(u16 *)((u8 *)(st)+(0x6e)));}for(p=(*(u8 **)((u8 *)(data_02160a6c)+(0xac)));p;p=(*(u8 **)((u8 *)(p)+(0x16c))))if((*(u16 *)((u8 *)((*(u8 **)((u8 *)(p)+(0x128))))+(0x1e)))&0x200)(*(u16 *)((u8 *)((*(u8 **)((u8 *)(p)+(0x128))))+(0x1e)))&=0xfdff;}
        }
        break;
    }
    
    
    

