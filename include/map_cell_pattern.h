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
#endif
