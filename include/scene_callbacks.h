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
/* Blocking scene runner fades both screens and waits for its completion flag. */
enum SceneRunConstant {
    SCENE_RUN_DONE = 0x4c, SCENE_RUN_FAST_EXIT = 0x25,
    SCENE_RUN_BOTH_SCREENS = 3, SCENE_RUN_WHITE = 16,
    SCENE_RUN_FADE_FRAMES = 30, SCENE_RUN_FAST_FADE_FRAMES = 15,
    SCENE_RUN_NEXT_STATE = 0x27
};
/* Frame task nodes embedded in the field controller. */
enum FieldFrameTaskLayout {
    FIELD_CONTROLLER_SLOT = 4,
    FIELD_UPDATE_TASK = 0x18,
    FIELD_INTERACTION_TASK = 0x2c,
    FIELD_HUD_TASK = 0x40,
    FIELD_UPDATE_TASK_PRIORITY = 0x1c,
    FIELD_INTERACTION_TASK_PRIORITY = 0x30,
    FIELD_HUD_TASK_PRIORITY = 0x44,
    FIELD_UPDATE_PRIORITY = 1011,
    FIELD_INTERACTION_PRIORITY = 1004,
    FIELD_HUD_PRIORITY_DELTA = 3
};
#endif
/* Script entry stops player movement and suspends field actor AI. */
enum FieldScriptEntryConstants {
    FIELD_SCRIPT_PLAYER_CONTEXT = 4, FIELD_SCRIPT_PLAYER_STATE = 3,
    FIELD_SCRIPT_PLAYER_CLEAR_FLAGS = 0x44a
};
