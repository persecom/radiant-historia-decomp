#ifndef ITEM_MENU_H
#define ITEM_MENU_H
/* Selected item transaction and its pending field-list entry. */
enum ItemMenuTransactionLayout {
    ITEM_MENU_PENDING_NODE_INDEX = 0xa0,
    ITEM_MENU_SELECTED_ITEM_ID = 0xa2,
    ITEM_MENU_QUANTITY_DELTA = 0xa8,
    ITEM_MENU_FIELD_PENDING_LIST = 0x10c
};
/* Bit tested by the pending-item validation gate. */
enum { ITEM_MENU_PENDING_REJECT_MASK = 2 };
#endif
