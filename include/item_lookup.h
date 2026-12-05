#ifndef ITEM_LOOKUP_H
#define ITEM_LOOKUP_H
/* Category list heads and node links differ with the item record's payload size. */
enum ItemCategoryListOffset {
    ITEM_LIST_IDS_001_051 = 0x10, ITEM_LIST_IDS_101_200 = 0x1c,
    ITEM_LIST_IDS_201_271 = 0x28, ITEM_LIST_IDS_301_425 = 0x34,
    ITEM_LIST_IDS_520_620 = 0x40, ITEM_LIST_IDS_701_798 = 0x4c,
    ITEM_LIST_IDS_801_900 = 0x58,
    ITEM_SMALL_RECORD_NEXT = 0x1c, ITEM_EQUIPMENT_RECORD_NEXT = 0x3c,
    ITEM_COMPACT_RECORD_NEXT = 0x18
};
/* CSV payloads store eight halfwords, then eight bytes beginning at +0x19. */
enum ItemCsvPayloadOffset {
    ITEM_CSV_PAYLOAD_HALFWORDS = 0,
    ITEM_CSV_PAYLOAD_BYTES = 0x19,
    ITEM_EQUIPMENT_EXTRA_VALUES = 0x10,
    ITEM_EQUIPMENT_EXTRA_KINDS = 0x16,
    ITEM_EQUIPMENT_EXTRA_COUNT = 3
};
/* Database flags record which CSV categories have already been loaded. */
enum ItemDatabaseLoadFlag {
    ITEM_LOAD_CONSUMABLES = 1, ITEM_LOAD_VALUABLES = 4,
    ITEM_LOAD_WEAPONS = 8, ITEM_LOAD_ARMOR = 0x10,
    ITEM_LOAD_ACCESSORIES = 0x20
};
/* Eight intrusive lists share one item database allocation. */
enum ItemDatabaseLayout {
    ITEM_DATABASE_ALLOCATION_SIZE = 0x64,
    ITEM_DATABASE_ALL_LINK = 0xc, ITEM_DATABASE_FIRST_CATEGORY_LINK = 0x18,
    ITEM_DATABASE_EQUIPMENT_LINK = 0x38, ITEM_DATABASE_COMPACT_LINK = 0x14
};
/* Item resource context: database pointer followed by the loaded sort table pointer. */
enum ItemResourceContextOffset {
    ITEM_RESOURCE_SORT_TABLE = 4
};
/* ItemSortTable.tbl records validate the ID before returning a signed display order. */
enum ItemSortTableLayout {
    ITEM_SORT_TABLE_ENTRY_COUNT = 901,
    ITEM_SORT_TABLE_ENTRY_BYTES = 4,
    ITEM_SORT_TABLE_ORDER_OFFSET = 2
};
#endif
