#ifndef FIELD_ACTION_RESET_H
#define FIELD_ACTION_RESET_H
/* Reset fields in the two field-action state blocks and the player controller. */
enum FieldActionResetLayout {
    FIELD_ACTION_PRIMARY_BLOCK = 8, FIELD_ACTION_SECONDARY_BLOCK = 4,
    FIELD_ACTION_STATE = 0, FIELD_ACTION_TIMER = 2, FIELD_ACTION_TARGET_ID = 0x14,
    FIELD_ACTION_ACTIVE = 1, FIELD_ACTION_FINISHED_FLAG = 0x879,
    FIELD_ACTION_PLAYER_ACTOR = 0x68, FIELD_ACTION_ACTOR_FLAGS = 0xac,
    FIELD_ACTION_CLEAR_FLAGS = 0x0a000000,
    FIELD_ACTION_ACTOR_ID = 0x90, FIELD_ACTION_INITIAL_TIMER = 24,
    FIELD_ACTION_EFFECT = 0x11, FIELD_ACTION_ATTACHMENT_REFERENCE = 2,
    FIELD_ACTION_SAVED_POSITION = 0x24, FIELD_ACTION_STARTED = 0x888,
    FIELD_ACTION_SOUND = 0x8d
};
/* World position components use signed 20.12 fixed-point values. */
typedef struct FieldActionPosition {
    s32 x, y, z;
} FieldActionPosition;
#endif
