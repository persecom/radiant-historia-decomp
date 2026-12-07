/* 21 functions from 0x020B8718 to 0x020B967C (main), found by ds-decomp. */
#include "common.h"
#include "ui_slide_animation.h"
#include "gx_registers.h"
typedef struct { u32 words[5]; } Unk_020b8ef4Entry;
extern u16 data_021626a8;
extern s32 func_02112038(void *);
extern s32 func_021120a4(void *);
extern s32 func_020c73d8(void *);
extern u16 func_020c94a0(void *);
extern void func_020c7090(void *);
extern void func_020b91a8(void);
extern s32 func_020ba5d4(void);
extern void func_020ba604(void);
typedef struct { u16 values[8]; } Unk_020b8aacIds;
extern const u16 data_021438e8[],data_021438fc[],data_021438dc[];
extern const Unk_020b8aacIds data_021439a4;
extern void func_020b8c44(void);
extern void func_020b92d4(void);
extern void func_020b948c(void);
extern void func_020b9990(void);
extern void func_020b9ad8(void);
extern void func_020b9b78(void);
extern void func_020ba118(void);
extern u32 data_02162858[2];
extern u32 data_02162854;

extern u8 *data_021601ec;
extern u8 *data_02160204;
extern void func_020c9b64(void *);
extern void func_020c9bb8(void *);
extern void func_020b8ef4(void);
extern void func_020b9350(void);
extern void func_020b967c(void);
extern void func_020b99d8(void);
extern void func_020b9af0(void);
extern void func_020b9c84(void);
extern void func_020ba214(void);
extern void func_020ba3c0(void);
extern void func_020ba3f8(void);
extern void func_020b748c(void);
extern void func_020b7624(void);
extern void func_020b8944(void);
extern s32 func_020de3d8(void);
extern void *ui_child_list_get(void *, s32);

extern void func_020c8488(void *);
extern s32 func_020b8dbc(void);
extern void func_02111ccc(void *);
extern void *func_02111d3c(void *);
extern u16 func_02110b38(u16);
extern void *func_02112688(void *);
extern const u16 data_021438e4[], data_021438f8[], data_021438d8[];
extern void func_020babec(void *, u32, void *);
extern void func_020c8640(void *, s32);
extern void func_02112fec(u16);
extern void func_02110abc(void *);
extern void func_020b9930(void);
extern void func_020ba6d0(u16);
extern void func_021108f0(void *, s32);
extern void func_02112068(void *);
extern void func_02111bf0(void *);
extern void func_02111ff0(void *);
extern void *func_02112048(void *);
extern void func_020b9214(void *, u16, s32);
extern void func_020b9274(void *, u16, s32);
extern void func_020b92b0(void);
extern void func_020b9250(void);
extern void func_020c83f4(u8 *, s32, s32, s32);
extern void func_020c738c(void *, s32, s32);
extern u16 data_02143904[];
extern u16 data_021438f0[];
extern u16 data_02143908[];
extern void func_020ba63c(s32);
extern void *func_020c8adc(void *);
extern void func_020c93f4(void *, u16);
extern u16 func_020c94a8(void *);
extern s16 func_020c94b0(void *);

/* Release the menu resources, unregister its tasks, and restore display state. */
void func_020b8718(void) {
    s32 disabled=0;
    u8 *screen;
    s32 resourceIndex;
    func_020a3b84();func_02107104();func_02112ed8();func_020a2e24();
    screen=data_021601ec;
    if(screen) {
        for(resourceIndex=0;resourceIndex<UI_SLIDE_RESOURCE_COUNT;resourceIndex++) {
            func_020a9544(*(void **)(screen+UI_SLIDE_FIRST_RESOURCES+resourceIndex*4));
            func_020a9544(*(void **)(screen+UI_SLIDE_SECOND_RESOURCES+resourceIndex*4));
        }
        func_020a9544(*(void **)(screen+UI_SLIDE_EXTRA_RESOURCE));
        if(*(void **)(screen+UI_SLIDE_WIDGETS)) {
            func_020c9940(*(void **)(screen+UI_SLIDE_WIDGETS));
            if(*(void **)(screen+UI_SLIDE_WIDGETS)) {func_0210c5dc(*(void **)(screen+UI_SLIDE_WIDGETS));*(void **)(screen+UI_SLIDE_WIDGETS)=0;}
            *(void **)(screen+UI_SLIDE_WIDGETS)=0;
        }
        if(*(void **)(screen+UI_SLIDE_SECOND_WIDGET_LIST)) {
            func_020c9940(*(void **)(screen+UI_SLIDE_SECOND_WIDGET_LIST));
            if(*(void **)(screen+UI_SLIDE_SECOND_WIDGET_LIST)) {func_0210c5dc(*(void **)(screen+UI_SLIDE_SECOND_WIDGET_LIST));*(void **)(screen+UI_SLIDE_SECOND_WIDGET_LIST)=0;}
            *(void **)(screen+UI_SLIDE_SECOND_WIDGET_LIST)=0;
        }
        func_0210dba0(screen+0x14);func_0210dbe8(screen+0x28);func_0210da14(screen);
        if(data_021601ec) func_0210c5dc(data_021601ec);
        data_021601ec=0;
    }
    if(*(void **)(data_02160204+0x10c)) {
        func_020de29c(*(void **)(data_02160204+0x10c));
        *(void **)(data_02160204+0x10c)=0;
    }
    func_0210e290(disabled);
    data_02162858[0]=0;data_02162854=0;
    func_0210f138();
}

void func_020b8844(void) {
    /* Reset main BG3 scrolling and enable all backgrounds and sprites. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

void func_020b886c(void) {
    func_020c9b64(*(void **)(data_021601ec + 0x48));
}

void func_020b8888(void) {
    func_020c9b64(*(void **)(data_021601ec + 0x4c));
}

void func_020b88a4(void) {
    /* Update both widget lists, dispatch menu input, and advance shared animations. */
    func_020c9bb8(*(void **)(data_021601ec + UI_SLIDE_WIDGETS));
    func_020c9bb8(*(void **)(data_021601ec + UI_SLIDE_SECOND_WIDGET_LIST));
    switch (*(u32 *)(data_021601ec + BATTLE_COMMAND_STATE)) {
    case BATTLE_COMMAND_MENU_SELECT: func_020b8ef4(); break;
    case BATTLE_COMMAND_MENU_ENTER_ITEMS: func_020b9350(); break;
    case BATTLE_COMMAND_MENU_SELECT_ITEM: func_020b967c(); break;
    case BATTLE_COMMAND_MENU_LEAVE_ITEMS: func_020b99d8(); break;
    case BATTLE_COMMAND_MENU_LEAVE_DETAIL: func_020b9af0(); break;
    case BATTLE_COMMAND_MENU_CONFIRM_ITEM: func_020b9c84(); break;
    case BATTLE_COMMAND_MENU_MESSAGE: func_020ba214(); break;
    }
    func_020ba3c0();
    func_020ba3f8();
    func_020b748c();
    func_020b7624();
    func_020b8944();
}

void func_020b8944(void) {
    /* Slide child 7 into view, pause, and accelerate it offscreen. */
    u8 *screen = data_021601ec;
    s32 offset;
    s16 x = 3;
    u8 *child;
    switch (screen[UI_CHILD_SLIDE_PHASE]) {
    case UI_CHILD_SLIDE_INIT:
        *(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) = 0x100000;
        screen[UI_CHILD_SLIDE_PHASE] = UI_CHILD_SLIDE_ENTER;
        break;
    case UI_CHILD_SLIDE_ENTER:
        offset = (*(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) * 80) / 100;
        *(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) = offset;
        x += (s16)(offset >> 12);
        child = ui_child_list_get(*(void **)(screen + UI_CHILD_SLIDE_LIST), UI_CHILD_SLIDE_CHILD);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, x);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, 0xb1);
        if (*(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) < 0x400) {
            *(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) = 0;
            screen[UI_CHILD_SLIDE_PHASE] = UI_CHILD_SLIDE_PAUSE;
        }
        break;
    case UI_CHILD_SLIDE_PAUSE:
        (*(s32 *)(screen + UI_CHILD_SLIDE_OFFSET))++;
        if (*(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) >= 60) {
            *(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) = -4096;
            screen[UI_CHILD_SLIDE_PHASE] = x;
        }
        break;
    case UI_CHILD_SLIDE_EXIT:
        offset = *(s32 *)(screen + UI_CHILD_SLIDE_OFFSET);
        offset += offset * 35 / 100;
        *(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) = offset;
        x += (s16)(offset >> 12);
        child = ui_child_list_get(*(void **)(screen + UI_CHILD_SLIDE_LIST), UI_CHILD_SLIDE_CHILD);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, x);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, 0xb1);
        if (*(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) < -0x37000) {
            *(s32 *)(screen + UI_CHILD_SLIDE_OFFSET) = 0;
            screen[UI_CHILD_SLIDE_PHASE] = UI_CHILD_SLIDE_INIT;
        }
        break;
    }
}

/* Reset shared widget flags and initialize the selected item-menu mode. */
void func_020b8aac(void) {
    u8 *menu=data_021601ec;
    u16 childIds[4];
    u16 *panelIds;
    Unk_020b8aacIds resetChildIds;
    u16 childIndex;
    childIds[1]=data_021438e8[0];
    func_020c738c(ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),childIds[1]),4,4);
    panelIds=childIds+2;
    childIds[2]=data_021438fc[0];childIds[3]=data_021438fc[1];
    for(childIndex=0;childIndex<2;childIndex++)func_020c738c(ui_child_list_get(*(void **)(menu+ITEM_MENU_PANEL_CHILDREN),panelIds[childIndex]),1,1);
    *((u8 *)ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),2)+0x73)=0;
    childIds[0]=data_021438dc[0];
    func_020c738c(ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),childIds[0]),0,1);
    resetChildIds=data_021439a4;
    for(childIndex=0;childIndex<8;childIndex++)func_020c738c(ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),resetChildIds.values[childIndex]),1,1);
    switch(*(u32 *)(menu+ITEM_MENU_STATE)) {
    case 0:func_020b8c44();break;
    case 1:func_020b92d4();break;
    case 2:func_020b948c();break;
    case 3:func_020b9990();break;
    case 5:func_020b9ad8();break;
    case 4:func_020b9b78();break;
    case 6:func_020ba118();break;
    }
    menu[ITEM_MENU_MODE_READY]=0;
}

void func_020b8d94(void);
void func_020b90f0(void);
void func_020b91a8(void);
/* Populate the menu list, restore its scroll position, and refresh the selected entry's details. */
void func_020b8c44(void) {
    u8 *screen = data_021601ec;
    u16 childIds[3];
    u16 *hiddenChildIds;
    u16 index;
    u8 *widget;

    childIds[0] = *(u16 *)data_021438f0;
    func_020c738c(ui_child_list_get(*(void **)(screen + 0x4c), childIds[0]), 0, 4);
    hiddenChildIds = childIds + 1;
    childIds[1] = *(u16 *)data_02143908;
    childIds[2] = *(u16 *)((u8 *)data_02143908 + 2);
    for (index = 0; index < 2; index++) {
        func_020c738c(ui_child_list_get(*(void **)(screen + 0x4c), hiddenChildIds[index]), 0, 1);
    }
    func_020ba63c(1);
    widget = func_020c8adc(ui_child_list_get(*(void **)(data_021601ec + 0x4c), 13));
    func_020c83f4(widget, *(void **)(data_021601ec + 0x88), 2, 0);
    func_020b8d94();
    func_020b90f0();
    if (func_020b8d60() != 0) {
        *(u32 *)(screen + 0x40) = 7;
    }
    widget = ui_child_list_get(*(void **)(screen + 0x4c), 2);
    func_020c93f4(*(void **)(widget + 0x6c), *(u16 *)(screen + 0x9c));
    *(u8 *)(screen + 0x9a) = func_020c94a8(*(void **)(widget + 0x6c));
    *(u8 *)(screen + 0x99) = func_020c94b0(*(void **)(widget + 0x6c));
    func_020b91a8();
}

/* Report whether the battle has no item rewards to display. */
s32 func_020b8d60(void) {
    if (*(u32 *)(data_02160204 + BATTLE_ITEM_REWARD_LIST) == 0) {
        return 1;
    }
    return func_020de3d8() == 0;
}

void func_020b8d94(void) {
    /* Initialize the command panel's entrance offset when its mode is not ready, then advance the slide. */
    u8 *menu = data_021601ec;
    if (menu[ITEM_MENU_MODE_READY] == 0) {
        *(u32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) = BATTLE_COMMAND_SLIDE_INITIAL_OFFSET;
    }
    func_020b8dbc();
}

s32 func_020b8dbc(void) {
    /* Ease the command panel into place, decaying the shared offset once per widget. */
    u8 *menu = data_021601ec;
    u8 *widget = ui_child_list_get(*(void **)(menu + BATTLE_COMMAND_WIDGETS), 2);
    s32 slideOffset = (*(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) * BATTLE_COMMAND_SLIDE_RETAIN_PERCENT) / 100;
    *(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) = slideOffset;
    ((void (*)(u8 *, s32))(*(void **)(widget + 0x10)))(widget, (s16)(-(slideOffset >> 12)));
    ((void (*)(u8 *, s32))(*(void **)(widget + 0x14)))(widget, 0x19);
    widget = ui_child_list_get(*(void **)(menu + BATTLE_COMMAND_WIDGETS), 0xd);
    slideOffset = (*(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) * BATTLE_COMMAND_SLIDE_RETAIN_PERCENT) / 100;
    *(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) = slideOffset;
    ((void (*)(u8 *, s32))(*(void **)(widget + 0x10)))(widget, (s16)(-5 - (slideOffset >> 12)));
    widget = ui_child_list_get(*(void **)(menu + BATTLE_COMMAND_WIDGETS), 0xf);
    slideOffset = (*(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) * BATTLE_COMMAND_SLIDE_RETAIN_PERCENT) / 100;
    *(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) = slideOffset;
    ((void (*)(u8 *, s32))(*(void **)(widget + 0x10)))(widget, (s16)(28 - (slideOffset >> 12)));
    widget = ui_child_list_get(*(void **)(menu + BATTLE_COMMAND_WIDGETS), 0xc);
    slideOffset = (*(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) * BATTLE_COMMAND_SLIDE_RETAIN_PERCENT) / 100;
    *(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) = slideOffset;
    ((void (*)(u8 *, s32))(*(void **)(widget + 0x10)))(widget, (s16)(5 - (slideOffset >> 12)));
    return *(s32 *)(menu + BATTLE_COMMAND_SLIDE_OFFSET) >= BATTLE_COMMAND_SLIDE_ACTIVE_THRESHOLD;
}

void func_020b8ef4(void) {
    /* Process command-list navigation, cancellation, and confirmation of the selected entry. */
    s32 enabled=1;
    u8 *menu=data_021601ec;
    u8 *commandList;
    s32 accept=0;
    s32 cancel=0;
    u8 *button;
    u8 oldVisibleRow,oldScrollRow;
    BattleCommandSelectionEntry *selectedEntry;
    func_020b8dbc();
    commandList=ui_child_list_get(*(void **)(menu+BATTLE_COMMAND_WIDGETS),2);
    if(func_02112038(commandList)) {
        oldVisibleRow=menu[BATTLE_COMMAND_VISIBLE_ROW];
        oldScrollRow=menu[BATTLE_COMMAND_SCROLL_ROW];
        menu[BATTLE_COMMAND_SCROLL_ROW]=func_020c94a8(*(void **)(commandList+0x6c));
        menu[BATTLE_COMMAND_VISIBLE_ROW]=func_020c94b0(*(void **)(commandList+0x6c));
        func_020b91a8();
        if(oldVisibleRow!=menu[BATTLE_COMMAND_VISIBLE_ROW] || oldScrollRow!=menu[BATTLE_COMMAND_SCROLL_ROW]) func_0210d27c(2);
    }
    selectedEntry=func_02112048(commandList);
    if(data_021626a8&1) func_020c7090(ui_child_list_get(*(void **)(menu+BATTLE_COMMAND_WIDGETS),3));
    if(data_021626a8&2) func_020c7090(ui_child_list_get(*(void **)(menu+BATTLE_COMMAND_WIDGETS),1));
    button=ui_child_list_get(*(void **)(menu+BATTLE_COMMAND_WIDGETS),enabled);
    if(!((s32 (*)(void *))(*(void **)(button+0x18)))(button) && !func_020c73d8(button)) cancel=enabled;
    button=ui_child_list_get(*(void **)(menu+BATTLE_COMMAND_WIDGETS),3);
    if(!((s32 (*)(void *))(*(void **)(button+0x18)))(button) && !func_020c73d8(button)) accept=1;
    if(func_021120a4(ui_child_list_get(*(void **)(menu+BATTLE_COMMAND_WIDGETS),2))) accept=1;
    if(cancel) {
        if(*(u16 *)(data_02160204+0x104)&2) {
            cancel=0;
            func_0210d27c(7);
        }
        else func_0210d27c(5);
        if(cancel) *(s32 *)(menu+BATTLE_COMMAND_STATE)=7;
    }
    if(!accept) return;
    if(selectedEntry) {
        *(BattleCommandSelectionEntry *)(menu+BATTLE_COMMAND_SELECTED_ENTRY)=*selectedEntry;
        func_0210d27c(11);
        if(func_020ba5d4()) {
            func_020ba604();
            func_020b8aac();
            return;
        }
        *(s32 *)(menu+BATTLE_COMMAND_STATE)=enabled;
        func_020b8aac();
        commandList=ui_child_list_get(*(void **)(menu+BATTLE_COMMAND_WIDGETS),2);
        *(u16 *)(menu+BATTLE_COMMAND_SELECTED_INDEX)=func_020c94a0(*(void **)(commandList+0x6c));
    }
    else func_0210d27c(7);
}

/* Populate the reward item list with pending drops and refresh its visible rows. */
void func_020b90f0(void) {
    void *itemList;
    u8 *rewardItem = NULL;
    u8 *pendingItems;
    void *listEntry;
    itemList = ui_child_list_get(*(void **)(data_021601ec + UI_SLIDE_LIST_WIDGETS), BATTLE_REWARD_ITEM_LIST_CHILD);
    pendingItems = *(u8 **)(data_02160204 + BATTLE_REWARD_PENDING_ITEMS);
    if (pendingItems != NULL) rewardItem = *(u8 **)pendingItems;
    func_02111ccc(itemList);
    while (rewardItem != NULL) {
        listEntry = func_02111d3c(itemList);
        *(u16 *)((u8 *)listEntry + BATTLE_REWARD_LIST_ITEM_ID) = *(u16 *)(rewardItem + BATTLE_REWARD_ITEM_ID);
        *(u16 *)((u8 *)listEntry + BATTLE_REWARD_LIST_CATEGORY) = func_02110b38(*(u16 *)((u8 *)listEntry + BATTLE_REWARD_LIST_ITEM_ID));
        *(u32 *)((u8 *)listEntry + BATTLE_REWARD_LIST_COUNT) = *(u16 *)(rewardItem + BATTLE_REWARD_ITEM_COUNT);
        *((u8 *)listEntry + BATTLE_REWARD_LIST_FLAGS) |= BATTLE_REWARD_LIST_HAS_COUNT;
        rewardItem = *(u8 **)(rewardItem + BATTLE_REWARD_ITEM_NEXT);
    }
    func_021108f0(func_02112688(itemList), 0);
    func_02112068(itemList);
    func_02111bf0(itemList);
    func_02111ff0(itemList);
}

/* Refresh both description text widgets for the selected list entry, or clear them. */
void func_020b91a8(void) {
    s32 zero = 0;
    u8 *screen = data_021601ec;
    void *selectionList = ui_child_list_get(*(void **)(screen + 0x4c), 2);
    u8 *selectedEntry = func_02112048(selectionList);
    if (selectedEntry != NULL) {
        func_020b9214(*(void **)(screen + *(u16 *)(selectedEntry + 4) * 4 + 0x60), *(u16 *)(selectedEntry + 2), zero);
        func_020b9274(*(void **)(screen + *(u16 *)(selectedEntry + 4) * 4 + 0x74), *(u16 *)(selectedEntry + 2), zero);
    } else {
        func_020b9250();
        func_020b92b0();
    }
}

/* Display the selected message in item-menu text child 10. */
void func_020b9214(void *messageArchive, u16 messageId, s32 alignment) {
    u8 *textWidget = ui_child_list_get(*(void **)(data_021601ec + ITEM_MENU_PANEL_CHILDREN), 10);
    func_020c83f4(textWidget, (s32)messageArchive, messageId, alignment & 0xff);
}

void func_020b9250(void) {
    /* Clear the item menu's message text drawable. */
    func_020c8488(ui_child_list_get(*(void **)(data_021601ec + ITEM_MENU_PANEL_CHILDREN), ITEM_MENU_MESSAGE_TEXT_CHILD));
}

/* Display the selected message in item-menu text child 11. */
void func_020b9274(void *messageArchive, u16 messageId, s32 alignment) {
    u8 *textWidget = ui_child_list_get(*(void **)(data_021601ec + ITEM_MENU_PANEL_CHILDREN), 11);
    func_020c83f4(textWidget, (s32)messageArchive, messageId, alignment & 0xff);
}

void func_020b92b0(void) {
    /* Clear the item menu's second description text drawable. */
    func_020c8488(ui_child_list_get(*(void **)(data_021601ec + ITEM_MENU_PANEL_CHILDREN), ITEM_MENU_SECOND_MESSAGE_TEXT_CHILD));
}

/* Clear bit 0 on the two item-menu children and start their slide at 250 pixels in Q12. */
void func_020b92d4(void) {
    u16 childIds[2];
    u16 *childIdList = childIds;
    u16 childIndex;
    u8 *widget;
    u8 *menu = data_021601ec;
    s32 clearedFlags = 0;
    childIds[0] = data_02143904[0];
    childIds[1] = data_02143904[1];
    for (childIndex = 0; childIndex < 2; childIndex++) {
        widget = ui_child_list_get(*(void **)(menu + ITEM_MENU_CHILDREN), childIdList[childIndex]);
        func_020c738c(widget, clearedFlags, 1);
    }
    *(u32 *)(menu + ITEM_MENU_SLIDE_OFFSET) = 0xfa000;
}

void func_020b9350(void) {
    /* Ease the item menu's four child widgets into place, then enter state 2. */
    u8 *menu=data_021601ec;
    u8 *widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),2);
    s32 slideOffset=(*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)*60)/100;
    *(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)=slideOffset;
    ((void (*)(u8 *,s32))(*(void **)(widget+0x10)))(widget,(s16)((slideOffset>>12)-0xe6));
    ((void (*)(u8 *,s32))(*(void **)(widget+0x14)))(widget,0x19);
    widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),0xd);
    slideOffset=(*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)*60)/100;
    *(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)=slideOffset;
    ((void (*)(u8 *,s32))(*(void **)(widget+0x10)))(widget,(s16)((slideOffset>>12)-0xe6));
    widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),0xf);
    slideOffset=(*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)*60)/100;
    *(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)=slideOffset;
    ((void (*)(u8 *,s32))(*(void **)(widget+0x10)))(widget,(s16)((slideOffset>>12)-0xca));
    widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),0xc);
    slideOffset=(*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)*60)/100;
    *(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)=slideOffset;
    ((void (*)(u8 *,s32))(*(void **)(widget+0x10)))(widget,(s16)((slideOffset>>12)-0xe1));
    if(*(s32 *)(menu+ITEM_MENU_SLIDE_OFFSET)<0x800) {
        *(s32 *)(menu+ITEM_MENU_STATE)=2;
        func_020b8aac();
    }
}

/* Open the selected item's category and restore the item-list cursor and detail panels. */
void func_020b948c(void) {
u8 *menu=data_021601ec;
u16 childIds[4];
u16 *panelIds;
u16 panelIndex;
u8 *widget;
u8 *childWidget;
u16 category;
void *categoryList;
u16 categoryMask;
if(menu[0x44]==0) *(u32 *)(menu+ITEM_MENU_SLIDE_OFFSET)=0xdc000;
childIds[1]=data_021438e4[0];
func_020c738c(ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),childIds[1]),0,4);
panelIds=childIds+2;
childIds[2]=data_021438f8[0];childIds[3]=data_021438f8[1];
for(panelIndex=0;panelIndex<2;panelIndex++) func_020c738c(ui_child_list_get(*(void **)(menu+0x48),panelIds[panelIndex]),0,1);
childIds[0]=data_021438d8[0];
func_020c738c(ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),childIds[0]),0,1);
widget=ui_child_list_get(*(void **)(menu+0x48),12);
func_020babec(widget,*(u32 *)(menu+0x60+func_02110b38(*(u16 *)(menu+0xa2))*4),menu+0xa0);
childWidget=ui_child_list_get(*(void **)(widget+0x30),4);
*(u32 *)(childWidget+0x4c)=*(u32 *)(menu+0xa8);
childWidget[0x50]=1;
func_020c8640(ui_child_list_get(*(void **)(widget+0x30),2),22);
func_020ba63c(0);
childWidget=func_020c8adc(ui_child_list_get(*(void **)(data_021601ec+0x4c),13));
func_020c83f4(childWidget,*(s32 *)(data_021601ec+0x88),3,0);
widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),2);
category=func_02110b38(*(u16 *)(menu+0xa2));
categoryList=func_02112688(widget);
categoryMask=1<<category;
func_02112fec(categoryMask);
func_021108f0(categoryList,categoryMask);
func_02110abc(categoryList);
func_020b9930();
func_020ba6d0(category);
widget=ui_child_list_get(*(void **)(menu+ITEM_MENU_CHILDREN),2);
func_020c93f4(*(void **)(widget+0x6c),*(u16 *)(menu+ITEM_MENU_SAVED_SELECTION));
menu[ITEM_MENU_FIRST_VISIBLE]=func_020c94a8(*(void **)(widget+0x6c));
menu[ITEM_MENU_VISIBLE_ROW]=func_020c94b0(*(void **)(widget+0x6c));
func_020b91a8();
}

