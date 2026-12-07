/* 38 functions from 0x020C7408 to 0x020C83F4 (main), found by ds-decomp. */
#include "common.h"
#include "ui_widget_slices.h"
#include "sprite_manager.h"
#include "font_surface.h"
#include "ui_screen_layout.h"
#include "text_printer.h"
/* 28-byte geometry block at widget+0x30 (copied wholesale to slice children). */
struct UiWidgetGeomBlk { u32 words[7]; };
#define Copy28_020c7930 UiWidgetGeomBlk

extern void func_0210c5dc(void *);
extern u32 func_020c73b8(void);
extern void func_020c74fc(void *);
extern void func_020c753c(void *);
extern void func_020c7630(void *);
extern void func_020c7f6c(void *, s32, s16);
extern void func_020f4f04(void *);
extern void func_020f4ea4(u32, s32);
extern s32 _s32_div_f(s32, s32);
extern void func_020c6dbc(void);
extern void func_020c992c(void);
extern void *func_0210c594(s32, void *);
extern void *data_02155c3c;
extern void func_020c9940(void *);
extern u32 func_020c7754(u32 **);
extern void func_020c7818(void *);
extern void func_020c85e8(void *);
extern void *func_020a94b8(void *);
extern s32 func_020c73c0(void *);
extern void func_020c9b64(void *);
extern void func_020c9a04(void *, s32);
extern u32 func_020c9c34(void *);
extern u8 *ui_child_list_get(void *, u32);
extern void func_020c9b24(void *, u32, s32);
extern void ui_widget_layout_slices(void *);
extern void func_020c83f4(void *, void *, s32, s32);
extern void func_020c8310(void **);
extern void func_020c84ac(void *);
extern u32 data_02162880;
extern void func_020c8568(void *, s32, s32);
extern void func_020a9068(u8);
extern void func_0210db70(void *);
extern u8 *func_020a84b8(s32, s32);
extern void func_020c8640(void *, s32);
extern void func_0210dba0(void *);

#pragma opt_propagation off
s32 func_020c7760(u8 *widget, s32 centerX, s32 centerY) {
    u8 *sprite = *(u8 **)(widget + UI_CURSOR_SPRITE);
    u8 *affine = *(u8 **)(sprite + SPRITE_AFFINE);
    s32 scaleDivisorX = 2 * SPRITE_AFFINE_UNIT_SCALE - *(s32 *)(affine + SPRITE_AFFINE_SCALE_X);
    s32 scaleDivisorY = 2 * SPRITE_AFFINE_UNIT_SCALE - *(s32 *)(affine + SPRITE_AFFINE_SCALE_Y);
    s32 scaledWidth = _s32_div_f(*(s32 *)(sprite + SPRITE_WIDTH_WORD * 4) << 12, scaleDivisorX);
    s32 scaledHeight;
    /* Position the cursor sprite around the requested center using its affine scale. */
    centerX = (s16)(centerX - scaledWidth / 2);
    scaledHeight = _s32_div_f(*(s32 *)(sprite + SPRITE_HEIGHT_WORD * 4) << 12, scaleDivisorY);
    *(s32 *)(sprite + SPRITE_X) = centerX;
    *(s32 *)(*(u8 **)(widget + UI_CURSOR_SPRITE) + SPRITE_Y) = (s16)(centerY - scaledHeight / 2);
    return 0;
}
#pragma opt_propagation on
/* Initialize the widget and allocate its child-list state, returning zero on success. */
s32 func_020c77d8(u8 *widget) {
    if (widget != NULL) {
        func_020c6dbc();
        *(void **)(widget + 0x4c) = func_0210c594(8, data_02155c3c);
        func_020c992c();
        return 0;
    }
    func_020c7818(widget);
    return 1;
}

extern void func_020c7838(void *);
extern u32 func_020c73b8(void);
extern void func_020c74fc(void *);
extern void func_020c753c(void *);
/* Destroy the sliced widget's children, then release the widget itself. */
void func_020c7818(void *widget) {
    func_020c7838(widget);
    if (widget != NULL) {
        func_0210c5dc(widget);
    }
}

/* Destroy and free the widget's slice-child list, then clear its pointer. */
void func_020c7838(void *widget) {
    u8 *widgetBytes = widget;
    func_020c9940(*(void **)(widgetBytes + UI_WIDGET_SLICE_CHILDREN));
    if (*(void **)(widgetBytes + UI_WIDGET_SLICE_CHILDREN) != NULL) {
        func_0210c5dc(*(void **)(widgetBytes + UI_WIDGET_SLICE_CHILDREN));
        *(void **)(widgetBytes + UI_WIDGET_SLICE_CHILDREN) = NULL;
    }
    *(void **)(widgetBytes + UI_WIDGET_SLICE_CHILDREN) = NULL;
}

s32 func_020c786c(u8 *widget) {
    /* Invoke slice-child callbacks unless the widget's disabled flag is set. */
    if (func_020c73c0(widget) == 0) {
        return 2;
    }
    func_020c9b64(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN));
    return 0;
}

void func_020c7894(u8 *widget, u8 sliceMode) {
    /* Resize and populate the slice children, then lay them out for the selected mode. */
    u16 childIndex;
    *(u8 *)(widget + UI_WIDGET_SLICE_MODE) = sliceMode;
    switch (sliceMode) {
    case UI_WIDGET_SLICE_HORIZONTAL:
        func_020c9a04(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN), UI_WIDGET_HORIZONTAL_SLICE_COUNT);
        break;
    case UI_WIDGET_SLICE_NINE:
        func_020c9a04(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN), UI_WIDGET_NINE_SLICE_COUNT);
        break;
    }
    for (childIndex = 0; childIndex < func_020c9c34(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN)); childIndex++) {
        if (ui_child_list_get(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN), childIndex) == NULL) {
            func_020c9b24(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN), childIndex, 1);
        }
    }
    ui_widget_layout_slices(widget);
}

/* Layout slice children for mode 1 (3 horizontal) or mode 3 (3x3 / 9-slice). */
void ui_widget_layout_slices(void *widget) {
u8 *parent=widget,*child;
void *children=*(void **)(parent+0x4c);
switch(parent[0x50]) {
case 1: {
s16 edge_w=*(s16 *)(parent+0x36)/3;
s16 src_w=*(s16 *)(parent+0x3e);
if(*(s16 *)(parent+0x36)>src_w) edge_w=src_w/3;
child=ui_child_list_get(children,0);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32);
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34);
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=*(s16 *)(parent+0x38);
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a);
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c);
*(s16 *)(child+0x3e)=edge_w;
*(s16 *)(child+0x40)=*(s16 *)(parent+0x40);
child[0x43]=parent[0x43];

child=ui_child_list_get(children,1);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32)+edge_w;
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34);
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=*(s16 *)(parent+0x38);
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a)+edge_w;
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c);
*(s16 *)(child+0x3e)=src_w-edge_w*2;
*(s16 *)(child+0x40)=*(s16 *)(parent+0x40);
child[0x43]=parent[0x43];

child=ui_child_list_get(children,2);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32)+*(s16 *)(parent+0x36)-edge_w;
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34);
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=*(s16 *)(parent+0x38);
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a)+*(s16 *)(parent+0x3e)-edge_w;
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c);
*(s16 *)(child+0x3e)=edge_w;
*(s16 *)(child+0x40)=*(s16 *)(parent+0x40);
child[0x43]=parent[0x43];

break;
}
case 3: {
s16 edge_w=*(s16 *)(parent+0x36)/3;
s16 edge_h=*(s16 *)(parent+0x38)/3;
s16 mid_src_w,mid_src_h;
if(*(s16 *)(parent+0x36)>*(s16 *)(parent+0x3e)) edge_w=*(s16 *)(parent+0x3e)/3;
mid_src_w=*(s16 *)(parent+0x3e)-edge_w*2;
mid_src_h=*(s16 *)(parent+0x40)-edge_h*2;
child=ui_child_list_get(children,0);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32);
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34);
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a);
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c);
*(s16 *)(child+0x3e)=edge_w;
*(s16 *)(child+0x40)=edge_h;
child[0x43]=parent[0x43];

child=ui_child_list_get(children,1);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32)+edge_w;
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34);
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a)+edge_w;
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c);
*(s16 *)(child+0x3e)=mid_src_w;
*(s16 *)(child+0x40)=edge_h;
child[0x43]=parent[0x43];

child=ui_child_list_get(children,2);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32)+*(s16 *)(parent+0x36)-edge_w;
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34);
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a)+*(s16 *)(parent+0x3e)-edge_w;
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c);
*(s16 *)(child+0x3e)=edge_w;
*(s16 *)(child+0x40)=edge_h;
child[0x43]=parent[0x43];

child=ui_child_list_get(children,3);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32);
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34)+edge_h;
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a);
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c)+edge_h;
*(s16 *)(child+0x3e)=edge_w;
*(s16 *)(child+0x40)=mid_src_h;
child[0x43]=parent[0x43];

child=ui_child_list_get(children,4);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32)+edge_w;
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34)+edge_h;
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a)+edge_w;
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c)+edge_h;
*(s16 *)(child+0x3e)=mid_src_w;
*(s16 *)(child+0x40)=mid_src_h;
child[0x43]=parent[0x43];

child=ui_child_list_get(children,5);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32)+*(s16 *)(parent+0x36)-edge_w;
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34)+edge_h;
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a)+*(s16 *)(parent+0x3e)-edge_w;
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c)+edge_h;
*(s16 *)(child+0x3e)=edge_w;
*(s16 *)(child+0x40)=mid_src_h;
child[0x43]=parent[0x43];

child=ui_child_list_get(children,6);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32);
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34)+*(s16 *)(parent+0x38)-edge_h;
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a);
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c)+*(s16 *)(parent+0x40)-edge_h;
*(s16 *)(child+0x3e)=edge_w;
*(s16 *)(child+0x40)=edge_h;
child[0x43]=parent[0x43];

child=ui_child_list_get(children,7);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32)+edge_w;
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34)+*(s16 *)(parent+0x38)-edge_h;
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a)+edge_w;
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c)+*(s16 *)(parent+0x40)-edge_h;
*(s16 *)(child+0x3e)=mid_src_w;
*(s16 *)(child+0x40)=edge_h;
child[0x43]=parent[0x43];

child=ui_child_list_get(children,8);
*(struct UiWidgetGeomBlk *)(child+0x30)=*(struct UiWidgetGeomBlk *)(parent+0x30);
*(s16 *)(child+0x32)=*(s16 *)(parent+0x32)+*(s16 *)(parent+0x36)-edge_w;
*(s16 *)(child+0x34)=*(s16 *)(parent+0x34)+*(s16 *)(parent+0x38)-edge_h;
*(s16 *)(child+0x36)=edge_w;
*(s16 *)(child+0x38)=edge_h;
*(s16 *)(child+0x3a)=*(s16 *)(parent+0x3a)+*(s16 *)(parent+0x3e)-edge_w;
*(s16 *)(child+0x3c)=*(s16 *)(parent+0x3c)+*(s16 *)(parent+0x40)-edge_h;
*(s16 *)(child+0x3e)=edge_w;
*(s16 *)(child+0x40)=edge_h;
child[0x43]=parent[0x43];

break;
}
}
}

/* Move the slice widget and its children while preserving each child's relative position. */
void func_020c7f6c(void *widget, s32 x, s16 y) {
    u8 *self = (u8 *)widget;
    u16 childIndex;
    u32 childCount = func_020c9c34(*(void **)(self + UI_WIDGET_SLICE_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(self + UI_WIDGET_SLICE_CHILDREN), childIndex);
        *(s16 *)(child + UI_WIDGET_SLICE_X) = x + (*(s16 *)(child + UI_WIDGET_SLICE_X) - *(s16 *)(self + UI_WIDGET_SLICE_X));
        *(s16 *)(child + UI_WIDGET_SLICE_Y) = y + (*(s16 *)(child + UI_WIDGET_SLICE_Y) - *(s16 *)(self + UI_WIDGET_SLICE_Y));
    }
    *(s16 *)(self + UI_WIDGET_SLICE_X) = x;
    *(s16 *)(self + UI_WIDGET_SLICE_Y) = y;
}

extern void func_020c7f6c(void *, s32, s16);
void func_020c7fe4(u8 *arg0, s32 arg1) {
    func_020c7f6c(arg0, arg1, *(s16 *)(arg0 + 0x3c));
}

void func_020c7ff4(u8 *arg0, s32 arg1) {
    ((void (*)(u8 *, s16, s32))func_020c7f6c)(arg0, *(s16 *)(arg0 + 0x3a), arg1);
}

/* Apply the same draw depth to every slice child and remember it on the widget. */
void func_020c8008(u8 *widget, u8 depth) {
    u16 childIndex;
    u32 childCount = func_020c9c34(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN), childIndex);
        ((void (*)(u8 *, u8))(*(void **)(child + UI_DEPTH_CHILD_SET_DEPTH)))(child, depth);
    }
    *(u8 *)(widget + UI_DEPTH_CHILD_DEPTH) = depth;
}

/* Apply the same alpha value to every child of a slice widget. */
void func_020c805c(u8 *widget, s32 alpha) {
    u16 childIndex;
    u32 childCount = func_020c9c34(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN), childIndex);
        ((void (*)(u8 *, s32))(*(void **)(child + UI_FADE_SET_ALPHA)))(child, alpha);
    }
}

void func_020c80ac(u8 *widget, u8 offsetX, u8 offsetY) {
    /* Propagate changed draw offsets to every slice child. */
    u16 childIndex;
    u32 childCount;
    if (*(u8 *)(widget + UI_WIDGET_DRAW_OFFSET_X) == offsetX && *(u8 *)(widget + UI_WIDGET_DRAW_OFFSET_Y) == offsetY) {
        return;
    }
    childCount = func_020c9c34(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN));
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = ui_child_list_get(*(void **)(widget + UI_WIDGET_SLICE_CHILDREN), childIndex);
        ((void (*)(u8 *, u8, u8))(*(void **)(child + UI_WIDGET_SET_DRAW_OFFSET)))(child, offsetX, offsetY);
    }
    *(u8 *)(widget + UI_WIDGET_DRAW_OFFSET_X) = offsetX;
    *(u8 *)(widget + UI_WIDGET_DRAW_OFFSET_Y) = offsetY;
}

s32 func_020c8124(void) {
    return 5;
}

extern void func_020c6d78(void);
s32 func_020c812c(void) {
    func_020c6d78();
    return 0;
}

void func_020c813c(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

s32 func_020c8150(u8 *fade) {
    /* Advance the target's alpha fade and detach it once the duration has elapsed. */
    u8 *target = *(u8 **)(fade + UI_FADE_TARGET);
    u16 duration;
    if (!target) return UI_FADE_NO_TARGET;
    duration = *(u16 *)(fade + UI_FADE_DURATION);
    ++*(u16 *)(fade + UI_FADE_TICK);
    if (*(u16 *)(fade + UI_FADE_TICK) > duration) {
        switch (fade[UI_FADE_MODE]) {
        case UI_FADE_OUT: ((void (*)(void *, s32))*(void **)(target + UI_FADE_SET_ALPHA))(target, 0); break;
        case UI_FADE_IN: ((void (*)(void *, s32))*(void **)(target + UI_FADE_SET_ALPHA))(target, UI_FADE_MAX_ALPHA); break;
        }
        *(void **)(fade + UI_FADE_TARGET) = 0;
        *(u16 *)(fade + UI_FADE_TICK) = 0;
        return UI_FADE_COMPLETE;
    }
    switch (fade[UI_FADE_MODE]) {
    case UI_FADE_OUT: ((void (*)(void *, s32))*(void **)(target + UI_FADE_SET_ALPHA))(target, (u8)(UI_FADE_MAX_ALPHA - (s32)(31.0f * ((float)*(u16 *)(fade + UI_FADE_TICK) / (float)duration)))); break;
    case UI_FADE_IN: {
        u8 alpha = (s32)(31.0f * ((float)*(u16 *)(fade + UI_FADE_TICK) / (float)duration));
        ((void (*)(void *, s32))*(void **)(target + UI_FADE_SET_ALPHA))(target, alpha);
        break;
    }
    }
    return UI_FADE_RUNNING;
}

s32 func_020c8268(u8 *arg0) {
    arg0[0x38] = 0x1f;
    return 0;
}

/* Release the text widget's content, drawable and printer, then free the widget. */
void func_020c8278(u8 *widget) {
    func_020c85e8(widget);
    func_020c8310((void **)(widget + TEXT_WIDGET_DRAWABLE));
    func_020c84ac(widget);
    if (widget != NULL) {
        func_0210c5dc(widget);
    }
}

s32 func_020c82a8(u8 *widget) {
    /* Draw the visible text surface at the widget position plus its byte offsets. */
    if (func_020c73c0(widget) == 0) {
        return 2;
    }
    data_02162880 = *(u32 *)(widget + UI_TEXT_WIDGET_SURFACE);
    if (*(u8 *)(widget + 0x38) == 0) {
        return 3;
    }
    func_020c8568(widget, *(s16 *)(widget + UI_WIDGET_SLICE_X) + *(u8 *)(widget + 0x3e), *(s16 *)(widget + UI_WIDGET_SLICE_Y) + *(u8 *)(widget + 0x3f));
    func_020a9068(*(u8 *)(widget + 0x38));
    return 0;
}

/* Queue the widget's task, invoke its release callback, and clear the owning pointer. */
void func_020c8310(void **widgetSlot) {
    if (*widgetSlot == NULL) {
        return;
    }
    func_0210db70((u8 *)(*widgetSlot) + 0x20);
    ((void (*)(void *))(*(void **)((u8 *)(*widgetSlot) + 0xc)))(*widgetSlot);
    *widgetSlot = NULL;
}

/* Replace a widget's text surface and register it for updates; return nonzero on failure. */
s32 func_020c8344(u8 *widget, s32 widthShift, s32 heightShift) {
    u8 *surface;
    func_020c8310((void **)(widget + UI_TEXT_WIDGET_SURFACE));
    surface = func_020a84b8(widthShift, heightShift);
    *(u8 **)(widget + UI_TEXT_WIDGET_SURFACE) = surface;
    if (surface != NULL) {
        *(u32 *)(surface + TEXT_RENDERER_Z) = UI_TEXT_WIDGET_SURFACE_DEPTH;
        func_020c8640(widget, 0);
        func_0210dba0(*(u8 **)(widget + UI_TEXT_WIDGET_SURFACE) + FONT_TEXTURE_UPDATE_TASK);
        return 0;
    }
    func_020c8310((void **)(widget + UI_TEXT_WIDGET_SURFACE));
    return 1;
}

/* Clear the widget's text and replace its owned message archive. */
void func_020c83b0(u8 *widget, void *archiveName) {
    func_020c85e8(widget);
    *(void **)(widget + TEXT_WIDGET_OWNED_ALLOCATION) = func_020a94b8(archiveName);
}

/* Print a message from the widget's owned archive when one is loaded. */
void func_020c83d0(u8 *widget, s32 messageId, s32 alignment) {
    void *messageArchive = *(void **)(widget + TEXT_WIDGET_OWNED_ALLOCATION);
    if (messageArchive != NULL) {
        func_020c83f4(widget, messageArchive, messageId, alignment);
    }
}

