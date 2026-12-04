#ifndef BATTLE_PENDING_LISTS_H
#define BATTLE_PENDING_LISTS_H
/* Two intrusive lists hold records with six and four halfwords of payload. */
typedef struct BattlePendingLists {
    void *sixValueHead;
    u8 sixValueListTail[8];
    void *fourValueHead;
} BattlePendingLists;
typedef struct BattlePendingListOwner {
    u8 unk00[8];
    BattlePendingLists *lists;
} BattlePendingListOwner;
#endif
