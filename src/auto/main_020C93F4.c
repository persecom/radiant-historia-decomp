/* 32 functions from 0x020C93F4 to 0x020CA10C (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160a80;
extern u8 *data_0216020c;
extern u16 gCameraYaw;
extern u32 data_02162830,data_02162834[],data_0216281c,data_02162820[];
extern u8 *func_020ea100(void);
extern void func_020ea188(void *,s32,s32);
extern void func_02108680(void *,s32,s32);
extern void func_021167f0(void *,void *);
extern void func_02002fb0(s32,s32,s32,s32,s32);
extern void func_020ca10c(void);
extern void func_020be6a0(void);
extern void func_020be704(void);
extern void func_020cb1f4(void);
extern void func_020cb1f8(void);
extern void func_020be764(void);
extern void func_020be774(void);
extern void func_020be650(void);
extern void func_020be678(void);
extern void func_0210f6d4(void);
extern void func_0210b894(void);
extern void func_020f40a4(void);
extern void func_020be784(void);
extern void func_020be874(void);
extern void func_020e9eb0(void);
extern void func_021070c4(void);
extern void func_0210d9e4(void *);
extern void func_0210dab0(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_0210dae0(void *);
extern void func_0210db40(void *);
extern void func_0210b750(s32);
extern void func_020bf414(s32);
extern void func_02120524(s32);
extern void func_020eff5c(s32);

extern u8 *data_02160234;
extern u32 data_02162858[], data_02162854, data_02162850;
extern u8 data_0216242c[];
extern void *data_02155984;

extern void func_020c9980();
extern void func_020c9404(u8 *, u16);
extern void func_020c94dc(u8 *);
extern void func_020c9348(u8 *, s32);
extern u8 *ui_child_list_get(void *, s32);
extern void func_020c9590(u8 *);
extern u16 func_020c9808(u8 *);
extern s32 func_020c9888(u8 *);
extern s32 func_0201f884(s32);
extern s32 func_02020604(s32, s32);
extern s32 func_02020888(s32, s32);
extern u16 data_021445f8[];
extern u16 data_02162908[];
extern s32 func_0201f8cc(u32);
extern s32 func_020201f4(s32, s32);
extern s32 func_0201ff0c(void);
extern void ui_widget_layout_slices(void *);
extern void func_020c9680(u8 *, s16 *, s16 *);
extern s32 func_020c992c(u8 *);
extern u16 func_020c9924(u8 *);
void func_020c93f4(u8 *arg0, u16 arg1) {
    *(u16 *)(arg0 + 0x3a) = arg1;
    func_020c9404(arg0, arg1);
}

/* Clamp the list selection and scroll range, flagging a changed selection. */
void func_020c9404(u8 *list, u16 unusedSelection) {
    u16 itemCount = *(u16 *)(list + UI_SCROLL_ITEM_COUNT);
    s16 lastFirstVisible = itemCount - *(u16 *)(list + UI_SCROLL_VISIBLE_COUNT);
    u16 oldSelection = *(u16 *)(list + UI_SCROLL_SELECTION);
    if (itemCount != 0) {
        if (oldSelection >= itemCount) {
            *(u16 *)(list + UI_SCROLL_SELECTION) = itemCount - 1;
        }
    } else {
        *(u16 *)(list + UI_SCROLL_SELECTION) = 0;
    }
    if (lastFirstVisible > 0) {
        if (*(u16 *)(list + UI_SCROLL_FIRST_VISIBLE) > lastFirstVisible) {
            *(u16 *)(list + UI_SCROLL_FIRST_VISIBLE) = lastFirstVisible;
        }
    } else {
        *(u16 *)(list + UI_SCROLL_FIRST_VISIBLE) = 0;
    }
    if (oldSelection != *(u16 *)(list + UI_SCROLL_SELECTION)) {
        func_020c9348(list, 1);
        *(u8 *)(list + UI_SCROLL_SELECTION_CHANGED) = 1;
    }
}

u8 func_020c9488(u8 *arg0) {
    return *(u8 *)(arg0 + 0x44);
}

u32 func_020c9490(u8 *arg0) {
    return arg0[0x44] | arg0[0x45];
}

u16 func_020c94a0(u8 *arg0) {
    return *(u16 *)(arg0 + 0x3a);
}

u16 func_020c94a8(u8 *arg0) {
    return *(u16 *)(arg0 + 0x3e);
}

s16 func_020c94b0(u8 *arg0) {
    return *(u16 *)(arg0 + 0x3a) - *(u16 *)(arg0 + 0x3e);
}

void func_020c94c8(u8 *arg0, u16 arg1, u16 arg2) {
    *(u16 *)(arg0 + 0x52) = arg1;
    *(u16 *)(arg0 + 0x54) = arg2;
    func_020c94dc(arg0);
}

void func_020c94dc(u8 *scrollList) {
    /* Align the bottom and top decorations at the list's right edge, then resize the third child. */
    u8 *child = ui_child_list_get(*(void **)(scrollList + UI_SCROLL_CHILDREN), 0);
    ((void (*)(u8 *, s16))(*(void **)(child + UI_CHILD_SET_X)))(child, *(s16 *)(scrollList + UI_SCROLL_X) + *(u16 *)(scrollList + UI_SCROLL_RIGHT_OFFSET) - *(s16 *)(child + UI_SCROLL_CHILD_WIDTH));
    ((void (*)(u8 *, s16))(*(void **)(child + UI_CHILD_SET_Y)))(child, *(s16 *)(scrollList + UI_SCROLL_Y) + *(u16 *)(scrollList + UI_SCROLL_BOTTOM_OFFSET) - *(s16 *)(child + UI_SCROLL_CHILD_HEIGHT));
    child = ui_child_list_get(*(void **)(scrollList + UI_SCROLL_CHILDREN), 1);
    ((void (*)(u8 *, s16))(*(void **)(child + UI_CHILD_SET_X)))(child, *(s16 *)(scrollList + UI_SCROLL_X) + *(u16 *)(scrollList + UI_SCROLL_RIGHT_OFFSET) - *(s16 *)(child + UI_SCROLL_CHILD_WIDTH));
    ((void (*)(u8 *, s16))(*(void **)(child + UI_CHILD_SET_Y)))(child, *(s16 *)(scrollList + UI_SCROLL_Y));
    func_020c9590(scrollList);
}

void func_020c9590(u8 *scrollList) {
    s16 thumbHeight = func_020c9808(scrollList);
    s16 hiddenItemCount = (s16)(*(u16 *)(scrollList + UI_SCROLL_ITEM_COUNT) - *(u16 *)(scrollList + UI_SCROLL_VISIBLE_COUNT));
    u8 *topDecoration = ui_child_list_get(*(void **)(scrollList + UI_SCROLL_CHILDREN), UI_SCROLL_TOP_CHILD);
    s16 thumbWidth = *(s16 *)(topDecoration + UI_SCROLL_CHILD_WIDTH);
    u8 *thumb = ui_child_list_get(*(void **)(scrollList + UI_SCROLL_CHILDREN), UI_SCROLL_THUMB_CHILD);
    /* Size the scrollbar thumb from the hidden-item count, retaining a minimum height. */
    if (hiddenItemCount > 0) thumbHeight -= (s16)(hiddenItemCount + func_020c9924(thumb + UI_SCROLL_THUMB_CHILDREN));
    if (thumbHeight < UI_SCROLL_THUMB_MIN_HEIGHT) thumbHeight = UI_SCROLL_THUMB_MIN_HEIGHT;
    *(u16 *)(thumb + UI_SCROLL_CHILD_HEIGHT) = thumbHeight;
    *(u16 *)(thumb + UI_SCROLL_CHILD_WIDTH) = thumbWidth;
}

/* Position the scrollbar thumb from the first visible item and track origin. */
void func_020c9610(u8 *scrollbar) {
    s16 trackX = 0;
    s16 trackY = 0;
    s32 pixelsPerItemBits;
    s32 firstVisibleBits;
    u8 *thumb;
    func_020c9680(scrollbar, &trackX, &trackY);
    pixelsPerItemBits = func_020c9888(scrollbar);
    firstVisibleBits = func_0201f8cc(*(u16 *)(scrollbar + UI_SCROLL_FIRST_VISIBLE));
    func_020201f4(firstVisibleBits, pixelsPerItemBits);
    trackY += func_0201ff0c();
    thumb = ui_child_list_get(*(void **)(scrollbar + UI_SCROLL_CHILDREN), UI_SCROLL_THUMB_CHILD);
    *(s16 *)(thumb + 0x3c) = trackY;
    *(s16 *)(thumb + 0x3a) = trackX;
    ui_widget_layout_slices(thumb);
}

/* Return the scrollbar track origin just below its top decoration. */
void func_020c9680(u8 *scrollbar, s16 *trackX, s16 *trackY) {
    u8 *topDecoration = ui_child_list_get(*(void **)(scrollbar + UI_SCROLL_CHILDREN), UI_SCROLL_TOP_CHILD);
    *trackY = *(s16 *)(topDecoration + 0x3c) + *(s16 *)(topDecoration + UI_SCROLL_CHILD_HEIGHT);
    *trackX = *(s16 *)(topDecoration + 0x3a);
}

/* Drag the scroll widget vertically, clamp it to the track, and refresh its slices. */
void func_020c96b4(u8 *scrollControl, u8 *widget) {
    s16 trackX = 0;
    s16 trackTop = 0;
    s32 trackBottom;
    func_020c9680(scrollControl, &trackX, &trackTop);
    trackBottom = trackTop + func_020c9808(scrollControl);
    {
        s16 limit = (s16)trackBottom;
        *(volatile s16 *)(widget + 0x3c) = *(s16 *)(scrollControl + UI_SCROLL_DRAG_START_Y) + (s16)(data_02162908[1] - *(s16 *)(scrollControl + UI_SCROLL_TOUCH_START_Y));
        if (*(volatile s16 *)(widget + 0x3c) < trackTop) {
            *(volatile s16 *)(widget + 0x3c) = trackTop;
        }
        {
            s16 height = *(volatile s16 *)(widget + 0x40);
            if (*(volatile s16 *)(widget + 0x3c) + height > limit) {
                *(volatile s16 *)(widget + 0x3c) = limit - height;
            }
        }
    }
    ui_widget_layout_slices(widget);
}

#pragma push
#pragma opt_lifetimes off
