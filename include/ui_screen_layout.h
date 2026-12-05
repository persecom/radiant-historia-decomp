#ifndef UI_SCREEN_LAYOUT_H
#define UI_SCREEN_LAYOUT_H
/* Screen-owned widget list and refresh callbacks. */
enum UiScreenOffset {
    UI_SCREEN_CHILDREN = 0x30,
    UI_SCREEN_TAB_SELECTION = 0x39,
    UI_SCREEN_TAB_SELECTION_CHANGED = 0x76,
    UI_SCREEN_REFRESH_CALLBACK = 0x4c,
    UI_SCREEN_SECONDARY_CALLBACK = 0x50
};
/* Widget state callbacks take the same boolean for both state channels here. */
enum UiWidgetStateLayout {
    UI_WIDGET_STATE_CALLBACK = 0x24,
    UI_WIDGET_FRAME_ID = 0x30 /* Frame propagated to the widget's slices. */
};
/* Halfword positions in a ten-field widget layout row. */
enum UiWidgetLayoutField {
    UI_LAYOUT_SLOT, UI_LAYOUT_KIND, UI_LAYOUT_SOURCE_X, UI_LAYOUT_SOURCE_Y,
    UI_LAYOUT_SOURCE_WIDTH, UI_LAYOUT_SOURCE_HEIGHT, UI_LAYOUT_WIDTH,
    UI_LAYOUT_HEIGHT, UI_LAYOUT_SLICE_MODE, UI_LAYOUT_DEPTH
};
/* Compact animated-widget setup: child slot, screen coordinates, and animation. */
enum UiAnimatedWidgetField {
    UI_ANIMATED_SLOT, UI_ANIMATED_X, UI_ANIMATED_Y, UI_ANIMATED_ANIMATION
};
/* Tab builders preserve this five-entry ordering when filtering a visibility mask. */
typedef struct UiTabBitOrder {
    u16 v[5];
} UiTabBitOrder;

enum UiTabBuildConstants {
    UI_TAB_ORDER_COUNT = 5,
    UI_TAB_WIDGET_KIND = 14,
    UI_TAB_ID_OFFSET = 0x3e,
    UI_TAB_X_OFFSET = 0x34,
    UI_TAB_Y_OFFSET = 0x36,
    UI_TAB_SPACING = 20,
    UI_TAB_STANDARD_MASK = 31,
    UI_TAB_DISABLED_FLAG = 4
};
/* Tab widgets retain their owning screen for normal and selected style lookup. */
enum UiTabStyleLayout {
    UI_TAB_OWNER_SCREEN = 0x34
};
/* Screen depth changes preserve each child's relative draw order. */
enum UiScreenChildPosition {
    UI_SCREEN_CHILD_X = 0x38, UI_SCREEN_CHILD_Y = 0x3a
};
enum UiScreenDepthLayout {
    UI_RELATIVE_DEPTH_CHILDREN = 0x54, UI_RELATIVE_DEPTH_ORIGIN = 0x5c,
    UI_SCREEN_DEPTH = 0x38,
    UI_SCREEN_DEPTH_CHILD_COUNT = 6,
    UI_DEPTH_GROUP_CHILDREN = 0x30, UI_DEPTH_GROUP_ORIGIN = 0x38,
    UI_DEPTH_CHILD_SET_DEPTH = 0x1c,
    UI_DEPTH_CHILD_GET_KIND = 0x28,
    UI_DEPTH_CHILD_DEPTH = 0x43,
    UI_DEPTH_CHILD_TEXT_KIND = 4
};
/* Five category lists own CSV records with embedded previous/next links. */
enum UiCatalogLayout {
    UI_CATALOG_CATEGORY_COUNT = 5,
    UI_CATALOG_LIST_SIZE = 0x0c,
    UI_CATALOG_RECORD_NEXT = 0x28
};
/* Value rows widen their frame widgets and move the label to leave room for digits. */
enum UiValueRowLayout {
    UI_VALUE_ROW_FRAME_FIRST = 0, UI_VALUE_ROW_FRAME_SECOND = 3,
    UI_VALUE_ROW_LABEL = 2, UI_VALUE_ROW_FRAME_WIDTH = 200,
    UI_VALUE_ROW_LABEL_X = 20, UI_VALUE_ROW_WIDGET_WIDTH = 0x3e
};
/* Panel child resizing also updates the inset scroll viewport. */
enum UiPanelResizeLayout {
    UI_PANEL_RESIZE_CHILDREN = 0x8c, UI_PANEL_SCROLL_VIEWPORT = 0x6c,
    UI_PANEL_WIDGET_WIDTH = 0x3e, UI_PANEL_WIDGET_HEIGHT = 0x40,
    UI_PANEL_SLICE_WIDGET_KIND = 5, UI_PANEL_VIEWPORT_INSET = 8
};
/* Source rectangle copied to each tab's image widget. */
typedef struct UiTabSourceRect {
    u16 x, y, width, height;
} UiTabSourceRect;
/* Packed source rectangles for all five tab categories. */
typedef struct UiTabSourceRectTable {
    u16 v[20];
} UiTabSourceRectTable;
enum UiTabStyleStorage {
    UI_TAB_STYLE_BASE = 0x30,
    UI_TAB_NORMAL_IMAGES = 0x0a, UI_TAB_SELECTED_IMAGES = 0x14,
    UI_TAB_SOURCE_RECTS = 0x1e,
    UI_TAB_SOURCE_RECT_SIZE = 8
};
/* Three child widgets each have normal and active frame IDs. */
enum UiScreenFramePairs {
    UI_SCREEN_FRAME_PAIR_0_NORMAL = 0x46, UI_SCREEN_FRAME_PAIR_0_ACTIVE = 0x48,
    UI_SCREEN_FRAME_PAIR_1_NORMAL = 0x4a, UI_SCREEN_FRAME_PAIR_1_ACTIVE = 0x4c,
    UI_SCREEN_FRAME_PAIR_2_NORMAL = 0x4e, UI_SCREEN_FRAME_PAIR_2_ACTIVE = 0x50
};
/* Default geometry for the callback-driven widget initialized at 020c874c. */
enum UiCallbackWidgetLayout {
    UI_CALLBACK_WIDGET_FIELD_36 = 0x36, UI_CALLBACK_WIDGET_FIELD_38 = 0x38,
    UI_CALLBACK_WIDGET_WIDTH = 0x3e, UI_CALLBACK_WIDGET_HEIGHT = 0x40,
    UI_CALLBACK_WIDGET_CALLBACK = 0x48,
    UI_CALLBACK_WIDGET_DEFAULT_EXTENT = 16
};
/* Widget draw callbacks return 2 when their visibility gate skips rendering. */
enum UiWidgetDrawResult { UI_WIDGET_DRAW_COMPLETE = 0, UI_WIDGET_DRAW_SKIPPED = 2 };
/* Composite content children inherit these signed screen coordinates on insertion. */
enum UiCompositePosition { UI_COMPOSITE_X = 0x58, UI_COMPOSITE_Y = 0x5a };
#endif
