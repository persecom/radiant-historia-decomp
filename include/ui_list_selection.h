#ifndef UI_LIST_SELECTION_H
#define UI_LIST_SELECTION_H

/* Scrollable list fields and the visible row's selection identifier. */
enum UiListSelectionOffset {
    UI_LIST_VISIBLE_ROWS = 0x34,
    UI_LIST_CHILDREN = 0x30, UI_LIST_ENTRIES = 0x38,
    UI_LIST_ENTRY_ID = 0, UI_LIST_ENTRY_NEXT = 0x10,
    UI_LIST_ROW_WIDGET_TYPE = 0x72,
    UI_LIST_DEFAULT_ROW_WIDGET_TYPE = 0x0b,
    UI_LIST_ROW_REFRESH_METHOD = 0x50,
    UI_LIST_SCROLL_WIDGET_TYPE = 0x14,
    UI_LIST_CHILD_CONTAINER_BYTES = 8, UI_LIST_ENTRY_LINK_OFFSET = 0x0c,
    UI_LIST_ENTRY_BYTES = 0x14,
    UI_LIST_POSITION_X = 0x44, UI_LIST_POSITION_Y = 0x46,
    UI_LIST_DEPTH = 0x48, UI_LIST_CHILD_DEPTH = 0x38, UI_LIST_CHILD_SET_DEPTH = 0x1c,
    UI_LIST_SCROLL_WIDGET = 0x6c,
    UI_LIST_SCROLL_UPDATE_METHOD = 0x0c,
    UI_LIST_SCROLL_DRAW_METHOD = 8,
    UI_LIST_CONFIRMED = 0x75,
    /* Extended lists own a second child container and a styled panel widget. */
    UI_LIST_PANEL_CHILDREN = 0x8c, UI_LIST_PANEL_WIDGET = 0x90,
    UI_LIST_PANEL_WIDGET_TYPE = 0x0f,
    UI_LIST_PANEL_UPDATE_METHOD = 0x0c,
    UI_LIST_PANEL_DRAW_METHOD = 8,
    UI_LIST_PANEL_STYLE_X = 5, UI_LIST_PANEL_STYLE_Y = 3,
    UI_LIST_ROW_UPDATE = 0x18,
    UI_LIST_ROW_INDEX = 0x3a,
    /* Confirmation pulses remain active until their byte countdown expires. */
    UI_LIST_ROW_PULSE_ACTIVE = 0x40, UI_LIST_ROW_PULSE_COUNTDOWN = 0x44
};

/* Map panel children to style values and optionally refresh sliced geometry. */
typedef struct UiListChildStyleBinding {
    u16 childIndex;
    s16 valueIndex;
    s16 relayoutSlices;
} UiListChildStyleBinding;

#endif
