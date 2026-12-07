#ifndef FIELD_ACTOR_AI_H
#define FIELD_ACTOR_AI_H
/* Word indices in the actor's fixed-point world position vector. */
enum FieldPositionWord { FIELD_POSITION_X_WORD = 0, FIELD_POSITION_Y_WORD = 1, FIELD_POSITION_Z_WORD = 2 };
/* Screen-space position passed by value to field indicator updates. */
typedef struct FieldIndicatorScreenPosition { s32 x, y; } FieldIndicatorScreenPosition;
enum FieldActorIndicatorLayout {
    FIELD_ACTOR_SCREEN_POSITION = 0xfc,
    FIELD_ACTOR_INDICATOR_ID_BASE = 3001,
    FIELD_ACTOR_INDICATOR_HIDDEN = 8
};
/* Byte offsets in a field actor and its movement/behavior state. */
enum FieldActorAiOffset {
    FIELD_ACTOR_AI = 0xd0,
    FIELD_ACTOR_ID = 0x90,
    FIELD_ACTOR_HEADING = 0x92,
    FIELD_AI_TIMER = 0,
    FIELD_AI_MODE = 1,
    FIELD_AI_SAVED_MODE = 0xc, /* Nonzero while the actor's AI mode is suspended. */
    FIELD_AI_PHASE = 4,
    FIELD_AI_ACTION_LATCH = 6,
    FIELD_AI_PROXIMITY_LATCH = 0xd,
    FIELD_AI_TIMER_RELOAD = 0x1b,
    FIELD_AI_BEHAVIOR = 0x25,
    FIELD_AI_MOVE_SPEED = 0x1a,
    FIELD_ACTOR_MOVE_BLOCKED_TICKS = 0x98,
    FIELD_ACTOR_MOVE_CONTACT_FLAGS = 0xa4,
    FIELD_ACTOR_AI_TARGET = 0x1b4,
    FIELD_ACTOR_AI_TARGET_Y = 0x1b8,
    FIELD_AI_PURSUIT_OVERSHOOT = 128,
    FIELD_AI_RETREAT_EXTENSION = 80
};
/* Mode 8 waits for the actor counter to exceed 120 before resuming AI. */
enum FieldActorAiWaitConstants {
    FIELD_AI_WAIT_TICKS = 120,
    FIELD_AI_MODE_DEFAULT = 1, FIELD_AI_MODE_SPECIAL = 3,
    FIELD_AI_SPECIAL_ACTION_LATCH = 2
};
/* Construction fields; model ID selects resources, instance ID identifies the actor. */
enum FieldActorCreateLayout {
    FIELD_ACTOR_SIZE = 0x1c8,
    FIELD_ACTOR_UNIT_ID = 0x8c,
    FIELD_ACTOR_MODEL_ID = 0x8e,
    FIELD_ACTOR_RESOURCE_FLAGS = 0x80,
    FIELD_ACTOR_MODEL_RESOURCE = 0x108,
    FIELD_ACTOR_INITIAL_BYTE_104 = 0xe7,
    FIELD_ACTOR_BEHAVIOR_STATE = 0xb0,
    FIELD_ACTOR_CHILD_LIST = 0xb8,
    FIELD_ACTOR_CHILD_LINK = 0x24
};
/* Touch sample indices and the actor selection rectangle in screen pixels. */
enum FieldActorTouchConstants {
    FIELD_TOUCH_X = 0,
    FIELD_TOUCH_Y = 1,
    FIELD_TOUCH_VALID = 2,
    FIELD_TOUCH_HALF_WIDTH = 16,
    FIELD_TOUCH_HEIGHT = 32
};
/* Links in the persistent actor list; transient instance IDs are removed on resource reset. */
enum FieldActorListLayout {
    FIELD_MANAGER_ACTORS = 0x64,
    FIELD_MANAGER_EFFECT_ACTORS = 0xa0,
    FIELD_ACTOR_EFFECT_NEXT = 0x154,
    FIELD_ACTOR_PREVIOUS = 0x130,
    FIELD_ACTOR_NEXT = 0x134,
    FIELD_ACTOR_TRANSIENT_ID_BASE = 12000,
    FIELD_ACTOR_TRANSIENT_ID_LAST = 13000
};
/* Model-ID ranges select the actor resource loader; 2000 has no model resource. */
enum FieldActorModelId {
    FIELD_MODEL_STANDARD_END = 700,
    FIELD_MODEL_EXTENDED_BASE = 1000,
    FIELD_MODEL_RESOURCELESS = 2000,
    FIELD_MODEL_SPECIAL_BASE = 5000,
    FIELD_MODEL_SPECIAL_END = 6000
};
/* Distances in the proximity configuration are integer world units. */
enum FieldActorProximityLayout {
    FIELD_AI_NEAR_RADIUS = 0x1e,
    FIELD_AI_FAR_RADIUS = 0x20,
    FIELD_AI_REACTION_RADIUS = 0x22
};
/* AI actors form a separate chain for bulk sprite-action changes. */
enum FieldActorActionListLayout {
    FIELD_MANAGER_ACTION_ACTORS = 0x40, FIELD_ACTOR_ACTION_NEXT = 0x13c
};
/* Touch history is indexed in halfwords; samples contain coordinates, contact and validity. */
typedef struct FieldTouchHalfwordPair {
    unsigned short first, second;
} FieldTouchHalfwordPair;
enum FieldTouchHistoryLayout {
    FIELD_TOUCH_PRESSED = 0, FIELD_TOUCH_RELEASED = 1,
    FIELD_TOUCH_PREVIOUS_X = 4, FIELD_TOUCH_PREVIOUS_CONTACT = 6,
    FIELD_TOUCH_CURRENT_X = 8, FIELD_TOUCH_CURRENT_CONTACT = 10,
    FIELD_TOUCH_SAMPLE_BYTES = 8
};
#endif
