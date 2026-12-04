#ifndef BATTLE_BOUNDS_H
#define BATTLE_BOUNDS_H

/* Three signed coordinates in the battle scene's fixed-point units. */
typedef struct BattleBoundsCenter {
    s32 x;
    s32 y;
    s32 z;
} BattleBoundsCenter;

/* Action entries use separate links for turn order and the current side's batch. */
enum BattleSideBatchOffsets {
    BATTLE_SIDE_BATCH_LIST = 0x14,
    BATTLE_SIDE_BATCH_NEXT = 0x24,
    BATTLE_SIDE_BATCH_SELECTED = 0xc,
    BATTLE_SIDE_BATCH_LIMIT = 10,
    BATTLE_SIDE_BATCH_SIDE = 0xc4
};

#endif
