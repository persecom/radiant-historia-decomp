/* 52 functions from 0x020C83F4 to 0x020C93F4 (main), found by ds-decomp. */
#include "common.h"
#include "ui_screen_layout.h"
#include "ui_widget_slices.h"
typedef UiScrollButtonBinding Row_020c9000;
typedef UiScrollButtonTable Table_020c9000;
extern const Table_020c9000 data_0214460c;
extern u16 data_021626a6;
s32 func_020c70c0(void *, u16);
void func_020c9404(u8 *);
s32 func_020c6fe4(void *);
void func_020c96b4(u8 *, void *);
u16 func_020c9744(u8 *, void *);
void func_020c7090(void *, s32);
void func_020c9348(u8 *, s32);
typedef struct { s16 data[24]; } Unk_020c8c08;
extern const Unk_020c8c08 data_02144618;
static inline s32 contains_020c8650(s32 x, s32 y, s32 right, s32 bottom, s32 tx, s32 ty) { if(tx>=x && tx<=right && ty>=y && ty<=bottom) return 1; return 0; }
extern const u16 data_02144600[6];

extern void func_020c6f14(void);
extern void func_0210c5dc(void *);
extern void func_020c8dc0(void *, s32, s32);
extern void func_020a9610(void *, s32, s32, void *, s32, s32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void func_0203bc34(s32, void *, s32, s32, s32, s32);
extern void func_020a98a0(void *);
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
extern s32 func_020c73c0(void *);
extern void func_020c9b64(void *);
extern u32 func_020c9c34(void *);
extern void *ui_child_list_get(void *, u16);
extern void func_020c7f6c(void *, s32, s32);
extern void func_020c8008(void *, u8);
extern void func_020c9bb8(void *);
extern void func_020c9000(u8 *);
extern void func_020c8f20(u8 *);
extern void func_020c80ac(u8 *, s32, s32);
extern u8 *func_020c9b24(void *, s32, s32);
extern void func_020c8b58(u8 *, u8 *);

extern void func_020c8548(u8 *, s32);
extern void func_020c8558(u8 *, s32);

extern void func_020c9940(void *);
extern void func_020a9544(void *);

extern void func_020a8810(void *);
extern void func_020a30c4(u16);

extern u16 data_021628fa[];
extern u16 data_021628f8;
extern s16 data_02162908[];
extern s32 func_020c73d8(void *);
extern void func_020c738c(void *, s32, s32);

extern void func_020c6dbc(void *);
void func_020c8794(u8 *arg0);

extern void func_020c8818(void *);

#pragma scheduling off

#pragma scheduling on
extern void func_020c888c(u8 *, s32, s32);

void func_020c8948(u8 *arg0, s32 arg1) {
    func_020c888c(arg0, arg1, *(s16 *)(arg0 + 0x5a));
}

extern s32 func_020c786c(u8 *);
void func_020c8958(u8 *arg0, s32 arg1) {
    func_020c888c(arg0, *(s16 *)(arg0 + 0x58), arg1);
}

void func_020c896c(u8 *widget, u8 depth) {
    /* Shift child depths by the origin change, preserving their relative draw order. */
    u8 *child;
    u16 childIndex;
    u32 childCount = func_020c9c34(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        child = ui_child_list_get(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN), childIndex);
        if (child != NULL) {
            u8 childDepth;
            if (((s32 (*)(u8 *))(*(void **)(child + UI_DEPTH_CHILD_GET_KIND)))(child) == UI_DEPTH_CHILD_TEXT_KIND) {
                childDepth = depth + (func_020c85cc(child) - widget[UI_RELATIVE_DEPTH_ORIGIN]);
            } else {
                childDepth = depth + (child[UI_DEPTH_CHILD_DEPTH] - widget[UI_RELATIVE_DEPTH_ORIGIN]);
            }
            ((void (*)(u8 *, u8))(*(void **)(child + UI_DEPTH_CHILD_SET_DEPTH)))(child, childDepth);
        }
    }
    widget[UI_RELATIVE_DEPTH_ORIGIN] = depth;
    func_020c8008(widget, depth);
}

void func_020c8a08(void) {
    func_020c6f14();
}

/* Apply the requested alpha to every existing content child. */
void func_020c8a14(u8 *widget, s32 alpha) {
    u16 childIndex;
    u32 childCount = func_020c9c34(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN), childIndex);
        if (child != NULL) {
            ((void (*)(u8 *, s32))(*(void **)(child + UI_FADE_SET_ALPHA)))(child, alpha);
        }
    }
}

/* Apply draw offsets to the widget's content children and slice children. */
void func_020c8a6c(u8 *widget, s32 offsetX, s32 offsetY) {
    u16 childIndex;
    u32 childCount = func_020c9c34(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN), childIndex);
        if (child != NULL) {
            ((void (*)(u8 *, s32, s32))(*(void **)(child + UI_WIDGET_SET_DRAW_OFFSET)))(child, offsetX, offsetY);
        }
    }
    func_020c80ac(widget, offsetX, offsetY);
}

/* Return content child zero, creating a type-four widget when its slot is empty. */
u8 *func_020c8adc(u8 *widget) {
    u8 *child = ui_child_list_get(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN), 0);
    if (child != NULL) {
        return child;
    }
    return func_020c9b24(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN), 0, 4);
}

/* Return content child 1, creating it and applying the widget's position if absent. */
u8 *func_020c8b10(u8 *widget) {
    u8 *existingChild = ui_child_list_get(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN), 1);
    if (existingChild != NULL) {
        return existingChild;
    }
    u8 *newChild = func_020c9b24(*(void **)(widget + UI_RELATIVE_DEPTH_CHILDREN), 1, 1);
    func_020c8b58(widget, newChild);
    return newChild;
}

/* Initialize a content child's position from its composite widget. */
void func_020c8b58(u8 *widget, u8 *child) {
    ((void (*)(u8 *, s16))(*(void **)(child + UI_CHILD_SET_X)))(child, *(s16 *)(widget + UI_COMPOSITE_X));
    ((void (*)(u8 *, s16))(*(void **)(child + UI_CHILD_SET_Y)))(child, *(s16 *)(widget + UI_COMPOSITE_Y));
}

s32 func_020c8b88(void) {
    return 0x12;
}

extern void func_020c71bc(void);
s32 func_020c8b90(void) {
    func_020c71bc();
    return 0;
}

void func_020c8ba0(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

BOOL func_020c8bb4(u8 *animation)
{
    /* Advance a scalar toward its target, clamping and stopping on arrival. */
    s32 unusedStep;
    s32 valueOrTargetOffset = *((s32 *)(animation + UI_SCALAR_VALUE));
    s32 nextValue = valueOrTargetOffset + (*((s32 *)(animation + UI_SCALAR_STEP)));
    *((s32 *)(animation + UI_SCALAR_VALUE)) = nextValue;
    valueOrTargetOffset = UI_SCALAR_TARGET;
    if ((*((s32 *)(animation + UI_SCALAR_STEP))) > 0) {
        if (nextValue >= (*((s32 *)(animation + UI_SCALAR_TARGET)))) {
            *((s32 *)(animation + UI_SCALAR_VALUE)) = *((s32 *)(animation + valueOrTargetOffset));
            *((s32 *)(animation + UI_SCALAR_STEP)) = UI_SCALAR_VALUE * 0;
        }
    } else if ((*((s32 *)(animation + UI_SCALAR_STEP))) < 0) {
        if (nextValue <= (*((s32 *)(animation + valueOrTargetOffset)))) {
            *((s32 *)(animation + UI_SCALAR_VALUE)) = *((s32 *)(animation + valueOrTargetOffset));
            *((s32 *)(animation + UI_SCALAR_STEP)) = 0;
        }
    }
    return FALSE;
}

s32 func_020c8c08(u8 *widget) {
    /* Create and configure the three child widgets from the fixed layout table. */
    Unk_020c8c08 layout;
    u16 row;
    func_020c6d78();
    if (*(void **)(widget + 0x30) == NULL) {
        *(void **)(widget + 0x30) = func_0210c594(8, data_02155c3c);
        func_020c992c(*(void **)(widget + 0x30));
        func_020c9a04(*(void **)(widget + 0x30), 3);
    }
    layout = data_02144618;
    for (row = 0; row < 3; row++) {
        s16 childSlot = ((s16 (*)[8])layout.data)[row][0];
        u8 *child = func_020c9b24(*(void **)(widget + 0x30), (u16)childSlot, (u8)((s16 (*)[8])layout.data)[row][1]);
        *(s16 *)(child + 0x32) = ((s16 (*)[8])layout.data)[row][2];
        *(s16 *)(child + 0x34) = ((s16 (*)[8])layout.data)[row][3];
        *(s16 *)(child + 0x36) = ((s16 (*)[8])layout.data)[row][4];
        *(s16 *)(child + 0x38) = ((s16 (*)[8])layout.data)[row][5];
        *(s16 *)(child + 0x3e) = ((s16 (*)[8])layout.data)[row][6];
        *(s16 *)(child + 0x40) = ((s16 (*)[8])layout.data)[row][7];
        (*(void (**)(u8 *, u8))(child + 0x1c))(child, (u8)(child[0x43] + 1));
        if (childSlot == 2) func_020c7894(child, 3);
    }
    return 0;
}

void func_020c8d24(u8 *screen) {
    /* Destroy the child list and release its storage before freeing the screen. */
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

s32 func_020c8d70(u8 *screen) {
    /* Dispatch child draw callbacks unless screen flag bit zero suppresses drawing. */
    if (func_020c73c0(screen) == 0) {
        return 1;
    }
    func_020c9b64(*(void **)(screen + UI_SCREEN_CHILDREN));
    return 0;
}

s32 func_020c8d98(u8 *screen) {
    /* Update child widgets, handle list scrolling, and refresh the scroll controls' frames. */
    func_020c9bb8(*(void **)(screen + UI_SCREEN_CHILDREN));
    func_020c9000(screen);
    func_020c8f20(screen);
    return 0;
}

/* Move every child by the group's displacement, then save its new origin. */
void func_020c8dc0(void *groupAddress, s32 newX, s32 newY) {
    u8 *group = groupAddress;
    u16 childIndex;
    s16 childX;
    s16 childY;
    u32 childCount = func_020c9c34(*(void **)(group + UI_CHILD_GROUP_LIST));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(group + UI_CHILD_GROUP_LIST), childIndex);
        childX = newX + (*(s16 *)(child + TEXT_WIDGET_HIT_X) - *(s16 *)(group + UI_CHILD_GROUP_X));
        childY = newY + (*(s16 *)(child + TEXT_WIDGET_HIT_Y) - *(s16 *)(group + UI_CHILD_GROUP_Y));
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, childX);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, childY);
    }
    *(s16 *)(group + UI_CHILD_GROUP_X) = newX;
    *(s16 *)(group + UI_CHILD_GROUP_Y) = newY;
}

void func_020c8e5c(u8 *group, u8 depth) {
    /* Shift every child's depth while preserving its offset from the group origin. */
    u16 childIndex;
    u32 childCount = func_020c9c34(*(void **)(group + UI_DEPTH_GROUP_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(group + UI_DEPTH_GROUP_CHILDREN), childIndex);
        s32 depthOffset = child[UI_DEPTH_CHILD_DEPTH] - group[UI_DEPTH_GROUP_ORIGIN];
        ((void (*)(u8 *, u8))(*(void **)(child + UI_DEPTH_CHILD_SET_DEPTH)))(child, depth + depthOffset);
    }
    group[UI_DEPTH_GROUP_ORIGIN] = depth;
}

void func_020c8ec0(u8 *arg0, s32 arg1) {
    func_020c8dc0(arg0, arg1, *(s16 *)(arg0 + 0x36));
}

extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
void func_020c8ed0(u8 *arg0, s32 arg1) {
    func_020c8dc0(arg0, *(s16 *)(arg0 + 0x34), arg1);
}

extern void func_020c9610(u8 *);
/* Copy three normal/active frame pairs and refresh the screen's child frames. */
void func_020c8ee4(u8 *screen, u16 *framePairs)
{
    u16 normalFrame0 = framePairs[0];
    u16 activeFrame0 = framePairs[1];
    u16 normalFrame2Copy;
    u16 normalFrame1 = framePairs[2];
    u16 activeFrame1 = framePairs[3];
    u16 normalFrame2 = framePairs[4];
    u16 activeFrame2 = framePairs[5];
    u16 *activeFrame2Slot;
    *((u16 *)(screen + UI_SCREEN_FRAME_PAIR_1_ACTIVE)) = activeFrame1;
    *((u16 *)(screen + UI_SCREEN_FRAME_PAIR_0_NORMAL)) = normalFrame0;
    *((u16 *)(screen + UI_SCREEN_FRAME_PAIR_0_ACTIVE)) = activeFrame0;
    *((u16 *)(screen + UI_SCREEN_FRAME_PAIR_1_NORMAL)) = normalFrame1;
    activeFrame2Slot = (u16 *)(screen + UI_SCREEN_FRAME_PAIR_2_ACTIVE);
    *((u16 *)(screen + UI_SCREEN_FRAME_PAIR_1_ACTIVE)) = activeFrame1;
    normalFrame2Copy = normalFrame2;
    *((u16 *)(screen + UI_SCREEN_FRAME_PAIR_2_NORMAL)) = normalFrame2Copy;
    *activeFrame2Slot = activeFrame2;
    func_020c8f20(screen);
}

/* Select each of three child widget styles from its current state flags. */
void func_020c8f20(u8 *screen) {
    u16 childRules[6];
    u16 *stylePairs[3];
    u16 *childIds = childRules;
    u16 childIndex;
    childRules[0] = data_02144600[0]; childRules[1] = data_02144600[1]; childRules[2] = data_02144600[2]; childRules[3] = data_02144600[3]; childRules[4] = data_02144600[4]; childRules[5] = data_02144600[5];
    stylePairs[0] = (u16 *)(screen + 0x46); stylePairs[1] = (u16 *)(screen + 0x4a); stylePairs[2] = (u16 *)(screen + 0x4e);
    for (childIndex = 0; childIndex < 3; childIndex++) {
        u8 *widget = ui_child_list_get(*(void **)(screen + 0x30), childIds[childIndex * 2]);
        u16 *styles = stylePairs[childIndex];
        if ((func_020c73d8(widget) != 0 || func_020c7420(widget) != 0) && (childIndex == 2 || func_020c73f0(widget) != 0))
            *(u16 *)(widget + 0x30) = styles[1];
        else
            *(u16 *)(widget + 0x30) = styles[0];
    }
}

void func_020c9000(u8 *list) {
/* Update list selection and scroll position from buttons and touch dragging. */
UiScrollButtonTable buttonBindings=data_0214460c;
u8 action=0;
u16 itemCount=*(u16 *)(list+UI_SCROLL_ITEM_COUNT),buttonIndex;
u8 *widget;
for(buttonIndex=0;buttonIndex<2;buttonIndex++) {
UiScrollButtonBinding *row=&((UiScrollButtonBinding *)&buttonBindings)[buttonIndex];
if(func_020c70c0(ui_child_list_get(*(void **)(list+UI_SCROLL_CHILDREN),row->id),row->mask)) {
s16 selection,previousFirstVisible; previousFirstVisible=*(u16 *)(list+UI_SCROLL_FIRST_VISIBLE); selection=*(s16 *)(list+UI_SCROLL_SELECTION);
if((s16)row->dir==1) ++*(u16 *)(list+UI_SCROLL_FIRST_VISIBLE);
else if((s16)row->dir==2 && *(u16 *)(list+UI_SCROLL_FIRST_VISIBLE)) --*(u16 *)(list+UI_SCROLL_FIRST_VISIBLE);
list[UI_SCROLL_MOVED]=1; func_020c9404(list);
if(previousFirstVisible!=*(u16 *)(list+UI_SCROLL_FIRST_VISIBLE)) *(s16 *)(list+UI_SCROLL_SELECTION)=selection+(s16)(*(u16 *)(list+UI_SCROLL_FIRST_VISIBLE)-previousFirstVisible);
ui_scroll_list_position_thumb(list);
}
}
widget=ui_child_list_get(*(void **)(list+UI_SCROLL_CHILDREN),2);
list[UI_SCROLL_MOVED]=0;
if(data_021628fa[0] && func_020c7420(widget)) {
func_020c738c(widget,0,8); func_020c8f20(list); ui_scroll_list_position_thumb(list);
}
if(((u16 *)data_02162908)[2]) {
if(data_021628f8) {
if(!func_020c6fe4(widget)) {
func_020c738c(widget,8,8);
*(u16 *)(list+UI_SCROLL_TOUCH_START_X)=((u16 *)data_02162908)[0]; *(u16 *)(list+UI_SCROLL_TOUCH_START_Y)=((u16 *)data_02162908)[1];
*(s16 *)(list+UI_SCROLL_DRAG_START_X)=*(s16 *)(widget+0x3a); *(s16 *)(list+UI_SCROLL_DRAG_START_Y)=*(s16 *)(widget+0x3c);
}
} else if(func_020c7420(widget)) {
u16 selectionOffset=0,firstVisible;
func_020c96b4(list,widget); firstVisible=func_020c9744(list,widget);
list[UI_SCROLL_MOVED]=1;
if(*(u16 *)(list+UI_SCROLL_SELECTION)>=*(u16 *)(list+UI_SCROLL_FIRST_VISIBLE)) selectionOffset=*(u16 *)(list+UI_SCROLL_SELECTION)-*(u16 *)(list+UI_SCROLL_FIRST_VISIBLE);
*(u16 *)(list+UI_SCROLL_FIRST_VISIBLE)=firstVisible;
*(u16 *)(list+UI_SCROLL_SELECTION)=firstVisible+selectionOffset;
}
}
if(data_021626a6&0x40) {widget=ui_child_list_get(*(void **)(list+UI_SCROLL_CHILDREN),1); action=2; func_020c7090(widget,action);}
if(data_021626a6&0x80) {widget=ui_child_list_get(*(void **)(list+UI_SCROLL_CHILDREN),0); action=1; func_020c7090(widget,action);}
list[UI_SCROLL_ACTION]=action; list[UI_SCROLL_SELECTION_CHANGED]=0;
if(action==1) {
++*(u16 *)(list+UI_SCROLL_SELECTION);
if(itemCount) {if(*(u16 *)(list+UI_SCROLL_SELECTION)>=itemCount) {*(u16 *)(list+UI_SCROLL_SELECTION)=itemCount-1; list[UI_SCROLL_SELECTION_CHANGED]|=1;}}
else *(u16 *)(list+UI_SCROLL_SELECTION)=0;
} else if(action==2) {
if(*(u16 *)(list+UI_SCROLL_SELECTION)) --*(u16 *)(list+UI_SCROLL_SELECTION);
else {*(u16 *)(list+UI_SCROLL_SELECTION)=0; list[UI_SCROLL_SELECTION_CHANGED]|=1;}
}
list[UI_SCROLL_SELECTION_CHANGED]|=(u8)(*(u16 *)(list+UI_SCROLL_PREVIOUS_SELECTION)!=*(u16 *)(list+UI_SCROLL_SELECTION));
if(list[UI_SCROLL_SELECTION_CHANGED]) func_020c9348(list,*(u16 *)(list+UI_SCROLL_PREVIOUS_SELECTION)>*(u16 *)(list+UI_SCROLL_SELECTION));
*(u16 *)(list+UI_SCROLL_PREVIOUS_SELECTION)=*(u16 *)(list+UI_SCROLL_SELECTION);
}

/* Keep the selected item visible, clamp the scroll range, and update the scrollbar. */
void func_020c9348(u8 *list, s32 alignment) {
    u32 itemCount;
    u32 visibleCount;
    s16 firstVisible;
    u16 currentFirst = *(u16 *)(list + UI_SCROLL_FIRST_VISIBLE);
    u16 selectedItem = *(u16 *)(list + UI_SCROLL_SELECTION);
    visibleCount = *(u16 *)(list + UI_SCROLL_VISIBLE_COUNT);
    firstVisible = (s16)currentFirst;
    itemCount = *(u16 *)(list + UI_SCROLL_ITEM_COUNT);
    if (selectedItem < currentFirst) {
        switch (alignment) {
        case 0: firstVisible = selectedItem - visibleCount + 1; break;
        case 1: firstVisible = selectedItem; break;
        }
    }
    if (selectedItem >= (s32)(currentFirst + visibleCount)) {
        switch (alignment) {
        case 0: firstVisible = selectedItem - visibleCount + 1; break;
        case 1: firstVisible = selectedItem; break;
        }
    }
    if (firstVisible < 0) firstVisible = 0;
    if (itemCount >= visibleCount) {
        s32 lastFirst = itemCount - visibleCount;
        if (firstVisible > lastFirst) firstVisible = lastFirst;
    }
    *(u16 *)(list + UI_SCROLL_FIRST_VISIBLE) = firstVisible;
    func_020c9610(list);
}

