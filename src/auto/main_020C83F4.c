/* 52 functions from 0x020C83F4 to 0x020C93F4 (main), found by ds-decomp. */
#include "common.h"
#include "text_printer.h"
#include "ui_screen_layout.h"
typedef struct Row_020c9000 { u16 id; s16 dir; u16 mask; } Row_020c9000;
typedef struct Table_020c9000 { u16 v[6]; } Table_020c9000;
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
/* Prepare the text drawable and print a message through its persistent printer or a temporary one. */
void func_020c83f4(u8 *widget, s32 messageFile, s32 messageId, s32 alignment) {
    (*(void (**)(void *))(*(u8 **)(widget + TEXT_WIDGET_DRAWABLE) + TEXT_DRAWABLE_PREPARE_METHOD))(*(void **)(widget + TEXT_WIDGET_DRAWABLE));
    (*(void (**)(void *))(*(u8 **)(widget + TEXT_WIDGET_DRAWABLE) + TEXT_DRAWABLE_CLEAR_METHOD))(*(void **)(widget + TEXT_WIDGET_DRAWABLE));
    if (*(void **)(widget + TEXT_WIDGET_PRINTER) != NULL) {
        func_020a9610(widget + TEXT_WIDGET_PRINT_STATE, messageFile, messageId, *(void **)(widget + TEXT_WIDGET_DRAWABLE), 0, 0);
        func_020a98ac(*(void **)(widget + TEXT_WIDGET_PRINTER));
        func_020a98f4(*(void **)(widget + TEXT_WIDGET_PRINTER));
    } else {
        func_0203bc34(messageFile, *(void **)(widget + TEXT_WIDGET_DRAWABLE), messageId, 0, 0, alignment);
    }
}

/* Prepare and clear the widget's text drawable. */
void func_020c8488(u8 *widget) {
    (*(void (**)(void *))(*(u8 **)(widget + TEXT_WIDGET_DRAWABLE) + TEXT_DRAWABLE_PREPARE_METHOD))(*(void **)(widget + TEXT_WIDGET_DRAWABLE));
    (*(void (**)(void *))(*(u8 **)(widget + TEXT_WIDGET_DRAWABLE) + TEXT_DRAWABLE_CLEAR_METHOD))(*(void **)(widget + TEXT_WIDGET_DRAWABLE));
}

/* Unqueue and free the widget's scheduled text printer. */
void func_020c84ac(u8 *widget) {
    if (*(void **)(widget + TEXT_WIDGET_PRINTER) != NULL) {
        func_020a98a0(*(void **)(widget + TEXT_WIDGET_PRINTER));
        if (*(void **)(widget + TEXT_WIDGET_PRINTER) != NULL) {
            func_0210c5dc(*(void **)(widget + TEXT_WIDGET_PRINTER));
            *(void **)(widget + TEXT_WIDGET_PRINTER) = NULL;
        }
        *(void **)(widget + TEXT_WIDGET_PRINTER) = NULL;
    }
}

/* Replace the widget's scheduled printer and bind it to the current drawable. */
void func_020c84e8(u8 *widget, s32 printerOption20, s32 printerOption24) {
    func_020c84ac(widget);
    *(void **)(widget + TEXT_WIDGET_PRINTER) = func_0210c594(TEXT_TASK_SIZE, data_02155c3c);
    *(void **)(widget + TEXT_WIDGET_PRINT_STATE + TEXT_STATE_DRAWABLE) = *(void **)(widget + TEXT_WIDGET_DRAWABLE);
    func_020a9830(*(void **)(widget + TEXT_WIDGET_PRINTER), widget + TEXT_WIDGET_PRINT_STATE, printerOption20, printerOption24, 0, 0);
}

void func_020c8548(u8 *arg0, s32 arg1) {
    *(s32 *)(*(u8 **)(arg0 + 0x30) + 0x44) = arg1 << 12;
}

void func_020c8558(u8 *arg0, s32 arg1) {
    *(s32 *)(*(u8 **)(arg0 + 0x30) + 0x48) = arg1 << 12;
}

void func_020c8568(u8 *widget, s32 drawableValue44, s32 drawableValue48) {
    /* Set both drawable properties, converting the integer values to 20.12 fixed point. */
    func_020c8548(widget, drawableValue44);
    func_020c8558(widget, drawableValue48);
}

void func_020c8588(u8 *arg0, u16 arg1) {
    *(u16 *)(arg0 + 0x3a) = arg1;
}

void func_020c8590(u8 *arg0, u16 arg1) {
    *(u16 *)(arg0 + 0x3c) = arg1;
}

void func_020c8598(u8 *arg0, s32 arg1) {
    *(s32 *)(*(u8 **)(arg0 + 0x30) + 0x4c) += arg1 << 12;
}

extern void func_020c8548(u8 *, s32);
extern void func_020c8558(u8 *, s32);
void func_020c85ac(u8 *arg0, s32 arg1) {
    *(s32 *)(*(u8 **)(arg0 + 0x30) + 0x4c) = arg1 << 12;
}

void func_020c85bc(u8 *arg0, s32 arg1) {
    *(s32 *)(*(u8 **)(arg0 + 0x30) + 0x4c) = arg1 << 12;
}

u8 func_020c85cc(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0x30);
    if (p == NULL) {
        return 0x2d;
    }
    return *(s32 *)(p + 0x4c) >> 12;
}

extern void func_020c9940(void *);
extern void func_020a9544(void *);
/* Clear the text drawable and release its owned allocation and buffer. */
void func_020c85e8(u8 *widget) {
    (*(void (**)(void *))(*(u8 **)(widget + TEXT_WIDGET_DRAWABLE) + TEXT_DRAWABLE_PREPARE_METHOD))(*(void **)(widget + TEXT_WIDGET_DRAWABLE));
    (*(void (**)(void *))(*(u8 **)(widget + TEXT_WIDGET_DRAWABLE) + TEXT_DRAWABLE_CLEAR_METHOD))(*(void **)(widget + TEXT_WIDGET_DRAWABLE));
    if (*(void **)(widget + TEXT_WIDGET_OWNED_ALLOCATION) != NULL) {
        func_020a9544(*(void **)(widget + TEXT_WIDGET_OWNED_ALLOCATION));
        *(void **)(widget + TEXT_WIDGET_OWNED_ALLOCATION) = NULL;
    }
}

s32 func_020c8624(void) {
    return 4;
}

void func_020c862c(u8 *arg0, u8 arg1) {
    arg0[0x38] = arg1;
}

void func_020c8634(u8 *arg0, u8 arg1, u8 arg2) {
    arg0[0x3e] = arg1;
    arg0[0x3f] = arg2;
}

extern void func_020a8810(void *);
extern void func_020a30c4(u16);
void func_020c8640(u8 *arg0) {
    func_020a8810(*(void **)(arg0 + 0x30));
}

extern u16 data_021628fa[];
extern u16 data_021628f8;
extern s16 data_02162908[];
extern s32 func_020c73d8(void *);
extern void func_020c738c(void *, s32, s32);
s32 func_020c8650(u8 *widget) {
    /* Track touch selection against the widget's inclusive screen rectangle. */
    u8 wasTouched = func_020c73d8(widget);
    s32 x, y, right, bottom, touchX, touchY;
    u8 inside;
    u8 *drawable;
    if (func_020c73d8(widget)) {
        if (data_021628fa[0] == 0) return UI_TOUCH_NO_EVENT;
        func_020c738c(widget, 0, MENU_WIDGET_TOUCHED);
    } else {
        if (data_021628f8 == 0) return UI_TOUCH_NO_EVENT;
        if ((u16)data_02162908[2] == 0) return UI_TOUCH_NO_EVENT;
    }
    drawable = *(u8 **)(widget + TEXT_WIDGET_DRAWABLE);
    y = *(s16 *)(widget + TEXT_WIDGET_HIT_Y);
    x = *(s16 *)(widget + TEXT_WIDGET_HIT_X);
    right = x + *(s32 *)(drawable + TEXT_DRAWABLE_WIDTH);
    bottom = y + *(s32 *)(drawable + TEXT_DRAWABLE_HEIGHT);
    touchX = data_02162908[0];
    touchY = data_02162908[1];
    inside = contains_020c8650(x, y, right, bottom, touchX, touchY);
    if (inside) {
        if (!wasTouched) func_020c738c(widget, MENU_WIDGET_TOUCHED, MENU_WIDGET_TOUCHED);
        return UI_TOUCH_HIT;
    }
    return UI_TOUCH_MISS;
}

extern void func_020c6dbc(void *);
void func_020c8794(u8 *arg0);
/* Initialize the callback widget with its handler and default geometry. */
s32 func_020c874c(u8 *widget) {
    func_020c6dbc(widget);
    *(void **)(widget + UI_CALLBACK_WIDGET_CALLBACK) = (void *)func_020c8794;
    *(u16 *)(widget + UI_CALLBACK_WIDGET_FIELD_36) = UI_CALLBACK_WIDGET_DEFAULT_EXTENT;
    *(u16 *)(widget + UI_CALLBACK_WIDGET_FIELD_38) = UI_CALLBACK_WIDGET_DEFAULT_EXTENT;
    *(u16 *)(widget + UI_CALLBACK_WIDGET_WIDTH) = UI_CALLBACK_WIDGET_DEFAULT_EXTENT;
    *(u16 *)(widget + UI_CALLBACK_WIDGET_HEIGHT) = UI_CALLBACK_WIDGET_DEFAULT_EXTENT;
    return 0;
}

void func_020c8780(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

void func_020c8794(u8 *arg0) {
    func_020a30c4(*(u16 *)(arg0 + 0x4c));
}

s32 func_020c87a4(u8 *widget) {
    /* Initialize the widget and lazily allocate its twelve-slot child list. */
    func_020c77d8(widget);
    if (*(void **)(widget + COMPOSITE_WIDGET_CHILDREN) == NULL) {
        *(void **)(widget + COMPOSITE_WIDGET_CHILDREN) = func_0210c594(UI_CHILD_LIST_SIZE, data_02155c3c);
        func_020c992c();
        func_020c9a04(*(void **)(widget + COMPOSITE_WIDGET_CHILDREN), COMPOSITE_WIDGET_INITIAL_CHILD_SLOTS);
    }
    *(u8 *)(widget + 0x5c) = *(u8 *)(widget + 0x43) - 1;
    return 0;
}

extern void func_020c8818(void *);
/* Destroy the composite widget's children and base state, then free the widget. */
void func_020c87f8(void *widget) {
    func_020c8818(widget);
    if (widget != NULL) {
        func_0210c5dc(widget);
    }
}

/* Destroy the composite widget's child list, then release its base widget resources. */
void func_020c8818(void *widget) {
    if (*(void **)((u8 *)widget + COMPOSITE_WIDGET_CHILDREN) != NULL) {
        func_020c9940(*(void **)((u8 *)widget + COMPOSITE_WIDGET_CHILDREN));
        if (*(void **)((u8 *)widget + COMPOSITE_WIDGET_CHILDREN) != NULL) {
            func_0210c5dc(*(void **)((u8 *)widget + COMPOSITE_WIDGET_CHILDREN));
            *(void **)((u8 *)widget + COMPOSITE_WIDGET_CHILDREN) = NULL;
        }
        *(void **)((u8 *)widget + COMPOSITE_WIDGET_CHILDREN) = NULL;
    }
    func_020c7838(widget);
}

/* Draw the composite widget's base and children when its visibility gate permits. */
s32 func_020c885c(u8 *widget) {
    if (func_020c73c0(widget) == 0) {
        return UI_WIDGET_DRAW_SKIPPED;
    }
    func_020c786c(widget);
    func_020c9b64(*(void **)(widget + COMPOSITE_WIDGET_CHILDREN));
    return UI_WIDGET_DRAW_COMPLETE;
}

#pragma scheduling off
