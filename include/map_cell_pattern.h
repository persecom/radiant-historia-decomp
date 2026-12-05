#ifndef MAP_CELL_PATTERN_H
#define MAP_CELL_PATTERN_H
/* A cell decoration pattern stores x, y, variant, and graphic-ID offset. */
typedef struct { s16 v[6][4]; } MapCellPattern6;
typedef struct { s16 v[7][4]; } MapCellPattern7;
enum MapCellPatternLayout {
    MAP_PATTERN_X = 0, MAP_PATTERN_Y = 1,
    MAP_PATTERN_VARIANT = 2, MAP_PATTERN_GRAPHIC_OFFSET = 3,
    MAP_CELL_ROW = 0x1c, MAP_DECORATION_GRAPHIC_ID = 6
};
/* Cell lists use links embedded at byte 12 in decorations and byte 4 in selections. */
enum MapCellLayout {
    MAP_CELL_DECORATIONS = 0, MAP_CELL_SELECTIONS = 0xc,
    MAP_CELL_FLAGS = 0x18, MAP_CELL_GRID_ROW = 0x1a, MAP_CELL_GRID_COLUMN = 0x1c,
    MAP_DECORATION_LINK_OFFSET = 0xc, MAP_SELECTION_LINK_OFFSET = 4,
    MAP_DECORATION_NEXT = 0x10,
    MAP_DECORATION_BYTES = 0x14
};
#endif
