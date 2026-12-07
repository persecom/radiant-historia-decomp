#ifndef BATTLE_GRID_PLACEMENT_H
#define BATTLE_GRID_PLACEMENT_H
/* Occupancy map used while choosing placements on the three-by-three battle grid. */
typedef struct BattlePlacementGrid {
    u8 unk_00[0x38];
    s8 grid[9];
} BattlePlacementGrid;
enum BattlePlacementShape {
    BATTLE_PLACEMENT_SINGLE = 0,
    BATTLE_PLACEMENT_HORIZONTAL = 1,
    BATTLE_PLACEMENT_VERTICAL = 2,
    BATTLE_PLACEMENT_SQUARE = 3,
    BATTLE_PLACEMENT_NONE = 4
};
/* Linked movement reservations identify the actor whose destination footprint they cover. */
enum BattleGridConflictLayout {
    BATTLE_GRID_MOVE_LIST = 0x44,
    BATTLE_GRID_MOVE_PRIORITY = 3,
    BATTLE_GRID_MOVE_FLAGS = 4,
    BATTLE_GRID_MOVE_QUEUED = 2,
    BATTLE_GRID_MOVE_NEXT = 0xc,
    BATTLE_GRID_MOVE_ACTOR_ID = 0x24
};
/* Action movement requests and the internal directions used to step grid anchors. */
enum BattleGridActionMove {
    BATTLE_GRID_ACTION_MOVE_FLAGS = 8,
    BATTLE_GRID_ACTION_DOWN = 0x4, BATTLE_GRID_ACTION_UP = 0x8,
    BATTLE_GRID_ACTION_RIGHT = 0x10, BATTLE_GRID_ACTION_LEFT = 0x20,
    BATTLE_GRID_ACTION_CENTER = 0x40, BATTLE_GRID_ACTION_EXCLUDE_TARGETS = 0x80
};
enum BattleGridMoveDirection {
    BATTLE_GRID_STEP_UP = 1, BATTLE_GRID_STEP_DOWN = 2,
    BATTLE_GRID_STEP_RIGHT = 4, BATTLE_GRID_STEP_LEFT = 8,
    BATTLE_GRID_STEP_EXCLUDE_TARGETS = 0x80
};
#define BATTLE_PLACEMENT_EMPTY (-1)
#endif
