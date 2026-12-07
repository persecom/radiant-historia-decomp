/* 23 functions from 0x020ADE8C to 0x020AEDC0 (main), found by ds-decomp. */
#include "common.h"
#include "shop_ui.h"
#include "quad_renderer.h"
extern u8 *func_020b3fd8(void);
extern u8 *func_020b4008(u32);
extern s32 func_020b3f14(u16);
extern u8 *func_020b3908(void);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern u8 data_02150c38[],data_02150c40[],data_02150c54[],data_02150c68[],data_02150c70[];
extern u8 data_02150c78[], data_02150c80[], data_02150c88[], data_02150c90[];
extern u32 func_020a94b8(void *);
extern u32 func_020a8604(int, int);
extern u32 func_020a84b8(int, int);
extern void func_020a8810(u32, int);
extern void func_020a9830(void *, void *, int, int, int, int);
extern void func_020a9610(void *, u32, int, u32, int, int);
extern u8 *func_020adda8(void);
extern void func_020a994c(void *);

typedef struct Unk_02150788 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
} Unk_02150788;

extern Unk_02150788 data_02150788[];
extern void func_02008f74(void *, s32, u32);
extern void *func_020ade60(s32);
extern u8 *func_0203be10(s32);
extern s32 func_0203be60(u8 *, s32, s32);
extern void func_020aed5c(s32);
extern void func_020aea1c(void);
extern void func_020ae530(void);
extern void func_0203be4c(void *);
extern void func_021098ac(void *);

/* Free and clear all 59 resource slots in the shop's resource array. */
void func_020adfb4(void **resources) {
    s32 resourceIndex;
    for (resourceIndex = 0; resourceIndex < 0x3b; resourceIndex++) {
        if (resources[resourceIndex] != NULL) {
            func_0203be4c(resources[resourceIndex]);
            resources[resourceIndex] = NULL;
        }
    }
}

void func_020adfe8(u16 arg0, u8 arg1) {
    *(u32 *)0x40004A4 = (arg1 << 24) | 0xC0 | (arg0 << 16);
}

/* Draw a shop texture region at the requested position and display size. */
void func_020ae004(s16 z, s16 textureX, s16 textureY, s16 textureWidth, s16 textureHeight, s16 x, s16 y, s16 displayWidth, s16 displayHeight) {
    s16 descriptor[10];
    descriptor[QUAD_DESC_FLAGS] = QUAD_DESC_EXPLICIT_DISPLAY_SIZE;
    descriptor[QUAD_DESC_TEXTURE_X] = textureX;
    descriptor[QUAD_DESC_TEXTURE_Y] = textureY;
    descriptor[QUAD_DESC_TEXTURE_WIDTH] = textureWidth;
    descriptor[QUAD_DESC_TEXTURE_HEIGHT] = textureHeight;
    descriptor[QUAD_DESC_POSITION_X] = x;
    descriptor[QUAD_DESC_POSITION_Y] = y;
    descriptor[QUAD_DESC_POSITION_Z] = z;
    descriptor[QUAD_DESC_DISPLAY_WIDTH] = displayWidth;
    descriptor[QUAD_DESC_DISPLAY_HEIGHT] = displayHeight;
    func_021098ac(descriptor);
}

/* Return the requested decimal place (one is units), or a blank for a leading zero. */
u8 func_020ae05c(u32 value, u32 decimalPlace) {
    u32 i;
    u32 placeValue = 1;
    u32 lowerPlaces;
    if (value == 0 && decimalPlace == 1) {
        return 0;
    }
    lowerPlaces = decimalPlace - 1;
    for (i = 0; i < lowerPlaces; i++) {
        placeValue *= 10;
    }
    if (value < placeValue) {
        return SHOP_NUMBER_BLANK_DIGIT;
    }
    for (i = 0; i < lowerPlaces; i++) {
        value /= 10;
    }
    return value % 10;
}

/* Draw up to nine decimal digits right to left, omitting leading blanks. */
void func_020ae0f0(u32 value, s16 z, s32 x, s16 y, s16 digitWidth, s16 digitHeight)
{
    int unitsPlace;
    u8 decimalPlace;
    int textureX;
    u8 digit;
    for (decimalPlace = 1; decimalPlace < 10; decimalPlace++)
    {
        digit = func_020ae05c(value, decimalPlace);
        do {
            if (digit == SHOP_NUMBER_BLANK_DIGIT) {
                break;
            }
            unitsPlace = 1;
            if (decimalPlace != unitsPlace) {
                x -= digitWidth;
            }
            textureX = digitWidth * digit;
            func_020ae004(z, textureX, 0, digitWidth, digitHeight, x, y, digitWidth, digitHeight);
        } while (0);
    }
}

void func_020ae180(u8 *shop) {
/* Load shop messages and initialize the eight text widgets and printers. */
u8 row;
*(u32 *)(shop+SHOP_TEXT_RESOURCES)=func_020a94b8(data_02150c38);
*(u32 *)(shop+SHOP_TEXT_HELP_RESOURCE)=func_020a94b8(data_02150c40);
*(u32 *)(shop+SHOP_TEXT_HELP_ALT_RESOURCE)=func_020a94b8(data_02150c54);
*(u32 *)(shop+SHOP_TEXT_NAME_RESOURCE)=func_020a94b8(data_02150c68);
*(u32 *)(shop+SHOP_TEXT_WARNING_RESOURCE)=func_020a94b8(data_02150c70);
for(row=0;row<SHOP_TEXT_RESOURCE_COUNT;row++){
if(row!=0 && row!=3) *(u32 *)(shop+row*SHOP_TEXT_ROW_STRIDE+SHOP_TEXT_WIDGETS)=func_020a8604(4,1);
else *(u32 *)(shop+row*SHOP_TEXT_ROW_STRIDE+SHOP_TEXT_WIDGETS)=func_020a84b8(4,1);
func_020a8810(*(u32 *)(shop+row*SHOP_TEXT_ROW_STRIDE+SHOP_TEXT_WIDGETS),SHOP_TEXT_PALETTE);
func_020a9830(shop+SHOP_TEXT_PRINTERS+row*SHOP_TEXT_ROW_STRIDE,shop+SHOP_TEXT_REQUESTS+row*SHOP_TEXT_ROW_STRIDE,SHOP_TEXT_WRAP_WIDTH,SHOP_TEXT_LINE_HEIGHT,0,0);
func_020a9610(shop+SHOP_TEXT_REQUESTS+row*SHOP_TEXT_ROW_STRIDE,*(u32 *)(shop+row*4+SHOP_TEXT_RESOURCES),1,*(u32 *)(shop+row*SHOP_TEXT_ROW_STRIDE+SHOP_TEXT_WIDGETS),0,0);
}
*(u32 *)(shop+SHOP_TEXT_WARNING_WIDGET)=func_020a84b8(5,1);
func_020a8810(*(u32 *)(shop+SHOP_TEXT_WARNING_WIDGET),SHOP_TEXT_PALETTE);
func_020a9830(shop+SHOP_TEXT_WARNING_PRINTER,shop+SHOP_TEXT_WARNING_REQUEST,SHOP_TEXT_WRAP_WIDTH,SHOP_TEXT_LINE_HEIGHT,0,0);
func_020a9610(shop+SHOP_TEXT_WARNING_REQUEST,*(u32 *)(shop+SHOP_TEXT_WARNING_RESOURCE),2,*(u32 *)(shop+SHOP_TEXT_WARNING_WIDGET),0,0);
for(row=6;row<SHOP_TEXT_ROW_COUNT;row++){
*(u32 *)(shop+row*SHOP_TEXT_ROW_STRIDE+SHOP_TEXT_WIDGETS)=func_020a8604(5,1);
func_020a8810(*(u32 *)(shop+row*SHOP_TEXT_ROW_STRIDE+SHOP_TEXT_WIDGETS),SHOP_TEXT_PALETTE);
func_020a9830(shop+SHOP_TEXT_PRINTERS+row*SHOP_TEXT_ROW_STRIDE,shop+SHOP_TEXT_REQUESTS+row*SHOP_TEXT_ROW_STRIDE,SHOP_TEXT_WRAP_WIDTH,SHOP_TEXT_LINE_HEIGHT,0,0);
func_020a9610(shop+SHOP_TEXT_REQUESTS+row*SHOP_TEXT_ROW_STRIDE,*(u32 *)(shop+SHOP_TEXT_RESOURCES),1,*(u32 *)(shop+row*SHOP_TEXT_ROW_STRIDE+SHOP_TEXT_WIDGETS),0,0);
}
}

void func_020ae35c(u8 *shop) {
    /* Release shop message resources, unregister text printers, and destroy their widgets. */
    s32 row;
    for (row = 0; row < 8; row++) {
        u8 *resource = *(u8 **)(shop + row * 4 + SHOP_TEXT_RESOURCES);
        if (resource) {
            func_020a9544(resource);
            ((u32 *)(shop + SHOP_TEXT_RESOURCES))[row] = 0;
        }
    }
    for (row = 0; row < SHOP_TEXT_ROW_COUNT; row++) {
        s32 rowOffset = row * SHOP_TEXT_ROW_STRIDE;
        u8 *widget;
        func_020a994c(shop + SHOP_TEXT_PRINTERS + rowOffset);
        func_020a98a0(shop + SHOP_TEXT_PRINTERS + rowOffset);
        widget = *(u8 **)(shop + rowOffset + SHOP_TEXT_WIDGETS);
        if (widget) {
            if (row != 0 && row != 3 && row != 5) {
                ((void (*)(u8 *))(*(void **)(widget + 12)))(widget);
            } else {
                ((s32 (*)(u8 *))(*(void **)(widget + 12)))(widget);
            }
            *(u32 *)(shop + rowOffset + SHOP_TEXT_WIDGETS) = 0;
        }
    }
}

void func_020ae3f8(s32 row, s32 palette, s32 messageId, s16 x, s16 y, s8 z) {
    /* Select a shop message resource, position its widget, and print the text row. */
    u8 *shop;
    u32 resource = 0;
    s32 rowOffset;
    shop = func_020adda8();
    rowOffset = row * SHOP_TEXT_ROW_STRIDE;
    func_020a994c(shop + SHOP_TEXT_PRINTERS + rowOffset);
    *(u32 *)(*(u8 **)(shop + SHOP_TEXT_WIDGETS + rowOffset) + SHOP_TEXT_WIDGET_VISIBLE) = 1;
    func_020a8810(*(u8 **)(shop + SHOP_TEXT_WIDGETS + rowOffset), palette);
    *(s32 *)(*(u8 **)(shop + SHOP_TEXT_WIDGETS + rowOffset) + SHOP_TEXT_WIDGET_Z) = z << SHOP_TEXT_COORD_SHIFT;
    *(s32 *)(*(u8 **)(shop + SHOP_TEXT_WIDGETS + rowOffset) + SHOP_TEXT_WIDGET_X) = x << SHOP_TEXT_COORD_SHIFT;
    *(s32 *)(*(u8 **)(shop + SHOP_TEXT_WIDGETS + rowOffset) + SHOP_TEXT_WIDGET_Y) = y << SHOP_TEXT_COORD_SHIFT;
    if (row < SHOP_TEXT_RESOURCE_COUNT) resource = *(u32 *)(shop + SHOP_TEXT_RESOURCES + row * 4);
    else if (row == 5) resource = *(u32 *)(shop + SHOP_TEXT_WARNING_RESOURCE);
    else if (row == 6) resource = *(u32 *)(shop + SHOP_TEXT_RESOURCES);
    else if (row == 7) {
        if ((u32)(func_020b3f14((u16)messageId) - 1) <= 2) resource = *(u32 *)(shop + SHOP_EQUIPMENT_NAME_RESOURCE);
        else resource = *(u32 *)(shop + SHOP_ITEM_NAME_RESOURCE);
    }
    func_020a9610(shop + SHOP_TEXT_REQUESTS + row * (u32)SHOP_TEXT_ROW_STRIDE, resource, messageId, *(u8 **)(shop + SHOP_TEXT_WIDGETS + rowOffset), 0, 0);
    func_020a98ac(shop + SHOP_TEXT_PRINTERS + row * (u32)SHOP_TEXT_ROW_STRIDE);
    func_020a98f4(shop + SHOP_TEXT_PRINTERS + row * (u32)SHOP_TEXT_ROW_STRIDE);
}

/* Hide the text widget for one shop message row. */
void func_020ae50c(s32 row) {
    u8 *shop = (u8 *)func_020adda8();
    u8 *textWidget = *(u8 **)(shop + row * SHOP_TEXT_ROW_STRIDE + SHOP_TEXT_WIDGETS);
    *(u32 *)(textWidget + SHOP_TEXT_WIDGET_VISIBLE) = 0;
}

/* Hide all eight shop message text rows. */
void func_020ae530(void) {
    u8 *shop = (u8 *)func_020adda8();
    s32 row;
    for (row = 0; row < SHOP_TEXT_ROW_COUNT; row++) {
        u8 *textWidget = *(u8 **)(shop + row * SHOP_TEXT_ROW_STRIDE + SHOP_TEXT_WIDGETS);
        *(u32 *)(textWidget + SHOP_TEXT_WIDGET_VISIBLE) = 0;
    }
}

void func_020ae560(u8 *shop) {
/* Load item and equipment messages and initialize the shop's name and description text rows. */
u8 row;
*(u32 *)(shop+SHOP_ITEM_NAME_RESOURCE)=func_020a94b8(data_02150c78);
*(u32 *)(shop+SHOP_ITEM_EXTRA_RESOURCE)=func_020a94b8(data_02150c80);
*(u32 *)(shop+SHOP_EQUIPMENT_NAME_RESOURCE)=func_020a94b8(data_02150c88);
*(u32 *)(shop+SHOP_EQUIPMENT_EXTRA_RESOURCE)=func_020a94b8(data_02150c90);
for(row=0;row<5;row++){
*(u32 *)(shop+row*SHOP_ITEM_NAME_STRIDE+SHOP_ITEM_NAME_WIDGETS)=func_020a8604(4,1);
func_020a8810(*(u32 *)(shop+row*SHOP_ITEM_NAME_STRIDE+SHOP_ITEM_NAME_WIDGETS),22);
func_020a9830(shop+SHOP_ITEM_NAME_PRINTERS+row*SHOP_ITEM_NAME_STRIDE,shop+SHOP_ITEM_NAME_REQUESTS+row*SHOP_ITEM_NAME_STRIDE,240,16,0,0);
func_020a9610(shop+SHOP_ITEM_NAME_REQUESTS+row*SHOP_ITEM_NAME_STRIDE,*(u32 *)(shop+SHOP_ITEM_NAME_RESOURCE),1,*(u32 *)(shop+row*SHOP_ITEM_NAME_STRIDE+SHOP_ITEM_NAME_WIDGETS),0,0);
}
*(u32 *)(shop+SHOP_SELECTED_NAME_WIDGET)=func_020a84b8(4,1);
func_020a8810(*(u32 *)(shop+SHOP_SELECTED_NAME_WIDGET),22);
func_020a9830(shop+SHOP_SELECTED_NAME_PRINTER,shop+SHOP_SELECTED_NAME_REQUEST,240,16,0,0);
func_020a9610(shop+SHOP_SELECTED_NAME_REQUEST,*(u32 *)(shop+SHOP_ITEM_NAME_RESOURCE),1,*(u32 *)(shop+SHOP_SELECTED_NAME_WIDGET),0,0);
*(u32 *)(shop+SHOP_EQUIPMENT_DESCRIPTION_WIDGET)=func_020a84b8(5,3);
func_020a8810(*(u32 *)(shop+SHOP_EQUIPMENT_DESCRIPTION_WIDGET),30);
func_020a9830(shop+SHOP_EQUIPMENT_DESCRIPTION_PRINTER,shop+SHOP_EQUIPMENT_DESCRIPTION_REQUEST,240,16,0,0);
func_020a9610(shop+SHOP_EQUIPMENT_DESCRIPTION_REQUEST,*(u32 *)(shop+SHOP_EQUIPMENT_EXTRA_RESOURCE),1,*(u32 *)(shop+SHOP_EQUIPMENT_DESCRIPTION_WIDGET),0,0);
}

/* Release shop item-name resources, stop their printers, and destroy the associated text widgets. */
void func_020ae6e8(u8 *shop) {
    s32 row;
    if (*(void **)(shop + SHOP_ITEM_NAME_RESOURCE) != NULL) { func_020a9544(*(void **)(shop + SHOP_ITEM_NAME_RESOURCE)); *(u32 *)(shop + SHOP_ITEM_NAME_RESOURCE) = 0; }
    if (*(void **)(shop + SHOP_ITEM_EXTRA_RESOURCE) != NULL) { func_020a9544(*(void **)(shop + SHOP_ITEM_EXTRA_RESOURCE)); *(u32 *)(shop + SHOP_ITEM_EXTRA_RESOURCE) = 0; }
    if (*(void **)(shop + SHOP_EQUIPMENT_NAME_RESOURCE) != NULL) { func_020a9544(*(void **)(shop + SHOP_EQUIPMENT_NAME_RESOURCE)); *(u32 *)(shop + SHOP_EQUIPMENT_NAME_RESOURCE) = 0; }
    if (*(void **)(shop + SHOP_EQUIPMENT_EXTRA_RESOURCE) != NULL) { func_020a9544(*(void **)(shop + SHOP_EQUIPMENT_EXTRA_RESOURCE)); *(u32 *)(shop + SHOP_EQUIPMENT_EXTRA_RESOURCE) = 0; }
    for (row = 0; row < SHOP_ITEM_NAME_COUNT; row++) {
        s32 rowOffset = row * SHOP_ITEM_NAME_STRIDE;
        u8 *widget;
        func_020a994c(shop + SHOP_ITEM_NAME_PRINTERS + rowOffset);
        func_020a98a0(shop + SHOP_ITEM_NAME_PRINTERS + rowOffset);
        widget = *(u8 **)(shop + rowOffset + SHOP_ITEM_NAME_WIDGETS);
        if (widget != NULL) {
            ((void (*)(u8 *))(*(void **)(widget + 0xc)))(widget);
            *(u8 **)(shop + row * SHOP_ITEM_NAME_STRIDE + SHOP_ITEM_NAME_WIDGETS) = NULL;
        }
    }
    for (row = 0; row < 2; row++) {
        s32 rowOffset = row * SHOP_ITEM_NAME_STRIDE;
        u8 *widget;
        func_020a994c(shop + SHOP_SELECTED_NAME_PRINTER + rowOffset);
        func_020a98a0(shop + SHOP_SELECTED_NAME_PRINTER + rowOffset);
        widget = *(u8 **)(shop + rowOffset + SHOP_SELECTED_NAME_WIDGET);
        if (widget != NULL) {
            ((void (*)(u8 *))(*(void **)(widget + 0xc)))(widget);
            *(u8 **)(shop + row * SHOP_ITEM_NAME_STRIDE + SHOP_SELECTED_NAME_WIDGET) = NULL;
        }
    }
}

/* Render one item name from the shop list or the equipped-item panel. */
s32 func_020ae7e0(s32 row,s32 textStyle,s32 equippedMode){
    u8 *ui;
    s32 itemCategory;
    s32 itemId;
    s32 rowGap;
    itemCategory=-1;
    itemId=0;
    rowGap=0;
    ui=func_020adda8();
    u8 *itemList=func_020b3fd8();
    u8 *itemRecord;
    s32 y;
    u32 nameResource;
    if(equippedMode==0){
        if(row<0||row>=SHOP_ITEM_NAME_COUNT)return 0;
        itemRecord=func_020b4008(*(u32 *)(itemList+SHOP_LIST_FIRST_ITEM)+row);
        itemCategory=func_020b3f14(*(u16 *)(itemRecord+4));
        itemId=*(u16 *)(itemRecord+4);
    }
    else{
        if(row<0||row>=SHOP_ITEM_NAME_COUNT)return 0;
        itemRecord=func_020b3908();
        if(row==0){
            if(*(u16 *)(itemRecord+SHOP_EQUIPPED_ITEM_IDS)){
                itemCategory=func_020b3f14(*(u16 *)(itemRecord+SHOP_EQUIPPED_ITEM_IDS));
                itemId=*(u16 *)(itemRecord+SHOP_EQUIPPED_ITEM_IDS);
            }
        }
        else if(row==1){
            if(*(u16 *)(itemRecord+0x3a)){
                itemCategory=func_020b3f14(*(u16 *)(itemRecord+0x3a));
                itemId=*(u16 *)(itemRecord+0x3a);
            }
        }
        else{
            if(*(u16 *)(itemRecord+row*2+SHOP_EQUIPPED_ITEM_IDS)){
                itemCategory=func_020b3f14(*(u16 *)(itemRecord+row*2+SHOP_EQUIPPED_ITEM_IDS));
                itemId=((u16 *)(itemRecord+SHOP_EQUIPPED_ITEM_IDS))[row];
            }
        }
    }
    if(itemCategory==-1)return 0;
    func_020a994c(ui+SHOP_ITEM_NAME_PRINTERS+row*SHOP_ITEM_NAME_STRIDE);
    *(u32 *)(*(u8 **)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE)+0x40)=1;
    func_020a8810(*(u32 *)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE),textStyle);
    if(equippedMode==0){
        *(u32 *)(*(u8 **)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE)+0x4c)=0x68000;
        y=row*18+55;
        *(u32 *)(*(u8 **)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE)+0x44)=0x26000;
        *(u32 *)(*(u8 **)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE)+0x48)=y<<12;
    }
    else{
        if(row>=2)rowGap=3;
        y=row*20+(rowGap+61);
        *(u32 *)(*(u8 **)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE)+0x4c)=0x6d000;
        *(u32 *)(*(u8 **)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE)+0x44)=0x30000;
        *(u32 *)(*(u8 **)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE)+0x48)=y<<12;
    }
    if((u32)(itemCategory-1)<=2)nameResource=*(u32 *)(ui+SHOP_EQUIPMENT_NAME_RESOURCE);
    else nameResource=*(u32 *)(ui+SHOP_ITEM_NAME_RESOURCE);
    func_020a9610(ui+SHOP_ITEM_NAME_REQUESTS+row*SHOP_ITEM_NAME_STRIDE,nameResource,itemId,*(u32 *)(ui+SHOP_ITEM_NAME_WIDGETS+row*SHOP_ITEM_NAME_STRIDE),0,0);
    func_020a98ac(ui+SHOP_ITEM_NAME_PRINTERS+row*SHOP_ITEM_NAME_STRIDE);
    func_020a98f4(ui+SHOP_ITEM_NAME_PRINTERS+row*SHOP_ITEM_NAME_STRIDE);
    return 1;
}

/* Hide a shop item-name row after validating its index for either display mode. */
s32 func_020ae9cc(u32 row, s32 equippedMode) {
    u8 *shop = func_020adda8();
    u8 *nameWidget;
    if (equippedMode == 0) {
        if (row >= SHOP_ITEM_NAME_COUNT) {
            return 0;
        }
    } else if (row >= SHOP_ITEM_NAME_COUNT) {
        return 0;
    }
    nameWidget = *(u8 **)(shop + row * SHOP_ITEM_NAME_STRIDE + SHOP_ITEM_NAME_WIDGETS);
    *(u32 *)(nameWidget + SHOP_TEXT_WIDGET_VISIBLE) = 0;
    return 1;
}

/* Hide all five shop item-name widgets that have been created. */
void func_020aea1c(void) {
    u8 *shop = func_020adda8();
    s32 row;
    for (row = 0; row < SHOP_ITEM_NAME_COUNT; row++) {
        u8 *nameWidget = *(u8 **)(shop + row * SHOP_ITEM_NAME_STRIDE + SHOP_ITEM_NAME_WIDGETS);
        if (nameWidget != NULL) {
            *(u32 *)(nameWidget + SHOP_TEXT_WIDGET_VISIBLE) = 0;
        }
    }
}

/* Show all five shop item-name widgets that have been created. */
void func_020aea50(void) {
    u8 *shop = func_020adda8();
    s32 row;
    for (row = 0; row < SHOP_ITEM_NAME_COUNT; row++) {
        u8 *nameWidget = *(u8 **)(shop + row * SHOP_ITEM_NAME_STRIDE + SHOP_ITEM_NAME_WIDGETS);
        if (nameWidget != NULL) {
            *(u32 *)(nameWidget + SHOP_TEXT_WIDGET_VISIBLE) = 1;
        }
    }
}

extern u8 *func_020adda8(void);
extern void func_020a994c(void *);
void func_020aea84(void) {
    /* Clear and stop the five visible shop item-name text printers. */
    u8 *shop = func_020adda8();
    s32 row;
    for (row = 0; row < SHOP_ITEM_NAME_COUNT; row++) {
        func_020a994c(shop + SHOP_ITEM_NAME_PRINTERS + row * SHOP_ITEM_NAME_STRIDE);
    }
}

extern u8 *func_020b4044(void);
s32 func_020aeab0(u8 *menuState,u8 *detailPanel,s32 displayMode) {
    /* Populate both detail text rows for the selected item or alternate menu mode. */
    s32 one=1,zero=0;
    s16 baseY=*(s32 *)((u8 *)func_020ade60(one)+4)+135;
    u8 *selectedItem=func_020b4044();
    u32 textResource;
    if(displayMode==0) {
        if(*(u16 *)(selectedItem+4)) {
            s32 itemCategory=func_020b3f14(*(u16 *)(selectedItem+4));
            if(itemCategory==-1)return zero;
            func_020a994c(detailPanel+SELECTION_DETAIL_ROW1_TEXT);
            *(u32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x40)=one;
            func_020a8810(*(u32 *)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT),24);
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x4c)=SELECTION_DETAIL_TEXT_DEPTH;
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x44)=SELECTION_DETAIL_TEXT_X;
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x48)=(baseY+1)<<12;
            if((u32)(itemCategory-1)<=2)textResource=*(u32 *)(detailPanel+0x160);
            else textResource=*(u32 *)(detailPanel+0x15c);
            func_020a9610(detailPanel+SELECTION_DETAIL_ROW1_REQUEST,textResource,*(u16 *)(selectedItem+4),*(u32 *)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT),zero,zero);
            func_020a98ac(detailPanel+SELECTION_DETAIL_ROW1_TEXT);
            func_020a98f4(detailPanel+SELECTION_DETAIL_ROW1_TEXT);
            func_020a994c(detailPanel+SELECTION_DETAIL_ROW2_TEXT);
            *(u32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x40)=1;
            func_020a8810(*(u32 *)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT),22);
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x4c)=SELECTION_DETAIL_TEXT_DEPTH;
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x44)=SELECTION_DETAIL_TEXT_X;
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x48)=(baseY+18)<<12;
            if((u32)(itemCategory-1)<=2)textResource=*(u32 *)(detailPanel+0x168);
            else textResource=*(u32 *)(detailPanel+0x164);
            func_020a9610(detailPanel+SELECTION_DETAIL_ROW2_REQUEST,textResource,*(u16 *)(selectedItem+4),*(u32 *)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT),zero,zero);
            func_020a98ac(detailPanel+SELECTION_DETAIL_ROW2_TEXT);
            func_020a98f4(detailPanel+SELECTION_DETAIL_ROW2_TEXT);
            return 1;
        }
        *(u32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x40)=zero;
        *(u32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x40)=zero;
    }
    else{
        if(*(s32 *)(menuState+0x3438)!=2) {
            func_020a994c(detailPanel+SELECTION_DETAIL_ROW1_TEXT);
            *(u32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x40)=one;
            func_020a8810(*(u32 *)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT),24);
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x4c)=SELECTION_DETAIL_TEXT_DEPTH;
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x44)=SELECTION_DETAIL_TEXT_X;
            *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT)+0x48)=(baseY+1)<<12;
            func_020a9610(detailPanel+SELECTION_DETAIL_ROW1_REQUEST,*(u32 *)(detailPanel+0x13c),9,*(u32 *)(detailPanel+SELECTION_DETAIL_ROW1_OBJECT),zero,zero);
            func_020a98ac(detailPanel+SELECTION_DETAIL_ROW1_TEXT);
            func_020a98f4(detailPanel+SELECTION_DETAIL_ROW1_TEXT);
        }
        func_020a994c(detailPanel+SELECTION_DETAIL_ROW2_TEXT);
        *(u32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x40)=1;
        func_020a8810(*(u32 *)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT),22);
        *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x4c)=SELECTION_DETAIL_TEXT_DEPTH;
        *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x44)=SELECTION_DETAIL_TEXT_X;
        *(s32 *)(*(u8 **)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT)+0x48)=(baseY+18)<<12;
        if(menuState[0x3440]==0)textResource=*(u32 *)(detailPanel+0x140);
        else textResource=*(u32 *)(detailPanel+0x144);
        func_020a9610(detailPanel+SELECTION_DETAIL_ROW2_REQUEST,textResource,*(s32 *)(menuState+0x3438)+1,*(u32 *)(detailPanel+SELECTION_DETAIL_ROW2_OBJECT),zero,zero);
        func_020a98ac(detailPanel+SELECTION_DETAIL_ROW2_TEXT);
        func_020a98f4(detailPanel+SELECTION_DETAIL_ROW2_TEXT);
    }
    return 0;
}

/* Hide the selected item's name row or equipment-description row if it exists. */
void func_020aed5c(s32 rowIndex) {
    u8 *detailPanel = func_020adda8();
    if (rowIndex == 0) {
        u8 *textWidget = *(u8 **)(detailPanel + SHOP_SELECTED_NAME_WIDGET);
        if (textWidget != NULL) {
            *(u32 *)(textWidget + SHOP_TEXT_WIDGET_VISIBLE) = 0;
        }
    } else if (rowIndex == 1) {
        u8 *textWidget = *(u8 **)(detailPanel + SHOP_EQUIPMENT_DESCRIPTION_WIDGET);
        if (textWidget != NULL) {
            *(u32 *)(textWidget + SHOP_TEXT_WIDGET_VISIBLE) = 0;
        }
    }
}

/* Hide the selected name, equipment description, item names, and message text. */
void func_020aeda0(void) {
    func_020aed5c(0);
    func_020aed5c(1);
    func_020aea1c();
    func_020ae530();
}

