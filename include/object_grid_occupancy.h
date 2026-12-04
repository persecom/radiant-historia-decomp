#ifndef OBJECT_GRID_OCCUPANCY_H
#define OBJECT_GRID_OCCUPANCY_H
/* Occupancy bits combined into each battle-grid cell. */
enum ObjectGridOccupancy {
    OBJECT_GRID_UNSELECTED = 1, OBJECT_GRID_SELECTED = 2, OBJECT_GRID_BLOCKED = 4
};
enum ObjectGridSelectionLayout {
    OBJECT_GRID_OBJECT_ID = 0, OBJECT_GRID_OBJECT_BLOCKED = 0xac,
    OBJECT_GRID_SELECTION_OBJECT_ID = 4, OBJECT_GRID_SELECTION_NEXT = 8
};
#endif
