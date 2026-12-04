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
    CELL_TRAP_VISUAL = 0x34
};
enum BattleCellTrapFlag {
    CELL_TRAP_ACTIVE = 1,
    CELL_TRAP_PERSISTENT = 2,
    CELL_TRAP_ENEMY_OWNER = 4
};
enum BattleCellTrapLimit {
    CELL_TRAP_EFFECT_FIRST = 0x190,
    CELL_TRAP_EFFECT_LAST = 0x1f3,
    CELL_TRAP_DEFAULT_DURATION = 15,
    CELL_TRAP_SKILL_CATEGORY = 8, CELL_TRAP_PLAYER_GRID_CELLS = 9
};
#endif
