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
#define BATTLE_PLACEMENT_EMPTY (-1)
#endif
