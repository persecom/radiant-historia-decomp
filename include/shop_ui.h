#ifndef SHOP_UI_H
#define SHOP_UI_H

/* Byte offsets in the shop's shared menu records. */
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
#endif
