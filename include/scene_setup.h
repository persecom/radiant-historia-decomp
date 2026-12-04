#ifndef SCENE_SETUP_H
#define SCENE_SETUP_H
#include "common.h"
typedef struct { s32 x, y, z; } ScenePosition3D;
enum SceneSetupLayout {
    SCENE_SETUP_SIZE = 0x240,
    SCENE_SETUP_EFFECTS = 0x8c,
    SCENE_SETUP_CONTROLLER = 0x90,
    SCENE_SETUP_MODEL_ID = 0x230,
    SCENE_SETUP_FIRST_INSTANCE_ID = 0x232,
    SCENE_SETUP_SECOND_INSTANCE_ID = 0x234,
    SCENE_SETUP_SELECTION_DONE = 0x238,
    SCENE_SETUP_SELECTION = 0x23c,
    SCENE_SETUP_NEW_GAME = 0, SCENE_SETUP_CONTINUE = 1
};
/* Tile animation for the title selection marker, in eight-update steps. */
enum TitleMarkerAnimation {
    TITLE_MARKER_LIST = 0x148,
    TITLE_MARKER_NODE_SPRITE = 0, TITLE_MARKER_NODE_NEXT = 8,
    TITLE_MARKER_SPRITE = 0x154,
    TITLE_MARKER_FRAME = 0x158,
    TITLE_MARKER_REVERSE = 0x159,
    TITLE_MARKER_STEP = 8,
    TITLE_MARKER_CYCLE = 32
};
/* Scene-owned sprite references use 16-byte intrusive-list nodes. */
enum SceneSpriteReferenceLayout {
    SCENE_SPRITE_REFERENCE_LIST = 0x1a0,
    SCENE_SPRITE_REFERENCE_BYTES = 0x10,
    SCENE_SPRITE_REFERENCE_OBJECT = 4,
    SCENE_REFERENCED_SPRITE_FLAGS = 0x18, SCENE_REFERENCED_SPRITE_ACTIVE = 1
};
#endif
