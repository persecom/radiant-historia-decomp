#ifndef SCENE_PROP_SPAWN_H
#define SCENE_PROP_SPAWN_H
#include "common.h"

/* 0x1c-byte unconditional scene spawn record; id -1 terminates the table. */
typedef struct ScenePropSpawnEntry {
    s32 id;
    s16 scene;
    s16 angle;
    s32 x;
    s32 z;
    s32 param;
    s8 collisionMode;
    s8 collisionSize;
    s8 unk16;
    s8 unk17;
    u32 unk18;
} ScenePropSpawnEntry;
enum ScenePropCollisionMode {
    SCENE_PROP_NO_COLLISION = 0,
    SCENE_PROP_CIRCLE_COLLISION = 1,
    SCENE_PROP_BOX_COLLISION = 2
};
/* Result of selecting a row from Script/Sheet%d.csv. */
typedef struct ScriptSheetSelection {
    u16 entryId;
    u16 groupId;
} ScriptSheetSelection;
enum ScriptSheetConstants {
    SCRIPT_SHEET_PATH_BYTES = 0x50,
    SCRIPT_SHEET_SAVED_GROUP_OFFSET = 0x16c
};
#endif
