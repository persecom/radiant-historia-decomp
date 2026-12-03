/* 2 functions from 0x02082C70 to 0x02083580 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s16 field[10]; } MenuDrawParams;
extern const MenuDrawParams data_02140c8c;
extern void func_0208b110(void);
extern void func_02084a70(void *);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern void func_0208c8b8(s32);
extern void func_0208cb1c(s32);
extern void func_0208cbcc(void);
extern void func_020899e8(u8);
extern void func_020a994c(void *);
extern void func_02092190(void);
extern void func_02089878(void);
extern s32 func_02085110(u8);
extern u8 *func_02021f10(s32);
extern void func_0208a3a4(u8);
extern void func_0208fa4c(s32,s32,s32,s32,s32);
extern void func_0208994c(s32);
typedef struct { u8 pad[0x1a]; s16 flags; } MenuFlagView;
typedef struct { u8 bytes[0x1a]; } MenuItem;
extern u16 data_02162908[4];
extern u8 *data_0216010c;
extern u8 *data_02160200;
extern u16 data_021626a8;
extern s32 func_02089ae4(s16,s16,s16,s16);
extern void func_0210d27c(s32);
extern void func_02084b54(void);
extern void func_0208480c(void);

void func_02082c70(void) {
    /* Handle category selection by touch or buttons, skipping the locked sixth category. */
    s32 columnOffset;
    volatile s8 *menu=(s8 *)data_0216010c;
    s32 row,column;
    u32 itemStride=26;
    if(data_02162908[2]){
        for(column=0;column<3;column=(s16)(column+1)){
            columnOffset=column*2;
            for(row=0;row<2;row=(s16)(row+1)){
                ((PartyMenuFlagView *)((u8 *)((PartyMenuItem *)((u8 *)(columnOffset*26)+(u32)data_0216010c)+(s32)row)+0x50f8))->flags&=~MENU_WIDGET_TOUCHED;
                if(func_02089ae4(column*83+3,row*50+9,36,36)==1){
                    if(row+columnOffset==5){
                        if(!(*(u32 *)(data_02160200+0x15c)&0x10000000))continue;
                        if((s8)menu[0x50d1]!=column || (s8)menu[0x50d2]!=row)func_0210d27c(2);
                        menu[0x50d1]=column;menu[0x50d2]=row;
                        ((PartyMenuFlagView *)((u8 *)((PartyMenuItem *)((u8 *)(columnOffset*26)+(u32)data_0216010c)+(s32)row)+0x50f8))->flags|=MENU_WIDGET_TOUCHED;
                    }else{
                        if((s8)menu[0x50d1]!=column || (s8)menu[0x50d2]!=row)func_0210d27c(2);
                        menu[0x50d1]=column;menu[0x50d2]=row;
                        ((PartyMenuFlagView *)((u8 *)((PartyMenuItem *)((u8 *)(columnOffset*26)+(u32)data_0216010c)+(s32)row)+0x50f8))->flags|=MENU_WIDGET_TOUCHED;
                    }
                }
            }
        }
        *(s16 *)(data_0216010c+0x51ae)&=~MENU_WIDGET_TOUCHED;
        if(func_02089ae4(232,2,20,20)==1) *(s16 *)(data_0216010c+0x51ae)|=MENU_WIDGET_TOUCHED;
    }else{
        for(column=0;column<3;column=(s16)(column+1))for(row=0;row<2;row=(s16)(row+1)){
            if(*(s16 *)((u8 *)((PartyMenuItem *)menu+column*2+row)+0x5112)&MENU_WIDGET_TOUCHED){
                *(s16 *)(menu+0x50f8+(column*2+row+1)*0x1a)&=~MENU_WIDGET_TOUCHED;
                func_02084b54();return;
            }
        }
        if(data_021626a8&MENU_INPUT_RIGHT){
            menu[0x50d1]++;
            if((s8)menu[0x50d2]+(s8)menu[0x50d1]*2==5 && !(*(u32 *)(data_02160200+0x15c)&0x10000000))menu[0x50d1]=0;
            if((s8)menu[0x50d1]>=3)menu[0x50d1]=0;
            func_0210d27c(2);
        }else if(data_021626a8&MENU_INPUT_LEFT){
            menu[0x50d1]--;
            if((s8)menu[0x50d1]<0)menu[0x50d1]=2;
            if((s8)menu[0x50d2]+(s8)menu[0x50d1]*2==5 && !(*(u32 *)(data_02160200+0x15c)&0x10000000))menu[0x50d1]=1;
            func_0210d27c(2);
        }
        if((data_021626a8&MENU_INPUT_UP)||(data_021626a8&MENU_INPUT_DOWN)){
            menu[0x50d2]^=1;
            if((s8)menu[0x50d2]+(s8)menu[0x50d1]*2==5 && !(*(u32 *)(data_02160200+0x15c)&0x10000000))menu[0x50d2]^=1;
            func_0210d27c(2);
        }
        if(data_021626a8&MENU_INPUT_CONFIRM){func_02084b54();return;}
        if((data_021626a8&MENU_INPUT_CANCEL)||(*(s16 *)(data_0216010c+0x51ae)&MENU_WIDGET_TOUCHED)){
            func_0208480c();func_0210d27c(5);
            *(s16 *)(data_0216010c+0x51ae)|=MENU_WIDGET_ACTIVATED;
            *(s16 *)(data_0216010c+0x51ae)&=~MENU_WIDGET_TOUCHED;
        }
    }
}

void func_02083078(void) {
    /* Draw the party menu body for the current tab. */
    MenuDrawParams params;
    u8 *item, *member;
    s32 one = 1, zero = 0;
    s32 equip_id;
    if (data_0216010c[0x3f] >= 7)
        return;
    if (data_0216010c[0x3f] == 6) {
        func_0208b110();
        return;
    }
    func_02084a70(*(void **)(data_0216010c + 0x5f0));
    params = data_02140c8c;
    func_020a3bbc(29);
    func_021098ac(&params);
    switch (data_0216010c[0x3f]) {
    case 0:
        func_0208c8b8(zero);
        func_0208cb1c(zero);
        func_0208cbcc();
        func_020899e8((u8)((s8)data_0216010c[0x50d2] + (s8)data_0216010c[0x50d1] * 2));
        func_020a994c(data_0216010c + 0x3e4);
        break;
    case 1:
        func_0208c8b8(1);
        func_02092190();
        if (**(u8 **)(data_0216010c + 0x44) <= 5) {
            func_0208cbcc();
            func_02089878();
        } else {
            func_020a994c(data_0216010c + 0x2f4);
            func_020a994c(data_0216010c + 0x344);
        }
        func_020a994c(data_0216010c + 0x3e4);
        break;
    case 3:
        func_0208c8b8(3);
        func_02092190();
        item = *(u8 **)(data_0216010c + 0x44);
        if (!item)
            return;
        func_02021f10(func_02085110(data_0216010c[0x50dc]));
        func_0208a3a4((u8)func_02085110(data_0216010c[0x50dc]));
        switch (item[0]) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            func_0208fa4c(10, 50, 177, 0, one);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            func_0208fa4c(10, 50, 177, 0, 0);
            if (*(s16 *)(data_0216010c + 0x50d4) > 0) {
                func_0208cbcc();
                func_0208994c(*(s16 *)(data_0216010c + data_0216010c[0x50d7] * 64 + 0x4894));
            } else {
                func_020a994c(data_0216010c + 0x2f4);
                func_020a994c(data_0216010c + 0x344);
            }
            break;
        }
        break;
    case 2:
        func_0208c8b8(2);
        func_02092190();
        item = *(u8 **)(data_0216010c + 0x44);
        if (!item)
            return;
        member = func_02021f10(func_02085110(data_0216010c[0x50dc]));
        func_0208a3a4((u8)func_02085110(data_0216010c[0x50dc]));
        switch (item[14]) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            func_0208fa4c(10, 50, 177, 0, one);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            func_0208fa4c(10, 50, 177, 0, 0);
            switch (data_0216010c[0x50dd]) {
            case 0:
                equip_id = *(s16 *)(member + 0x38);
                break;
            case 1:
                equip_id = *(s16 *)(member + 0x3a);
                break;
            case 2:
                equip_id = *(s16 *)(member + 0x3c);
                break;
            case 3:
                equip_id = *(s16 *)(member + 0x3e);
                break;
            case 4:
                equip_id = *(s16 *)(member + 0x40);
                break;
            }
            func_0208cbcc();
            func_0208994c(equip_id);
            break;
        case 8:
        case 9:
        case 10:
            func_0208fa4c(10, 50, 177, 1, zero);
            func_0208cbcc();
            func_02089878();
            break;
        }
        break;
    case 4:
        func_0208c8b8(4);
        func_02092190();
        if (!*(void **)(data_0216010c + 0x44))
            return;
        func_0208a3a4((u8)func_02085110(data_0216010c[0x50dc]));
        func_0208fa4c(10, 50, 177, 0, one);
        break;
    case 5:
        func_0208c8b8(5);
        func_02092190();
        if (!*(void **)(data_0216010c + 0x44))
            return;
        func_0208a3a4((u8)func_02085110(data_0216010c[0x50dc]));
        item = *(u8 **)(data_0216010c + 0x44);
        func_02021f10(func_02085110(data_0216010c[0x50dc]));
        switch (item[0]) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            func_0208fa4c(10, 50, 177, 0, one);
            break;
        case 4:
        case 5:
        case 6:
            func_0208fa4c(10, 50, 177, 0, 0);
            if (*(s16 *)(data_0216010c + 0x50d4) > 0) {
                func_0208cbcc();
                func_0208994c(*(s16 *)(data_0216010c + data_0216010c[0x50d7] * 64 + 0x4894));
            } else {
                func_020a994c(data_0216010c + 0x2f4);
                func_020a994c(data_0216010c + 0x344);
            }
            break;
        }
        break;
    case 6:
        break;
    }
}

