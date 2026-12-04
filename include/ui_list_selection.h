#ifndef UI_LIST_SELECTION_H
#define UI_LIST_SELECTION_H

/* Scrollable list fields and the visible row's selection identifier. */
enum UiListSelectionOffset {
    UI_LIST_VISIBLE_ROWS = 0x34,
    UI_LIST_POSITION_X = 0x44, UI_LIST_POSITION_Y = 0x46,
    UI_LIST_SCROLL_WIDGET = 0x6c,
    UI_LIST_CONFIRMED = 0x75,
    UI_LIST_ROW_UPDATE = 0x18,
    UI_LIST_ROW_INDEX = 0x3a
};

/* Map panel children to style values and optionally refresh sliced geometry. */
typedef struct UiListChildStyleBinding {
    u16 childIndex;
    s16 valueIndex;
    s16 relayoutSlices;
} UiListChildStyleBinding;

#endif
