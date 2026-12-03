#ifndef SHOP_UI_H
#define SHOP_UI_H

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
#endif
