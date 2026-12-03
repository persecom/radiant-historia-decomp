#ifndef BATTLE_SCENE_INIT_H
#define BATTLE_SCENE_INIT_H

/* Battle scene allocation and scheduler priority shared by its three hooks. */
enum BattleSceneInitConstants {
    BATTLE_SCENE_STATE_SIZE = 0xa8,
    BATTLE_SCENE_TASK_PRIORITY = 1002,
    BATTLE_SCENE_DEFAULT_MODEL = 3,
    BATTLE_SCENE_MODEL_ID = 0x7c,
    BATTLE_SCENE_ENTRY_MODE = 0x89,
    BATTLE_SCENE_SAVED_MODEL_ID = 0xfc,
    BATTLE_SCENE_ENCOUNTER_ID = 0x6a,
    BATTLE_SCENE_ENCOUNTER_GROUP = 0x72,
    BATTLE_SCENE_PARTY_SLOTS = 3
};

#endif
