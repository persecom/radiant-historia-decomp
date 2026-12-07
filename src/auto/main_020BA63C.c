/* 28 functions from 0x020BA63C to 0x020BB558 (main), found by ds-decomp. */
#include "common.h"
#include "ui_screen_layout.h"

extern void func_02110b94(void *);
extern void func_02110d94(void *);
extern void func_020ba9c4(u8 *);
extern void func_020baae0(u8 *);
extern u8 *func_020c9b24(void *, u32, u32);
extern void func_020babe8(void);
extern void func_020ba948(u8 *);
extern void func_020baa74(u8 *);
extern void func_020c4c60(void *, s32);
extern void func_0211137c(void *, void *);
extern u8 *func_02111d7c(void *, u32);
extern void *func_02022068(u32);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
extern void func_0210c5dc(void *);
extern void func_020a9610(void *, void *, void *, void *, s32, s32);
extern void *ui_child_list_get(void *, u32);
extern void func_020c738c(void *, u32, u32);
extern void **data_021601ec;
extern void *func_020c8b10(void);
extern void func_020c7894();
extern u16 data_02143954[];
typedef struct { s16 values[6]; } Unk_020ba6d0_Values;
extern void func_020c52c0(void);
extern u8 data_021601f0;
extern u32 data_02162868;
extern u32 data_0216bf84;
extern void draw_textbox_frame(u8 *);
extern void func_020c83f4(u8 *, s32, s32, s32);
extern void func_020c8640(u8 *, u32);
extern void func_020c4e00(void *, u32);
extern void func_020c4fa4(void *);
extern void func_0210968c(u32, u32, u32);
extern void func_02109790(u32);
extern void func_02108e54(u32);
extern void func_020bad3c(void);
extern void func_020baeb0(void);
extern void func_0210dc88(void);
/* Switch the list controls and their shared frame between active and inactive states. */
void func_020ba63c(s32 listControlsActive) {
    void *menu = (void *)data_021601ec;
    void *activeControl = ui_child_list_get(*(void **)((u8 *)menu + UI_SLIDE_LIST_WIDGETS), 5);
    void *inactiveControl = ui_child_list_get(*(void **)((u8 *)menu + UI_SLIDE_LIST_WIDGETS), 6);
    void *frame;

    if (listControlsActive != 0) {
        func_020c738c(activeControl, 0, UI_WIDGET_FLAG_BIT0);
        func_020c738c(inactiveControl, 1, UI_WIDGET_FLAG_BIT0);
    } else {
        func_020c738c(inactiveControl, 0, UI_WIDGET_FLAG_BIT0);
        func_020c738c(activeControl, 1, UI_WIDGET_FLAG_BIT0);
    }
    frame = ui_child_list_get(*(void **)((u8 *)menu + UI_SLIDE_LIST_WIDGETS), 4);
    if (listControlsActive != 0) {
        *(u16 *)((u8 *)frame + MENU_SELECTION_RECT_X) = 0;
        *(u16 *)((u8 *)frame + MENU_SELECTION_RECT_Y) = 0;
    } else {
        *(u16 *)((u8 *)frame + MENU_SELECTION_RECT_X) = 0;
        *(u16 *)((u8 *)frame + MENU_SELECTION_RECT_Y) = 0xb;
    }
}

/* Set the selected row's rectangle and resize its three-slice frame. */
void func_020ba6d0(u32 selection) {
    MenuSelectionWidths widths;
    void *root = (void *)data_021601ec;
    void *frame, *row;
    s16 *widthTable = widths.values;
    widths = *(MenuSelectionWidths *)data_02143954;
    frame = ui_child_list_get(*(void **)((u8 *)root + MENU_SELECTION_CHILDREN), MENU_SELECTION_FRAME_CHILD);
    row = func_020c8b10();
    *(u16 *)((u8 *)row + MENU_SELECTION_RECT_X) = 0;
    *(u16 *)((u8 *)row + MENU_SELECTION_RECT_Y) = selection * MENU_SELECTION_ROW_HEIGHT;
    *(u16 *)((u8 *)frame + MENU_SELECTION_FRAME_WIDTH) = widthTable[selection] + MENU_SELECTION_FRAME_PADDING;
    *(u16 *)((u8 *)frame + MENU_SELECTION_RECT_X) = 0;
    *(u16 *)((u8 *)frame + MENU_SELECTION_RECT_Y) = 0;
    *(u16 *)((u8 *)frame + MENU_SELECTION_RECT_WIDTH) = 0x20;
    *(u16 *)((u8 *)frame + MENU_SELECTION_RECT_HEIGHT) = 0x11;
    *(u16 *)((u8 *)frame + MENU_SELECTION_FRAME_HEIGHT) = 0x11;
    func_020c7894(frame,1);
}

s32 func_020ba78c(u8 *row) {
    /* Initialize a single-value list row, its callbacks, and its label geometry. */
    u8 *widget;
    func_02110b94(row);
    *(void **)(row + UI_SCREEN_REFRESH_CALLBACK) = (void *)func_020ba948;
    *(void **)(row + UI_SCREEN_SECONDARY_CALLBACK) = (void *)func_020baa74;
    widget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 0);
    *(u16 *)(widget + UI_SCROLL_CHILD_WIDTH) = 0x87;
    widget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 3);
    *(u16 *)(widget + UI_SCROLL_CHILD_WIDTH) = 0x87;
    widget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 2);
    ((void (*)(u8 *, s32))(*(void **)(widget + UI_CHILD_SET_X)))(widget, 0x23);
    return 0;
}

s32 func_020ba7f8(u8 *row) {
    /* Initialize an inventory row with two value widgets and a wider label area. */
    u8 *widget;
    func_02110b94(row);
    *(void **)(row + 0x4c) = (void *)func_020ba9c4;
    *(void **)(row + 0x50) = (void *)func_020baae0;
    widget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 0);
    *(u16 *)(widget + UI_SCROLL_CHILD_WIDTH) = 0x96;
    widget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 3);
    *(u16 *)(widget + UI_SCROLL_CHILD_WIDTH) = 0x96;
    widget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 2);
    ((void (*)(u8 *, s32))(*(void **)(widget + UI_CHILD_SET_X)))(widget, 0x1b);
    ((void (*)(u8 *, s32))(*(void **)(widget + UI_CHILD_SET_Y)))(widget, 1);
    return 0;
}

/* Set the row's value and apply the owning list's visibility flag. */
void func_020ba878(u8 *row, u32 value) {
    u8 *list = *(u8 **)(row + UI_LIST_ROW_OWNER);
    BOOL valueVisible = 1;
    u8 *valueWidget = func_020c9b24(*(void **)(row + UI_LIST_ROW_CHILDREN), UI_LIST_VALUE_FIRST_CHILD, UI_LIST_VALUE_NUMBER_TYPE);
    *(u32 *)(valueWidget + UI_NUMBER_VALUE) = value;
    valueWidget[UI_NUMBER_ALIGNMENT] = valueVisible;
    if (list[UI_LIST_VALUE_VISIBILITY_FLAGS] & UI_LIST_VALUE_HIDDEN) {
        valueVisible = 0;
    }
    func_020c738c(valueWidget, !valueVisible, UI_WIDGET_FLAG_BIT0);
}

/* Set the row's right-aligned value and apply the list's visibility flag to both value widgets. */
void func_020ba8c4(u8 *row, u32 value) {
    u8 *list = *(u8 **)(row + UI_LIST_ROW_OWNER);
    BOOL valueVisible = 1;
    u8 *valueWidget = func_020c9b24(*(void **)(row + UI_LIST_ROW_CHILDREN), UI_LIST_VALUE_FIRST_CHILD, UI_LIST_VALUE_NUMBER_TYPE);
    *(u32 *)(valueWidget + UI_NUMBER_VALUE) = value;
    valueWidget[UI_NUMBER_ALIGNMENT] = valueVisible;
    if (list[UI_LIST_VALUE_VISIBILITY_FLAGS] & UI_LIST_VALUE_HIDDEN) {
        valueVisible = 0;
    }
    func_020c738c(valueWidget, !valueVisible, UI_WIDGET_FLAG_BIT0);
    valueWidget = func_020c9b24(*(void **)(row + UI_LIST_ROW_CHILDREN), UI_LIST_VALUE_SECOND_CHILD, UI_LIST_VALUE_GLYPH_TYPE);
    if (list[UI_LIST_VALUE_VISIBILITY_FLAGS] & UI_LIST_VALUE_HIDDEN) {
        valueVisible = 0;
    }
    func_020c738c(valueWidget, !valueVisible, UI_WIDGET_FLAG_BIT0);
}

/* Refresh a list row's value style and display the selected entry's stored value. */
void func_020ba948(u8 *row) {
    u8 *list = *(u8 **)(row + UI_LIST_ROW_OWNER);
    u8 *style = list + UI_LIST_OWNER_STYLE;
    s32 disabledIndex = 0;
    u8 *entry;
    u8 *valueWidget;
    func_0211137c(row, list);
    entry = func_02111d7c(*(void **)(row + UI_LIST_ROW_OWNER), *(u16 *)(row + UI_LIST_ROW_ENTRY_ID));
    if (entry != NULL && (*(u8 *)(entry + UI_LIST_ENTRY_FLAGS) & UI_LIST_ENTRY_DISABLED)) {
        disabledIndex = 1;
    }
    valueWidget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 4);
    *(u16 *)(valueWidget + UI_LIST_VALUE_WIDGET_STYLE) = (*(u16 *)(row + UI_LIST_ROW_SELECTED) != 0) ? *(u16 *)(style + disabledIndex * 2 + UI_LIST_STYLE_SELECTED_VALUES) : *(u16 *)(style + disabledIndex * 2 + UI_LIST_STYLE_NORMAL_VALUES);
    if (entry != NULL) {
        func_020ba878(row, func_02022068(*(u16 *)(entry + UI_LIST_ENTRY_TEXT_ID)));
    }
}

void func_020ba9c4(u8 *row) {
    /* Refresh row value styles and resolve the selected entry's inline or stored value. */
    u8 *list = *(u8 **)(row + UI_LIST_ROW_OWNER);
    u8 *style = list + UI_LIST_OWNER_STYLE;
    s32 disabledIndex = 0;
    u8 *entry;
    u8 *valueWidget;
    func_0211137c(row, list);
    entry = func_02111d7c(*(void **)(row + UI_LIST_ROW_OWNER), *(u16 *)(row + UI_LIST_ROW_ENTRY_ID));
    if (entry != NULL && (*(u8 *)(entry + UI_LIST_ENTRY_FLAGS) & UI_LIST_ENTRY_DISABLED)) {
        disabledIndex = 1;
    }
    valueWidget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 4);
    if (*(u16 *)(row + UI_LIST_ROW_SELECTED) != 0) {
        *(u16 *)(valueWidget + UI_LIST_VALUE_WIDGET_STYLE) = ((u16 *)(style + UI_LIST_STYLE_SELECTED_VALUES))[disabledIndex];
    } else {
        *(u16 *)(valueWidget + UI_LIST_VALUE_WIDGET_STYLE) = ((u16 *)(style + UI_LIST_STYLE_NORMAL_VALUES))[disabledIndex];
    }
    valueWidget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 5);
    if (*(u16 *)(row + UI_LIST_ROW_SELECTED) != 0) {
        *(u16 *)(valueWidget + UI_LIST_VALUE_WIDGET_STYLE) = ((u16 *)(style + UI_LIST_STYLE_SELECTED_VALUES))[disabledIndex];
    } else {
        *(u16 *)(valueWidget + UI_LIST_VALUE_WIDGET_STYLE) = ((u16 *)(style + UI_LIST_STYLE_NORMAL_VALUES))[disabledIndex];
    }
    if (entry != NULL) {
        void *value;
        if (*(u8 *)(entry + UI_LIST_ENTRY_FLAGS) & UI_LIST_ENTRY_INLINE_VALUE) {
            value = *(void **)(entry + UI_LIST_ENTRY_VALUE);
        } else {
            value = func_02022068(*(u16 *)(entry + UI_LIST_ENTRY_TEXT_ID));
        }
        func_020ba8c4(row, value);
    }
}

/* Configure the 7-by-8 glyph quad in child slot four. */
void func_020baa74(u8 *parent) {
    u8 *glyph = func_020c9b24(*(void **)(parent + 0x30), 4, 2);
    *(u16 *)(glyph + UI_NUMBER_SOURCE_RECT) = 0;
    *(u16 *)(glyph + UI_NUMBER_SOURCE_RECT + 2) = 0;
    *(u16 *)(glyph + UI_NUMBER_SOURCE_RECT + 4) = 7;
    *(u16 *)(glyph + UI_NUMBER_SOURCE_RECT + 6) = 8;
    *(u16 *)(glyph + UI_NUMBER_DEST_RECT + 4) = 7;
    *(u16 *)(glyph + UI_NUMBER_DEST_RECT + 6) = 8;
    *(u8 *)(glyph + 0x43) += 1;
    ((void (*)(u8 *, s32))(*(void **)(glyph + 0x10)))(glyph, 0x1b);
    ((void (*)(u8 *, s32))(*(void **)(glyph + 0x14)))(glyph, 2);
}

/* Configure the two 7-by-8 UI glyph quads in child slots four and five. */
void func_020baae0(u8 *parent) {
    u8 *widget;

    widget = func_020c9b24(*(void **)(parent + 0x30), 4, 2);
    *(u16 *)(widget + UI_NUMBER_SOURCE_RECT) = 0;
    *(u16 *)(widget + UI_NUMBER_SOURCE_RECT + 2) = 0;
    *(u16 *)(widget + UI_NUMBER_SOURCE_RECT + 4) = 7;
    *(u16 *)(widget + UI_NUMBER_SOURCE_RECT + 6) = 8;
    *(u16 *)(widget + UI_NUMBER_DEST_RECT + 4) = 7;
    *(u16 *)(widget + UI_NUMBER_DEST_RECT + 6) = 8;
    widget[0x43]++;
    (*(void (**)(u8 *, s32))(widget + 0x10))(widget, 0x8a);
    (*(void (**)(u8 *, s32))(widget + 0x14))(widget, 5);

    widget = func_020c9b24(*(void **)(parent + 0x30), 5, 1);
    *(u16 *)(widget + UI_NUMBER_SOURCE_RECT) = 0x46;
    *(u16 *)(widget + UI_NUMBER_SOURCE_RECT + 2) = 0;
    *(u16 *)(widget + UI_NUMBER_SOURCE_RECT + 4) = 7;
    *(u16 *)(widget + UI_NUMBER_SOURCE_RECT + 6) = 8;
    *(u16 *)(widget + UI_NUMBER_DEST_RECT + 4) = 7;
    *(u16 *)(widget + UI_NUMBER_DEST_RECT + 6) = 8;
    widget[0x43]++;
    (*(void (**)(u8 *, s32))(widget + 0x10))(widget, 0x7c);
    (*(void (**)(u8 *, s32))(widget + 0x14))(widget, 5);
}

s32 func_020baba8(u8 *screen) {
    /* Initialize the screen layout and install its empty refresh callback. */
    func_02110b94(screen);
    *(void **)(screen + UI_SCREEN_REFRESH_CALLBACK) = (void *)func_020babe8;
    return 0;
}

s32 func_020babc8(u8 *screen) {
    /* Initialize the alternate screen layout and install its empty refresh callback. */
    func_02110d94(screen);
    *(void **)(screen + UI_SCREEN_REFRESH_CALLBACK) = (void *)func_020babe8;
    return 0;
}

void func_020babe8(void) {
}

/* Refresh the detail text and the companion widget's entry ID. */
void func_020babec(u8 *row, u32 messageFile, u8 *entry) {
    u8 *widget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), UI_LIST_DETAIL_TEXT_CHILD);
    func_020c8640(widget, UI_LIST_DETAIL_TEXT_STYLE);
    func_020c83f4(widget, messageFile, *(u16 *)(entry + UI_LIST_ENTRY_TEXT_ID), 0);
    widget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), UI_LIST_DETAIL_ID_CHILD);
    if (entry != NULL) {
        func_020c738c(widget, 0, UI_WIDGET_FLAG_BIT0);
        *(u16 *)(widget + UI_LIST_DETAIL_WIDGET_TEXT_ID) = *(u16 *)(entry + UI_LIST_ENTRY_TEXT_ID);
    } else {
        func_020c738c(widget, 1, UI_WIDGET_FLAG_BIT0);
    }
}

void func_020bac70(u8 arg0) {
    data_021601f0 = arg0;
}

/* Run the menu screen between brightness fades, waiting for its completion flag. */
s32 func_020bac80(void) {
    data_02162868 = 1;
    data_0216bf84 = 0;
    func_0210968c(3, 16, 1);
    func_02108e54(0);
    func_02108e54(1);
    func_020bad3c();
    func_0210968c(3, 0, 30);
    func_02109790(3);
    for (;;) {
        u8 *controller = *(u8 **)((u8 *)&data_021601f0 + 4);
        if (*(u32 *)(controller + MENU_SCREEN_FLAGS) != 0) {
            break;
        }
        func_0210dc88();
    }
    func_0210968c(3, -16, 30);
    func_02109790(3);
    func_020baeb0();
    func_0210dc88();
    data_02162868 = 0;
    return 2;
}

extern void func_020a2c20(void);
extern void func_0210f6d4(void);
extern void func_020a31c8(s32);
extern void func_020eb180(s32,s32);
extern void func_020ec12c(void);
extern u8 *func_0210c594(u32,u32);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_020bafb4(void);
extern void func_020bafdc(void);
extern void func_020bafe8(void);
extern void func_020bb008(void);
extern u8 *func_020c4bd0(void);
extern u8 *func_020c4c00(void);
extern u8 *func_020c4c30(void);
extern u32 data_02155c3c;
extern u32 data_02162858, data_02162854;
extern u32 data_02162830,data_02162834,data_0216281c,data_02162820;
void func_020bad3c(void) {
    /* Create the menu controller, register both screen callbacks, and initialize its owned buffers. */
    u16 initialValue;
    u8 *controllerState = &data_021601f0;
#define MENU_CONTROLLER (*(u8 **)(controllerState + 4))
    if (MENU_CONTROLLER) return;
    func_020a2c20(); func_0210f6d4();
    data_02162858 = (u32)func_020bafb4; data_02162854 = (u32)func_020bafb4;
    func_020a31c8(20); func_020eb180(3, 1); func_020ec12c();
    MENU_CONTROLLER = func_0210c594(MENU_SCREEN_CONTROLLER_SIZE, data_02155c3c);
    *(u32 *)(MENU_CONTROLLER) = (u32)func_020bafdc;
    *(u32 *)(MENU_CONTROLLER + 4) = MENU_SCREEN_UPDATE_PRIORITY;
    func_0210d9e4(MENU_CONTROLLER);
    *(u32 *)(MENU_CONTROLLER + MENU_SCREEN_DRAW_MAIN) = (u32)func_020bafe8;
    *(u32 *)(MENU_CONTROLLER + 0x18) = MENU_SCREEN_DRAW_PRIORITY;
    func_0210db70(MENU_CONTROLLER + MENU_SCREEN_DRAW_MAIN);
    *(u32 *)(MENU_CONTROLLER + MENU_SCREEN_DRAW_SUB) = (u32)func_020bb008;
    *(u32 *)(MENU_CONTROLLER + 0x2c) = MENU_SCREEN_DRAW_PRIORITY;
    func_0210dbd0(MENU_CONTROLLER + MENU_SCREEN_DRAW_SUB);
    *(u8 **)(MENU_CONTROLLER + MENU_SCREEN_STATE) = func_020c4bd0();
    initialValue = *controllerState;
    *(u16 *)(*(u8 **)(MENU_CONTROLLER + MENU_SCREEN_STATE) + 0xc) = initialValue;
    *(u16 *)(*(u8 **)(MENU_CONTROLLER + MENU_SCREEN_STATE) + 6) = initialValue;
    *(u8 **)(MENU_CONTROLLER + MENU_SCREEN_FRAME) = func_020c4c00();
    *(u8 **)(MENU_CONTROLLER + MENU_SCREEN_MAIN_WORK) = func_020c4c30();
    *(u8 **)(MENU_CONTROLLER + MENU_SCREEN_SUB_WORK) = func_020c4c30();
    *(u32 *)(MENU_CONTROLLER + MENU_SCREEN_FLAGS) = 0;
    data_02162830 = 30; data_02162834 = 1; data_0216281c = 2; data_02162820 = 2;
#undef MENU_CONTROLLER
}

