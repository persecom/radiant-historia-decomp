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
#endif
