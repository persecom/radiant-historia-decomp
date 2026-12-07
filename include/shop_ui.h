#ifndef SHOP_UI_H
#define SHOP_UI_H
/* Three embedded scheduler records drive shop logic and rendering. */
enum ShopTaskLayout {
    SHOP_WORK_BYTES = 0x3448, SHOP_TASK_CALLBACK = 0, SHOP_TASK_PRIORITY = 4,
    SHOP_UPDATE_TASK = 0, SHOP_SCENE_DRAW_TASK = 0x14,
    SHOP_PANEL_DRAW_TASK = 0x28, SHOP_TASK_DEFAULT_PRIORITY = 1000
};
/* Active map markers retain grid coordinates and computed screen coordinates. */
enum UiMapMarkerLayout {
    UI_MAP_MARKER_GRID_X = 4, UI_MAP_MARKER_GRID_Y = 8,
    UI_MAP_MARKER_SCREEN_X = 0x10, UI_MAP_MARKER_SCREEN_Y = 0x12,
    UI_MAP_MARKER_NEXT = 0x18,
    UI_MAP_MARKER_X_BIAS = 32, UI_MAP_MARKER_Y_BIAS = 12
};
/* Digit atlas index used to suppress leading zeroes. */
enum ShopNumberDigit { SHOP_NUMBER_BLANK_DIGIT = 10 };
/* Shop entry/exit brightness transitions and Select-triggered shared-state toggle. */
enum ShopSessionConstant {
    SHOP_BOTH_SCREENS = 3, SHOP_FADE_IN_FRAMES = 16,
    SHOP_FADE_OUT_FRAMES = 1, SHOP_BLACK_BRIGHTNESS = -16,
    SHOP_SELECT_BUTTON = 4, SHOP_SHARED_TOGGLE = 0x12a,
    SHOP_SESSION_RETURN = 2
};

/* Byte offsets in the shop's shared menu records. */
/* Five visible item names have independent text-rendering work records. */
enum ShopItemNameLayout {
    SHOP_ITEM_NAME_COUNT = 5, SHOP_ITEM_NAME_STRIDE = 0x50,
    SHOP_ITEM_NAME_WIDGETS = 0x3ec, SHOP_ITEM_NAME_PRINTERS = 0x3f0,
    SHOP_ITEM_NAME_REQUESTS = 0x424,
    SHOP_EQUIPMENT_NAME_RESOURCE = 0x160, SHOP_ITEM_NAME_RESOURCE = 0x15c,
    SHOP_LIST_FIRST_ITEM = 0x2a98, SHOP_EQUIPPED_ITEM_IDS = 0x38
};
enum ShopRecordOffset {
    SHOP_MONEY = 0x258,
    SHOP_MODE = 0x263,
    SHOP_ITEM_ID = 4,
    SHOP_EQUIPMENT_SLOT = 0x2aa8,
    SHOP_PURCHASE_QUANTITY = 0x2aac
};
/* The lower menu panel follows animation record 1's vertical offset. */
/* Animation record 0 repeatedly slides horizontally, pauses, then exits. */
enum ShopPanelCycle {
    SHOP_PANEL_CYCLE_TIMER = 8, SHOP_PANEL_CYCLE_STATE = 13,
    SHOP_PANEL_ENTER = 0, SHOP_PANEL_HOLD = 1, SHOP_PANEL_EXIT = 2,
    SHOP_PANEL_START_X = 256, SHOP_PANEL_EXIT_DISTANCE = 100,
    SHOP_PANEL_SLIDE_FRAMES = 30, SHOP_PANEL_HOLD_FRAMES = 60
};
enum ShopLowerPanelLayout {
    SHOP_LOWER_PANEL_ANIMATION = 1, SHOP_PANEL_ANIMATION_Y = 4,
    SHOP_LOWER_PANEL_BASE_Y = 0x87, SHOP_LOWER_PANEL_TEXTURE = 0x14
};
/* Texture, text, and highlight storage owned by the shop view. */
enum { SHOP_VIEW_SIZE = 0x6cc };
enum ShopHighlightLayout {
    SHOP_HIGHLIGHT_CURRENT = 0x6bc, SHOP_HIGHLIGHT_PREVIOUS = 0x6c0,
    SHOP_HIGHLIGHT_TIMER = 0x6c4, SHOP_HIGHLIGHT_TICKS = 4,
    SHOP_LIST_DISPLAY_MODE = 0x3440
};
enum ShopTouchRepeatField {
    SHOP_TOUCH_SELECTION,
    SHOP_TOUCH_HELD_FRAMES,
    SHOP_TOUCH_RELEASED,
    SHOP_TOUCH_REPEAT
};
/* Byte offset of the main option; -1 clears the touch selection. */
enum ShopMainTouchLayout { SHOP_MAIN_SELECTED_OPTION = 0x3438, SHOP_TOUCH_NONE = -1 };
/* Shop controller phases share a delay counter with submenu input. */
enum ShopControllerLayout {
    SHOP_PHASE = 0x3434, SHOP_DELAY = 0x343c,
    SHOP_SUBMENU_STATE = 0x3442, SHOP_FINISHED = 0x3444
};
enum ShopControllerPhase {
    SHOP_OPEN_MAIN = 0, SHOP_WAIT_MAIN = 1, SHOP_MAIN_INPUT = 2,
    SHOP_WAIT_SUBMENU = 3, SHOP_SUBMENU_INPUT = 4,
    SHOP_FADE_OUT = 5, SHOP_COMPLETE = 6
};
/* Message resources and eight 0x50-byte shop text rows. */
enum ShopTextLayout {
    SHOP_TEXT_RESOURCES = 0x13c, SHOP_TEXT_HELP_RESOURCE = 0x140,
    SHOP_TEXT_HELP_ALT_RESOURCE = 0x144, SHOP_TEXT_NAME_RESOURCE = 0x148,
    SHOP_TEXT_WARNING_RESOURCE = 0x14c,
    SHOP_TEXT_WIDGETS = 0x16c, SHOP_TEXT_PRINTERS = 0x170,
    SHOP_TEXT_REQUESTS = 0x1a4, SHOP_TEXT_ROW_STRIDE = 0x50,
    SHOP_TEXT_WARNING_WIDGET = 0x2fc, SHOP_TEXT_WARNING_PRINTER = 0x300,
    SHOP_TEXT_WARNING_REQUEST = 0x334, SHOP_TEXT_PALETTE = 22,
    SHOP_TEXT_WRAP_WIDTH = 240, SHOP_TEXT_LINE_HEIGHT = 16,
    SHOP_TEXT_RESOURCE_COUNT = 5, SHOP_TEXT_ROW_COUNT = 8
};
/* Additional item-name and equipment-description text rows. */
enum ShopItemTextLayout {
    SHOP_ITEM_EXTRA_RESOURCE = 0x164, SHOP_EQUIPMENT_EXTRA_RESOURCE = 0x168,
    SHOP_SELECTED_NAME_WIDGET = 0x57c, SHOP_SELECTED_NAME_PRINTER = 0x580,
    SHOP_SELECTED_NAME_REQUEST = 0x5b4,
    SHOP_EQUIPMENT_DESCRIPTION_WIDGET = 0x5cc,
    SHOP_EQUIPMENT_DESCRIPTION_PRINTER = 0x5d0,
    SHOP_EQUIPMENT_DESCRIPTION_REQUEST = 0x604
};
/* CSV stock entries are kept only when the item's availability byte equals one. */
enum ShopStockLayout {
    SHOP_STOCK_SHOP_ID = 0x3441, SHOP_STOCK_ITEM_IDS = 0x2a48,
    SHOP_STOCK_COUNT = 0x2a9c, SHOP_STOCK_ITEM_AVAILABILITY = 7,
    SHOP_STOCK_ITEM_AVAILABLE = 1, SHOP_STOCK_PATH_SIZE = 0x40
};
/* Framed message panel used by shop submenu state 4. */
enum ShopSubmenuPanelLayout {
    SHOP_SUBMENU_PANEL_TEXTURE = 0x94,
    SHOP_SUBMENU_PANEL_FRAME = 0x6a,
    SHOP_SUBMENU_PANEL_ICON = 0x6b,
    SHOP_SUBMENU_PANEL_TEXT_ROW = 6,
    SHOP_SUBMENU_PANEL_TEXT_PALETTE = 0x1e,
    SHOP_SUBMENU_PANEL_MESSAGE = 2,
    SHOP_SUBMENU_STATE3_MESSAGE = 0xa,
    SHOP_PANEL_OPAQUE_ALPHA = 0x1f
};
/* Text widget visibility and 20.12 screen coordinates. */
enum ShopTextWidgetLayout {
    SHOP_TEXT_WIDGET_VISIBLE = 0x40,
    SHOP_TEXT_WIDGET_X = 0x44, SHOP_TEXT_WIDGET_Y = 0x48,
    SHOP_TEXT_WIDGET_Z = 0x4c, SHOP_TEXT_COORD_SHIFT = 12
};
/* Equipment comparison uses a copy of the selected character's 0x128-byte record. */
enum ShopEquipmentPreviewLayout {
    SHOP_PREVIEW_CHARACTER_BYTES = 0x128,
    SHOP_PREVIEW_STATE_BYTES = 0x264, SHOP_PREVIEW_PARTY_SLOT_COUNT = 7,
    SHOP_PREVIEW_PARTY_STATE = 0x258,
    SHOP_PREVIEW_CHARACTER_COUNT = 0x254, SHOP_PREVIEW_CHARACTER_ID = 0x42,
    SHOP_PREVIEW_CURRENT_HP = 0x10, SHOP_PREVIEW_BASE_HP = 0x12,
    SHOP_PREVIEW_CURRENT_MP = 0x14, SHOP_PREVIEW_BASE_MP = 0x16,
    SHOP_PREVIEW_HP_BONUS = 0x24, SHOP_PREVIEW_MP_BONUS = 0x26,
    SHOP_PREVIEW_CHARACTER_INDEX = 0x250, SHOP_PREVIEW_CHARACTER_IDS = 0x25c,
    SHOP_PREVIEW_WEAPON_ID = 0x38, SHOP_PREVIEW_ARMOR_ID = 0x3a,
    SHOP_PREVIEW_ACCESSORY_IDS = 0x3c,
    SHOP_PREVIEW_WEAPON_BONUSES = 0x7c, SHOP_PREVIEW_ARMOR_BONUSES = 0x9e,
    SHOP_PREVIEW_ACCESSORY_BONUSES = 0xc0,
    SHOP_EQUIPMENT_CHARACTER_MASK = 8, SHOP_EQUIPMENT_BONUSES = 0x14,
    SHOP_EQUIPMENT_BONUS_BYTES = 0x22
};
enum ShopEquipmentPreviewResult {
    SHOP_PREVIEW_NOT_EQUIPMENT = 0, SHOP_PREVIEW_INCOMPATIBLE = 1,
    SHOP_PREVIEW_COMPATIBLE = 2
};
/* Input handlers return a transition request; confirmed actions pause input for six frames. */
enum ShopInputResult {
 SHOP_INPUT_IDLE = 0, SHOP_INPUT_CONFIRM = 2, SHOP_INPUT_CANCEL = 3,
 SHOP_INPUT_COMPLETE = 4, SHOP_INPUT_DELAY_TICKS = 6
};
/* Paired shop models slide inward from opposite screen edges. */
enum ShopSlidingModelLayout {
    SHOP_SLIDE_OBJECT = 0, SHOP_SLIDE_SIDE = 6,
    SHOP_SLIDE_DISTANCE = 8, SHOP_SLIDE_FLAGS = 10,
    SHOP_SLIDE_IN = 1, SHOP_SLIDE_OUT = 2,
    SHOP_SLIDE_STEP = 4, SHOP_SLIDE_LIMIT = 128, SHOP_SCREEN_WIDTH = 256,
    SHOP_SLIDE_MODEL_FLAGS = 4, SHOP_SLIDE_MODEL_X = 0x14,
    SHOP_SLIDE_MODEL_Y = 0x18, SHOP_SLIDE_MODEL_Z = 0x1c,
    SHOP_SLIDE_LEFT = 0, SHOP_SLIDE_RIGHT = 1,
    SHOP_SLIDE_RESOURCE_BLOCK_SHIFT = 14,
    SHOP_SLIDE_RESOURCE_VALUE = 0x4000,
    SHOP_SLIDE_INITIAL_Y = 0x40000, SHOP_SLIDE_INITIAL_Z = 0x257000,
    SHOP_SLIDE_RESOURCE_DRAW_FLAGS = 0x70, SHOP_SLIDE_RESOURCE_FLAG_2 = 2
};
/* Owned sliding-model records in the shop object manager. */
enum ShopObjectManagerLayout {
    SHOP_OBJECT_MANAGER_SLIDE_0 = 12,
    SHOP_OBJECT_MANAGER_SLIDE_1 = 16,
    SHOP_OBJECT_MANAGER_MESSAGE = 0x14,
    SHOP_OBJECT_MANAGER_BYTES = 0x1c, SHOP_SLIDE_RECORD_BYTES = 0xc,
    SHOP_OBJECT_LIST_LINK_OFFSET = 0x60
};
/* Flags controlling the shared event-message presentation. */
enum EventMessageLayout {
    EVENT_MESSAGE_FLAGS = 0x108,
    EVENT_MESSAGE_CENTERED = 0x10
};
/* Item-list cursor and category used when opening buy/sell selection. */
enum ShopListCursorLayout {
    SHOP_LIST_CURSOR_BASE = 0x2000,
    SHOP_LIST_SELECTED_ITEM = 0x2aa0,
    SHOP_LIST_CATEGORY_FILTER = 0x2aa4
};
/* Coordinated four-frame panel entrance and alpha animation. */
enum ShopPanelEntranceLayout {
    SHOP_PANEL_ALPHA_ANIMATION = 2, SHOP_PANEL_ENTRANCE_ALPHA = 12,
    SHOP_PANEL_ENTRANCE_FRAMES = 4, SHOP_PANEL_ENTRANCE_START_Y = 57,
    SHOP_PANEL_ENTRANCE_MIN_ALPHA = 1
};
/* Five 16-byte animation records hold position, timer, alpha and phase. */
enum ShopAnimationDefaults {
    SHOP_ANIMATION_RECORD_BYTES = 16, SHOP_CYCLE_ANIMATION = 0,
    SHOP_SIDE_PANEL_ANIMATION = 3, SHOP_SECOND_ALPHA_ANIMATION = 4,
    SHOP_ANIMATION_COUNT = 5,
    SHOP_SIDE_PANEL_START_DISTANCE = 220
};
/* A registered reference followed by intrusive previous/next links. */
typedef struct WorldReferenceNode {
    void *object;
    struct WorldReferenceNode *previous;
    struct WorldReferenceNode *next;
} WorldReferenceNode;
/* Category-mask endpoints define a half-open range for category navigation. */
enum ShopCategoryRange {
    SHOP_CATEGORY_FIRST_ENABLED = 1, SHOP_CATEGORY_LAST_ENABLED = 8,
    SHOP_CATEGORY_FIRST = 0, SHOP_CATEGORY_LAST = 3,
    SHOP_CATEGORY_RANGE_END = 4
};
#endif
