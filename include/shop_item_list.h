#ifndef SHOP_ITEM_LIST_H
#define SHOP_ITEM_LIST_H
#include "common.h"

/* Shop entries store the offered price, item ID, sort key and inventory quantity. */
typedef struct { u32 value; u16 id, order; u8 owned; u8 pad[3]; } ShopItemEntry;
typedef struct {
    ShopItemEntry entries[901], selected;
    u16 ids[40];
    s32 unk_2a98, count, unk_2aa0, filter, unk_2aa8, active;
    u8 flags;
} ShopItemList;
enum { SHOP_LIST_BUY = 0, SHOP_LIST_SELL = 1, SHOP_STOCK_CAPACITY = 40,
       SHOP_ITEM_ID_LIMIT = 901, SHOP_CATEGORY_COUNT = 4,
       SHOP_LIST_ENTRY_BYTES = 12, SHOP_LIST_ITEMS_BYTES = 0x2a3c };
/* Category-mask endpoints define a half-open range for category navigation. */
enum ShopCategoryRange {
    SHOP_CATEGORY_FIRST_ENABLED = 1, SHOP_CATEGORY_LAST_ENABLED = 8,
    SHOP_CATEGORY_FIRST = 0, SHOP_CATEGORY_LAST = 3
};
#endif
