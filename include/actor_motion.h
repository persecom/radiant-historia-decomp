#ifndef ACTOR_MOTION_H
#define ACTOR_MOTION_H
#include "common.h"

/* Actor positions and movement deltas use 20.12 fixed-point coordinates. */
typedef struct ActorMotionVec3 {
    s32 x, y, z;
} ActorMotionVec3;

/* Byte offsets shared by field actor movement routines. */
enum ActorMotionOffset {
    ACTOR_POSITION_X = 0, ACTOR_POSITION_Y = 4, ACTOR_POSITION_Z = 8,
    ACTOR_PREVIOUS_POSITION = 0xc,
    ACTOR_DESTINATION = 0x24, ACTOR_DESTINATION_Z = 0x2c,
    ACTOR_VELOCITY_X = 0x30, ACTOR_VELOCITY_Z = 0x38,
    ACTOR_KIND = 0x8e, ACTOR_INSTANCE_ID = 0x90, ACTOR_HEADING = 0x92,
    ACTOR_CONTACT_FLAGS = 0xa4, ACTOR_MOTION_FLAGS = 0xac,
    ACTOR_HIT_INFO = 0xb0, ACTOR_BEHAVIOR = 0xd0,
    ACTOR_RENDER_RESOURCE = 0x108,
    ACTOR_MOVE_START = 0xd4, ACTOR_MOVE_END = 0xe0,
    ACTOR_LAST_POSITION = 0xec, ACTOR_LAST_POSITION_Z = 0xf4,
    ACTOR_HIT_PARTNER_ID = 4, ACTOR_BEHAVIOR_MOVING = 8
};
enum ActorContactFlags {
    ACTOR_CONTACT_PLAYER = 1, ACTOR_CONTACT_ACTOR = 2,
    ACTOR_CONTACT_PROP = 4, ACTOR_CONTACT_NO_MOVEMENT = 8
};
#define ACTOR_MOVEMENT_COLLISION_ENABLED 1
#define ACTOR_MOVE_CONTACT_DISTANCE 3
#define ACTOR_MOVE_BURST_LAST_TICK 7

#endif
