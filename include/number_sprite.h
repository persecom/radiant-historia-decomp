#ifndef NUMBER_SPRITE_H
#define NUMBER_SPRITE_H
#include "common.h"
/* Packed quad parameters: texture rectangle, screen translation and output size. */
typedef struct { s16 v[10]; } NumberSpriteQuad;
typedef NumberSpriteQuad Unk_020bfb44;
enum NumberSpriteField {
    NUMBER_QUAD_FLAGS, NUMBER_QUAD_TEXTURE_X, NUMBER_QUAD_TEXTURE_Y,
    NUMBER_QUAD_TEXTURE_WIDTH, NUMBER_QUAD_TEXTURE_HEIGHT,
    NUMBER_QUAD_X, NUMBER_QUAD_Y, NUMBER_QUAD_Z,
    NUMBER_QUAD_WIDTH, NUMBER_QUAD_HEIGHT
};
enum { NUMBER_SPRITE_SMALL = 0, NUMBER_SPRITE_MEDIUM = 1,
       NUMBER_SPRITE_LARGE = 2, NUMBER_SPRITE_SCALED = 5 };
#endif
