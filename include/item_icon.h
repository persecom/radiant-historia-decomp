#ifndef ITEM_ICON_H
#define ITEM_ICON_H
#include "common.h"

/* Inclusive item-ID range sharing one icon, followed by intrusive list links. */
typedef struct ItemIconRange {
    u16 firstItemId;
    u16 lastItemId;
    u16 iconId;
    u16 padding;
    struct ItemIconRange *prev;
    struct ItemIconRange *next;
} ItemIconRange;
enum ItemIconStateOffset {
    ITEM_ICON_RANGE_LIST = 4,
    ITEM_ICON_STATE_BYTES = 0x10,
    ITEM_ICON_RANGE_LINK_OFFSET = 8
};
/* The packed icon texture bundle contains 33 texture/palette specifications. */
enum { ITEM_ICON_PACK_TEXTURE_COUNT = 33 };

#endif
