#ifndef BATTLE_CELL_TRAP_H
#define BATTLE_CELL_TRAP_H
/* Byte offsets in a battle grid cell's installed trap record. */
enum BattleCellTrapOffset {
    CELL_TRAP_FLAGS = 0x1c,
    CELL_TRAP_DURATION = 0x1e,
    CELL_TRAP_OWNER = 0x20,
    CELL_TRAP_SKILL = 0x24,
    CELL_TRAP_EFFECT_ID = 0x28,
    CELL_TRAP_TARGET_MASK = 0x2c,
    CELL_TRAP_VISUAL = 0x34,
    CELL_TRAP_OWNERSHIP = 0x30, CELL_TRAP_FIELD_38 = 0x38,
    CELL_TRAP_AFFECTED_UNITS = 0x10, CELL_TRAP_AFFECTED_NEXT = 0xc
};
enum BattleCellTrapFlag {
    CELL_TRAP_ACTIVE = 1,
    CELL_TRAP_PERSISTENT = 2,
    CELL_TRAP_ENEMY_OWNER = 4,
    CELL_TRAP_CLEAR_REQUESTED = 8
};
enum BattleCellTrapLimit {
    CELL_TRAP_EFFECT_FIRST = 0x190,
    CELL_TRAP_EFFECT_LAST = 0x1f3,
    CELL_TRAP_DEFAULT_DURATION = 15,
    CELL_TRAP_SKILL_CATEGORY = 8, CELL_TRAP_PLAYER_GRID_CELLS = 9
};
/* Cleanup mode selects duration ticking or checking the owner's state field. */
enum BattleCellTrapCleanup {
    CELL_TRAP_TICK_DURATION = 0,
    CELL_TRAP_CHECK_OWNER = 1,
    CELL_TRAP_GRID_CELLS = 8,
    CELL_TRAP_OWNER_STATE = 0x118,
    CELL_TRAP_OWNER_STATE_FIELD_70 = 0x70
};
/* Battle status-icon containers own an intrusive list of icon records. */
enum BattleStatusIconLayout {
    BATTLE_STATUS_ICON_COUNT = 4,
    BATTLE_STATUS_ICON_LIST = 8,
    BATTLE_STATUS_ICON_CONTAINER_BYTES = 0x14,
    BATTLE_STATUS_ICON_LINK_OFFSET = 4,
    BATTLE_STATUS_ICON_NEXT = 8
};
#endif
