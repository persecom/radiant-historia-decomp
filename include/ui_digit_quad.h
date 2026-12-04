#ifndef UI_DIGIT_QUAD_H
#define UI_DIGIT_QUAD_H
#include "common.h"
/* Compact quad uses implicit texture dimensions equal to width and height. */
typedef struct UiDigitQuad {
    s16 flags, sourceX, sourceY, width, height, x, y, z;
} UiDigitQuad;
enum UiDigitQuadConstants { UI_SMALL_DIGIT_WIDTH = 6 };
#endif
