/* 11 functions from 0x020ACE8C to 0x020ADE8C (main), found by ds-decomp. */
#include "common.h"
#include "touch_panel.h"
#include "shop_ui.h"
extern u8 func_020b3be8(u16,u8);
extern void func_020ac094(s32 *,s32 *);
extern void func_020b3fb4(u8,s32 *,s32 *);
extern u32 func_020b3908(void);
extern u16 func_020b39f4(u32,u8);
extern void func_020b3924(void),func_020aea84(void);
extern void func_020ade30(s32);

extern u8 *func_020b3890(void), *func_020b4044(void), *func_020b3fd8(void);
extern s32 func_020b3f14(u16);
extern void func_020220b0(u16,s32);
extern void func_020b41b8(s32);
extern void func_020b40a4(s32,s32*,s32*);
extern void func_020aaf88(s32*,s32,s32,s32,s32);
extern void func_020b4058(s32);
extern void func_0210d27c(s32);
extern void func_0210d490(s32);

extern u8 *func_020b442c(void);
extern s32 func_020abf5c(s32, s32, s32, s32, s32);
extern void func_020ae50c(s32);
extern void func_020abf3c(void);
extern u8 *func_020b3880(void);
extern void func_02008f74(void *, s32, u32);
extern void func_020adf34(void *);
extern void func_020ae180(void *);
extern void func_020ae560(void *);
extern void func_020adf14(void);
extern void func_020adfb4(void *);
extern void func_020ae35c(void *);
extern void func_020ae6e8(void *);
extern u8 data_02162908[];
u8 *func_020adda8(void);
/* Handle equipment-slot touch selection, confirmation, cancellation, and repeat timing. */
s32 func_020ace8c(u8 *active) {
u8 *selectedItem,*equipmentMenu;
s32 *touchState;
s32 itemKind;
u8 accessorySlot=0;
s32 confirm=0;
selectedItem=func_020b4044();equipmentMenu=func_020b3fd8();touchState=(s32 *)func_020b442c();
itemKind=func_020b3f14(*(u16 *)(selectedItem+4));
if(func_020abf5c(24,59,130,18,0)){
if(touchState[MENU_TOUCH_RELEASED]==1 && itemKind==EQUIPMENT_KIND_WEAPON){*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)=0;func_020abf3c();confirm=1;}
}else if(func_020abf5c(24,79,130,18,0)){
if(touchState[MENU_TOUCH_RELEASED]==1 && itemKind==EQUIPMENT_KIND_ARMOR){*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)=1;func_020abf3c();confirm=1;}
}
else if(func_020abf5c(24,99,130,18,0)){
if(itemKind==EQUIPMENT_KIND_ACCESSORY){
if(touchState[MENU_TOUCH_TARGET]!=21){
func_0210d27c(2);
*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)=2;
accessorySlot=(u8)(*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)-2);
func_020b3be8(*(u16 *)(func_020b4044()+4),accessorySlot);
touchState[MENU_TOUCH_TARGET]=21;
}else if(touchState[MENU_TOUCH_RELEASED]==1){
*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)=2;
accessorySlot=(u8)(*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)-2);
func_020b3be8(*(u16 *)(func_020b4044()+4),accessorySlot);
func_020abf3c();confirm=1;
}
}
}
else if(func_020abf5c(24,119,130,18,0)){
if(itemKind==EQUIPMENT_KIND_ACCESSORY){
if(touchState[MENU_TOUCH_TARGET]!=22){
func_0210d27c(2);
*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)=3;
accessorySlot=(u8)(*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)-2);
func_020b3be8(*(u16 *)(func_020b4044()+4),accessorySlot);
touchState[MENU_TOUCH_TARGET]=22;
}else if(touchState[MENU_TOUCH_RELEASED]==1){
*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)=3;
accessorySlot=(u8)(*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)-2);
func_020b3be8(*(u16 *)(func_020b4044()+4),accessorySlot);
func_020abf3c();confirm=1;
}
}
}
else if(func_020abf5c(24,139,130,18,0)){
if(itemKind==EQUIPMENT_KIND_ACCESSORY){
if(touchState[MENU_TOUCH_TARGET]!=23){
func_0210d27c(2);
*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)=4;
accessorySlot=(u8)(*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)-2);
func_020b3be8(*(u16 *)(func_020b4044()+4),accessorySlot);
touchState[MENU_TOUCH_TARGET]=23;
}else if(touchState[MENU_TOUCH_RELEASED]==1){
*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)=4;
accessorySlot=(u8)(*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)-2);
func_020b3be8(*(u16 *)(func_020b4044()+4),accessorySlot);
func_020abf3c();confirm=1;
}
}
}
if(func_020abf5c(234,3,18,18,1)){
*active=0;func_020220b0(*(u16 *)(selectedItem+4),1);func_020ae50c(6);func_020ade30(2);func_020abf3c();func_0210d27c(5);func_020aea84();return 2;
}
if(func_020abf5c(194,156,52,16,1))confirm=1;
if(confirm){
*active=0;
func_020220b0(func_020b39f4(func_020b3908(),(u8)*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)),1);
if(itemKind==EQUIPMENT_KIND_ACCESSORY)accessorySlot=(u8)(*(s32 *)(equipmentMenu+EQUIPMENT_MENU_SLOT)-2);
func_020b3be8(*(u16 *)(selectedItem+4),accessorySlot);
func_020b3924();func_020ae50c(6);func_020abf3c();func_020ade30(18);func_0210d27c(76);func_020aea84();return 2;
}
if(*(u16 *)(data_02162908+4)==0){touchState[MENU_TOUCH_RELEASED]=1;touchState[MENU_TOUCH_REPEAT]=0;touchState[MENU_TOUCH_FRAMES]=0;}
else{
touchState[MENU_TOUCH_RELEASED]=0;touchState[MENU_TOUCH_REPEAT]=0;
if(touchState[MENU_TOUCH_FRAMES]==0)touchState[MENU_TOUCH_REPEAT]=1;
if(touchState[MENU_TOUCH_FRAMES]>=20 && touchState[MENU_TOUCH_FRAMES]%2==0)touchState[MENU_TOUCH_REPEAT]=1;
touchState[MENU_TOUCH_FRAMES]++;
if(touchState[MENU_TOUCH_FRAMES]>100)touchState[MENU_TOUCH_FRAMES]=20;
}
return 0;
}

/* Dismiss the active panel on a new touch and update its stylus-release state. */
s32 func_020ad26c(u8 *active) {
    u8 *touchState = func_020b442c();
    if (func_020abf5c(0, 0, TP_SCREEN_WIDTH, TP_SCREEN_HEIGHT, TOUCH_RECT_PRESS) != 0) {
        *active = 0;
        func_020ae50c(6);
        func_020abf3c();
        return 2;
    }
    if (*(u16 *)(data_02162908 + TOUCH_SAMPLE_CONTACT * 2) == 0) {
        *(s32 *)(touchState + MENU_TOUCH_FRAMES * 4) = 0;
        *(s32 *)(touchState + MENU_TOUCH_RELEASED * 4) = 1;
    } else {
        *(s32 *)(touchState + MENU_TOUCH_RELEASED * 4) = 0;
    }
    return 0;
}

s32 func_020ad2dc(u8 *active) {
    /* Dismiss the active panel on a new touch and track whether the stylus is released. */
    u8 *touchState = func_020b442c();
    if (func_020abf5c(0, 0, TP_SCREEN_WIDTH, TP_SCREEN_HEIGHT, TOUCH_RECT_PRESS) != 0) {
        *active = 0;
        func_020ae50c(6);
        func_020abf3c();
        return 2;
    }
    if (*(u16 *)(data_02162908 + TOUCH_SAMPLE_CONTACT * 2) == 0) {
        *(s32 *)(touchState + MENU_TOUCH_FRAMES * 4) = 0;
        *(s32 *)(touchState + MENU_TOUCH_RELEASED * 4) = 1;
    } else {
        *(s32 *)(touchState + MENU_TOUCH_RELEASED * 4) = 0;
    }
    return 0;
}

void func_020ade44(s32);
s32 func_020ad34c(u8 *arg) {
u8 *menu,*player;
s32 *touch;
s32 row=-1, tab=-1, dir=0, commit=0;
s32 end=0,start=0,te=0,ts=0,x=0,y=0;
s32 n,i;
menu=func_020b3fd8();player=func_020b3890();touch=(s32*)func_020b442c();
func_020b40a4(*(s32*)(menu+0x2aa4),&end,&start);
n=end-start;
if(func_020abf5c(18,54,200,15,0)&&n>=1){if(touch[0]!=10){touch[0]=10;row=0;}else if(touch[2]==1)commit=1;}
else if(func_020abf5c(18,72,200,15,0)&&n>=2){if(touch[0]!=11){touch[0]=11;row=1;}else if(touch[2]==1)commit=1;}
else if(func_020abf5c(18,90,200,15,0)&&n>=3){if(touch[0]!=12){touch[0]=12;row=2;}else if(touch[2]==1)commit=1;}
else if(func_020abf5c(18,108,200,15,0)&&n>=4){if(touch[0]!=13){touch[0]=13;row=3;}else if(touch[2]==1)commit=1;}
else if(func_020abf5c(18,126,200,15,0)&&n>=5){if(touch[0]!=14){touch[0]=14;row=4;}else if(touch[2]==1)commit=1;}
for(i=0;i<4;i++) if(func_020abf5c(12+20*i,28,18,18,0)){touch[0]=i+6;tab=i;}
if(func_020abf5c(226,54,14,14,0)){if(touch[3]==1)dir=-1;}
else if(func_020abf5c(226,133,14,14,0)){if(touch[3]==1)dir=1;}
if(end-start>5){
if(dir==0){
if(func_020abf5c(226,68,14,65,0)){
s32 offset,h,pos,delta;
func_020ade44(17);
h=53-(end-start-5)*4;if(h<=0)h=1;
pos=(*(s32*)(menu+0x2a98)-start)*(65-(h+12))/(end-start-5);
func_020ac094(&x,&y);
if(!func_020abf5c(226,pos+68,14,h+12,0)){
offset=*(s32*)(menu+0x2aa0)-*(s32*)(menu+0x2a98);
y-=68;
{ float f=(float)y/75.0f; delta=start+(s32)(f*(float)(end-start))-*(s32*)(menu+0x2a98); }
if(delta>0){func_0210d27c(2);(*(s32*)(menu+0x2a98))++;}
else if(delta<0){func_0210d27c(2);(*(s32*)(menu+0x2a98))--;}
if(*(s32*)(menu+0x2a98)>end-5)*(s32*)(menu+0x2a98)=end-5;
*(s32*)(menu+0x2aa0)=*(s32*)(menu+0x2a98)+offset;
func_020b4058(*(s32*)(menu+0x2aa0));
player[0x263]=func_020b3be8(*(u16*)(func_020b4044()+4),0);
if(player[0x263]!=1)func_020ae50c(5);
}
}
}else{
s32 old=*(s32*)(menu+0x2a98);
s32 off=*(s32*)(menu+0x2aa0)-old;
if(dir==1)(*(s32*)(menu+0x2a98))++;
else if(dir==-1)(*(s32*)(menu+0x2a98))--;
if(*(s32*)(menu+0x2a98)>end-5)*(s32*)(menu+0x2a98)=end-5;
if(*(s32*)(menu+0x2a98)<start)*(s32*)(menu+0x2a98)=start;
*(s32*)(menu+0x2aa0)=*(s32*)(menu+0x2a98)+off;
if(old!=*(s32*)(menu+0x2a98)){
if(dir==1)func_020ade44(16);else if(dir==-1)func_020ade44(15);
func_0210d27c(2);
func_020b4058(*(s32*)(menu+0x2aa0));
player[0x263]=func_020b3be8(*(u16*)(func_020b4044()+4),0);
if(player[0x263]!=1)func_020ae50c(5);
}
}
}
if(func_020abf5c(234,3,18,18,1)){func_020ade30(2);func_020abf3c();func_0210d27c(5);return 3;}
if(func_020abf5c(194,156,52,16,1))commit=1;
if(row!=-1){
*(s32*)(menu+0x2aa0)=*(s32*)(menu+0x2a98)+row;
func_020b4058(*(s32*)(menu+0x2aa0));
player[0x263]=func_020b3be8(*(u16*)(func_020b4044()+4),0);
if(player[0x263]!=1)func_020ae50c(5);
func_0210d27c(2);
}
if(tab!=-1){
row=*(s32*)(menu+0x2aa4);
func_020b3fb4(menu[0x2ab0],&te,&ts);
if(te-ts==1)row=3;
else if(te-ts==4){if(tab==0)row=3;else row=tab-1;}
else if(te-ts==3){if(tab!=3)row=tab;}
if(*(s32*)(menu+0x2aa4)!=row){
*(s32*)(menu+0x2aa4)=row;
func_020b40a4(row,&end,&start);
{s32 first=start; *(s32*)(menu+0x2a98)=first;*(s32*)(menu+0x2aa0)=first;
func_020b4058(first);}
player[0x263]=func_020b3be8(*(u16*)(func_020b4044()+4),0);
if(player[0x263]!=1)func_020ae50c(5);
func_0210d27c(1);
}
}
if(commit==1 && start>=0){*arg=1;func_020ade30(18);func_0210d27c(11);return 2;}
if(*(u16*)(data_02162908+4)==0){touch[2]=1;touch[3]=0;touch[1]=0;}
else{touch[2]=0;touch[3]=0;if(touch[1]==0)touch[3]=1;if(touch[1]>=20 && touch[1]%2==0)touch[3]=1;touch[1]++;if(touch[1]>100)touch[1]=20;}
return 0;
}

void func_020ade30(s32);
/* Handle selling the selected quantity, cancellation, and held-touch quantity changes. */
s32 func_020ada80(u8 *active) {
u8 *player,*selectedItem,*shopMenu,*touch;
s32 quantityDelta=0;
s32 categoryEnd=0,categoryStart=0;
player=func_020b3890();selectedItem=func_020b4044();shopMenu=ShopMenu_GetState();touch=func_020b442c();
func_020b3f14(*(u16*)(selectedItem+4));
if(func_020abf5c(0xa5,0x3b,14,14,0)) {
if(*(s32*)(touch+12)==1) quantityDelta=-1;
} else if(func_020abf5c(0xe4,0x3b,14,14,0)) {
if(*(s32*)(touch+12)==1) quantityDelta=1;
}
s32 one=1;
if(func_020abf5c(0xc2,0x9c,0x34,16,one)) {
*(s32*)(player+0x258)+=*(s32*)selectedItem * *(s32*)(shopMenu+SHOP_LIST_QUANTITY);
if(*(s32*)(player+0x258)>9999999) *(s32*)(player+0x258)=9999999;
func_020220b0(*(u16*)(selectedItem+4),-*(s32*)(shopMenu+SHOP_LIST_QUANTITY));
func_020ae50c(6);func_020ae50c(7);
func_020b41b8(1);
func_020b40a4(*(s32*)(shopMenu+SHOP_LIST_CATEGORY),&categoryEnd,&categoryStart);
if(categoryStart>=0) {
if(categoryEnd-categoryStart>=5 && *(s32*)(shopMenu+SHOP_LIST_TOP)>categoryEnd-5) *(s32*)(shopMenu+SHOP_LIST_TOP)=categoryEnd-5;
if(*(s32*)(shopMenu+SHOP_LIST_CURSOR)>=categoryEnd) *(s32*)(shopMenu+SHOP_LIST_CURSOR)=categoryEnd-1;
if(*(s32*)(shopMenu+SHOP_LIST_CURSOR)<categoryStart) *(s32*)(shopMenu+SHOP_LIST_CURSOR)=categoryStart;
}
s32 zero=0;
func_020aaf88((s32*)(shopMenu+SHOP_LIST_CURSOR),zero,categoryStart,categoryEnd,one);
func_020b4058(*(s32*)(shopMenu+SHOP_LIST_CURSOR));
*(s32*)(shopMenu+SHOP_LIST_QUANTITY)=one;
*active=zero;
func_020ade30(18);func_0210d27c(15);
return 2;
}
if(func_020abf5c(0xea,3,18,18,one)) {
*active=0;*(s32*)(shopMenu+SHOP_LIST_QUANTITY)=one;
func_020ae50c(6);func_020ae50c(7);
s32 closedResult=2;
func_020ade30(closedResult);func_0210d27c(5);return closedResult;
}
if(quantityDelta!=0) {
s32 oldQuantity=*(s32*)(shopMenu+SHOP_LIST_QUANTITY);
func_020aaf88((s32*)(shopMenu+SHOP_LIST_QUANTITY),quantityDelta,1,selectedItem[8]+1,0);
if(oldQuantity!=*(s32*)(shopMenu+SHOP_LIST_QUANTITY)) {
if(quantityDelta==1) func_020ade30(24); else func_020ade30(25);
func_0210d27c(2);
} else func_0210d490(7);
}
if(*(u16*)(data_02162908+4)==0) {
*(s32*)(touch+8)=1;
*(s32*)(touch+12)=0;
*(s32*)(touch+4)=0;
} else {
*(s32*)(touch+8)=0; *(s32*)(touch+12)=0;
if(*(s32*)(touch+4)==0) *(s32*)(touch+12)=1;
if(*(s32*)(touch+4)>=20 && *(s32*)(touch+4)%2==0) *(s32*)(touch+12)=1;
if(++*(s32*)(touch+4)>100) *(s32*)(touch+4)=20;
}
return 0;
}

u8 *func_020adda8(void) {
    return func_020b3880() + 0x3C;
}

s32 func_020addb8(void) {
    /* Initialize shop graphics and text resources, then clear the selection highlight. */
    u8 *shop = func_020adda8();
    func_02008f74(shop, 0, SHOP_VIEW_SIZE);
    func_020adf34(shop);
    func_020ae180(shop);
    func_020ae560(shop);
    func_020adf14();
    *(s32 *)(shop + SHOP_HIGHLIGHT_PREVIOUS) = -1;
    *(s32 *)(shop + SHOP_HIGHLIGHT_CURRENT) = -1;
    *(s32 *)(shop + SHOP_HIGHLIGHT_TIMER) = 0;
    return 1;
}

void func_020ade0c(void) {
    /* Release the shop's graphics resources, text rows, and item-name widgets. */
    u8 *shop = func_020adda8();
    func_020adfb4(shop);
    func_020ae35c(shop);
    func_020ae6e8(shop);
}

void func_020ade30(s32 arg0) {
    u8 *p = func_020adda8();
    *(s32 *)(p + 0x6BC) = arg0;
}

void func_020ade44(s32 arg0) {
    u8 *p = func_020adda8();
    *(s32 *)(p + 0x6BC) = arg0;
    *(s32 *)(p + 0x6C0) = -1;
}

/* Return one of the five shop-view entries, or NULL for an invalid index. */
void *func_020ade60(s32 entryIndex) {
    if (entryIndex >= 0 && entryIndex < 5) {
        return func_020adda8() + 0xEC + entryIndex * 0x10;
    }
    return NULL;
}

