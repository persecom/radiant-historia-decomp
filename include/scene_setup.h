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
    SCENE_SETUP_SECOND_INSTANCE_ID = 0x234
};
#endif
