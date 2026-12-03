#ifndef FIELD_ACTOR_AI_H
#define FIELD_ACTOR_AI_H
/* Byte offsets in a field actor and its movement/behavior state. */
enum FieldActorAiOffset {
    FIELD_ACTOR_AI = 0xd0,
    FIELD_ACTOR_ID = 0x90,
    FIELD_ACTOR_HEADING = 0x92,
    FIELD_AI_TIMER = 0,
    FIELD_AI_MODE = 1,
    FIELD_AI_PHASE = 4,
    FIELD_AI_ACTION_LATCH = 6,
    FIELD_AI_PROXIMITY_LATCH = 0xd,
    FIELD_AI_TIMER_RELOAD = 0x1b,
    FIELD_AI_BEHAVIOR = 0x25,
    FIELD_AI_MOVE_SPEED = 0x1a,
    FIELD_ACTOR_MOVE_BLOCKED_TICKS = 0x98,
    FIELD_ACTOR_MOVE_CONTACT_FLAGS = 0xa4,
    FIELD_ACTOR_AI_TARGET = 0x1b4
};
#endif
