/* 33 functions from 0x0211242C to 0x021133F8 (main), found by ds-decomp. */
#include "common.h"
#include "ui_screen_layout.h"
typedef struct { u16 id; s16 x,y; } InitPosition_021128fc;
typedef struct { InitPosition_021128fc entries[9]; } InitPositions_021128fc;
extern const InitPositions_021128fc data_02144cc0;
extern void func_020c87a4(void *);
typedef struct { s16 v[9]; } InitNine;
typedef struct { s16 v[6]; } InitSix;
typedef struct { u32 v[2]; } InitPair;
extern const InitNine data_02144d0c;
extern const InitSix data_02144d00;
extern InitPair data_02155ca0;
extern void func_020c6d78(void *);
extern void func_020c992c(void *);
extern void func_020c9a04(void *,s32);
extern void func_020c7894(void *,u8);
extern void func_020c8344(void *,s32,s32);
extern void func_020c83b0(void *,u32);
extern void func_020c83d0(void *,s32,s32);
extern void func_020c8640(void *,s32);
extern u8 *func_020c9b24(void *, s32, s32);
extern void func_020c738c(void *, u32, s32);
extern u8 data_02155d6c[24];

extern void func_0211242c(void *, s32, s32);
extern u32 func_020c9c34(void *);
extern u8 *ui_child_list_get(void *, u16);
extern void func_02111a3c(void *, u8);
extern void func_02112dcc(void *, s32, s32);
extern void ui_widget_layout_slices(void *);
extern void func_020c94c8(void *, u16, u16);
extern void func_02110b94(void *);
extern void func_02112724(u8 *);
extern void func_0211137c(void *);
extern u8 *func_02111d7c(void *, u16);
extern u32 func_02113624(void *);
extern u32 func_0211361c(void *);
extern void func_021127fc(u8 *);
extern u8 *func_020c9b24(void *, s32, s32);
extern const u16 data_02144cfc[2];
extern const u16 data_02144cf8[2];
extern u32 func_020c73b8(void *);
extern void func_020c738c(void *, u32, s32);
extern u32 data_02155c3c;
extern u32 data_0216bf88;
extern u32 func_0210c594(s32, u32);
extern void func_021167ac(void *, s32);
extern void linked_list_remove(void *, void *);
extern void func_02112ed8(void);
extern void func_02112f14(void);
extern void func_0210c5dc(void *);
typedef struct UnkFuncTable20 {
    void (*fn[5])(void);
} UnkFuncTable20;
extern UnkFuncTable20 data_02155d1c;

extern void func_02112110(void);
void func_0211192c(u8 *, s32, s32);
/* Move the panel and its child widgets while preserving their relative positions. */
void func_0211242c(void *panelArg, s32 originX, s32 originY) {
    u8 *panel = panelArg;
    s16 x, y;
    u32 childCount = func_020c9c34(*(void **)(panel + UI_PANEL_CHILDREN));
    u16 childIndex;
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(panel + UI_PANEL_CHILDREN), childIndex);
        if (child) {
            x = originX + (*(s16 *)(child + UI_PANEL_CHILD_X) - *(s16 *)(panel + UI_PANEL_ORIGIN_X));
            y = originY + (*(s16 *)(child + UI_PANEL_CHILD_Y) - *(s16 *)(panel + UI_PANEL_ORIGIN_Y));
            ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, x);
            ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, y);
        }
    }
    {
        u8 *decoration = *(u8 **)(panel + UI_PANEL_DECORATION);
        s16 x, y;
        x = originX + (*(s16 *)(decoration + UI_PANEL_DECORATION_X) - *(s16 *)(panel + UI_PANEL_ORIGIN_X));
        y = originY + (*(s16 *)(decoration + UI_PANEL_DECORATION_Y) - *(s16 *)(panel + UI_PANEL_ORIGIN_Y));
        ((void (*)(u8 *, s32))(*(void **)(decoration + UI_CHILD_SET_X)))(decoration, x);
        ((void (*)(u8 *, s32))(*(void **)(decoration + UI_CHILD_SET_Y)))(decoration, y);
    }
    x = originX + (*(s16 *)(panel + UI_PANEL_BASE_X) - *(s16 *)(panel + UI_PANEL_ORIGIN_X));
    y = originY + (*(s16 *)(panel + UI_PANEL_BASE_Y) - *(s16 *)(panel + UI_PANEL_ORIGIN_Y));
    *(s16 *)(panel + UI_PANEL_ORIGIN_X) = originX;
    *(s16 *)(panel + UI_PANEL_ORIGIN_Y) = originY;
    func_0211192c(panel, x, y);
}

void func_02112554(u8 *arg0, s32 arg1) {
    func_0211242c(arg0, arg1, *(s16 *)(arg0 + 0x96));
}

void func_02112564(u8 *arg0, s32 arg1) {
    func_0211242c(arg0, *(s16 *)(arg0 + 0x94), arg1);
}

/* Change the panel depth while preserving its children's relative draw order. */
void func_02112578(u8 *panel, u8 depth) {
    u32 childCount = func_020c9c34(*(void **)(panel + UI_PANEL_CHILDREN));
    u16 childIndex;
    u8 *child;
    u8 baseDepth;

    for (childIndex = 0; childIndex < childCount; childIndex++) {
        child = ui_child_list_get(*(void **)(panel + UI_PANEL_CHILDREN), childIndex);
        if (child != NULL) {
            ((void (*)(u8 *, u8))(*(void **)(child + UI_DEPTH_CHILD_SET_DEPTH)))(child, depth + (child[UI_PANEL_CHILD_DEPTH] - panel[UI_PANEL_ORIGIN_DEPTH]));
        }
    }
    child = *(u8 **)(panel + UI_PANEL_DECORATION);
    ((void (*)(u8 *, u8))(*(void **)(child + UI_DEPTH_CHILD_SET_DEPTH)))(child, depth + (child[UI_PANEL_DECORATION_DEPTH] - panel[UI_PANEL_ORIGIN_DEPTH]));
    baseDepth = depth + (panel[UI_PANEL_BASE_DEPTH] - panel[UI_PANEL_ORIGIN_DEPTH]);
    panel[UI_PANEL_ORIGIN_DEPTH] = depth;
    func_02111a3c(panel, baseDepth);
}

u16 func_02112620(u8 *arg0) {
    return *(u16 *)(arg0 + 0x9a);
}

void func_02112628(u8 *panel, u16 childIndex, u16 width, u16 height) {
    /* Resize a panel child, relayout slices, and update the inset scroll viewport. */
    u8 *child = ui_child_list_get(*(void **)(panel + UI_PANEL_RESIZE_CHILDREN), childIndex);
    *(u16 *)(child + UI_PANEL_WIDGET_WIDTH) = width;
    *(u16 *)(child + UI_PANEL_WIDGET_HEIGHT) = height;
    if (((s32 (*)(u8 *))(*(void **)(child + UI_DEPTH_CHILD_GET_KIND)))(child) == UI_PANEL_SLICE_WIDGET_KIND) {
        ui_widget_layout_slices(child);
    }
    func_020c94c8(*(void **)(panel + UI_PANEL_SCROLL_VIEWPORT), (u16)(width - UI_PANEL_VIEWPORT_INSET), (u16)(height - UI_PANEL_VIEWPORT_INSET));
}

void *func_02112688(u8 *arg0) {
    return *(void **)(arg0 + 0x90);
}

/* Initialize a value row, install its callbacks, widen its frames, and position its label. */
s32 func_02112690(u8 *row) {
    u8 *widget;
    func_02110b94(row);
    *(void **)(row + UI_SCREEN_REFRESH_CALLBACK) = (void *)func_02112724;
    *(void **)(row + UI_SCREEN_SECONDARY_CALLBACK) = (void *)func_021127fc;
    widget = ui_child_list_get(*(void **)(row + UI_SCREEN_CHILDREN), UI_VALUE_ROW_FRAME_FIRST);
    *(u16 *)(widget + UI_VALUE_ROW_WIDGET_WIDTH) = UI_VALUE_ROW_FRAME_WIDTH;
    widget = ui_child_list_get(*(void **)(row + UI_SCREEN_CHILDREN), UI_VALUE_ROW_FRAME_SECOND);
    *(u16 *)(widget + UI_VALUE_ROW_WIDGET_WIDTH) = UI_VALUE_ROW_FRAME_WIDTH;
    widget = ui_child_list_get(*(void **)(row + UI_SCREEN_CHILDREN), UI_VALUE_ROW_LABEL);
    ((void (*)(u8 *, s32))(*(void **)(widget + UI_CHILD_SET_X)))(widget, UI_VALUE_ROW_LABEL_X);
    return 0;
}

void func_021126fc(u8 *row, u32 value) {
    /* Set the value row's numeric widget and request its refresh. */
    u8 *valueWidget = func_020c9b24(*(void **)(row + UI_SCREEN_CHILDREN), 4, 2);
    *(u32 *)(valueWidget + 0x4c) = value;
    valueWidget[0x50] = 1;
}

void *func_02112f88(u16);
/* Refresh the selected entry's value widgets and choose their active or inactive style. */
void func_02112724(u8 *screen) {
    u8 *style;
    u8 *screenData = *(u8 **)(screen + UI_LIST_ROW_OWNER);
    s32 styleIndex = 0;
    u8 *entry, *widget;
    style = screenData + UI_LIST_OWNER_STYLE;
    func_0211137c(screen);
    entry = func_02111d7c(*(void **)(screen + UI_LIST_ROW_OWNER), *(u16 *)(screen + UI_LIST_ROW_ENTRY_ID));
    if (entry != NULL && (entry[UI_LIST_ENTRY_FLAGS] & UI_LIST_ENTRY_DISABLED)) styleIndex = 1;
    widget = ui_child_list_get(*(void **)(screen + UI_LIST_ROW_CHILDREN), 4);
    if (*(u16 *)(screen + UI_LIST_ROW_SELECTED)) *(u16 *)(widget + 0x30) = ((u16 *)(style + 0x26))[styleIndex];
    else *(u16 *)(widget + 0x30) = ((u16 *)(style + 0x22))[styleIndex];
    widget = ui_child_list_get(*(void **)(screen + UI_LIST_ROW_CHILDREN), 5);
    if (*(u16 *)(screen + UI_LIST_ROW_SELECTED)) *(u16 *)(widget + 0x30) = ((u16 *)(style + 0x26))[styleIndex];
    else *(u16 *)(widget + 0x30) = ((u16 *)(style + 0x22))[styleIndex];
    if (entry != NULL) {
        void *valueRecord = func_02112f88(*(u16 *)(entry + UI_LIST_ENTRY_TEXT_ID));
        if (valueRecord != NULL) {
            u32 displayValue;
            if (func_02112620(screenData) & 1) displayValue = func_02113624(valueRecord);
            else displayValue = func_0211361c(valueRecord);
            func_021126fc(screen, displayValue);
        } else func_021126fc(screen, 0);
    }
}

/* Configure the two 8-by-10 UI glyph quads in child slots four and five. */
void func_021127fc(u8 *parent) {
 u8 *widget;
 s32 widgetType=2, zero=0, glyphWidth=8, glyphHeight=10;
 widget=func_020c9b24(*(void **)(parent+0x30),4,widgetType);
 *(u16 *)(widget+UI_NUMBER_SOURCE_RECT)=zero;
 *(u16 *)(widget+UI_NUMBER_SOURCE_RECT+2)=zero;
 *(u16 *)(widget+UI_NUMBER_SOURCE_RECT+4)=glyphWidth;
 *(u16 *)(widget+UI_NUMBER_SOURCE_RECT+6)=glyphHeight;
 *(u16 *)(widget+UI_NUMBER_DEST_RECT+4)=glyphWidth;
 *(u16 *)(widget+UI_NUMBER_DEST_RECT+6)=glyphHeight;
 widget[0x43]++;
 (*(void (**)(u8 *,s32))(widget+0x10))(widget,0xb6);
 (*(void (**)(u8 *,s32))(widget+0x14))(widget,widgetType);
 widget=func_020c9b24(*(void **)(parent+0x30),5,1);
 *(u16 *)(widget+UI_NUMBER_SOURCE_RECT)=0x50;
 *(u16 *)(widget+UI_NUMBER_SOURCE_RECT+2)=zero;
 *(u16 *)(widget+UI_NUMBER_SOURCE_RECT+4)=glyphWidth;
 *(u16 *)(widget+UI_NUMBER_SOURCE_RECT+6)=glyphHeight;
 *(u16 *)(widget+UI_NUMBER_DEST_RECT+4)=glyphWidth;
 *(u16 *)(widget+UI_NUMBER_DEST_RECT+6)=glyphHeight;
 widget[0x43]++;
 (*(void (**)(u8 *,s32))(widget+0x10))(widget,0xbe);
 (*(void (**)(u8 *,s32))(widget+0x14))(widget,widgetType);
}

s32 func_021128c4(void) {
    func_02112110();
    return 0;
}

extern void func_0210c5dc(void *);
extern void func_021121b8(void *);
void func_021128d4(void *list) {
    /* Destroy the extended list panel and release its allocation. */
    func_021121b8(list);
    if (list != NULL) {
        func_0210c5dc(list);
    }
}

s32 func_021128f4(void) {
    return 0x11;
}

/* Create the panel children, apply their initial positions, and configure slice layouts. */
s32 func_021128fc(u8 *panel) {
    InitPositions_021128fc initialPositions;
    u16 positionIndex;
    u8 *child;
    InitPosition_021128fc *position;
    func_020c87a4(panel);
    func_020c9b24(*(void **)(panel+0x54),2,5);
    func_020c9b24(*(void **)(panel+0x54),3,4);
    func_020c9b24(*(void **)(panel+0x54),4,2);
    func_020c9b24(*(void **)(panel+0x54),5,1);
    func_020c9b24(*(void **)(panel+0x54),6,2);
    func_020c9b24(*(void **)(panel+0x54),7,1);
    func_020c9b24(*(void **)(panel+0x54),8,5);
    func_020c9b24(*(void **)(panel+0x54),9,5);
    func_020c9b24(*(void **)(panel+0x54),10,25);
    func_020c9b24(*(void **)(panel+0x54),11,1);
    initialPositions=data_02144cc0;
    for (positionIndex=0; positionIndex<9; positionIndex++) {
        position=&initialPositions.entries[positionIndex];
        child=ui_child_list_get(*(void **)(panel+0x54),position->id);
        ((void (*)(u8 *,s32))(*(void **)(child+0x10)))(child,position->x);
        ((void (*)(u8 *,s32))(*(void **)(child+0x14)))(child,position->y);
    }
    child=ui_child_list_get(*(void **)(panel+0x54),6); child[0x43]++;
    child=ui_child_list_get(*(void **)(panel+0x54),7); child[0x43]++;
    child=ui_child_list_get(*(void **)(panel+0x54),4); child[0x43]++;
    func_020c7894(ui_child_list_get(*(void **)(panel+0x54),8),3);
    func_020c7894(ui_child_list_get(*(void **)(panel+0x54),9),3);
    return 0;
}

extern void func_020c8818(void *);
void func_02112ac0(void *widget) {
    /* Destroy the composite widget and release its allocation. */
    func_020c8818(widget);
    if (widget != NULL) {
        func_0210c5dc(widget);
    }
}

s32 func_02112ae0(void) {
    return 0x13;
}

#pragma opt_propagation off
s32 func_02112ae8(u8 *widget) {
    /* Create and configure the widget's panel and animated graphic children. */
    InitNine panelTemplate;
    InitSix graphicTemplate;
    InitPair graphicResource;
    s16 *fields;
    u8 *child;
    s32 widgetType;
    func_020c6d78(widget);
    if (!*(void **)(widget + 0x30)) {
        *(u32 *)(widget + 0x30) = func_0210c594(8, data_02155c3c);
        func_020c992c(*(void **)(widget + 0x30));
    }
    func_020c9a04(*(void **)(widget + 0x30), 2);
    panelTemplate = data_02144d0c;
    fields = panelTemplate.v;
    widgetType = fields[1];
    child = func_020c9b24(*(void **)(widget + 0x30), (u16)fields[0], (u8)widgetType);
    *(s16 *)(child + 0x32) = fields[2];
    *(s16 *)(child + 0x34) = fields[3];
    *(s16 *)(child + 0x36) = fields[4];
    *(s16 *)(child + 0x38) = fields[5];
    *(s16 *)(child + 0x3e) = fields[6];
    *(s16 *)(child + 0x40) = fields[7];
    if (widgetType == 5) {
        func_020c7894(child, (u8)fields[8]);
    }
    graphicTemplate = data_02144d00;
    graphicResource = data_02155ca0;
    fields = graphicTemplate.v;
    child = func_020c9b24(*(void **)(widget + 0x30), (u16)fields[0], 4);
    (*(void (**)(void *, s32))(child + 0x10))(child, fields[1]);
    (*(void (**)(void *, s32))(child + 0x14))(child, fields[2]);
    func_020c8344(child, 4, 1);
    func_020c83b0(child, graphicResource.v[0]);
    func_020c83d0(child, fields[4], 0);
    func_020c8640(child, fields[5]);
    func_020c738c(child, fields[3], fields[3]);
    return 0;
}
#pragma opt_propagation on
extern void func_020c9940(void *);
void func_02112c94(u8 *screen) {
    /* Destroy the screen's child widgets and list, then free the screen. */
    if (*(void **)(screen + UI_SCREEN_CHILDREN) != NULL) {
        func_020c9940(*(void **)(screen + UI_SCREEN_CHILDREN));
        if (*(void **)(screen + UI_SCREEN_CHILDREN) != NULL) {
            func_0210c5dc(*(void **)(screen + UI_SCREEN_CHILDREN));
            *(void **)(screen + UI_SCREEN_CHILDREN) = NULL;
        }
        *(void **)(screen + UI_SCREEN_CHILDREN) = NULL;
    }
    if (screen != NULL) {
        func_0210c5dc(screen);
    }
}

extern void func_020c9b64(void *);
s32 func_02112ce0(void *arg0) {
    func_020c9b64(*(void **)((u8 *)arg0 + 0x30));
    return 0;
}

void func_02112cf4(u8 *screen, u32 primaryState, u32 secondaryState) {
    /* Forward both state channels to the screen's two child widgets. */
    u16 childIds[2];
    u16 *ids = childIds;
    u16 childIndex;
    u8 *child;
    childIds[0] = data_02144cfc[0];
    childIds[1] = data_02144cfc[1];
    for (childIndex = 0; childIndex < 2; childIndex++) {
        child = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), ids[childIndex]);
        ((void (*)(u8 *, u32, u32))(*(void **)(child + UI_WIDGET_STATE_CALLBACK)))(child, primaryState, secondaryState);
    }
}

void func_02112d64(u8 *arg0, s32 arg1) {
    func_02112dcc(arg0, arg1, *(s16 *)(arg0 + 0x36));
}

void func_02112d74(u8 *arg0, s32 arg1) {
    func_02112dcc(arg0, *(s16 *)(arg0 + 0x34), arg1);
}

/* Run the first child callback and copy its flag bit 1 to the parent panel. */
u32 func_02112d88(u8 *panel) {
    u8 *child = ui_child_list_get(*(void **)(panel + 0x30), 0);
    u32 result = ((u32 (*)(u8 *))(*(void **)(child + 0x18)))(child);
    func_020c738c(panel, func_020c73b8(child), 2);
    return result;
}

/* Move the two child widgets while preserving their offsets from the screen origin. */
void func_02112dcc(void *screenArg, s32 originX, s32 originY) {
    u8 *screen = (u8 *)screenArg;
    u16 childIds[2];
    u16 *ids = childIds;
    u16 childIndex;
    u8 *child;
    s16 x;
    s16 y;
    childIds[0] = data_02144cf8[0];
    childIds[1] = data_02144cf8[1];
    for (childIndex = 0; childIndex < 2; childIndex++) {
        child = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), ids[childIndex]);
        x = originX + (*(s16 *)(child + UI_PANEL_CHILD_X) - *(s16 *)(screen + UI_TAB_X_OFFSET));
        y = originY + (*(s16 *)(child + UI_PANEL_CHILD_Y) - *(s16 *)(screen + UI_TAB_Y_OFFSET));
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, x);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, y);
    }
    *(s16 *)(screen + UI_TAB_X_OFFSET) = originX;
    *(s16 *)(screen + UI_TAB_Y_OFFSET) = originY;
}

/* Replace the UI catalog with five empty category lists linked at record offset 0x24. */
s32 func_02112e80(void) {
    s32 category;
    func_02112ed8();
    data_0216bf88 = func_0210c594(0x3c, data_02155c3c);
    for (category = 0; category < UI_CATALOG_CATEGORY_COUNT; category++) {
        func_021167ac((u8 *)data_0216bf88 + category * UI_CATALOG_LIST_SIZE, 0x24);
    }
    return 0;
}

extern u32 data_0216bf88;
extern const u16 data_02144cfc[2];
extern const u16 data_02144cf8[2];
extern void func_02112f14(void);
extern u32 func_020c73b8(void *);
extern void func_020c738c(void *, u32, s32);
void func_02112ed8(void) {
    /* Release all catalog records and their category-list container. */
    u32 *catalogHandle = &data_0216bf88;
    if (*catalogHandle == 0) {
        return;
    }
    func_02112f14();
    if (*catalogHandle != 0) {
        func_0210c5dc((void *)*catalogHandle);
    }
    data_0216bf88 = 0;
}

/* Remove and free every record in all five catalog categories. */
void func_02112f14(void) {
    u8 *record;
    s32 category;
    if (data_0216bf88 == 0) {
        return;
    }
    for (category = 0; category < UI_CATALOG_CATEGORY_COUNT; category++) {
        record = *(u8 **)((u8 *)data_0216bf88 + category * UI_CATALOG_LIST_SIZE);
        while (record != NULL) {
            u8 *nextRecord = *(u8 **)(record + UI_CATALOG_RECORD_NEXT);
            linked_list_remove((u8 *)data_0216bf88 + category * UI_CATALOG_LIST_SIZE, record);
            if (record != NULL) {
                func_0210c5dc(record);
            }
            record = nextRecord;
        }
    }
}

void *func_02112f88(u16 recordId) {
    /* Find the first catalog record with this ID across all five categories. */
    s32 category;
    u8 *record;
    if (data_0216bf88 == 0) {
        return NULL;
    }
    for (category = 0; category < UI_CATALOG_CATEGORY_COUNT; category++) {
        record = *(u8 **)((u8 *)data_0216bf88 + category * UI_CATALOG_LIST_SIZE);
        while (record != NULL) {
            if (*(u16 *)record == recordId) {
                return record;
            }
            record = *(u8 **)(record + UI_CATALOG_RECORD_NEXT);
        }
    }
    return NULL;
}

/* Clear the item catalog, then reload each category selected by the mask. */
void func_02112fec(u32 categoryMask) {
    UnkFuncTable20 categoryLoaders;
    s32 category;
    func_02112f14();
    categoryLoaders = data_02155d1c;
    for (category = 0; category < UI_CATALOG_CATEGORY_COUNT; category++) {
        if (categoryMask & (1 << category)) {
            categoryLoaders.fn[category]();
        }
    }
}

extern u8 data_02155d58[20];
extern void *func_021092d8(void *);
extern s32 func_020f685c(void *, s32);
extern void func_021093f0(void *);
extern void func_021167f0(u32, void *);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
/* Load item CSV records, skipping three unused columns, into the item list. */
void func_02113048(void) {
    void *itemCsv = func_021092d8(data_02155d58);
    if (itemCsv != NULL) {
        do {
            u8 *itemRecord = (u8 *)func_0210c594(LIST_ITEM_RECORD_SIZE, data_02155c3c);
            *(u16 *)(itemRecord + LIST_ITEM_ID) = func_020f685c(itemCsv, 0);
            *(s32 *)(itemRecord + LIST_ITEM_FIELD_04) = func_020f685c(itemCsv, 0);
            *(u16 *)(itemRecord + LIST_ITEM_FLAGS) |= (u16)(func_020f685c(itemCsv, 0) != 0 ? 1 : 0);
            func_021093f0(itemCsv);
            func_021093f0(itemCsv);
            func_021093f0(itemCsv);
            *(u16 *)(itemRecord + LIST_ITEM_FIELD_10) = func_020f685c(itemCsv, 0);
            func_021167f0(data_0216bf88, itemRecord);
        } while (func_02109444(itemCsv) != 0);
    }
    if (itemCsv != NULL) {
        func_021093b0(itemCsv);
    }
}

void func_02113130(void) {
    /* Read weapon CSV rows into zero-initialized records and append them to the weapon list. */
    void *csv = func_021092d8(data_02155d6c);
    if (csv != NULL) {
        do {
            u8 *record = (u8 *)func_0210c594(WEAPON_CSV_RECORD_SIZE, data_02155c3c);
            *(u16 *)(record) = func_020f685c(csv, 0);
            *(s32 *)(record + WEAPON_CSV_FIELD_04) = func_020f685c(csv, 0);
            *(u16 *)(record + WEAPON_CSV_FLAGS) |= (u16)(func_020f685c(csv, 0) != 0 ? 1 : 0);
            *(s32 *)(record + WEAPON_CSV_FIELD_0C) = func_020f685c(csv, 0);
            func_021093f0(csv); func_021093f0(csv);
            *(u16 *)(record + WEAPON_CSV_FIELD_12) = func_020f685c(csv, 0);
            *(u16 *)(record + WEAPON_CSV_FIELD_14) = func_020f685c(csv, 0);
            *(u16 *)(record + WEAPON_CSV_FIELD_16) = func_020f685c(csv, 0);
            *(u16 *)(record + WEAPON_CSV_FIELD_18) = func_020f685c(csv, 0);
            *(u16 *)(record + WEAPON_CSV_FIELD_1A) = func_020f685c(csv, 0);
            *(u16 *)(record + WEAPON_CSV_FIELD_1C) = func_020f685c(csv, 0);
            *(u16 *)(record + WEAPON_CSV_FIELD_1E) = func_020f685c(csv, 0);
            *(u16 *)(record + WEAPON_CSV_FIELD_20) = func_020f685c(csv, 0);
            func_021167f0(data_0216bf88 + 0xc, record);
        } while (func_02109444(csv) != 0);
    }
    if (csv != NULL) func_021093b0(csv);
}

extern u8 data_02155d84[20];
void func_02113294(void) {
 /* Load armor CSV rows into the armor record list. */
 void *csv=func_021092d8(data_02155d84);
 if(csv!=NULL) {
  do {
   u8 *record=(u8 *)func_0210c594(0x2c,data_02155c3c);
   *(u16 *)record=func_020f685c(csv,0);
   *(s32 *)(record+4)=func_020f685c(csv,0);
   *(u16 *)(record+8)|=(u16)(func_020f685c(csv,0)!=0?1:0);
   *(s32 *)(record+12)=func_020f685c(csv,0);
   func_021093f0(csv);
   func_021093f0(csv);
   *(u16 *)(record+18)=func_020f685c(csv,0);
   *(u16 *)(record+20)=func_020f685c(csv,0);
   *(u16 *)(record+22)=func_020f685c(csv,0);
   *(u16 *)(record+24)=func_020f685c(csv,0);
   *(u16 *)(record+26)=func_020f685c(csv,0);
   *(u16 *)(record+28)=func_020f685c(csv,0);
   *(u16 *)(record+30)=func_020f685c(csv,0);
   *(u16 *)(record+32)=func_020f685c(csv,0);
   func_021167f0(data_0216bf88+24,record);
  }while(func_02109444(csv)!=0);
 }
 if(csv!=NULL) func_021093b0(csv);
}

