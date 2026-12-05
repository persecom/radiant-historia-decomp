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
    BATTLE_ACTION_ACTOR_MARK_CLEAR = 0xfd,
    BATTLE_ACTION_UNK_MARK_4_CLEAR = 0xfb
};

/* Zero-initialized action entries own targets linked at offset 0x14 in each target record. */
enum BattleActionAllocationLayout {
    BATTLE_ACTION_ENTRY_BYTES = 0x54,
    BATTLE_ACTION_UNK12 = 0x12,
    BATTLE_ACTION_TARGET_LINK_OFFSET = 0x14
};

/* An action owns a unique list of target actors. */
enum BattleActionTargetLayout {
    BATTLE_ACTION_TARGET_LIST = 0x28,
    BATTLE_ACTION_TARGET_SIZE = 0x1c,
    BATTLE_ACTION_TARGET_FLAGS = 4,
    BATTLE_ACTION_TARGET_PRIMARY = 0x20,
    BATTLE_UNIT_TARGET_FLAGS = 0x8c,
    BATTLE_UNIT_TARGET_FLAG_8 = 8,
    BATTLE_UNIT_PRIMARY_TARGET_FLAG = 0x800
};

/* Character skill lookup falls back to skill 11 when no party body exists. */
enum BattleActorSkillLookup {
    BATTLE_ACTOR_SKILL_FALLBACK = 11
};
/* Battle UI background state stores the sub-engine BG2 scroll coordinates. */
enum BattleUiBackgroundLayout {
    BATTLE_UI_BG_SCROLL = 0x14, BATTLE_UI_BG_SCROLL_BYTES = 8,
    BATTLE_UI_BG_ID = 4, BATTLE_UI_BG_CHARACTER_BASE = 13,
    BATTLE_UI_BG_RESOURCE_ID = 101
};
/* Battle skill and cell-value markers share an ID-indexed intrusive list. */
enum BattleValueMarkerLayout {
    BATTLE_VALUE_MARKER_LIST = 0x2c,
    BATTLE_VALUE_MARKER_NEXT = 4, BATTLE_VALUE_MARKER_ID = 8
};
#endif
