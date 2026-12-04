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

/* Actor movement vectors use signed 20.12 fixed-point coordinates. */
enum BattleActorMovementOffsets {
    BATTLE_ACTOR_POSITION_Y = 4,
    BATTLE_ACTOR_TARGET_Y = 0x28,
    BATTLE_ACTOR_VELOCITY = 0x30,
    BATTLE_ACTOR_VELOCITY_Y = 0x34,
    BATTLE_ACTOR_FIXED_SHIFT = 12,
    BATTLE_ACTOR_XZ_ARRIVAL_RANGE = 20,
    BATTLE_ACTOR_Y_ARRIVAL_RANGE = 10
};
/* Raw action-entry offsets preserve the original queue representation. */
enum BattleActionMarkOffsets {
    BATTLE_ACTION_QUEUE_LIST = 8,
    BATTLE_ACTION_QUEUE_NEXT = 0x1c,
    BATTLE_ACTION_MARK_FLAGS = 0x41,
    BATTLE_ACTION_ACTOR_MARK = 2,
    BATTLE_ACTION_ACTOR_MARK_CLEAR = 0xfd
};

#endif
