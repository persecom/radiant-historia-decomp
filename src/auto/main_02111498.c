/* 45 functions from 0x02111498 to 0x0211242C (main), found by ds-decomp. */
#include "common.h"
#include "ui_list_selection.h"
#include "ui_screen_layout.h"

typedef struct {
    u8 pad[0x6c];
    void *field;
} MainSub_6C;

typedef struct {
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} Unk_02144c90_Item;

typedef struct {
    Unk_02144c90_Item items[2];
} Unk_02144c90;

extern const Unk_02144c90 data_02144c90;

extern void func_0210c5dc(void *);
extern s32 func_020c9490(void *);
extern void func_020c9940(void *);
extern void func_02111ccc(u8 *);
extern void *ui_child_list_get(void *, u32);
extern void ui_widget_layout_slices(void *);
extern void func_020c6d78(void *);
extern void *func_020c641c(s32);
extern void func_020c992c(void *);
extern void *func_0210c594(s32, u32);
extern void func_021167ac(void *, s32);
extern u32 data_02155c3c;
extern void func_020c9a04(void *);
extern u32 func_020c9c34(void *);
extern u8 *func_020c9b24(void *, u16, u8);
extern u16 func_020c94a8(void *);
extern void func_02111374(u8 *, u8 *);
extern void func_021118bc(u8 *);
extern u16 func_020c94a0(u8 *);
extern u8 *func_02111d7c(void *, u32);
extern s32 func_020c7408(u8 *);
extern void func_020c9bb8(void *);
extern void func_0211078c(void *);
extern void func_020c9940(void *);
extern void func_02111728(void *);
extern u16 func_02111d10(u8 *);
extern void func_020c98f8(void *);
extern u32 func_02111dbc(u8 *, u32);
extern void func_020c738c(u8 *, s32, s32);
extern void func_020c83f4(void *, u32, u16, s32);
extern void func_021115bc(u8 *, u16);
void func_02111498(u8 *row) {
    /* Refresh a list row's label, text resource and selected/disabled frame. */
    u8 *list = *(u8 **)(row + UI_LIST_ROW_OWNER);
    u32 textResource = 0;
    u8 *entry;
    u8 *style = list + UI_LIST_OWNER_STYLE;
    u32 disabledIndex = 0;
    u8 *labelWidget;
    u16 animationId;
    void *textWidget;
    u8 *extraWidget;

    entry = func_02111d7c(list, *(u16 *)(row + UI_LIST_ROW_ENTRY_ID));
    if (entry != NULL) {
        textResource = func_02111dbc(list, *(u16 *)(entry + UI_LIST_ENTRY_RESOURCE_INDEX));
    }

    labelWidget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 1);
    if (entry != NULL) {
        func_020c738c(labelWidget, 0, UI_WIDGET_FLAG_BIT0);
        *(u16 *)(labelWidget + UI_LIST_ROW_LABEL_ID) = *(u16 *)(entry + UI_LIST_ENTRY_TEXT_ID);
    } else {
        func_020c738c(labelWidget, 1, UI_WIDGET_FLAG_BIT0);
    }

    if (entry != NULL && (entry[UI_LIST_ENTRY_FLAGS] & UI_LIST_ENTRY_DISABLED)) {
        disabledIndex = 1;
    }

    if (*(u16 *)(row + UI_LIST_ROW_SELECTED) != 0) {
        animationId = ((u16 *)(style + UI_LIST_STYLE_SELECTED_FRAMES))[disabledIndex];
    } else {
        animationId = ((u16 *)(style + UI_LIST_STYLE_NORMAL_FRAMES))[disabledIndex];
    }
    func_021115bc(row, animationId);

    textWidget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 2);
    if (entry == NULL) {
        return;
    }

    extraWidget = ui_child_list_get(*(void **)(row + UI_LIST_ROW_CHILDREN), 3);
    func_020c83f4(textWidget, textResource, *(u16 *)(entry + UI_LIST_ENTRY_TEXT_ID), 0);
    func_020c738c(extraWidget, 1, UI_WIDGET_FLAG_BIT0);
}

void func_02111594(void) {
}

extern void func_020c7090(void *);
void func_02111598(void *arg0) {
    func_020c7090(ui_child_list_get(*(void **)((u8 *)arg0 + 0x30), 0));
}

void func_021115b0(u8 *arg0, u32 arg1) {
    *(u16 *)(arg0 + 0x3c) = (u8)arg1;
}

void func_021115bc(u8 *screen, u16 frameId) {
    /* Update the background frame and rebuild its slices when it changes. */
    int changed = 0;
    void *background = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), 0);
    changed |= (*(u16 *)((u8 *)background + UI_WIDGET_FRAME_ID) != frameId);
    *(u16 *)((u8 *)background + UI_WIDGET_FRAME_ID) = frameId;
    if (changed) {
        ui_widget_layout_slices(background);
    }
}

/* Change a child widget's frame and rebuild its slices only when the frame changes. */
void func_021115f8(u8 *screen, u32 childIndex, u16 frameId) {
    void *child = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), childIndex);
    int changed = 0;
    changed |= (*(u16 *)((u8 *)child + UI_WIDGET_FRAME_ID) != frameId);
    *(u16 *)((u8 *)child + UI_WIDGET_FRAME_ID) = frameId;
    if (changed) {
        ui_widget_layout_slices(child);
    }
}

u32 func_02111630(u32 *arg) {
    return arg[0x10];
}

void func_02111638(u8 *arg0) {
    *(u32 *)(arg0 + 0x40) = 1;
    arg0[0x44] = 4;
}

/* Advance the row's confirmation pulse countdown and clear it when it expires. */
void func_0211164c(u8 *row) {
    if (*(u32 *)(row + UI_LIST_ROW_PULSE_ACTIVE) == 0) {
        return;
    }
    row[UI_LIST_ROW_PULSE_COUNTDOWN] -= 1;
    if (row[UI_LIST_ROW_PULSE_COUNTDOWN] == 0) {
        *(u32 *)(row + UI_LIST_ROW_PULSE_ACTIVE) = 0;
    }
}

/* Initialize the list's child containers, scroll widget, entry list and row type. */
s32 func_02111674(u8 *list) {
    func_020c6d78(list);
    if (*(void **)(list + UI_LIST_CHILDREN) == NULL) {
        void *children = func_0210c594(UI_LIST_CHILD_CONTAINER_BYTES, data_02155c3c);
        *(void **)(list + UI_LIST_CHILDREN) = children;
        func_020c992c(children);
    }
    if (*(void **)(list + UI_LIST_SCROLL_WIDGET) == NULL) {
        void *scrollWidget = func_020c641c(UI_LIST_SCROLL_WIDGET_TYPE);
        *(void **)(list + UI_LIST_SCROLL_WIDGET) = scrollWidget;
        ((void (*)(void *))*(void **)scrollWidget)(scrollWidget);
    }
    if (*(void **)(list + UI_LIST_VISIBLE_ROWS) == NULL) {
        void *visibleRows = func_0210c594(UI_LIST_CHILD_CONTAINER_BYTES, data_02155c3c);
        *(void **)(list + UI_LIST_VISIBLE_ROWS) = visibleRows;
        func_020c992c(visibleRows);
    }
    list[UI_LIST_ROW_WIDGET_TYPE] = UI_LIST_DEFAULT_ROW_WIDGET_TYPE;
    func_021167ac(list + UI_LIST_ENTRIES, UI_LIST_ENTRY_LINK_OFFSET);
    return 0;
}

void func_02111708(void *list) {
    /* Destroy the list and release its allocation. */
    func_02111728(list);
    if (list != NULL) {
        func_0210c5dc(list);
    }
}

/* Destroy the list's child containers and scroll widget, then free its entries. */
void func_02111728(void *listObject) {
    u8 *list = (u8 *)listObject;
    if (*(void **)(list + UI_LIST_CHILDREN) != NULL) {
        func_020c9940(*(void **)(list + UI_LIST_CHILDREN));
        if (*(void **)(list + UI_LIST_CHILDREN) != NULL) {
            func_0210c5dc(*(void **)(list + UI_LIST_CHILDREN));
            *(void **)(list + UI_LIST_CHILDREN) = NULL;
        }
        *(void **)(list + UI_LIST_CHILDREN) = NULL;
    }
    if (*(u8 **)(list + UI_LIST_SCROLL_WIDGET) != NULL) {
        (*(void (**)(void *))(*(u8 **)(list + UI_LIST_SCROLL_WIDGET) + 4))(*(void **)(list + UI_LIST_SCROLL_WIDGET));
    }
    if (*(void **)(list + UI_LIST_VISIBLE_ROWS) != NULL) {
        func_020c9940(*(void **)(list + UI_LIST_VISIBLE_ROWS));
        if (*(void **)(list + UI_LIST_VISIBLE_ROWS) != NULL) {
            func_0210c5dc(*(void **)(list + UI_LIST_VISIBLE_ROWS));
            *(void **)(list + UI_LIST_VISIBLE_ROWS) = NULL;
        }
        *(void **)(list + UI_LIST_VISIBLE_ROWS) = NULL;
    }
    func_02111ccc(list);
}

extern void func_020c9b64(void *);
extern void func_02111ad8(u8 *);
extern void func_02111bf0(u8 *);
extern void func_02111ff0(u8 *);
/* Draw the list's child containers and scroll widget. */
s32 func_021117b0(u8 *list) {
    func_020c9b64(*(void **)(list + UI_LIST_CHILDREN));
    func_020c9b64(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    (*(void (**)(void *))(*(u8 **)(list + UI_LIST_SCROLL_WIDGET) + UI_LIST_SCROLL_DRAW_METHOD))(*(void **)(list + UI_LIST_SCROLL_WIDGET));
    return 0;
}

/* Update scrolling and row selection, then refresh rows when the scroll state changes. */
s32 func_021117dc(u8 *list) {
    list[UI_LIST_CONFIRMED] = 0;
    (*(void (**)(void *))(*(u8 **)(list + UI_LIST_SCROLL_WIDGET) + UI_LIST_SCROLL_UPDATE_METHOD))(*(void **)(list + UI_LIST_SCROLL_WIDGET));
    func_02111ad8(list);
    func_02111bf0(list);
    if (func_020c9490(*(void **)(list + UI_LIST_SCROLL_WIDGET)) != 0) {
        func_02111ff0(list);
    }
    return 0;
}

/* Create missing visible rows, assign their scrolled entry indices, and position them. */
void func_02111828(u8 *list) {
    u16 rowIndex;
    u32 rowCount;
    func_020c9a04(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    rowCount = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    for (rowIndex = 0; rowIndex < rowCount; rowIndex++) {
        if (ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), rowIndex) == NULL) {
            u8 *row = func_020c9b24(*(void **)(list + UI_LIST_VISIBLE_ROWS), rowIndex, list[UI_LIST_ROW_WIDGET_TYPE]);
            *(u16 *)(row + UI_LIST_ROW_ENTRY_ID) = rowIndex + func_020c94a8(*(void **)(list + UI_LIST_SCROLL_WIDGET));
            func_02111374(row, list);
            ((void (*)(u8 *))*(void **)(row + UI_LIST_ROW_REFRESH_METHOD))(row);
        }
    }
    func_021118bc(list);
}

/* Position visible list rows at a common x coordinate with 19-pixel spacing. */
void func_021118bc(u8 *list) {
    u16 rowIndex;
    u32 rowCount = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    for (rowIndex = 0; rowIndex < rowCount; rowIndex++) {
        u8 *row = ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), rowIndex);
        ((void (*)(u8 *, s16))*(void **)(row + UI_CHILD_SET_X))(row, *(s16 *)(list + UI_LIST_POSITION_X));
        ((void (*)(u8 *, s16))*(void **)(row + UI_CHILD_SET_Y))(row, (s16)(rowIndex * 0x13 + *(s16 *)(list + UI_LIST_POSITION_Y)));
    }
}

/* Move the visible rows and scroll widget while preserving their offsets from the list origin. */
void func_0211192c(u8 *list, s32 newX, s32 newY) {
    s16 childX;
    s16 childY;
    u32 childCount = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    u16 childIndex;
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), childIndex);
        childX = newX + (*(s16 *)(child + UI_PANEL_DECORATION_X) - *(s16 *)(list + UI_LIST_POSITION_X));
        childY = newY + (*(s16 *)(child + UI_PANEL_DECORATION_Y) - *(s16 *)(list + UI_LIST_POSITION_Y));
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, childX);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, childY);
    }
    {
        u8 *child = *(u8 **)(list + UI_LIST_SCROLL_WIDGET);
        childX = newX + (*(s16 *)(child + UI_PANEL_DECORATION_X) - *(s16 *)(list + UI_LIST_POSITION_X));
        childY = newY + (*(s16 *)(child + UI_PANEL_DECORATION_Y) - *(s16 *)(list + UI_LIST_POSITION_Y));
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, childX);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, childY);
    }
    *(s16 *)(list + UI_LIST_POSITION_X) = newX;
    *(s16 *)(list + UI_LIST_POSITION_Y) = newY;
}

extern void func_0211192c(u8 *, s32, s32);
void func_02111a18(u8 *arg0, s32 arg1) {
    func_0211192c(arg0, arg1, *(s16 *)(arg0 + 0x46));
}

extern void func_020c9940(void *);
extern void func_02111ccc(u8 *);
void func_02111a28(u8 *arg0, s32 arg1) {
    func_0211192c(arg0, *(s16 *)(arg0 + 0x44), arg1);
}

/* Change list depth while preserving each visible row and scroll widget's depth offset. */
void func_02111a3c(u8 *list, u8 depth) {
    u32 rowCount = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    u16 rowIndex;
    u8 *child;

    for (rowIndex = 0; rowIndex < rowCount; rowIndex++) {
        child = ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), rowIndex);
        ((void (*)(u8 *, u8))*(void **)(child + UI_LIST_CHILD_SET_DEPTH))(child, (u8)(depth + (child[UI_LIST_CHILD_DEPTH] - list[UI_LIST_DEPTH])));
    }
    child = *(u8 **)(list + UI_LIST_SCROLL_WIDGET);
    ((void (*)(u8 *, u8))*(void **)(child + UI_LIST_CHILD_SET_DEPTH))(child, (u8)(depth + (child[UI_LIST_CHILD_DEPTH] - list[UI_LIST_DEPTH])));
    list[UI_LIST_DEPTH] = depth;
}

void func_02111ac0(u8 *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    *(u16 *)(arg0 + 0x4e) = arg1;
    *(u16 *)(arg0 + 0x50) = arg3;
    *(u16 *)(arg0 + 0x4a) = arg2;
    *(u16 *)(arg0 + 0x4c) = arg4;
}

extern s32 func_020c73d8(void *);
extern void func_020c93f4(void *, u32);
extern s32 func_020c9488(void *);
/* Update selection from active rows and pulse the newly selected visible row. */
void func_02111ad8(u8 *list) {
    u32 visibleCount = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    s16 selectedIndex = func_020c94a0(*(void **)(list + UI_LIST_SCROLL_WIDGET));
    u16 rowIndex;
    for (rowIndex = 0; rowIndex < visibleCount; rowIndex++) {
        u8 *row = ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), rowIndex);
        if (((s32 (*)(void *))*(void **)(row + UI_LIST_ROW_UPDATE))(row) == 0 && func_020c73d8(row)) {
            if (selectedIndex == *(u16 *)(row + UI_LIST_ROW_INDEX)) list[UI_LIST_CONFIRMED] = 1;
            else func_020c93f4(*(void **)(list + UI_LIST_SCROLL_WIDGET), *(u16 *)(row + UI_LIST_ROW_INDEX));
        }
    }
    if (func_020c9488(*(void **)(list + UI_LIST_SCROLL_WIDGET))) {
        s16 visibleIndex = func_020c94a0(*(void **)(list + UI_LIST_SCROLL_WIDGET)) - ui_scroll_get_first_visible(*(void **)(list + UI_LIST_SCROLL_WIDGET));
        if ((s32)visibleCount <= visibleIndex) func_02111598(ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), (u16)(visibleCount - 1)));
        else if (visibleIndex < 0) func_02111598(ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), 0));
        else func_02111598(ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), (u16)visibleIndex));
    }
}

extern void func_0211164c(u8 *);
extern void func_020c738c(u8 *, s32, s32);
/* Refresh visible row indices, visibility, selection and pulse state. */
void func_02111bf0(u8 *list) {
    u8 *row;
    u32 visibleCount = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    u16 entryCount = func_02111d10(list);
    u16 rowIndex;
    for (rowIndex = 0; rowIndex < visibleCount; rowIndex++) {
        u16 entryIndex;
        row = ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), rowIndex);
        entryIndex = rowIndex + func_020c94a8(*(void **)(list + UI_LIST_SCROLL_WIDGET));
        if (func_02111630((u32 *)row) != 0) {
            ((void (*)(u8 *, s32, s32))(*(void **)(row + 0x24)))(row, 1, 1);
        } else {
            ((void (*)(u8 *, s32, s32))(*(void **)(row + 0x24)))(row, 0, 0);
        }
        func_0211164c(row);
        *(u16 *)(row + UI_LIST_ROW_INDEX) = entryIndex;
        func_020c738c(row, entryIndex < entryCount ? 0 : 1, UI_WIDGET_FLAG_BIT0);
        func_021115b0(row, entryIndex == func_020c94a0(*(u8 **)(list + UI_LIST_SCROLL_WIDGET)) ? 1 : 0);
    }
}

void func_02111ccc(u8 *list) {
    /* Unlink and free every entry owned by the list. */
    u8 *entry = *(u8 **)(list + UI_LIST_ENTRIES);
    while (entry != NULL) {
        u8 *nextEntry = *(u8 **)(entry + UI_LIST_ENTRY_LINK_OFFSET + INTRUSIVE_LINK_NEXT);
        linked_list_remove(list + UI_LIST_ENTRIES, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
        entry = nextEntry;
    }
}

/* Count the entries in the scrollable list. */
u16 func_02111d10(u8 *list) {
    u16 count = 0;
    u8 *entry = *(u8 **)(list + UI_LIST_ENTRIES);
    if (entry == NULL) {
        return 0;
    }
    do {
        count++;
        entry = *(u8 **)(entry + UI_LIST_ENTRY_LINK_OFFSET + INTRUSIVE_LINK_NEXT);
    } while (entry != NULL);
    return count;
}

void *func_02111d3c(u8 *list) {
    /* Append a cleared list entry whose identifier is the current entry count. */
    u16 entryIndex = func_02111d10(list);
    u16 *entry = func_0210c594(UI_LIST_ENTRY_BYTES, data_02155c3c);
    *entry = entryIndex;
    func_021167f0(list + UI_LIST_ENTRIES, entry);
    return entry;
}

/* Find a list entry by its identifier, or return NULL. */
u8 *func_02111d7c(void *list, u32 entryId) {
    u8 *entry = *(u8 **)((u8 *)list + UI_LIST_ENTRIES);
    if (entry != NULL) {
        do {
            if (*(u16 *)entry == entryId) {
                return entry;
            }
            entry = *(u8 **)(entry + UI_LIST_ENTRY_NEXT);
        } while (entry != NULL);
    }
    return NULL;
}

s32 func_02111da8(u8 *arg0) {
    return *(s32 *)(arg0 + 0x38);
}

void func_02111db0(u8 *arg0, u32 arg1, u32 arg2) {
    *(u32 *)(arg0 + 0x78 + (arg2 << 2)) = arg1;
}

u32 func_02111dbc(u8 *arg0, u32 arg1) {
    return *(u32 *)(arg0 + 0x78 + (arg1 << 2));
}

extern s32 func_02022068(u32);
/* Rebuild the inventory rows, keeping a separate row for each equipment copy. */
void func_02111dc8(u8 *list, u32 categoryMask) {
    func_02111ccc(list);
    if (categoryMask & 1) {
        u16 itemId;
        for (itemId = 1; itemId < 51; itemId++) {
            s32 count = func_02022068(itemId);
            if (count) {
                u8 *entry = func_02111d3c(list);
                *(u16 *)(entry + 2) = itemId;
                *(s32 *)(entry + 8) = count;
                *(u16 *)(entry + 4) = 0;
            }
        }
    }
    if (categoryMask & 2) {
        u16 copyIndex; s32 count; u16 itemId;
        for (itemId = 301; itemId < 425; itemId++) {
            count = func_02022068(itemId);
            if (count) {
                for (copyIndex = 0; copyIndex < count; copyIndex++) {
                    u8 *entry = func_02111d3c(list);
                    *(u16 *)(entry + 2) = itemId;
                    *(s32 *)(entry + 8) = 1;
                    *(u16 *)(entry + 4) = 1;
                    entry[6] |= 4;
                }
            }
        }
    }
    if (categoryMask & 4) {
        s32 count; u16 itemId; u16 copyIndex;
        for (itemId = 520; itemId < 620; itemId++) {
            count = func_02022068(itemId);
            if (count) {
                for (copyIndex = 0; copyIndex < count; copyIndex++) {
                    u8 *entry = func_02111d3c(list);
                    *(u16 *)(entry + 2) = itemId;
                    *(s32 *)(entry + 8) = 1;
                    *(u16 *)(entry + 4) = 2;
                    entry[6] |= 4;
                }
            }
        }
    }
    if (categoryMask & 8) {
        s32 count; u16 itemId; u16 copyIndex;
        for (itemId = 701; itemId < 798; itemId++) {
            count = func_02022068(itemId);
            if (count) {
                for (copyIndex = 0; copyIndex < count; copyIndex++) {
                    u8 *entry = func_02111d3c(list);
                    *(u16 *)(entry + 2) = itemId;
                    *(s32 *)(entry + 8) = 1;
                    *(u16 *)(entry + 4) = 3;
                    entry[6] |= 4;
                }
            }
        }
    }
    if (categoryMask & 16) {
        u16 itemId;
        for (itemId = 201; itemId < 271; itemId++) {
            s32 count = func_02022068(itemId);
            if (count) {
                u8 *entry = func_02111d3c(list);
                *(u16 *)(entry + 2) = itemId;
                *(s32 *)(entry + 8) = count;
                *(u16 *)(entry + 4) = 4;
            }
        }
    }
    *(u16 *)(list + 0x70) = categoryMask;
    func_02111ff0(list);
}

void func_02111ff0(u8 *list) {
    /* Invoke the refresh callback on every visible list row. */
    u32 rowCount = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    u16 rowIndex;
    for (rowIndex = 0; rowIndex < rowCount; rowIndex++) {
        u8 *row = ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), rowIndex);
        ((void (*)(u8 *))(*(void **)(row + UI_SCREEN_REFRESH_CALLBACK)))(row);
    }
}

void func_02112038(MainSub_6C *arg0) {
    func_020c9490(arg0->field);
}

/* Look up the list entry for the scroll widget's current selection. */
void func_02112048(u8 *list) {
    func_02111d7c(list, func_020c94a0(*(u8 **)(list + UI_LIST_SCROLL_WIDGET)));
}

void func_02112068(u8 *list) {
    /* Refresh the scrollbar's total and visible item counts and thumb position. */
    u8 *scrollbar = *(u8 **)(list + UI_LIST_SCROLL_WIDGET);
    *(u16 *)(scrollbar + UI_SCROLL_ITEM_COUNT) = func_02111d10(list);
    *(u16 *)(scrollbar + UI_SCROLL_VISIBLE_COUNT) = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    func_020c98f8(*(void **)(list + UI_LIST_SCROLL_WIDGET));
}

extern void func_020c8ee4(void *);
void func_02112094(MainSub_6C *arg0) {
    func_020c8ee4(arg0->field);
}

u8 func_021120a4(u8 *arg) {
    return arg[0x75];
}

void func_021120ac(u8 *list) {
    /* Start the confirmation flash on the visible row matching the selected index. */
    u32 rowCount = func_020c9c34(*(void **)(list + UI_LIST_VISIBLE_ROWS));
    s16 selectedIndex = (s16)func_020c94a0(*(u8 **)(list + UI_LIST_SCROLL_WIDGET));
    u16 rowIndex;
    for (rowIndex = 0; rowIndex < rowCount; rowIndex++) {
        u8 *row = ui_child_list_get(*(void **)(list + UI_LIST_VISIBLE_ROWS), rowIndex);
        if (selectedIndex == *(u16 *)(row + UI_LIST_ROW_INDEX)) {
            func_02111638(row);
        }
    }
}

/* Initialize the extended list's child container and default styled panel. */
s32 func_02112110(u8 *list) {
    func_02111674(list);
    if (*(void **)(list + UI_LIST_PANEL_CHILDREN) == NULL) {
        void *children = func_0210c594(UI_LIST_CHILD_CONTAINER_BYTES, data_02155c3c);
        *(void **)(list + UI_LIST_PANEL_CHILDREN) = children;
        func_020c992c(children);
    }
    if (*(void **)(list + UI_LIST_PANEL_WIDGET) == NULL) {
        void *panel = func_020c641c(UI_LIST_PANEL_WIDGET_TYPE);
        *(void **)(list + UI_LIST_PANEL_WIDGET) = panel;
        ((void (*)(void *))*(void **)panel)(panel);
        ((void (*)(void *, s32))*(void **)(panel + 0x10))(panel, UI_LIST_PANEL_STYLE_X);
        ((void (*)(void *, s32))*(void **)(panel + 0x14))(panel, UI_LIST_PANEL_STYLE_Y);
    }
    func_0211078c(*(void **)(list + UI_LIST_PANEL_WIDGET));
    return 0;
}

extern s32 func_021121b8(u8 *);
void func_02112198(void *panel) {
    /* Destroy the list panel's contents and free its storage. */
    func_021121b8(panel);
    if (panel != NULL) {
        func_0210c5dc(panel);
    }
}

s32 func_021121b8(u8 *list) {
    /* Release the base list, the extended panel's child container, and its widget. */
    func_02111728(list);
    if (*(void **)(list + UI_LIST_PANEL_CHILDREN) != NULL) {
        func_020c9940(*(void **)(list + UI_LIST_PANEL_CHILDREN));
        if (*(void **)(list + UI_LIST_PANEL_CHILDREN) != NULL) {
            func_0210c5dc(*(void **)(list + UI_LIST_PANEL_CHILDREN));
            *(void **)(list + UI_LIST_PANEL_CHILDREN) = NULL;
        }
        *(void **)(list + UI_LIST_PANEL_CHILDREN) = NULL;
    }
    void *panelWidget = *(void **)(list + UI_LIST_PANEL_WIDGET);
    if (panelWidget == NULL) {
        return (s32)panelWidget;
    }
    ((void (*)(void *))*(void **)(panelWidget + 4))(panelWidget);
    *(void **)(list + UI_LIST_PANEL_WIDGET) = NULL;
    return 0;
}

extern s32 func_021117b0(u8 *);
extern u16 func_02111d10(u8 *);
extern void func_020c98f8(void *);
/* Draw the base list, its extra children, and its styled panel widget. */
s32 func_02112214(u8 *list) {
    func_021117b0(list);
    func_020c9b64(*(void **)(list + UI_LIST_PANEL_CHILDREN));
    (*(void (**)(void *))(*(u8 **)(list + UI_LIST_PANEL_WIDGET) + UI_LIST_PANEL_DRAW_METHOD))(*(void **)(list + UI_LIST_PANEL_WIDGET));
    return 0;
}

s32 func_0211223c(u8 *list) {
    /* Update the extended list and its panel unless widget flag 4 suppresses updates. */
    if (func_020c7408(list)) {
        return 1;
    }
    func_021117dc(list);
    func_020c9bb8(*(void **)(list + UI_LIST_PANEL_CHILDREN));
    u8 *panel = *(u8 **)(list + UI_LIST_PANEL_WIDGET);
    ((void (*)(u8 *))*(void **)(panel + UI_LIST_PANEL_UPDATE_METHOD))(panel);
    return 0;
}

extern void func_020c7894(void *, u8);
/* Create and position the list panel's two configured decoration widgets. */
void func_02112278(u8 *panel) {
    Unk_02144c90 decorationLayout = data_02144c90;
    u16 decorationIndex;

    ((void (*)(void *, s32))func_020c9a04)(*(void **)(panel + 0x8c), 6);
    for (decorationIndex = 0; decorationIndex < 2; decorationIndex++) {
        Unk_02144c90_Item *layout = &decorationLayout.items[decorationIndex];
        s16 widgetType = layout->f02;
        u8 *widget = func_020c9b24(*(void **)(panel + 0x8c), layout->f00, (u8)widgetType);
        *(s16 *)(widget + 0x32) = layout->f04;
        *(s16 *)(widget + 0x34) = layout->f06;
        *(s16 *)(widget + 0x36) = layout->f08;
        *(s16 *)(widget + 0x38) = layout->f0a;
        *(s16 *)(widget + 0x3e) = layout->f10;
        *(s16 *)(widget + 0x40) = layout->f12;
        widget[0x43] += (u8)layout->f16;
        ((void (*)(void *, s16))(*(void **)(widget + 0x10)))(widget, layout->f0c);
        ((void (*)(void *, s16))(*(void **)(widget + 0x14)))(widget, layout->f0e);
        if (widgetType == 5) {
            func_020c7894(widget, (u8)layout->f14);
        }
    }
    func_0211192c(panel, 0xb, 0x1d);
}

void func_02112388(u8 *panel, u16 *styleValues) {
    /* Apply the two child styles and refresh their sliced geometry. */
    UiListChildStyleBinding bindings[2] = {
        { 0, 0, 1 },
        { 1, 1, 1 },
    };
    u16 bindingIndex;
    for (bindingIndex = 0; bindingIndex < 2; bindingIndex++) {
        u8 *child = ui_child_list_get(*(void **)(panel + UI_PANEL_CHILDREN), bindings[bindingIndex].childIndex);
        *(u16 *)(child + UI_LIST_VALUE_WIDGET_STYLE) = styleValues[bindings[bindingIndex].valueIndex];
        if (bindings[bindingIndex].relayoutSlices == 1) {
            ui_widget_layout_slices(child);
        }
    }
}

