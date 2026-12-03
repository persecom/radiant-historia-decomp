#ifndef TEXTURED_QUAD_H
#define TEXTURED_QUAD_H
#include "common.h"
/* Signed halfword command consumed by the 3D textured-quad renderer. */
typedef struct { s16 data[10]; } TexturedQuadCommand;
enum TexturedQuadField {
    QUAD_FLAGS, QUAD_SOURCE_X, QUAD_SOURCE_Y, QUAD_SOURCE_WIDTH,
    QUAD_SOURCE_HEIGHT, QUAD_X, QUAD_Y, QUAD_Z, QUAD_WIDTH, QUAD_HEIGHT
};
/* Battle command rows use 17-pixel atlas cells and a 4-pixel screen inset. */
enum BattleCommandRowLayout {
    BATTLE_COMMAND_ROW_HEIGHT = 17,
    BATTLE_COMMAND_ROW_WIDTH = 79,
    BATTLE_COMMAND_ROW_INSET = 4
};
/* Inventory category entries are 0x40-byte records in the menu state. */
enum InventoryCategoryPanelLayout {
    INVENTORY_CATEGORY_RECORD_SIZE = 0x40,
    INVENTORY_CATEGORY_QUANTITY = 0x4890,
    INVENTORY_CATEGORY_ICON = 0x489c
};
#endif
