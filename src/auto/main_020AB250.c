/* 10 functions from 0x020AB250 to 0x020AC0B0 (main), found by ds-decomp. */
#include "common.h"
#include "touch_panel.h"
#include "shop_ui.h"
void func_020b40a4(s32,s32 *,s32 *);
void func_020b4058(s32);
extern u16 data_021626a6;
extern u8 *func_020b4044(void);
extern u8 *func_020b3fd8(void);
extern s32 func_020b3f14(u16);
extern s32 func_020b3908(void);
extern s32 func_020b39f4(s32, u8);
extern void func_020220b0(s32, s32);
extern s32 func_020b3be8(u16, s32);
extern void func_020b3fb4(u8,s32 *,s32 *);
extern void func_020b3924(void);
extern void func_0210d27c(s32);
extern void func_020ade30(s32);
extern void func_020aea84(void);
extern void func_020aaf88(s32 *, s32, s32, s32, s32);
extern u16 data_021628f8, data_021628fa[3], data_02162900[4];

extern u16 data_021626a8;
extern u16 data_02162908[4];
extern void func_020ae50c(s32);
extern void *func_020b442c(void);

u8 *func_020b3890(void);
void func_020ade8c(s32);
s32 func_02022068(u16);
void func_0210d490(s32);
s32 func_020b3d88(void);
void func_020b38c0(u8);
void func_020ade44(s32);
/* Navigate shop categories, items and party previews, validating money and inventory capacity on purchase. */
s32 func_020ab250(u8 *purchaseResult) {
    u8 *selectedItem,*shopList,*partyPreview;
    s32 rowDelta=0,categoryDelta=0,characterDelta=0;
    s32 categoryItemEnd=0,categoryItemStart=0,categoryEnd=0,categoryStart=0,category=0;
    shopList=func_020b3fd8();
    partyPreview=func_020b3890();
    selectedItem=func_020b4044();
    func_020b40a4(*(s32 *)(shopList+SHOP_LIST_CATEGORY),&categoryItemEnd,&categoryItemStart);
    if(data_021626a6&0x80) rowDelta=1;
    else if(data_021626a6&0x40) rowDelta--;
    else if(data_021626a6&0x10) categoryDelta=1;
    else if(data_021626a6&0x20) categoryDelta=rowDelta-1;
    else if(data_021626a6&0x100) characterDelta=1;
    else if(data_021626a6&0x200) characterDelta=rowDelta-1;
    else if(data_021626a8&1) {
        if(*(s32 *)(partyPreview+0x258)-((ShopPurchaseItem *)selectedItem)->price>=0) {
            if((u32)func_02022068(((ShopPurchaseItem *)selectedItem)->itemId)>=99) {
                *purchaseResult=SHOP_BUY_INVENTORY_FULL;
                func_0210d27c(7);
            }
            else {
                *purchaseResult=SHOP_BUY_ALLOWED;
                func_0210d27c(11);
            }
        }
        else {
            *purchaseResult=SHOP_BUY_NO_MONEY;
            func_0210d27c(7);
        }
        func_020ade30(18);
        return 2;
    }
    else if(data_021626a8&2) {
        func_020ade30(2);
        func_0210d27c(5);
        return 3;
    }
    {
        s32 zero=0,one=1;
        if(rowDelta) {
            s32 old=*(s32 *)(shopList+SHOP_LIST_CURSOR);
            func_020aaf88((s32 *)(shopList+SHOP_LIST_CURSOR),rowDelta,categoryItemStart,categoryItemEnd,one);
            func_020b4058(*(s32 *)(shopList+SHOP_LIST_CURSOR));
            partyPreview[0x263]=func_020b3be8(*(u16 *)(func_020b4044()+4),zero);
            if(partyPreview[0x263]!=1)func_020ae50c(5);
            if(rowDelta==1) {
                if(categoryItemEnd-categoryItemStart>=SHOP_LIST_VISIBLE_ROWS) {
                    if(*(s32 *)(shopList+SHOP_LIST_TOP)+4<*(s32 *)(shopList+SHOP_LIST_CURSOR)) *(s32 *)(shopList+SHOP_LIST_TOP)=*(s32 *)(shopList+SHOP_LIST_CURSOR)-4;
                    if(*(s32 *)(shopList+SHOP_LIST_CURSOR)==categoryItemStart) *(s32 *)(shopList+SHOP_LIST_TOP)=categoryItemStart;
                }
            }
            else if(rowDelta==-1) {
                if(*(s32 *)(shopList+SHOP_LIST_CURSOR)<*(s32 *)(shopList+SHOP_LIST_TOP)) *(s32 *)(shopList+SHOP_LIST_TOP)=*(s32 *)(shopList+SHOP_LIST_CURSOR);
                else if(*(s32 *)(shopList+SHOP_LIST_CURSOR)==categoryItemEnd-1) {
                    if(categoryItemEnd-categoryItemStart>=SHOP_LIST_VISIBLE_ROWS) *(s32 *)(shopList+SHOP_LIST_TOP)=categoryItemEnd-SHOP_LIST_VISIBLE_ROWS;
                    else *(s32 *)(shopList+SHOP_LIST_TOP)=categoryItemStart;
                }
            }
            if(old!=*(s32 *)(shopList+SHOP_LIST_CURSOR)) {
                *(s32 *)func_020b442c()=-1;
                func_0210d27c(2);
            }
        }
        if(categoryDelta) {
            s32 old=*(s32 *)(shopList+SHOP_LIST_CATEGORY);
            category=old;
            func_020b3fb4(shopList[SHOP_LIST_CATEGORY_MASK],&categoryEnd,&categoryStart);
            func_020aaf88(&category,categoryDelta,categoryStart,categoryEnd,one);
            if(*(s32 *)(shopList+SHOP_LIST_CATEGORY)!=category) {
                s32 newCategory=category;
                *(s32 *)(shopList+SHOP_LIST_CATEGORY)=newCategory;
                func_020b40a4(newCategory,&categoryItemEnd,&categoryItemStart);
                {
                    s32 firstItem=categoryItemStart;
                    *(s32 *)(shopList+SHOP_LIST_TOP)=firstItem;
                    *(s32 *)(shopList+SHOP_LIST_CURSOR)=firstItem;
                    func_020b4058(firstItem);
                }
                partyPreview[0x263]=func_020b3be8(*(u16 *)(func_020b4044()+4),0);
                if(partyPreview[0x263]!=1)func_020ae50c(5);
                *(s32 *)func_020b442c()=-1;
                func_0210d27c(1);
                func_020ae50c(4);
                func_020ae50c(0);
                func_020ae50c(3);
                if((u32)(old-2)<=1 && (u32)*(s32 *)(shopList+SHOP_LIST_CATEGORY)<=1)func_020ade8c(3);
            }
        }
        if(characterDelta && func_020b3d88()) {
            s32 old=*(s32 *)(partyPreview+0x250);
            func_020aaf88((s32 *)(partyPreview+0x250),characterDelta,zero,*(s32 *)(partyPreview+0x254),one);
            if(old!=*(s32 *)(partyPreview+0x250)) {
                func_020b38c0((u8)*(s32 *)(partyPreview+0x250));
                partyPreview[0x263]=func_020b3be8(*(u16 *)(func_020b4044()+4),zero);
                if(partyPreview[0x263]!=1)func_020ae50c(5);
                if(characterDelta==1)func_020ade44(5);
                else func_020ade44(4);
                func_0210d27c(1);
            }
        }
    }
    return 0;
}

/* Adjust purchase quantity and confirm or cancel, enforcing wallet and stack limits. */
s32 func_020ab638(u8 *purchaseResult) {
s32 two=2,one=1;
u8 *partyPreview,*selectedItem,*shopList;
s32 quantityDelta=0;
s32 quantity=0;
partyPreview=func_020b3890();
selectedItem=func_020b4044();
shopList=func_020b3fd8();
s32 itemType=func_020b3f14(*(u16*)(selectedItem+4));
if(data_021626a6&16) quantityDelta=one;
else if(data_021626a6&32) quantityDelta--;
else if(data_021626a8&1) {
*(s32*)(partyPreview+0x258)-=*(s32*)selectedItem * *(s32*)(shopList+SHOP_LIST_QUANTITY);
if(partyPreview[0x263]==2) {
if(itemType==1) *(s32*)(shopList+0x2aa8)=quantityDelta;
else if(itemType==2) *(s32*)(shopList+0x2aa8)=one;
else {func_020ade8c(3);*(s32*)(shopList+0x2aa8)=two;}
func_020ade8c(4);
*purchaseResult=two;
} else {
func_020220b0(*(u16*)(selectedItem+4),*(s32*)(shopList+SHOP_LIST_QUANTITY));
*purchaseResult=quantityDelta;
}
func_020ae50c(6);func_020ae50c(7);func_020ade30(18);func_0210d27c(15);
*(s32*)(shopList+SHOP_LIST_QUANTITY)=1;return 2;
} else if(data_021626a8&2) {
*purchaseResult=quantityDelta;
*(s32*)(shopList+SHOP_LIST_QUANTITY)=one;
func_020ae50c(6);func_020ae50c(7);func_020ade30(two);func_0210d27c(5);
return two;
}
if(quantityDelta!=0 && itemType==0) {
s32 previousQuantity=*(s32*)(shopList+SHOP_LIST_QUANTITY);
quantity=previousQuantity;
func_020aaf88(&quantity,quantityDelta,1,100,0);
s32 remainingMoney=*(s32*)(partyPreview+0x258)-*(s32*)selectedItem*quantity;
if(previousQuantity!=quantity) {
if(remainingMoney>=0 && quantity+func_02022068(*(u16*)(selectedItem+4))<=99) {
func_0210d27c(2);
*(s32*)(shopList+SHOP_LIST_QUANTITY)=quantity;
} else { func_0210d490(7); }
} else { func_0210d490(7); }
}
done:
return 0;
}

s32 func_020ab840(u8 *selectionResult) {
/* Confirm or cancel equipment selection, or cycle the three accessory slots. */
u8 *shopList;
s32 slotDelta = 0;
u8 *selectedItem = func_020b4044();
shopList = func_020b3fd8();
s32 itemType = func_020b3f14(*(u16 *)(selectedItem+4));
if (data_021626a6 & 0x80) slotDelta = 1;
else if (data_021626a6 & 0x40) slotDelta--;
else if (data_021626a8 & 1) {
*selectionResult = 0;
func_020220b0(func_020b39f4(func_020b3908(), (u8)*(s32 *)(shopList+EQUIPMENT_MENU_SLOT)),1);
if(itemType == 3) slotDelta = (u8)(*(s32 *)(shopList+EQUIPMENT_MENU_SLOT)-2);
func_020b3be8(*(u16 *)(selectedItem+4),slotDelta);
func_020b3924();
func_0210d27c(0x4c);
func_020ae50c(6);
func_020ade30(0x12);
func_020aea84();
return 2;
} else if (data_021626a8 & 2) {
*selectionResult=0;
func_020220b0(*(u16 *)(selectedItem+4),1);
func_020ae50c(6);
func_020ade30(2);
func_020aea84();
func_0210d27c(5);
return 2;
}
if(slotDelta != 0 && itemType == 3) {
func_020aaf88((s32 *)(shopList+EQUIPMENT_MENU_SLOT),slotDelta,2,5,1);
func_020b3be8(*(u16 *)(func_020b4044()+4),(u8)(*(s32 *)(shopList+EQUIPMENT_MENU_SLOT)-2));
*(s32 *)func_020b442c()=-1;
func_0210d27c(2);
}
return 0;
}

s32 func_020ab9c8(u8 *selectionResult) {
    /* Dismiss the shop message on confirm or cancel and reset its text widget. */
    u16 pressedKeys = data_021626a8;
    if ((pressedKeys & MENU_INPUT_CONFIRM) || (pressedKeys & MENU_INPUT_CANCEL)) {
        *selectionResult = 0;
        func_020ae50c(SHOP_SUBMENU_PANEL_TEXT_ROW);
        return SHOP_INPUT_CONFIRM;
    }
    return SHOP_INPUT_IDLE;
}

s32 func_020aba08(u8 *selectionResult) {
    /* Dismiss the shop message on confirm or cancel and reset its text widget. */
    u16 pressedKeys = data_021626a8;
    if ((pressedKeys & MENU_INPUT_CONFIRM) || (pressedKeys & MENU_INPUT_CANCEL)) {
        *selectionResult = 0;
        func_020ae50c(SHOP_SUBMENU_PANEL_TEXT_ROW);
        return SHOP_INPUT_CONFIRM;
    }
    return SHOP_INPUT_IDLE;
}

/* Navigate shop items and categories, updating the equipment preview and scroll window. */
s32 func_020aba48(u8 *selectionResult) {
    u8 *shopList,*partyPreview;
    s32 rowDelta=0,categoryDelta=0;
    s32 itemEnd=0,itemStart=0,categoryEnd=0,categoryStart=0;
    s32 one=1;
    shopList=func_020b3fd8();
    partyPreview=func_020b3890();
    func_020b40a4(*(s32 *)(shopList+SHOP_LIST_CATEGORY),&itemEnd,&itemStart);
    if(data_021626a6&0x80) rowDelta=one;
    else if(data_021626a6&0x40) rowDelta--;
    else if(data_021626a6&0x10) categoryDelta=one;
    else if(data_021626a6&0x20) categoryDelta=rowDelta-1;
    else if(data_021626a8&1) {
        if(itemStart>=0) {
            *selectionResult=one;
            func_020ade30(18);
            func_0210d27c(11);
            return 2;
        }
    }
    else if(data_021626a8&2) {
        func_020ade30(2);
        func_0210d27c(5);
        return 3;
    }
    if(rowDelta) {
        s32 previousIndex=*(s32 *)(shopList+SHOP_LIST_CURSOR);
        func_020aaf88((s32 *)(shopList+SHOP_LIST_CURSOR),rowDelta,itemStart,itemEnd,one);
        func_020b4058(*(s32 *)(shopList+SHOP_LIST_CURSOR));
        partyPreview[0x263]=func_020b3be8(*(u16 *)(func_020b4044()+4),0);
        if(partyPreview[0x263]!=1)func_020ae50c(5);
        if(rowDelta==1) {
            if(itemEnd-itemStart>=SHOP_LIST_VISIBLE_ROWS) {
                if(*(s32 *)(shopList+SHOP_LIST_TOP)+4<*(s32 *)(shopList+SHOP_LIST_CURSOR)) *(s32 *)(shopList+SHOP_LIST_TOP)=*(s32 *)(shopList+SHOP_LIST_CURSOR)-4;
                if(*(s32 *)(shopList+SHOP_LIST_CURSOR)==itemStart) *(s32 *)(shopList+SHOP_LIST_TOP)=itemStart;
            }
        }
        else if(rowDelta==-1) {
            if(*(s32 *)(shopList+SHOP_LIST_CURSOR)<*(s32 *)(shopList+SHOP_LIST_TOP)) *(s32 *)(shopList+SHOP_LIST_TOP)=*(s32 *)(shopList+SHOP_LIST_CURSOR);
            else if(*(s32 *)(shopList+SHOP_LIST_CURSOR)==itemEnd-1) {
                if(itemEnd-itemStart>=SHOP_LIST_VISIBLE_ROWS) *(s32 *)(shopList+SHOP_LIST_TOP)=itemEnd-SHOP_LIST_VISIBLE_ROWS;
                else *(s32 *)(shopList+SHOP_LIST_TOP)=itemStart;
            }
        }
        if(previousIndex!=*(s32 *)(shopList+SHOP_LIST_CURSOR)) {
            s32 two=2;
            func_0210d27c(two);
            *(s32 *)func_020b442c()=two-3;
        }
    }
    if(categoryDelta) {
        s32 previousIndex;
        func_020b3fb4(shopList[SHOP_LIST_CATEGORY_MASK],&categoryEnd,&categoryStart);
        previousIndex=*(s32 *)(shopList+SHOP_LIST_CATEGORY);
        func_020aaf88((s32 *)(shopList+SHOP_LIST_CATEGORY),categoryDelta,categoryStart,categoryEnd,one);
        if(previousIndex!=*(s32 *)(shopList+SHOP_LIST_CATEGORY)) {
            func_020b40a4(*(s32 *)(shopList+SHOP_LIST_CATEGORY),&itemEnd,&itemStart);
            {
                s32 firstItem=itemStart;
                *(s32 *)(shopList+SHOP_LIST_TOP)=firstItem;
                *(s32 *)(shopList+SHOP_LIST_CURSOR)=firstItem;
                func_020b4058(firstItem);
            }
            partyPreview[0x263]=func_020b3be8(*(u16 *)(func_020b4044()+4),0);
            if(partyPreview[0x263]!=1)func_020ae50c(5);
            *(s32 *)func_020b442c()=-1;
            func_0210d27c(1);
        }
    }
    return 0;
}

void func_020b41b8(s32);
void func_020b40a4(s32,s32 *,s32 *);
void func_020b4058(s32);
/* Adjust the sale quantity, credit the proceeds, and keep the rebuilt item list selection valid. */
s32 func_020abd0c(u8 *saleResult) {
s32 one=1;
u8 *partyPreview,*selectedItem,*shopList;
s32 quantityDelta=0;
s32 categoryEnd=0,categoryStart=0;
partyPreview=func_020b3890();selectedItem=func_020b4044();shopList=func_020b3fd8();
func_020b3f14(*(u16*)(selectedItem+4));
if(data_021626a6&16) quantityDelta=one;
else if(data_021626a6&32) quantityDelta--;
else if(data_021626a8&1) {
*(s32*)(partyPreview+0x258)+=*(s32*)selectedItem * *(s32*)(shopList+SHOP_LIST_QUANTITY);
if(*(s32*)(partyPreview+0x258)>9999999) *(s32*)(partyPreview+0x258)=9999999;
func_020220b0(*(u16*)(selectedItem+4),-*(s32*)(shopList+SHOP_LIST_QUANTITY));
func_020ae50c(6);func_020ae50c(7);
func_020b41b8(1);
func_020b40a4(*(s32*)(shopList+SHOP_LIST_CATEGORY),&categoryEnd,&categoryStart);
if(categoryStart>=0) {
if(categoryEnd-categoryStart>=5 && *(s32*)(shopList+SHOP_LIST_TOP)>categoryEnd-5) *(s32*)(shopList+SHOP_LIST_TOP)=categoryEnd-5;
if(*(s32*)(shopList+SHOP_LIST_CURSOR)>=categoryEnd) *(s32*)(shopList+SHOP_LIST_CURSOR)=categoryEnd-1;
if(*(s32*)(shopList+SHOP_LIST_CURSOR)<categoryStart) *(s32*)(shopList+SHOP_LIST_CURSOR)=categoryStart;
}
s32 zero=0;
func_020aaf88((s32*)(shopList+SHOP_LIST_CURSOR),zero,categoryStart,categoryEnd,one);
func_020b4058(*(s32*)(shopList+SHOP_LIST_CURSOR));
*(s32*)(shopList+SHOP_LIST_QUANTITY)=one;
*saleResult=zero;
func_020ade30(18);func_0210d27c(15);
return 2;
} else if(data_021626a8&2) {
*saleResult=quantityDelta;*(s32*)(shopList+SHOP_LIST_QUANTITY)=one;
func_020ae50c(6);func_020ae50c(7);
s32 two=2;
func_020ade30(two);func_0210d27c(5);return two;
}
if(quantityDelta!=0) {
s32 oldQuantity=*(s32*)(shopList+SHOP_LIST_QUANTITY);
func_020aaf88((s32*)(shopList+SHOP_LIST_QUANTITY),quantityDelta,1,selectedItem[8]+1,0);
if(oldQuantity!=*(s32*)(shopList+SHOP_LIST_QUANTITY)) func_0210d27c(2);
else func_0210d490(7);
}
return 0;
}

/* Clear the shop touch selection, release flag, and held-frame counter. */
void *func_020abf3c(void) {
    void *touchState = func_020b442c();
    *(s32 *)touchState = SHOP_TOUCH_NONE;
    *(s32 *)((u8 *)touchState + SHOP_TOUCH_RELEASED * sizeof(s32)) = 0;
    *(s32 *)((u8 *)touchState + SHOP_TOUCH_HELD_FRAMES * sizeof(s32)) = 0;
    return touchState;
}

/* Test contact, press or release within an inclusive screen rectangle. */
s32 func_020abf5c(s32 x, s32 y, s32 width, s32 height, s32 mode) {
    s32 right = x + width, bottom = y + height;
    s32 touchX, touchY, inside;
    if (mode == TOUCH_RECT_CONTACT || mode == TOUCH_RECT_PRESS || mode == TOUCH_RECT_PRESS_ALTERNATE) {
        touchX = data_02162908[TOUCH_SAMPLE_X]; touchY = data_02162908[TOUCH_SAMPLE_Y];
        if (touchX >= x && touchX <= right && touchY >= y && touchY <= bottom) inside = 1; else inside = 0;
        if (inside == 1) {
            if (mode == TOUCH_RECT_CONTACT) { if (data_02162908[TOUCH_SAMPLE_CONTACT]) return 1; }
            else if ((data_021628f8 & 1) && !(data_021628fa[0] & 1)) return 1;
        }
    } else if (mode == TOUCH_RECT_RELEASE) {
        touchX = data_02162900[TOUCH_SAMPLE_X]; touchY = data_02162900[TOUCH_SAMPLE_Y];
        if (touchX >= x && touchX <= right && touchY >= y && touchY <= bottom) inside = 1; else inside = 0;
        if (inside == 1 && !(data_021628f8 & 1) && (data_021628fa[0] & 1) && data_02162908[TOUCH_SAMPLE_CONTACT] == 0) return 1;
    }
    return 0;
}

void func_020ac094(s32 *arg0, s32 *arg1) {
    *arg0 = data_02162908[0];
    *arg1 = data_02162908[1];
}

