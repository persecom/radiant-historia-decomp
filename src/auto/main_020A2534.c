/* 12 functions from 0x020A18F8 to 0x020A28E0 (main), found by ds-decomp. */
#include "common.h"

extern u8 data_02160124;
extern u8 *data_021600b0;
extern void func_0209ee60(s32);
extern void func_0209ed58(s32, s32);
extern void func_0209f010(s32);
extern void func_0209edc8(s32, s32);
extern void func_020ec548(void *);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);

static inline BOOL in_rect_020a2664(s32 x, s32 y, s32 x0, s32 y0, s32 x1, s32 y1) {
    if (x >= x0 && x <= x1 && y >= y0 && y <= y1) {
        return TRUE;
    }
    return FALSE;
}
extern u16 data_021626b0[];
extern u16 data_02162908[];
extern u16 data_021626a8;
extern u8 data_02148aa8[];
extern s32 func_0209f424(s32);
extern void func_020a1750(s32);
extern void func_020a18c8(s32);
extern void func_0210d27c(s32);
extern s32 func_020a2754(s32, s32, s32, s32);
extern s32 func_02064b84(s32, s32, s32, s32);
extern s32 func_0210c28c(void *, void *, void *);
extern s32 func_020a1734(s32);
extern void func_0209ebec(u32, u32, u32, u32, u32);
extern void func_0210eb98(const u8 *, s32);
extern u8 *func_020f57e8(void);
#pragma push
#pragma optimization_level 3

#pragma pop

/* Draw the enabled flipped menu panel and selected-entry content. */
void func_020a2534(void) {
    u8 *menu = data_021600b0;
    if (*(u16 *)(menu + MENU_TRANSITION_FLAGS) & MENU_TRANSITION_DRAW_PANEL) {
        func_0209ee60(0xa);
    }
    if (*(u16 *)(menu + MENU_TRANSITION_FLAGS) & MENU_TRANSITION_DRAW_CONTENT) {
        func_0209ed58(0, 0);
    }
}

/* Draw the enabled menu panel and map layers at their requested depths. */
void func_020a2574(void) {
    u8 *menu = data_021600b0;
    if (*(u16 *)(menu + 0xe0) & 1) {
        func_0209f010(0xa);
    }
    if (*(u16 *)(menu + 0xe0) & 2) {
        func_0209edc8(0, 0);
    }
    if (*(u16 *)(menu + 0xe0) & 4) {
        func_0209f010(0x74);
    }
}

/* Release the menu's model entry and clear its associated ID. */
void func_020a25c8(void) {
    u8 *menu = data_021600b0;
    if (*(void **)(menu + 0x19c) != NULL) {
        func_020ec548(*(void **)(menu + 0x19c));
        *(void **)(menu + 0x19c) = NULL;
        *(u16 *)(menu + 0x198) = 0;
    }
}

/* Reset, set, clear, or test the menu's flag mask. */
s32 func_020a25fc(s32 operation, u32 flagMask) {
    u8 *menu = data_021600b0;
    if (operation == MENU_FLAGS_RESET) {
        *(u32 *)(menu + MENU_FLAGS_OFFSET) = 0;
        goto end;
    }
    if (operation == MENU_FLAGS_SET) {
        *(u32 *)(menu + MENU_FLAGS_OFFSET) |= flagMask;
        goto end;
    }
    if (operation == MENU_FLAGS_CLEAR) {
        *(u32 *)(menu + MENU_FLAGS_OFFSET) &= ~flagMask;
        goto end;
    }
    if (operation == MENU_FLAGS_TEST) {
        if (*(u32 *)(menu + MENU_FLAGS_OFFSET) & flagMask) {
            return 1;
        }
    }
end:
    return 0;
}

/* Scroll the menu strip when an active touch falls in either edge region. */
s32 func_020a2664(s32 touchX, s32 touchY, s32 touchActive) {
    u8 *menu = data_021600b0;
    if (touchActive == 0) {
        return 1;
    }
    *(s16 *)(menu + MENU_EDGE_SCROLL_TOUCH_Y) = touchY;
    if (in_rect_020a2664(touchX, touchY, MENU_EDGE_SCROLL_LEFT_MIN, MENU_EDGE_SCROLL_TOP, MENU_EDGE_SCROLL_LEFT_MAX, MENU_EDGE_SCROLL_BOTTOM)) {
        if (*(s32 *)(menu + MENU_EDGE_SCROLL_LEFT_ENABLED) == 1) {
            *(s16 *)(menu + MENU_EDGE_SCROLL_OFFSET) += menu[MENU_EDGE_SCROLL_STEP];
            if (*(s16 *)(menu + MENU_EDGE_SCROLL_OFFSET) > 0) {
                *(s16 *)(menu + MENU_EDGE_SCROLL_OFFSET) = 0;
            }
        }
        return 1;
    }
    if (in_rect_020a2664(touchX, touchY, MENU_EDGE_SCROLL_RIGHT_MIN, MENU_EDGE_SCROLL_TOP, MENU_EDGE_SCROLL_RIGHT_MAX, MENU_EDGE_SCROLL_BOTTOM)) {
        if (*(s32 *)(menu + MENU_EDGE_SCROLL_RIGHT_ENABLED) == 1) {
            *(s16 *)(menu + MENU_EDGE_SCROLL_OFFSET) -= menu[MENU_EDGE_SCROLL_STEP];
        }
        return 1;
    }
    return 0;
}

s32 func_020a2754(s32 left, s32 top, s32 width, s32 height)
{
    /* Test the stored touch position against an inclusive rectangle. */
    s32 right = left + width;
    u16 touchX;
    s32 bottom = top + height;
    int atOrRightOfLeft;
    u16 touchY = data_02162908[1];
    s32 inside;
    touchX = data_02162908[0];
    atOrRightOfLeft = touchX >= left;
    if (((atOrRightOfLeft && (touchX <= right)) && (touchY >= top)) && (touchY <= bottom))
    {
        inside = 1;
    }
    else
    {
        inside = 0;
    }
    return !(!inside);
}

/* Map a menu entry type to its field-opening transition variant. */
s32 func_020a27a8(s32 entryType) {
    switch (entryType) {
    case 1:
        return MENU_ENTRY_OPENING_DEFAULT;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return MENU_ENTRY_OPENING_VARIANT_1;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return MENU_ENTRY_OPENING_VARIANT_2;
    default:
        return MENU_ENTRY_OPENING_DEFAULT;
    }
}

u8 func_020a2814(void) {
    return data_02160124;
}

/* Allocate a zeroed menu-pool entry and initialize its identifier and state. */
void func_020a2824(u16 entryId) {
    void *entry = func_0210c594(0x14, data_02155c3c);
    *(u16 *)entry = entryId;
    *(u8 *)((u8 *)entry + 4) = 0;
}

/* Populate the menu entry pool with IDs 1 through 32. */
void func_020a2850(void) {
    u16 entryIndex;
    u8 *menu = data_021600b0;
    for (entryIndex = 0; entryIndex < MENU_ENTRY_POOL_COUNT; entryIndex++) {
        func_021167f0(menu + MENU_ENTRY_POOL_LIST, ((void *(*)(u16))func_020a2824)((u16)(entryIndex + 1)));
    }
}

extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
/* Unlink and free every entry in the menu entry pool. */
void func_020a2898(void) {
    u8 *menu = data_021600b0;
    void *entry;
    while ((entry = *(void **)(menu + MENU_ENTRY_POOL_LIST)) != NULL) {
        linked_list_remove(menu + MENU_ENTRY_POOL_LIST, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
}

