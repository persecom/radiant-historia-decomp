/* 27 functions from 0x02110518 to 0x02111498 (main), found by ds-decomp. */
#include "common.h"
#include "ui_screen_layout.h"
extern void *data_02155c3c;
extern const struct Unk_02110b94Table { s16 v[2][10]; } data_02144c34;
typedef struct { u16 v[4]; } Unk_02110b94Small;
extern const u16 data_02144c00[4];
extern const struct Unk_02110b94Table data_02144c5c;
extern const Unk_02110b94Small data_02144c08;
extern void func_02111498(u8 *);
extern void func_0211137c(u8 *);
extern void func_02111594(u8 *);
extern u16 data_021626a6;
typedef UiTabBitOrder Unk10;
extern const Unk10 data_02144bcc;
extern u8 *func_020c9b24(void *, u16, int);

extern void func_021107cc(u8 *, s32, s32);
extern void func_02110abc(void *);
extern void func_0211111c(void *, s32, s32);
extern u32 func_020c9c34(void *);
extern u8 *ui_child_list_get(void *, u16);
typedef UiTabSourceRectTable Unk40;
extern const Unk40 data_02144bd8;
extern const u16 data_02144c1c[6];
extern u32 func_020c73c0(void *);
extern void func_020c9b64(void *);
extern void func_0211379c(u32, u16 *, u16 *);

extern void func_0210c5dc(void *);
extern void func_0211106c(void *);
extern s32 func_020c7408();
extern void func_021103a8(void *);
extern u8 *func_02113834(void);
/* Update the selected tab from widget input and refresh the selection indicator. */
void func_02110518(u8 *screen) {
u8 previousSelection=screen[UI_SCREEN_TAB_SELECTION];
s32 tabCount=func_020c9c34(*(void **)(screen+UI_SCREEN_CHILDREN));
u16 tabIndex;
u8 *tab;
for(tabIndex=0;tabIndex<(u32)tabCount;tabIndex++) {
tab=ui_child_list_get(*(void **)(screen+UI_SCREEN_CHILDREN),tabIndex);
if(!((s32 (*)(void *))(*(void **)(tab+0x18)))(tab) && func_020c73d8((u16 *)tab)) screen[UI_SCREEN_TAB_SELECTION]=tabIndex;
}
if(data_021626a6&16) {screen[UI_SCREEN_TAB_SELECTION]++;screen[UI_SCREEN_TAB_SELECTION]%=tabCount;}
if(data_021626a6&32) {
if(screen[UI_SCREEN_TAB_SELECTION]) screen[UI_SCREEN_TAB_SELECTION]--;
else {if(tabCount==0)screen[UI_SCREEN_TAB_SELECTION]=0;else screen[UI_SCREEN_TAB_SELECTION]=tabCount-1;}
}
tab=ui_child_list_get(*(void **)(screen+UI_SCREEN_CHILDREN),screen[UI_SCREEN_TAB_SELECTION]);
if(tab && func_020c7408(tab))screen[UI_SCREEN_TAB_SELECTION]=previousSelection;
screen[UI_SCREEN_TAB_SELECTION_CHANGED]=previousSelection!=screen[UI_SCREEN_TAB_SELECTION];
if(screen[UI_SCREEN_TAB_SELECTION_CHANGED]) {
tab=ui_child_list_get(*(void **)(screen+UI_SCREEN_CHILDREN),screen[UI_SCREEN_TAB_SELECTION]);
if(tab) {func_021103a8(tab);func_0210d27c(1);}
}
tab=ui_child_list_get(*(void **)(screen+UI_SCREEN_CHILDREN),screen[UI_SCREEN_TAB_SELECTION]);
if(!tab)return;
switch(*(u16 *)(tab+0x3e)) {
case 1:case 2:if(func_02113834())func_02113834()[0x90]=1;break;
case 3:if(func_02113834())func_02113834()[0x90]=4;break;
case 0:case 4:if(func_02113834())func_02113834()[0x90]=2;break;
}
}

/* Copy the five tab image source rectangles into the owning screen. */
void func_021106cc(u8 *screen, u8 *sourceRects) {
    UiTabSourceRect *rects = (UiTabSourceRect *)sourceRects;
    u8 *style = screen + UI_TAB_STYLE_BASE;
    u16 tabIndex;
    for (tabIndex = 0; tabIndex < UI_TAB_ORDER_COUNT; tabIndex++) {
        *(UiTabSourceRect *)(style + tabIndex * UI_TAB_SOURCE_RECT_SIZE + UI_TAB_SOURCE_RECTS) = rects[tabIndex];
    }
}

/* Replace the five normal tab image IDs and refresh the screen's tabs. */
void func_0211071c(u8 *screen, u16 *imageIds) {
    u8 *style = screen + UI_TAB_STYLE_BASE;
    u16 tabIndex;
    for (tabIndex = 0; tabIndex < UI_TAB_ORDER_COUNT; tabIndex++) {
        *(u16 *)(style + tabIndex * 2 + UI_TAB_NORMAL_IMAGES) = imageIds[tabIndex];
    }
    func_02110abc(screen);
}

void func_02110754(u8 *screen, u16 *imageIds) {
    /* Replace the five selected tab image IDs and refresh the screen's tabs. */
    u8 *style = screen + UI_TAB_STYLE_BASE;
    u16 tabIndex;
    for (tabIndex = 0; tabIndex < UI_TAB_ORDER_COUNT; tabIndex++) {
        *(u16 *)(style + tabIndex * 2 + UI_TAB_SELECTED_IMAGES) = imageIds[tabIndex];
    }
    func_02110abc(screen);
}

/* Restore the screen's five default tab image source rectangles. */
void func_0211078c(u8 *screen) {
    UiTabSourceRectTable defaultRects = data_02144bd8;
    func_021106cc(screen, (u8 *)&defaultRects);
}

/* Translate screen children while preserving their offsets from the screen origin. */
void func_021107cc(u8 *screen, s32 newX, s32 newY) {
    u16 childIndex;
    s16 childX;
    s16 childY;
    u32 childCount = func_020c9c34(*(void **)(screen + UI_CHILD_GROUP_LIST));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(screen + UI_CHILD_GROUP_LIST), childIndex);
        childX = newX + (*(s16 *)(child + UI_SCREEN_CHILD_X) - *(s16 *)(screen + UI_CHILD_GROUP_X));
        childY = newY + (*(s16 *)(child + UI_SCREEN_CHILD_Y) - *(s16 *)(screen + UI_CHILD_GROUP_Y));
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, childX);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, childY);
    }
    *(s16 *)(screen + UI_CHILD_GROUP_X) = newX;
    *(s16 *)(screen + UI_CHILD_GROUP_Y) = newY;
}

void func_02110868(u8 *arg0, s32 arg1) {
    func_021107cc(arg0, arg1, *(s16 *)(arg0 + 0x36));
}

void func_02110878(u8 *arg0, s32 arg1) {
    func_021107cc(arg0, *(s16 *)(arg0 + 0x34), arg1);
}

/* Change group depth while preserving each child's relative depth. */
void func_0211088c(u8 *group, u8 newDepth) {
    u16 childIndex;
    u32 childCount = func_020c9c34(*(void **)(group + UI_DEPTH_GROUP_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(group + UI_DEPTH_GROUP_CHILDREN), childIndex);
        s32 relativeDepth = child[0x3c] - group[UI_DEPTH_GROUP_ORIGIN];
        ((void (*)(u8 *, u8))(*(void **)(child + UI_DEPTH_CHILD_SET_DEPTH)))(child, newDepth + relativeDepth);
    }
    group[UI_DEPTH_GROUP_ORIGIN] = newDepth;
}

void func_021108f0(u8 *screen, u32 visibleTabs) {
    /* Rebuild the visible tabs in table order and place them horizontally. */
    UiTabBitOrder tabOrder = data_02144bcc;
    u16 visibleCount = 0;
    u16 orderIndex;
    u16 tabIndex;
    u8 *tab;
    u32 tabMask;
    u16 tabBit;
    for (orderIndex = 0; orderIndex < UI_TAB_ORDER_COUNT; orderIndex++) {
        if (visibleTabs & (1 << tabOrder.v[orderIndex])) visibleCount++;
    }
    func_020c9980(*(void **)(screen + UI_SCREEN_CHILDREN));
    func_020c9a04(*(void **)(screen + UI_SCREEN_CHILDREN), visibleCount);
    tabIndex = 0;
    for (orderIndex = 0; orderIndex < UI_TAB_ORDER_COUNT; orderIndex++) {
        tabBit = tabOrder.v[orderIndex]; tabMask = 1 << tabBit;
        if (visibleTabs & tabMask) {
            tab = func_020c9b24(*(void **)(screen + UI_SCREEN_CHILDREN), tabIndex, UI_TAB_WIDGET_KIND);
            *(u16 *)(tab + UI_TAB_ID_OFFSET) = tabBit;
            ((void (*)(u8 *, s32))(*(void **)(tab + 0x10)))(tab, (s16)(*(s16 *)(screen + UI_TAB_X_OFFSET) + tabIndex * UI_TAB_SPACING));
            ((void (*)(u8 *, s32))(*(void **)(tab + 0x14)))(tab, *(s16 *)(screen + UI_TAB_Y_OFFSET));
            if (!(tabMask & UI_TAB_STANDARD_MASK)) func_020c738c(tab, UI_TAB_DISABLED_FLAG, UI_TAB_DISABLED_FLAG);
            tabIndex++;
        }
    }
}

/* Refresh each child's state callback from its active and disabled flags. */
void func_02110a28(u8 *screen) {
    u8 *widget;
    u32 childCount = func_020c9c34(*(void **)(screen + UI_SCREEN_CHILDREN));
    u16 childIndex;
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        widget = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), childIndex);
        {
            s32 active = func_020c73d8((u16 *)widget);
            s32 enabled = func_020c7408((u16 *)widget) == 0 ? 1 : 0;
            active = active & enabled;
            if (active != 0) {
                ((void (*)(u8 *, s32, s32))(*(void **)(widget + UI_WIDGET_STATE_CALLBACK)))(widget, 1, 1);
            } else {
                ((void (*)(u8 *, s32, s32))(*(void **)(widget + UI_WIDGET_STATE_CALLBACK)))(widget, 0, 0);
            }
        }
    }
}

/* Attach tabs to their screen and refresh each tab's selected or normal style. */
void func_02110abc(void *screenObject)
{
    u8 *screen = (u8 *)screenObject;
    u32 tabCount = func_020c9c34(*((void **)(screen + UI_SCREEN_CHILDREN)));
    u16 tabIndex;
    for (tabIndex = 0; tabIndex < tabCount; tabIndex++)
    {
        u8 *tab = ui_child_list_get(*((void **)(screen + UI_SCREEN_CHILDREN)), tabIndex);
        *((u8 **)(tab + UI_TAB_OWNER_SCREEN)) = screen;
        func_021103c0(tab, (u8)(tabIndex == screen[UI_SCREEN_TAB_SELECTION]));
    }
}

extern s32 func_020c73d8(u16 *);
extern BOOL func_020c7408(void);
u16 func_02110b20(u8 *arg0) {
    u8 *obj = ui_child_list_get(*(void **)(arg0 + 0x30), arg0[0x39]);
    return *(u16 *)(obj + 0x3e);
}

#pragma optimization_level 0
/* Return the inventory category containing this item ID, or the category count if none matches. */
u8 func_02110b38(u16 itemId) {
    u8 category;
    for (category = 0; category < INVENTORY_CATEGORY_COUNT; category++) {
        u16 firstItemId;
        u16 endItemId;
        func_0211379c(category, &firstItemId, &endItemId);
        if (itemId >= firstItemId && itemId < endItemId) return category;
    }
    return INVENTORY_CATEGORY_COUNT;
}
#pragma optimization_level reset
extern void func_020c6d78(void *);
extern void *func_0210c594(u32,void *);
extern void func_020c992c(void *);
extern void func_020c7894(void *,u8);
extern void func_020c8344(void *,s32,s32);
extern void func_020c8640(void *,s32);
extern void func_020c8598(void *,s32);
s32 func_02110b94(u8 *screen) {
    /* Create the screen's layout widgets, selection marker, and animated preview. */
    struct Unk_02110b94Table layout;
    Unk_02110b94Small animatedLayout;
    u8 *widget;
    u16 rowIndex;
    func_020c6d78(screen);
    if(!*(void **)(screen+UI_SCREEN_CHILDREN)) {
        *(void **)(screen+UI_SCREEN_CHILDREN)=func_0210c594(8,data_02155c3c);
        func_020c992c(*(void **)(screen+UI_SCREEN_CHILDREN));
    }
    *(u32 *)(screen+0x40)=0;
    screen[0x44]=0;
    *(void (**)(u8 *))(screen+UI_SCREEN_REFRESH_CALLBACK)=func_0211137c;
    *(void (**)(u8 *))(screen+UI_SCREEN_SECONDARY_CALLBACK)=func_02111594;
    func_020c9a04(*(void **)(screen+UI_SCREEN_CHILDREN),6);
    layout=data_02144c34;
    for(rowIndex=0;rowIndex<2;rowIndex++) {
        s16 *layoutRow=layout.v[rowIndex];
        s16 widgetKind=layoutRow[UI_LAYOUT_KIND];
        widget=func_020c9b24(*(void **)(screen+UI_SCREEN_CHILDREN),(u16)layoutRow[UI_LAYOUT_SLOT],(u8)widgetKind);
        *(s16 *)(widget+0x32)=layoutRow[UI_LAYOUT_SOURCE_X];
        *(s16 *)(widget+0x34)=layoutRow[UI_LAYOUT_SOURCE_Y];
        *(s16 *)(widget+0x36)=layoutRow[UI_LAYOUT_SOURCE_WIDTH];
        *(s16 *)(widget+0x38)=layoutRow[UI_LAYOUT_SOURCE_HEIGHT];
        *(s16 *)(widget+0x3e)=layoutRow[UI_LAYOUT_WIDTH];
        *(s16 *)(widget+0x40)=layoutRow[UI_LAYOUT_HEIGHT];
        widget[0x43]+=(u8)layoutRow[UI_LAYOUT_DEPTH];
        if(widgetKind==5)func_020c7894(widget,(u8)layoutRow[UI_LAYOUT_SLICE_MODE]);
    }
    {
        s32 enabled=1,widgetKind=25,spriteKind=4;
        widget=func_020c9b24(*(void **)(screen+UI_SCREEN_CHILDREN),enabled,widgetKind);
        ((void (*)(void *,u8))(*(void **)(widget+0x1c)))(widget,widget[0x43]+2);
        ((void (*)(void *,s32))(*(void **)(widget+0x10)))(widget,enabled);
        ((void (*)(void *,s32))(*(void **)(widget+0x14)))(widget,-1);
        animatedLayout=*(const Unk_02110b94Small *)data_02144c00;
        widget=func_020c9b24(*(void **)(screen+UI_SCREEN_CHILDREN),animatedLayout.v[UI_ANIMATED_SLOT],spriteKind);
        ((void (*)(void *,s32))(*(void **)(widget+0x10)))(widget,(s16)animatedLayout.v[UI_ANIMATED_X]);
        ((void (*)(void *,s32))(*(void **)(widget+0x14)))(widget,(s16)animatedLayout.v[UI_ANIMATED_Y]);
        func_020c8344(widget,spriteKind,enabled);
        func_020c8640(widget,(s16)animatedLayout.v[UI_ANIMATED_ANIMATION]);
        func_020c8598(widget,enabled);
    }
    return 0;
}

/* Build the screen's six child widgets and install its refresh callbacks. */
s32 func_02110d94(u8 *screen) {
    struct Unk_02110b94Table widgetLayout;
    Unk_02110b94Small textLayout;
    u8 *widget;
    u16 layoutIndex;
    func_020c6d78(screen);
    if(!*(void **)(screen+UI_SCREEN_CHILDREN)) {
        *(void **)(screen+UI_SCREEN_CHILDREN)=func_0210c594(8,data_02155c3c);
        func_020c992c(*(void **)(screen+UI_SCREEN_CHILDREN));
    }
    *(u32 *)(screen+0x40)=0;screen[0x44]=0;
    *(void (**)(u8 *))(screen+UI_SCREEN_REFRESH_CALLBACK)=func_02111498;
    *(void (**)(u8 *))(screen+UI_SCREEN_SECONDARY_CALLBACK)=func_02111594;
    func_020c9a04(*(void **)(screen+UI_SCREEN_CHILDREN),6);
    widgetLayout=data_02144c5c;
    for(layoutIndex=0;layoutIndex<2;layoutIndex++) {
        s16 *layoutRow=widgetLayout.v[layoutIndex];
        s16 widgetKind=layoutRow[UI_LAYOUT_KIND];
        widget=func_020c9b24(*(void **)(screen+UI_SCREEN_CHILDREN),(u16)layoutRow[UI_LAYOUT_SLOT],(u8)widgetKind);
        *(s16 *)(widget+0x32)=layoutRow[UI_LAYOUT_SOURCE_X];
        *(s16 *)(widget+0x34)=layoutRow[UI_LAYOUT_SOURCE_Y];
        *(s16 *)(widget+0x36)=layoutRow[UI_LAYOUT_SOURCE_WIDTH];
        *(s16 *)(widget+0x38)=layoutRow[UI_LAYOUT_SOURCE_HEIGHT];
        *(s16 *)(widget+0x3e)=layoutRow[UI_LAYOUT_WIDTH];
        *(s16 *)(widget+0x40)=layoutRow[UI_LAYOUT_HEIGHT];
        widget[0x43]+=(u8)layoutRow[UI_LAYOUT_DEPTH];
        if(widgetKind==5)func_020c7894(widget,(u8)layoutRow[UI_LAYOUT_SLICE_MODE]);
    }
    { s32 one=1,widgetKind=25,four=4,zero=0,seven=7,eight=8,six=6;
        widget=func_020c9b24(*(void **)(screen+UI_SCREEN_CHILDREN),one,widgetKind);
        ((void (*)(void *,u8))(*(void **)(widget+0x1c)))(widget,widget[0x43]+2);
        ((void (*)(void *,s32))(*(void **)(widget+0x10)))(widget,one);
        ((void (*)(void *,s32))(*(void **)(widget+0x14)))(widget,zero);
        textLayout=data_02144c08;
        widget=func_020c9b24(*(void **)(screen+UI_SCREEN_CHILDREN),textLayout.v[0],four);
        ((void (*)(void *,s32))(*(void **)(widget+0x10)))(widget,(s16)textLayout.v[1]);
        ((void (*)(void *,s32))(*(void **)(widget+0x14)))(widget,(s16)textLayout.v[2]);
        func_020c8344(widget,four,one);
        func_020c8640(widget,(s16)textLayout.v[3]);
        func_020c8598(widget,one);
        widget=func_020c9b24(*(void **)(screen+UI_SCREEN_CHILDREN),four,2);
        *(s16 *)(widget+0x32)=zero;*(s16 *)(widget+0x34)=zero;
        *(s16 *)(widget+0x36)=seven;*(s16 *)(widget+0x38)=eight;
        *(s16 *)(widget+0x3e)=seven;*(s16 *)(widget+0x40)=eight;
        widget[0x43]+=one;
        ((void (*)(void *,s32))(*(void **)(widget+0x10)))(widget,0x8a);
        ((void (*)(void *,s32))(*(void **)(widget+0x14)))(widget,six);
        widget=func_020c9b24(*(void **)(screen+UI_SCREEN_CHILDREN),5,one);
        *(s16 *)(widget+0x32)=0x46;*(s16 *)(widget+0x34)=zero;
        *(s16 *)(widget+0x36)=seven;*(s16 *)(widget+0x38)=eight;
        *(s16 *)(widget+0x3e)=seven;*(s16 *)(widget+0x40)=eight;
        widget[0x43]+=one;
        ((void (*)(void *,s32))(*(void **)(widget+0x10)))(widget,0x7c);
        ((void (*)(void *,s32))(*(void **)(widget+0x14)))(widget,six);
    }
    return 0;
}

/* Destroy the screen's child widgets and release the screen allocation. */
void func_0211104c(void *screen) {
    func_0211106c(screen);
    if (screen != NULL) {
        func_0210c5dc(screen);
    }
}

extern void func_020c9940(void *);
void func_0211106c(void *screen) {
    /* Destroy the screen's child widgets and free their owning list. */
    if (*(void **)((u8 *)screen + UI_SCREEN_CHILDREN) != NULL) {
        func_020c9940(*(void **)((u8 *)screen + UI_SCREEN_CHILDREN));
        if (*(void **)((u8 *)screen + UI_SCREEN_CHILDREN) != NULL) {
            func_0210c5dc(*(void **)((u8 *)screen + UI_SCREEN_CHILDREN));
            *(void **)((u8 *)screen + UI_SCREEN_CHILDREN) = NULL;
        }
        *(void **)((u8 *)screen + UI_SCREEN_CHILDREN) = NULL;
    }
}

/* Dispatch child callbacks when the screen is enabled; otherwise report it skipped. */
s32 func_021110a8(u8 *screen) {
    if (func_020c73c0(screen) == 0) {
        return 2;
    }
    func_020c9b64(*(void **)(screen + UI_SCREEN_CHILDREN));
    return 0;
}

s32 func_021110d0(u8 *screen)
{
    /* Update the first child and propagate its state bit to the owning screen. */
    u8 *child;
    s32 updateResult;
    void *resultStorage = &updateResult;
    child = (u8 *)ui_child_list_get(*(u8 **)(screen + UI_SCREEN_CHILDREN), 0);
    *(s32 *)resultStorage = (*(s32 (**)(u8 *))(child + 0x18))(child);
    func_020c738c(screen, func_020c73b8(child), 2);
    return *(s32 *)resultStorage;
}

extern const u16 data_02144c10[];
/* Move six screen children by the change in the screen's origin. */
void func_0211111c(void *screenArg, s32 originX, s32 originY) {
    u8 *screen = (u8 *)screenArg;
    u16 childIds[6];
    u16 *childOrder = childIds;
    u16 childIndex;
    u8 *child;
    s16 childX;
    s16 childY;
    childIds[0] = data_02144c10[0];
    childIds[1] = data_02144c10[1];
    childIds[2] = data_02144c10[2];
    childIds[3] = data_02144c10[3];
    childIds[4] = data_02144c10[4];
    childIds[5] = data_02144c10[5];
    for (childIndex = 0; childIndex < 6; childIndex++) {
        child = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), childOrder[childIndex]);
        if (child != NULL) {
            childX = originX + (*(s16 *)(child + UI_PANEL_CHILD_X) - *(s16 *)(screen + UI_TAB_X_OFFSET));
            childY = originY + (*(s16 *)(child + UI_PANEL_CHILD_Y) - *(s16 *)(screen + UI_TAB_Y_OFFSET));
            ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, childX);
            ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, childY);
        }
    }
    *(s16 *)(screen + UI_TAB_X_OFFSET) = originX;
    *(s16 *)(screen + UI_TAB_Y_OFFSET) = originY;
}

void func_021111f4(u8 *screen, u32 callbackArg1, u32 callbackArg2) {
    /* Forward the screen callback to its six children in table order. */
    u16 childIds[6];
    u16 *childOrder = childIds;
    u16 childIndex;
    u8 *child;
    childIds[0] = data_02144c1c[0];
    childIds[1] = data_02144c1c[1];
    childIds[2] = data_02144c1c[2];
    childIds[3] = data_02144c1c[3];
    childIds[4] = data_02144c1c[4];
    childIds[5] = data_02144c1c[5];
    for (childIndex = 0; childIndex < 6; childIndex++) {
        child = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), childOrder[childIndex]);
        if (child != NULL) {
            ((void (*)(u8 *, u32, u32))(*(void **)(child + 0x24)))(child, callbackArg1, callbackArg2);
        }
    }
}

void func_0211128c(u8 *arg0, s32 arg1) {
    func_0211111c(arg0, arg1, *(s16 *)(arg0 + 0x36));
}

void func_0211129c(u8 *arg0, s32 arg1) {
    func_0211111c(arg0, *(s16 *)(arg0 + 0x34), arg1);
}

extern const u16 data_02144c28[];
extern u32 func_020c85cc(u8 *);
void func_021112b0(u8 *screen, u8 depth) {
    /* Shift six children to a new screen depth while preserving their relative depths. */
    u16 childIds[6];
    u16 *childOrder = childIds;
    u8 *child;
    u16 childIndex;
    childIds[0] = data_02144c28[0];
    childIds[1] = data_02144c28[1];
    childIds[2] = data_02144c28[2];
    childIds[3] = data_02144c28[3];
    childIds[4] = data_02144c28[4];
    childIds[5] = data_02144c28[5];
    for (childIndex = 0; childIndex < UI_SCREEN_DEPTH_CHILD_COUNT; childIndex++) {
        child = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), childOrder[childIndex]);
        if (child != NULL) {
            u32 childDepth;
            if (((u32 (*)(u8 *))(*(void **)(child + UI_DEPTH_CHILD_GET_KIND)))(child) == UI_DEPTH_CHILD_TEXT_KIND) {
                childDepth = func_020c85cc(child);
            } else {
                childDepth = *(u8 *)(child + UI_DEPTH_CHILD_DEPTH);
            }
            ((void (*)(u8 *, u8))(*(void **)(child + UI_DEPTH_CHILD_SET_DEPTH)))(child, depth + (childDepth - *(u8 *)(screen + UI_SCREEN_DEPTH)));
        }
    }
    *(u8 *)(screen + UI_SCREEN_DEPTH) = depth;
}

void func_02111374(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0x48) = arg1;
}

void func_0211137c(u8 *screen) {
    /* Refresh the selected entry's icon, background, and text widgets. */
    u8 *screenData = *(u8 **)(screen + 0x48);
    u32 textSource = 0;
    u8 *entry;
    u8 *style = screenData + 0x30;
    u32 styleIndex = 0;
    u8 *iconWidget;
    u16 backgroundLayout;
    void *textWidget;
    u8 *placeholderWidget;
    u32 textStyle;
    entry = func_02111d7c(screenData, *(u16 *)(screen + 0x3a));
    if (entry != NULL) textSource = func_02111dbc(screenData, *(u16 *)(entry + 4));
    iconWidget = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), 1);
    if (entry != NULL) {
        func_020c738c(iconWidget, 0, 1);
        *(u16 *)(iconWidget + 0x4c) = *(u16 *)(entry + 2);
    } else func_020c738c(iconWidget, 1, 1);
    if (entry != NULL && (entry[6] & 1)) styleIndex = 1;
    if (*(u16 *)(screen + 0x3c)) backgroundLayout = ((u16 *)(style + 0x1a))[styleIndex];
    else backgroundLayout = ((u16 *)(style + 0x1e))[styleIndex];
    func_021115bc(screen, backgroundLayout);
    textWidget = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), 2);
    if (*(u16 *)(screen + 0x3c)) textStyle = ((u32 *)(style + 0x2c))[styleIndex];
    else textStyle = ((u32 *)(style + 0x34))[styleIndex];
    if (entry != NULL) {
        placeholderWidget = ui_child_list_get(*(void **)(screen + UI_SCREEN_CHILDREN), 3);
        func_020c83f4(textWidget, textSource, *(u16 *)(entry + 2), 0);
        func_020c738c(placeholderWidget, 1, 1);
    }
    func_020c8640(textWidget, textStyle);
}

