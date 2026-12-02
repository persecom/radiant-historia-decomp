/* retired; body restored into main_020D0D1C.c */
/*CUT1*/

                    
        
        for(p=(*(u8 **)((u8 *)(data_02160a6c)+(0xac)));p;p=(*(u8 **)((u8 *)(p)+(0x16c)))) {
            if(func_020bd490(two,((u8)(*(u16 *)((u8 *)(p)+(0x90)))))) {
                q=(*(u8 **)((u8 *)(p)+(0x118)));
                if((*(u32 *)((u8 *)(q)+(0x70)))) value=func_020bd490(one,((u8)(*(u16 *)((u8 *)(p)+(0x90)))))-1;
                else {(*(u32 *)((u8 *)(q)+(4)))=one;(*(u32 *)((u8 *)((*(u8 **)((u8 *)(p)+(0x118))))+(0x70)))=one;value=func_020bd490(one,((u8)(*(u16 *)((u8 *)(p)+(0x90)))))-1;}
            } else if(func_020bd490(zero,((u8)(*(u16 *)((u8 *)(p)+(0x90)))))) {
                q=(*(u8 **)((u8 *)(p)+(0x118)));
                if((*(u32 *)((u8 *)(q)+(0x70)))) value=func_020bd490(one+one+one,((u8)(*(u16 *)((u8 *)(p)+(0x90)))));
                else {(*(u32 *)((u8 *)(q)+(4)))=one;(*(u32 *)((u8 *)((*(u8 **)((u8 *)(p)+(0x118))))+(0x70)))=one;value=func_020bd490(one+one+one,((u8)(*(u16 *)((u8 *)(p)+(0x90)))));}
            } else continue;
            func_020d7a68(value,p,zero);
        }
        break;
    }
    case 13: {
        u8 *p,*q;u16 state,bonus=0;
        s32 ready = zero;
        if((*(u8 *)((u8 *)(data_02160204)+(0x89)))==0) {(*(u32 *)((u8 *)(mgr)+(0x7c)))&=~4u;ready=one;(*(u8 *)((u8 *)(data_02160a74)+(0x1c0)))&=0xfb;}
        if((*(u32 *)((u8 *)(data_02160244)+(0x7c)))&4) {
            q=data_021601e8;
            if(q) {if((*(u16 *)((u8 *)(q)+(8)))==0) {func_020d0cd4(zero,4);(*(u8 *)((u8 *)(data_02160a74)+(0x1c0)))&=0xfb;q=(*(u8 **)((u8 *)(data_02160244)+(0)));if((*(u16 *)((u8 *)(q)+(2)))==9)(*(u16 *)((u8 *)(q)+(2)))=999;} else {for(p=(*(u8 **)((u8 *)(q)+(0)));p;p=(*(u8 **)((u8 *)(p)+(0x64)))){}}}
            break;
        }
        if((*(u32 *)((u8 *)(data_02160244)+(0x7c)))&8) {(*(u32 *)((u8 *)(data_02160244)+(0x7c)))&=~8u;ready=one;}
        if((*(u32 *)((u8 *)(data_02160244)+(0x7c)))&0x10) {(*(u16 *)((u8 *)((*(u8 **)((u8 *)(data_02160244)+(0))))+(2)))=14;ready=one;}
        q=(*(u8 **)((u8 *)(data_02160244)+(0)));state=(*(u16 *)((u8 *)(q)+(2)));
        if(state==14)ready=one;
        if(state==9&&(*(u32 *)((u8 *)(data_02160244)+(0x7c)))==0)ready=one;
        if(state==999) {(*(u16 *)((u8 *)(q)+(2)))=9;ready=one;}
        if(!ready)break;
        state=(*(u16 *)((u8 *)((*(u8 **)((u8 *)(data_02160244)+(0))))+(2)));
        if(state==9){func_020d0a40(9);goto tail;};
        if(state!=14 || ((*(u32 *)((u8 *)(data_02160260)+(0x60)))&4))break;
        (*(u32 *)((u8 *)(data_02160260)+(0x60)))|=4;
        {
            u8 *head=(*(u8 **)((u8 *)(data_02160a6c)+(0xac)));s32 count=zero;
            for(p=head;p;p=(*(u8 **)((u8 *)(p)+(0x16c))))if((*(u32 *)((u8 *)((*(u8 **)((u8 *)(p)+(0x118))))+(0x70))))++count;
            for(p=head;p;p=(*(u8 **)((u8 *)(p)+(0x16c)))) {
                s32 active;
                if(func_020bd490(2,((u8)(*(u16 *)((u8 *)(p)+(0x90)))))) {
                    q=(*(u8 **)((u8 *)(p)+(0x118)));active=(*(u32 *)((u8 *)(q)+(0x70)));
                    if(active) {
                        if(!((*(u32 *)((u8 *)(q)+(0x78)))&0x20)) {
                            func_020d7a68(func_020bd490(one,((u8)(*(u16 *)((u8 *)(p)+(0x90)))))-1,p,(*(u32 *)((u8 *)(data_02160a6c)+(0x124))));
                            (*(u32 *)((u8 *)(data_02160244)+(0x13c)))=(*(u32 *)((u8 *)(data_02160a6c)+(0x124)))>>1;
                            continue;
                        }
                    } else {
                        (*(u32 *)((u8 *)(q)+(4)))=one;(*(u32 *)((u8 *)((*(u8 **)((u8 *)(p)+(0x118))))+(0x70)))=one;
                    }
                    func_020d7a68(func_020bd490(one,((u8)(*(u16 *)((u8 *)(p)+(0x90)))))-1,p,zero);
                } else if(func_020bd490(zero,((u8)(*(u16 *)((u8 *)(p)+(0x90)))))) {
                    q=(*(u8 **)((u8 *)(p)+(0x118)));active=(*(u32 *)((u8 *)(q)+(0x70)));
                    if(active) {
                        if(!((*(u32 *)((u8 *)(q)+(0x78)))&0x20)) {
                            func_020d7a68(func_020bd490(one+one+one,((u8)(*(u16 *)((u8 *)(p)+(0x90))))),p,(*(u32 *)((u8 *)(data_02160a6c)+(0x124))));
                            (*(u32 *)((u8 *)(data_02160244)+(0x13c)))=(*(u32 *)((u8 *)(data_02160a6c)+(0x124)))>>1;
                            continue;
                        }
                    } else {
                        (*(u32 *)((u8 *)(q)+(4)))=one;(*(u32 *)((u8 *)((*(u8 **)((u8 *)(p)+(0x118))))+(0x70)))=one;
                    }
                    func_020d7a68(func_020bd490(one+one+one,((u8)(*(u16 *)((u8 *)(p)+(0x90))))),p,zero);
                }
            }
        }
        if((*(u8 *)((u8 *)(data_02160204)+(0x140)))==0)(*(u8 *)((u8 *)(data_02160204)+(0x140)))=one;
        q=(u8 *)func_020d3e60((*(u8 *)((u8 *)(data_02160204)+(0x140))));
        if(q) {
            (*(u32 *)((u8 *)(data_02160204)+(0x108)))=(*(u32 *)((u8 *)(data_02160a6c)+(0x128)));
            (*(s16 *)((u8 *)(data_02160204)+(0x142)))=(s32)((*(s16 *)((u8 *)(q)+(6)))*(*(s32 *)((u8 *)(data_02160a6c)+(0x128))))/1000-(*(u32 *)((u8 *)(data_02160204)+(0x108)));
            {u32 base=(*(u32 *)((u8 *)(data_02160a6c)+(0x124)));s16 scale=(*(s16 *)((u8 *)(q)+(0xa)));u16 w=(*(u16 *)((u8 *)(q)+(8)));u32 product=scale*base;s32 product2=w*1000;bonus=(u16)(product2/1000-1000);(*(s16 *)((u8 *)(data_02160204)+(0x144)))=product/1000-base;}
        }
        for(p=(*(u8 **)((u8 *)(data_02160250)+(0)));p;p=(*(u8 **)((u8 *)(p)+(0x10)))) {
            u16 i;for(i=0;i<(one+one+one);++i) {u16 random,weight;
                data_0216263c[0]=data_0216263c[1]*data_0216263c[0]+data_0216263c[2];
                random=(u16)(((data_0216263c[0]>>16)*1000)>>16);if(random==0)random=1;else if(random>=1000)random=999;
                weight=(u16)((*(u16 *)((u16 *)p + i + (one+one+one)))*10);
                if(random<=weight+(u16)((s32)(weight*bonus)/1000)&&(*(u16 *)((u8 *)(p)+(i*2))))func_020de2a8((*(u8 **)((u8 *)(data_02160204)+(0x10c))),(*(u16 *)((u8 *)(p)+(i*2))),zero);
            }
        }
        break;
    }
                      /*END*/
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
    
    
    

