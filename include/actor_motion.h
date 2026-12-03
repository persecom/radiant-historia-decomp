#ifndef ACTOR_MOTION_H
#define ACTOR_MOTION_H
#include "common.h"

/* Actor positions and movement deltas use 20.12 fixed-point coordinates. */
typedef struct ActorMotionVec3 {
    s32 x, y, z;
} ActorMotionVec3;

#define ACTOR_MOVEMENT_COLLISION_ENABLED 1
#define ACTOR_MOVE_CONTACT_DISTANCE 3
#define ACTOR_MOVE_BURST_LAST_TICK 7

#endif
