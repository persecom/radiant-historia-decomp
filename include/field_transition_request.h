#ifndef FIELD_TRANSITION_REQUEST_H
#define FIELD_TRANSITION_REQUEST_H
/* Five-word request prepared before leaving the field scene. */
enum FieldTransitionRequestLayout {
    FIELD_REQUEST_SIZE = 0x14,
    FIELD_REQUEST_ACTIVE = 0,
    FIELD_REQUEST_ID = 4,
    FIELD_REQUEST_FIELD_08 = 8,
    FIELD_REQUEST_FLAGS = 0xc,
    FIELD_REQUEST_FIELD_10 = 0x10,
    FIELD_REQUEST_NORMAL_ID = 2000,
    FIELD_REQUEST_SPECIAL_ID = 2001
};
/* Special requests select an opening variant and may defer its setup. */
enum FieldOpeningRequestFlags {
    FIELD_REQUEST_OPENING_FLAGS = 5,
    FIELD_REQUEST_EXIT_FLAGS = 9,
    FIELD_REQUEST_OPENING_VARIANT_1 = 0x10,
    FIELD_REQUEST_OPENING_VARIANT_2 = 0x20,
    FIELD_REQUEST_DEFER_OPENING = 0x40,
    FIELD_REQUEST_RUNTIME_FLAGS = 0x15c
};
#define FIELD_REQUEST_SPECIAL_RUNTIME_FLAG 0x80000000U
#endif
