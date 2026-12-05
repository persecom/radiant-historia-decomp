#ifndef BATTLE_PENDING_LISTS_H
#define BATTLE_PENDING_LISTS_H
/* Two intrusive lists hold records with six and four halfwords of payload. */
enum {
    BATTLE_AFFINITY_VALUE_COUNT = 3,
    BATTLE_AFFINITY_RECORD_SIZE = 0x14, /* Six halfwords followed by intrusive list links. */
    BATTLE_DROP_VALUE_COUNT = 2,
    BATTLE_DROP_RECORD_SIZE = 0x10 /* Four halfwords followed by intrusive list links. */
};
typedef struct BattlePendingLists {
    void *unk00;
    u8 sixValueListTail[8];
    void *unk0c;
} BattlePendingLists;
typedef struct BattlePendingListOwner {
    u8 unk00[8];
    BattlePendingLists *unk08;
} BattlePendingListOwner;
#endif
