#ifndef SPRITE_DRAW_H
#define SPRITE_DRAW_H
/* Byte offsets in the sprite object passed to the cell renderer. */
enum SpriteDrawLayout {
    SPRITE_DRAW_RESOURCE = 0x58,
    SPRITE_DRAW_ANGLE = 0x5e,
    SPRITE_DRAW_FIELD_60 = 0x60,
    SPRITE_DRAW_X = 0x64,
    SPRITE_DRAW_Y = 0x68,
    SPRITE_DRAW_Z = 0x6c,
    SPRITE_DRAW_FLAGS = 0x70,
    SPRITE_DRAW_ALPHA = 0x71,
    SPRITE_DRAW_RENDERER_INDEX = 0x78,
    SPRITE_DRAW_UNIT_SCALE = 0x1000
};
#endif
