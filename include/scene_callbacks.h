#ifndef SCENE_CALLBACKS_H
#define SCENE_CALLBACKS_H

/* Scene callback nodes contain a function, sort priority, and intrusive links. */
enum SceneCallbackOffset {
    SCENE_CALLBACK_FUNCTION = 0,
    SCENE_CALLBACK_PRIORITY = 4,
    SCENE_UPDATE_CALLBACK = 0,
    SCENE_DRAW_CALLBACK_A = 0x14,
    SCENE_DRAW_CALLBACK_B = 0x28,
    SCENE_RENDER_LIST = 0x3c,
    SCENE_RENDER_STATE = 0x40
};
enum SceneCallbackPriority {
    SCENE_DRAW_PRIORITY = 1000,
    SCENE_UPDATE_PRIORITY_1011 = 1011
};

/* The setup scene owns a second render node and two additional update nodes. */
enum SceneSetupCallbackOffset {
    SCENE_SETUP_RENDER_CALLBACK_B = 0x50,
    SCENE_SETUP_UPDATE_CALLBACK_A = 0x64,
    SCENE_SETUP_UPDATE_CALLBACK_B = 0x78
};
#endif
