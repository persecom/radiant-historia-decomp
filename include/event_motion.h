#ifndef EVENT_MOTION_H
#define EVENT_MOTION_H
#include "common.h"
/* Event motion retains a target and a per-frame displacement vector. */
typedef struct EventMotionVector {
    u32 x, y, z;
} EventMotionVector;
enum EventMotionLayout {
    EVENT_MOTION_POSITION_POINTER = 0x30,
    EVENT_MOTION_TARGET = 0x34,
    EVENT_MOTION_STEP_X = 0x40,
    EVENT_MOTION_STEP_Y = 0x44,
    EVENT_MOTION_STEP_Z = 0x48
};
#endif
