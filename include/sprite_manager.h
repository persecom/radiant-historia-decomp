#ifndef SPRITE_MANAGER_H
#define SPRITE_MANAGER_H
#include "common.h"
/* Sprite entry offsets; the manager retains removed entries across three frames. */
enum SpriteManagerLayout {
    SPRITE_RETAINED_FRAMES = 3, SPRITE_DRAW_LAYERS = 5,
    SPRITE_OAM = 0, SPRITE_AFFINE = 4,
    SPRITE_X = 8, SPRITE_Y = 0xc, SPRITE_PRIORITY = 0x10,
    SPRITE_VISIBLE = 0x20, SPRITE_DELETE_PENDING = 0x24,
    SPRITE_UPDATE_CALLBACK = 0x28, SPRITE_OWNER_LIST = 0x34,
    SPRITE_NEXT = 0x3c, SPRITE_DRAW_LAYER = 0x44,
    SPRITE_AFFINE_INDEX = 0x48
};
/* Combined OAM attribute-0 shape and attribute-1 size bits. */
#define SPRITE_SIZE_8X8 0
#define SPRITE_SIZE_16X8 0x4000
#define SPRITE_SIZE_16X16 0x40000000
#define SPRITE_SIZE_32X8 0x40004000
#define SPRITE_SIZE_8X16 0x8000
#define SPRITE_SIZE_8X32 0x40008000
#define SPRITE_SIZE_32X32 ((s32)0x80000000)
#define SPRITE_SIZE_32X16 ((s32)0x80004000)
#define SPRITE_SIZE_16X32 ((s32)0x80008000)
#define SPRITE_SIZE_64X64 ((s32)0xc0000000)
#define SPRITE_SIZE_64X32 ((s32)0xc0004000)
#define SPRITE_SIZE_32X64 ((s32)0xc0008000)
enum SpriteDimensionWords {
    SPRITE_WIDTH_WORD = 5, SPRITE_HEIGHT_WORD = 6
};
#endif
