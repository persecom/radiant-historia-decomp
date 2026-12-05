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
/* Fixed-point point transform stored in the active grid state. */
enum ObjectGridPointTransform {
    OBJECT_GRID_POINT_TRANSLATE_X = 0x44, OBJECT_GRID_POINT_TRANSLATE_Y = 0x48,
    OBJECT_GRID_POINT_SCALE = 0x6c, OBJECT_GRID_POINT_SCALE_ONE = 4096,
    OBJECT_GRID_POINT_BIAS_X = 32, OBJECT_GRID_POINT_BIAS_Y = 20
};
/* Selection queue nodes use the next link at byte 8. */
enum { OBJECT_GRID_SELECTION_QUEUE = 0x13c8 };
#endif
