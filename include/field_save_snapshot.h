#ifndef FIELD_SAVE_SNAPSHOT_H
#define FIELD_SAVE_SNAPSHOT_H
#include "common.h"
typedef struct { u16 x, y; } FieldSaveHalfwordPair;
typedef FieldSaveHalfwordPair BDPair;
/* Field-state bit indices select a 32-bit word and a signed remainder bit position. */
enum FieldStateBitLayout {
    FIELD_STATE_BUFFER_BYTES = 0x1a0,
    FIELD_STATE_WORD_SHIFT = 5, FIELD_STATE_BITS_PER_WORD = 32,
    FIELD_STATE_SELECTION_MASK = 0x1c
};
/* Runtime field state is copied back into the persistent configuration. */
enum FieldSaveSnapshotConstants {
    FIELD_SAVE_WORD_COUNT = 90, FIELD_SAVE_GROUP_COUNT = 3,
    FIELD_SAVE_GROUP_BYTES = 5, FIELD_SAVE_WORDS_OFFSET = 0x14f4,
    FIELD_SAVE_AREA_TYPE = 0x1690, FIELD_SAVE_PLAYER_X = 0x1692,
    FIELD_SAVE_PLAYER_Z = 0x1694, FIELD_SAVE_PLAYER_DIRECTION = 0x1696,
    FIELD_RUNTIME_FLAGS = 0x160, FIELD_RUNTIME_SAVE_POSITION = 0x80,
    FIELD_RUNTIME_AREA_TYPE = 0x72,
    FIELD_RUNTIME_PLAYER_X = 0x74, FIELD_RUNTIME_PLAYER_Z = 0x76,
    FIELD_SAVE_SELECTED_FORMATION = 0x30, FIELD_SAVE_FIELD_ID = 0x20,
    FIELD_RUNTIME_FIELD_ID = 0x14a,
    FIELD_RUNTIME_EVENT_SCRIPT_ID = 0x70,
    FIELD_RUNTIME_EVENT_GROUP = 0xd4,
    FIELD_RUNTIME_TMS_AREA = 0x110,
    FIELD_RUNTIME_PREVIOUS_MODE = 0xd6,
    FIELD_RUNTIME_CURRENT_MODE = 0xd7,
    FIELD_RUNTIME_REQUESTED_MODE = 0xd8,
    FIELD_RUNTIME_TRANSITION_FLAGS = 0x102,
    FIELD_RUNTIME_PREVIOUS_TRANSITION_FLAGS = 0x104
};
/* Startup fallback uses the same field defaults as the new-game menu path. */
enum FieldNewGameDefaults {
    FIELD_NEW_GAME_AREA = 331, FIELD_NEW_GAME_EVENT_GROUP = 1,
    FIELD_NEW_GAME_UNK_DA = 999, FIELD_NEW_GAME_UNK_DC = 231,
    FIELD_RUNTIME_UNK_DA = 0xda, FIELD_RUNTIME_UNK_DC = 0xdc
};
/* Three return slots retain area, coordinates, mode byte and field flag word. */
enum FieldReturnSlotLayout {
    FIELD_RETURN_MODES = 0x16c, FIELD_RETURN_POSITION_X = 0x170,
    FIELD_RETURN_POSITION_Z = 0x172, FIELD_RETURN_AREA = 0x17c,
    FIELD_RETURN_FLAGS = 0x184
};
/* Party-slot queries distinguish character storage indices from displayed character IDs. */
enum PartySlotQuery {
    PARTY_SLOT_QUERY_ACTIVE = 0, PARTY_SLOT_QUERY_CHARACTER_ID = 1,
    PARTY_SLOT_QUERY_OVERRIDE = 2, PARTY_SLOT_QUERY_CHARACTER_INDEX = 3,
    PARTY_SLOT_QUERY_FLAG_04 = 4, PARTY_SLOT_SET_FLAG_04 = 5
};
/* Seven four-byte party slots are stored consecutively in the save record. */
enum PartySlotSaveLayout {
    PARTY_SLOT_COUNT = 7, PARTY_SLOT_RECORD_SIZE = 4,
    PARTY_SLOT_SAVE_FLAGS = 0x14d0,
    PARTY_SLOT_SAVE_CHARACTER_INDEX = 0x14d2,
    PARTY_SLOT_SAVE_OVERRIDE_CHARACTER_ID = 0x14d3
};
typedef struct PartySlotRecord {
    u16 flags;
    u8 characterIndex;
    u8 overrideCharacterId;
} PartySlotRecord;
/* Runtime party list headers are twelve bytes; each slot node links at byte eight. */
enum PartySlotListLayout {
    PARTY_SLOT_LIST_BYTES = 0xc, PARTY_SLOT_NODE_LINK_OFFSET = 8
};
enum PartySlotLayout {
    PARTY_SLOT_ACTIVE = 1, PARTY_SLOT_OVERRIDE_ID = 2, PARTY_SLOT_FLAG_04 = 4,
    PARTY_SLOT_ACTIVATE_PENDING = 8, PARTY_SLOT_DEACTIVATE_PENDING = 0x10,
    PARTY_SLOT_FRONTLINE_COUNT = 3,
    PARTY_SLOT_CHARACTER_INDEX = 2, PARTY_SLOT_OVERRIDE_CHARACTER_ID = 3
};
/* Most recently requested event, retained even when its script cannot be loaded. */
enum FieldEventRequestLayout {
    FIELD_EVENT_REQUEST_BASE = 0x100,
    FIELD_EVENT_REQUEST_GROUP = 0x26,
    FIELD_EVENT_REQUEST_SCRIPT = 0x28
};

#endif
