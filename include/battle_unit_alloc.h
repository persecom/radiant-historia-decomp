#ifndef BATTLE_UNIT_ALLOC_H
#define BATTLE_UNIT_ALLOC_H
/* Unit storage includes a status-list pointer and an embedded buff list. */
enum BattleUnitAllocation {
    BATTLE_UNIT_ALLOCATION_BYTES = 0xcc,
    BATTLE_UNIT_BUFF_LINK_OFFSET = 8
};
#endif
