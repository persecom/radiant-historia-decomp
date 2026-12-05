/* 20 functions from 0x020B967C to 0x020BA63C (main), found by ds-decomp. */
#include "common.h"
#include "item_menu.h"
typedef struct { u16 data[5]; } Unk_020b9b78_5;
typedef struct { u16 data[2]; } Unk_020b9b78_2;
extern const Unk_020b9b78_5 data_02143930;
extern const Unk_020b9b78_2 data_02143900;
extern const u16 data_02143914[4];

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

void func_020ba63c(s32);
void func_020b9f6c(void);

extern u16 data_02143948[6];

/* Position the list panel's three edge widgets using its fixed-point slide displacement. */
void func_020b9f6c(void) {
    UiListEdgeRule rules[UI_LIST_EDGE_RULE_COUNT];
    u8 *menu = data_021601ec;
    u16 ruleIndex;

    *(UiListEdgeRuleTriple *)rules = *(UiListEdgeRuleTriple *)data_02143948;

    for (ruleIndex = 0; ruleIndex < UI_LIST_EDGE_RULE_COUNT; ruleIndex++) {
        u8 *widget = ui_child_list_get(*(void **)(menu + UI_LIST_EDGE_WIDGETS_OFFSET), rules[ruleIndex].widgetId);
        if (rules[ruleIndex].edge == UI_LIST_EDGE_BOTTOM) {
            ((void (*)(u8 *, s16))(*(void **)(widget + 0x10)))(widget, (*(s32 *)(menu + UI_LIST_EDGE_DISPLACEMENT_OFFSET) >> 12) + UI_LIST_EDGE_BOTTOM_Y);
        } else if (rules[ruleIndex].edge == UI_LIST_EDGE_TOP) {
            ((void (*)(u8 *, s16))(*(void **)(widget + 0x10)))(widget, -(*(s32 *)(menu + UI_LIST_EDGE_DISPLACEMENT_OFFSET) >> 12));
        }
    }
}

void func_020c8640(s32, s32);
/* Refresh the two selection widgets and relayout them when their style changes. */
void func_020ba034(void) {
    u16 widgetRules[4];
    u16 *table = widgetRules;
    u8 *menu = data_021601ec;
    u8 *widget;
    u16 optionIndex;
    s32 textComponent;
    s32 mode;
    u16 previousStyle;
    widgetRules[0] = data_02143914[0]; widgetRules[1] = data_02143914[1]; widgetRules[2] = data_02143914[2]; widgetRules[3] = data_02143914[3];

    for (optionIndex = 0; optionIndex < 2; optionIndex++) {
        widget = ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), table[optionIndex * 2]);
        textComponent = func_020c8adc(widget);
        previousStyle = *(u16 *)(widget + 0x30);
        if (menu[0x98] == optionIndex) {
            *(u16 *)(widget + 0x30) = 0x11;
            func_020c8640(textComponent, 0x13);
        } else {
            *(u16 *)(widget + 0x30) = 0x10;
            func_020c8640(textComponent, 0x14);
        }
        if (func_020c73d8(widget) == 0)
            ((void (*)(u8 *, s32, s32))(*(void **)(widget + 0x24)))(widget, 0, 0);
        if (previousStyle != *(u16 *)(widget + 0x30))
            ui_widget_layout_slices(widget);
    }
}

void func_020ba118(void) {
    /* Prepare the list panel, populate its entries, and set its starting slide displacement. */
    u8 *menu = data_021601ec;
    u16 clearedWidgetIds[5] = {11, 16, 13, 15, 12};
    u16 widgetIndex;
    u8 *textWidget;
    for (widgetIndex = 0; widgetIndex < 5; widgetIndex++)
        func_020c738c(ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), clearedWidgetIds[widgetIndex]), 0, UI_WIDGET_FLAG_BIT0);
    func_020ba63c(1);
    textWidget = ui_child_list_get(*(void **)(data_021601ec + UI_SLIDE_LIST_WIDGETS), 13);
    textWidget = (u8 *)func_020c8adc(textWidget);
    func_020c83f4(textWidget, *(void **)(data_021601ec + UI_SLIDE_LIST_TEXT_RESOURCE), 2, 0);
    {
        u16 enabledWidgetIds[1] = {1};
        func_020c738c(ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), enabledWidgetIds[0]), 1, UI_WIDGET_FLAG_BIT0);
    }
    *(u32 *)(menu + UI_SLIDE_LIST_DISPLACEMENT) = UI_SLIDE_LIST_START_DISPLACEMENT;
    func_020b8d94(); func_020b90f0(); func_020b91a8(); func_020ba2d0();
}

/* Ease the list panel into place and return to the main menu once its text widget finishes. */
void func_020ba214(void) {
    u8 *menu = data_021601ec;
    u8 *textWidget;
    s32 finished;
    func_020b8dbc();
    func_020ba2d0();
    *(s32 *)(menu + UI_SLIDE_LIST_DISPLACEMENT) = (*(s32 *)(menu + UI_SLIDE_LIST_DISPLACEMENT) * 50) / 100;
    finished = 0;
    textWidget = ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), 3);
    if (((s32 (*)(u8 *))(*(void **)(textWidget + 0x18)))(textWidget) == 0) {
        if (func_020c73d8(textWidget) == 0) {
            finished = 1;
        }
    }
    if (data_021626a8 & 1) {
        func_020c7090(ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), 3));
    }
    if (finished != 0) {
        *(s32 *)(menu + ITEM_MENU_STATE) = 0;
        menu[ITEM_MENU_MODE_READY] = 1;
        func_020b8aac();
        func_0210d27c(0xb);
    }
}

extern u16 data_0214391c[4];
/* Apply the list panel's slide displacement to its text widgets. */
void func_020ba2d0(void) {
    UiSlideWidgetRule rules[2];
    u8 *menu = data_021601ec;
    u16 ruleIndex;

    *(UiSlideRulePairStorage *)rules = *(UiSlideRulePairStorage *)data_0214391c;

    for (ruleIndex = 0; ruleIndex < UI_SLIDE_RULE_PAIR_COUNT; ruleIndex++) {
        s16 widgetId = rules[ruleIndex].widgetId;
        u8 *widget = ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), (u16)widgetId);
        if (rules[ruleIndex].edge == UI_SLIDE_EDGE_BOTTOM) {
            ((void (*)(u8 *, s16))(*(void **)(widget + 0x10)))(widget, (*(s32 *)(menu + UI_SLIDE_LIST_DISPLACEMENT) >> 12) + UI_SLIDE_SCREEN_HEIGHT);
        } else if (rules[ruleIndex].edge == UI_SLIDE_EDGE_TOP) {
            ((void (*)(u8 *, s16))(*(void **)(widget + 0x10)))(widget, -(*(s32 *)(menu + UI_SLIDE_LIST_DISPLACEMENT) >> 12));
            if (widgetId == UI_SLIDE_TEXT_WIDGET) {
                ((void (*)(u8 *, s16))(*(void **)(widget + 0x10)))(widget, -UI_SLIDE_TEXT_INSET - (*(s32 *)(menu + UI_SLIDE_LIST_DISPLACEMENT) >> 12));
            }
        }
    }
}

/* Select widget 1's style from its state flag. */
void func_020ba3c0(void) {
    u8 *widget = ui_child_list_get(*(void **)(data_021601ec + UI_SLIDE_LIST_WIDGETS), 1);
    *(u16 *)(widget + UI_LIST_OWNER_STYLE) = func_020c73d8(widget) != 0 ? 0x1a : 0x19;
}

/* Refresh the list controls' styles from widget 3's state flag and relayout changed slices. */
void func_020ba3f8(void) {
    u8 *menu = data_021601ec;
    u8 *widget = ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), 3);
    s32 stateFlag = func_020c73d8(widget);
    u16 previousStyle = *(u16 *)(widget + UI_LIST_OWNER_STYLE);
    u8 controlIndex;
    u16 style;
    *(u16 *)(widget + UI_LIST_OWNER_STYLE) = stateFlag != 0 ? 0xd : 0xc;
    if (*(volatile u16 *)(widget + UI_LIST_OWNER_STYLE) != previousStyle) {
        ui_widget_layout_slices(widget);
    }
    for (controlIndex = 0; controlIndex < 2; controlIndex++) {
        u8 *control = ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), controlIndex == 0 ? 5 : 6);
        u16 previousControlStyle = *(u16 *)(control + UI_LIST_OWNER_STYLE);
        if (stateFlag == 0) {
            *(u16 *)(control + UI_LIST_OWNER_STYLE) = 0x12;
        }
        if (*(u16 *)(control + UI_LIST_OWNER_STYLE) != previousControlStyle) {
            ui_widget_layout_slices(control);
        }
    }
    widget = ui_child_list_get(*(void **)(menu + UI_SLIDE_LIST_WIDGETS), 4);
    style = 0xf;
    if (stateFlag == 0) {
        style = 0xe;
    }
    *(u16 *)(widget + UI_LIST_OWNER_STYLE) = style;
}

/* Mark item-list entries disabled when their item check returns a nonzero result. */
void func_020ba4b4(void) {
    u8 *itemList = ui_child_list_get(*(void **)(data_021601ec + ITEM_MENU_CHILDREN), 2);
    u8 *entry = func_02111da8(itemList);
    while (entry != NULL) {
        if (func_020ba504(entry) != 0) {
            entry[ITEM_MENU_ENTRY_FLAGS] |= ITEM_MENU_ENTRY_DISABLED;
        }
        entry = *(u8 **)(entry + 0x10);
    }
}

s32 func_020ba504(u8 *arg0) {
    s32 ret = 0;
    ret |= func_02113824(*(u16 *)(arg0 + 2));
    if (ret != 0) {
        return ret;
    }
    return 0;
}

/* Remove the selected inventory entry and advance the item menu after checking the pending item. */
void func_020ba520(void) {
    void *menu = data_021601ec;
    u8 *entry = func_02112048(ui_child_list_get(*(void **)((u8 *)menu + ITEM_MENU_CHILDREN), 2));
    u32 quantity = func_02022068(*(u16 *)(entry + ITEM_MENU_ENTRY_ITEM));
    u16 category;
    s32 removeOne;
    if (entry[ITEM_MENU_ENTRY_FLAGS] & ITEM_MENU_ENTRY_DISABLED) {
        return;
    }
    category = *(u16 *)(entry + ITEM_MENU_ENTRY_CATEGORY);
    removeOne = category == INVENTORY_MENU_IDS_301_424 ? 1 : (category == INVENTORY_MENU_IDS_520_619 ? 1 : (category == INVENTORY_MENU_IDS_701_797 ? 1 : 0));
    if (removeOne != 0) {
        func_020220b0(*(u16 *)(entry + ITEM_MENU_ENTRY_ITEM), ~0);
    } else {
        func_020220b0(*(u16 *)(entry + ITEM_MENU_ENTRY_ITEM), -quantity);
    }
    if ((func_021136b0(*(u16 *)((u8 *)menu + ITEM_MENU_PENDING_ITEM)) & 2) != 0) {
        *(u32 *)((u8 *)menu + ITEM_MENU_STATE) = 2;
        func_020b8aac();
        return;
    }
    func_020ba604();
    *(u32 *)((u8 *)menu + ITEM_MENU_STATE) = 3;
    func_020b8aac();
}

/* Accept the pending item when its validation result has no rejection bit. */
s32 func_020ba5d4(void) {
    s32 accepted = 0;
    u32 validationFlags = 0;
    validationFlags |= func_021136b0(*(u16 *)(data_021601ec + ITEM_MENU_SELECTED_ITEM_ID));
    if ((validationFlags & ITEM_MENU_PENDING_REJECT_MASK) == 0) {
        accepted = 1;
    }
    return accepted;
}

/* Apply the selected item's quantity change and remove its pending field-list entry. */
void func_020ba604(void) {
    u8 *itemMenu = data_021601ec;
    func_020220b0(*(u16 *)(itemMenu + ITEM_MENU_SELECTED_ITEM_ID), *(u32 *)(itemMenu + ITEM_MENU_QUANTITY_DELTA));
    func_020de394(*(u32 *)(data_02160204 + ITEM_MENU_FIELD_PENDING_LIST), *(u16 *)(itemMenu + ITEM_MENU_PENDING_NODE_INDEX));
}

