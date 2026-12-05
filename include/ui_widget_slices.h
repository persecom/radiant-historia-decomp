#ifndef UI_WIDGET_SLICES_H
#define UI_WIDGET_SLICES_H
/* Slice widgets own a child list and select horizontal or nine-slice layout. */
enum UiWidgetSliceLayout {
    UI_WIDGET_SLICE_CHILDREN = 0x4c,
    UI_TEXT_WIDGET_SURFACE = 0x30, UI_TEXT_WIDGET_SURFACE_DEPTH = 0x2e000,
    UI_WIDGET_SET_DRAW_OFFSET = 0x24,
    UI_WIDGET_DRAW_OFFSET_X = 0x44, UI_WIDGET_DRAW_OFFSET_Y = 0x45,
    UI_WIDGET_SLICE_X = 0x3a, UI_WIDGET_SLICE_Y = 0x3c,
    UI_WIDGET_SLICE_MODE = 0x50,
    UI_WIDGET_SLICE_HORIZONTAL = 1,
    UI_WIDGET_SLICE_NINE = 3,
    UI_WIDGET_HORIZONTAL_SLICE_COUNT = 3,
    UI_WIDGET_NINE_SLICE_COUNT = 9
};
/* Scalar animation widget fields; the signed step stops at the target. */
enum UiScalarAnimationLayout {
    UI_SCALAR_VALUE = 0x4c,
    UI_SCALAR_TARGET = 0x54,
    UI_SCALAR_STEP = 0x58
};
#endif
