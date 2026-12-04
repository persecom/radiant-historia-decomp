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
#endif
