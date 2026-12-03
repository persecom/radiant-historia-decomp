#ifndef FIELD_SAVE_SNAPSHOT_H
#define FIELD_SAVE_SNAPSHOT_H
#include "common.h"
typedef struct { u16 x, y; } FieldSaveHalfwordPair;
typedef FieldSaveHalfwordPair BDPair;
/* Runtime field state is copied back into the persistent configuration. */
enum FieldSaveSnapshotConstants {
    FIELD_SAVE_WORD_COUNT = 90, FIELD_SAVE_GROUP_COUNT = 3,
    FIELD_SAVE_GROUP_BYTES = 5, FIELD_SAVE_WORDS_OFFSET = 0x14f4,
    FIELD_SAVE_AREA_TYPE = 0x1690, FIELD_SAVE_PLAYER_X = 0x1692,
    FIELD_SAVE_PLAYER_Z = 0x1694, FIELD_SAVE_PLAYER_DIRECTION = 0x1696,
    FIELD_RUNTIME_FLAGS = 0x160, FIELD_RUNTIME_SAVE_POSITION = 0x80,
    FIELD_RUNTIME_AREA_TYPE = 0x72
};
#endif
