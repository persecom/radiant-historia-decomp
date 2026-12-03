#ifndef TEXTURED_QUAD_H
#define TEXTURED_QUAD_H
#include "common.h"
/* Signed halfword command consumed by the 3D textured-quad renderer. */
typedef struct { s16 data[10]; } TexturedQuadCommand;
enum TexturedQuadField {
    QUAD_FLAGS, QUAD_SOURCE_X, QUAD_SOURCE_Y, QUAD_SOURCE_WIDTH,
    QUAD_SOURCE_HEIGHT, QUAD_X, QUAD_Y, QUAD_Z, QUAD_WIDTH, QUAD_HEIGHT
};
#endif
