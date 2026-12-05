/* 20 functions from 0x020B967C to 0x020BA63C (main), found by ds-decomp. */
#include "common.h"
extern s32 func_02112038(void *);
extern u8 func_020c94a8(void *),func_020c94b0(void *);
extern u16 func_020c94a0(void *);
extern void func_020b91a8(void),func_0210d27c(s32),func_020c7090(void *);
extern s32 func_020c73d8(void *),func_021120a4(void *);
extern void func_021120ac(void *);
typedef struct { u16 data[5]; } Unk_020b9b78_5;
typedef struct { u16 data[2]; } Unk_020b9b78_2;
extern const Unk_020b9b78_5 data_02143930;
extern const Unk_020b9b78_2 data_02143900;
extern const u16 data_02143914[4];
typedef struct { u16 id; s16 flag, value; } Unk_020b9c84_entry;
typedef struct { Unk_020b9c84_entry data[2]; } Unk_020b9c84_table;
extern const Unk_020b9c84_table data_02143978;
extern const Unk_020b9b78_2 data_021438f4;

extern u8 *data_021601ec;
extern u16 data_021438e0;
extern u16 data_021626a8;
extern u8 *ui_child_list_get(void *, u32);
extern u16 func_021136b0(u16);
extern u8 *func_02111da8(u8 *);
extern u8 *func_02112048(u8 *);
extern u32 func_02022068(u16);
extern void func_020220b0(u16, u32);
extern void func_020b8aac(void);
extern u8 *data_02160204;
extern void func_020de394(u32, u16);
void func_020ba2d0(void);
void func_020ba4b4(void);
void func_020ba520(void);
void func_020ba604(void);

/* Animate the item list and handle selection, cancellation, and item-use selectedEntry. */
void func_020b967c(void) {
u8 *menu=data_021601ec;
s32 listChildId=2;
u8 *widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),listChildId);
s32 slideOffset=(*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)*60)/100;
s32 accept,cancel;
u8 *button,*selectedEntry;
*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)=slideOffset;
((void (*)(u8 *,s32))(*(void **)(widget+0x10)))(widget,(s16)-(slideOffset>>12));
((void (*)(u8 *,s32))(*(void **)(widget+0x14)))(widget,25);
if(func_02112038(widget)){
u8 previousVisibleRow=menu[ITEM_MENU_VISIBLE_ROW],previousFirstVisible=menu[ITEM_MENU_FIRST_VISIBLE];
menu[ITEM_MENU_FIRST_VISIBLE]=func_020c94a8(*(void **)(widget+0x6c));
menu[ITEM_MENU_VISIBLE_ROW]=func_020c94b0(*(void **)(widget+0x6c));
func_020b91a8();
if(previousVisibleRow!=menu[ITEM_MENU_VISIBLE_ROW]||previousFirstVisible!=menu[ITEM_MENU_FIRST_VISIBLE])func_0210d27c(2);
}
widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),13);
slideOffset=(*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)*60)/100;
*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)=slideOffset;
((void (*)(u8 *,s32))(*(void **)(widget+0x10)))(widget,(s16)(-5-(slideOffset>>12)));
widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),14);
slideOffset=(*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)*60)/100;
*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)=slideOffset;
((void (*)(u8 *,s32))(*(void **)(widget+0x10)))(widget,(s16)(28-(slideOffset>>12)));
accept=0;cancel=0;
if(data_021626a8&2)func_020c7090(ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),1));
if(data_021626a8&0x400)func_020c7090(ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),3));
button=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),1);
if(!((s32 (*)(void *))(*(void **)(button+0x18)))(button)&&!func_020c73d8(button))cancel=1;
button=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),3);
if(!((s32 (*)(void *))(*(void **)(button+0x18)))(button)&&!func_020c73d8(button))accept=1;
if(func_021120a4(ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),2)))accept=1;
if(cancel){
*(s32 *)(menu+ITEM_MENU_STATE)=3;func_020b8aac();
widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),2);
*(u16 *)(menu+ITEM_MENU_SAVED_SELECTION)=func_020c94a0(*(void **)(widget+0x6c));
func_0210d27c(5);
}
if(!accept)return;
widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),listChildId);
selectedEntry=func_02112048(widget);func_021120ac(widget);
widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),listChildId);
*(u16 *)(menu+ITEM_MENU_SAVED_SELECTION)=func_020c94a0(*(void **)(widget+0x6c));
if(selectedEntry[6]&1)accept=0;
if(accept){*(s32 *)(menu+ITEM_MENU_STATE)=4;func_020b8aac();func_0210d27c(11);}
else func_0210d27c(7);
}

void func_020b9930(void) {
    /* Rebuild the selected item category and refresh its availability, scrolling and rows. */
    u8 *itemList = ui_child_list_get(*(void **)(data_021601ec + ITEM_MENU_CHILDREN), 2);
    func_02112688();
    func_02111dc8(itemList, (u16)(1 << func_02110b20()));
    func_020ba4b4();
    func_02112068(itemList);
    func_02111bf0(itemList);
    func_02111ff0(itemList);
}

/* Clear child 14's first flag and start the item menu's 250-pixel slide. */
void func_020b9990(void) {
    u8 *menu = data_021601ec;
    u16 childIds[1] = { 0xe };
    func_020c738c(ui_child_list_get(*(void **)(menu + ITEM_MENU_CHILDREN), childIds[0]), 0, 1);
    *(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) = 0xfa000;
}

void func_020b99d8(void) {
    /* Slide the item-list widgets left, then return to the default menu state. */
    u8 *menu = data_021601ec;
    u8 *widget = ui_child_list_get(*(void **)(menu + ITEM_MENU_CHILDREN), 2);
    s32 slideOffset = (*(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) * 60) / 100;
    *(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) = slideOffset;
    ((void (*)(u8 *,s32))(*(void **)(widget + UI_CHILD_SET_X)))(widget, (s16)((slideOffset >> 12) - 0xe6));
    ((void (*)(u8 *,s32))(*(void **)(widget + UI_CHILD_SET_Y)))(widget, 0x19);
    widget = ui_child_list_get(*(void **)(menu + ITEM_MENU_CHILDREN), 0xd);
    slideOffset = (*(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) * 60) / 100;
    *(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) = slideOffset;
    ((void (*)(u8 *,s32))(*(void **)(widget + UI_CHILD_SET_X)))(widget, (s16)((slideOffset >> 12) - 0xe6));
    widget = ui_child_list_get(*(void **)(menu + ITEM_MENU_CHILDREN), 0xe);
    slideOffset = (*(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) * 60) / 100;
    *(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) = slideOffset;
    ((void (*)(u8 *,s32))(*(void **)(widget + UI_CHILD_SET_X)))(widget, (s16)((slideOffset >> 12) - 0xca));
    if (*(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) < 0x800) {
        *(s32 *)(menu + ITEM_MENU_STATE) = 0;
        func_020b8aac();
    }
}

void func_020b9ad8(void) {
    *(s32 *)(data_021601ec + 0x5c) = 0xe6000;
}

/* Slide the item list back to x=20, then restore the default menu state. */
void func_020b9af0(void) {
    u8 *menu = data_021601ec;
    u8 *listWidget = ui_child_list_get(*(void **)(menu + ITEM_MENU_CHILDREN), 2);
    s32 slideOffset = (*(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) * 60) / 100;
    *(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) = slideOffset;
    ((void (*)(u8 *, s32))(*(void **)(listWidget + UI_CHILD_SET_X)))(listWidget, (s16)((slideOffset >> 12) + 0x14));
    ((void (*)(u8 *, s32))(*(void **)(listWidget + UI_CHILD_SET_Y)))(listWidget, 0x19);
    if (*(s32 *)(menu + ITEM_MENU_SLIDE_OFFSET) < 0x800) {
        *(s32 *)(menu + ITEM_MENU_STATE) = 0;
        func_020b8aac();
    }
}

void func_020ba63c(s32);
void func_020b9f6c(void);
/* Prepare the item list and its controls for their slide-in animation. */
void func_020b9b78(void) {
    u8 *menu = data_021601ec;
    Unk_020b9b78_5 primaryChildIds = data_02143930;
    u16 i;
    u8 *list;
    for (i = 0; i < 5; i++) func_020c738c(ui_child_list_get(*(void **)(menu + ITEM_MENU_CHILDREN), primaryChildIds.data[i]), 0, 1);
    {
        Unk_020b9b78_2 secondaryChildIds = data_02143900;
        for (i = 0; i < 2; i++) func_020c738c(ui_child_list_get(*(void **)(menu + ITEM_MENU_PANEL_CHILDREN), secondaryChildIds.data[i]), 0, 1);
    }
    func_020ba63c(1);
    list = ui_child_list_get(*(void **)(menu + ITEM_MENU_CHILDREN), 2);
    list[0x73] = 1;
    func_02111ff0(list);
    *(s32 *)(menu + 0x94) = 0x5a000;
    menu[0x98] = 1;
    func_020b9f6c();
}

/* Handle the item-use confirmation choices, cancellation, and selection feedback. */
void func_020b9c84(void) {
    u8 *menu=data_021601ec;
    s32 one=1;
    s32 confirm, confirmPressed, cancel;
    u16 choiceIndex;
    u8 *widget;
    *(s32 *)(menu+0x94)=(*(s32 *)(menu+0x94)*50)/100;
    func_020b9f6c();
    {
        Unk_020b9c84_table choices=data_02143978;
        confirmPressed=0;
        confirm=0;
        cancel=0;
        for(choiceIndex=0;choiceIndex<2;choiceIndex++){
            Unk_020b9c84_entry *choice=&choices.data[choiceIndex];
            widget=ui_child_list_get(*(void **)(menu+0x4c),choice->id);
            if(choice->flag==0&&!((s32 (*)(void *))(*(void **)(widget+0x18)))(widget)&&!func_020c73d8(widget)){
                u8 selection=choice->value;
                if(menu[0x98]==selection)confirm=one;
                else {
                    menu[0x98]=selection;
                    func_0210d27c(2);
                }
            }
        }
    }
    widget=ui_child_list_get(*(void **)(menu+0x4c),1);
    if(!((s32 (*)(void *))(*(void **)(widget+0x18)))(widget)&&!func_020c73d8(widget))cancel=1;
    widget=ui_child_list_get(*(void **)(menu+0x4c),3);
    if(!((s32 (*)(void *))(*(void **)(widget+0x18)))(widget)&&!func_020c73d8(widget))confirm=1;
    if(data_021626a8&2)func_020c7090(ui_child_list_get(*(void **)(menu+0x4c),1));
    if(data_021626a8&1){
        func_020c7090(ui_child_list_get(*(void **)(menu+0x4c),3));
        confirmPressed=1;
    }
    if(data_021626a8&0x40){
        {
            u8 selection=menu[0x98];
            if(selection!=0)menu[0x98]=selection-1;
            else menu[0x98]=0;
        }
        func_0210d27c(2);
    }
    if(data_021626a8&0x80){
        if(menu[0x98]<1)menu[0x98]++;
        else menu[0x98]=1;
        func_0210d27c(2);
    }
    if(confirmPressed){
        Unk_020b9b78_2 choices=data_021438f4;
        for(choiceIndex=0;choiceIndex<2;choiceIndex++){
            widget=ui_child_list_get(*(void **)(menu+0x4c),choices.data[choiceIndex]);
            if(choiceIndex==menu[0x98])func_020c7090(widget);
        }
    }
    if(confirm){
        switch(menu[0x98]){
            case 0:func_020ba520();
            func_0210d27c(12);
            break;
            case 1:cancel=1;
            break;
        }
    }
    if(cancel){
        menu[0x44]=1;
        *(s32 *)(menu+0x40)=2;
        func_020b8aac();
        func_0210d27c(5);
    }
    func_02111bf0(ui_child_list_get(*(void **)(menu+0x4c),2));
    func_020ba034();
}

extern u16 data_02143948[6];

