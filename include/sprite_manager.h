#ifndef SPRITE_MANAGER_H
#define SPRITE_MANAGER_H
#include "common.h"
/* Sprite entry offsets; the manager retains removed entries across three frames. */
enum SpriteManagerLayout {
    SPRITE_RETAINED_FRAMES = 3, SPRITE_DRAW_LAYERS = 5,
    SPRITE_ENTRY_SIZE = 0x54,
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
/* Cached Q20.12 matrices and transform inputs in a sprite affine entry. */
enum SpriteAffineLayout {
    SPRITE_AFFINE_MATRIX = 0, SPRITE_AFFINE_SCALE_MATRIX = 0x10,
    SPRITE_AFFINE_SCALE_X = 0x20, SPRITE_AFFINE_SCALE_Y = 0x24,
    SPRITE_AFFINE_SCALE_DIRTY = 0x28, SPRITE_AFFINE_ROTATION_MATRIX = 0x2c,
    SPRITE_AFFINE_ANGLE = 0x3c, SPRITE_AFFINE_ROTATION_DIRTY = 0x40,
    SPRITE_AFFINE_ID = 0x44, SPRITE_AFFINE_LINK_PREVIOUS = 0x4c,
    SPRITE_AFFINE_NEXT = 0x50,
    SPRITE_AFFINE_ENTRY_SIZE = 0x54, SPRITE_AFFINE_ID_COUNT = 32,
    SPRITE_AFFINE_UNIT_SCALE = 0x1000,
    SPRITE_AFFINE_PRESET_COUNT = 9,
    SPRITE_AFFINE_HALF_TURN = 0x8000, SPRITE_AFFINE_THREE_QUARTER_TURN = 0xc000,
    SPRITE_AFFINE_MIN_SCALE = 0x100, SPRITE_AFFINE_MAX_SCALE = 0x3000
};
/* UI sprite-list nodes own a separately allocated sprite entry. */
enum UiSpriteNodeLayout {
    UI_SPRITE_NODE_SIZE = 0x18,
    UI_SPRITE_NODE_SPRITE = 4
};
/* UI cursor widgets own one sprite; resource words encode its OAM attributes. */
enum UiCursorSpriteLayout {
    UI_CURSOR_SPRITE = 0x30,
    UI_CURSOR_UNIT_SCALE = 0x1000,
    UI_CURSOR_OAM_FLAGS = 0x300
};
/* OAM attribute 2 holds priority in bits 10-11; manager word 3 owns active sprites. */
enum SpriteOamBinding {
    SPRITE_MANAGER_ACTIVE_LIST_WORD = 3,
    SPRITE_OAM_ATTRIBUTE_2 = 4,
    SPRITE_OAM_PRIORITY_MASK = 0xc00,
    SPRITE_OAM_PRIORITY_SHIFT = 10
};
/* OAM resource inputs are mode, packed shape/size, tile index, palette, and color bits. */
enum SpriteOamBuild {
    SPRITE_OAM_MODE_SHIFT = 10,
    SPRITE_OAM_PALETTE_SHIFT = 12,
    SPRITE_OAM_DEFAULT_PRIORITY = 0x800,
    SPRITE_OAM_TILE_INDEX_MASK = 0x3ff,
    SPRITE_OAM_CACHED_TILE_INDEX = 0x10
};
/* Manager word 4 owns the frame task used to update and submit sprites. */
enum SpriteFrameTaskLayout {
    SPRITE_MANAGER_FRAME_TASK_WORD = 4,
    SPRITE_FRAME_TASK_PRIORITY = 4
};
#endif
