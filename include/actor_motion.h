#ifndef ACTOR_MOTION_H
#define ACTOR_MOTION_H

/* Actor animation queries report the requested frame and a pending resource independently. */
enum ActorAnimationQueryFlags {
    ACTOR_ANIMATION_FRAME_MATCH = 1,
    ACTOR_ANIMATION_RESOURCE_PENDING = 2
};
#include "common.h"

/* Battle camera focus is the actor centroid raised by 8 world units. */
enum BattleActorCentroidLayout {
    BATTLE_CENTROID_FOCUS_X = 0x1e8, BATTLE_CENTROID_FOCUS_Y = 0x1ec,
    BATTLE_CENTROID_FOCUS_Z = 0x1f0, BATTLE_CENTROID_HEIGHT_BIAS = 0x8000
};

/* Actor positions and movement deltas use 20.12 fixed-point coordinates. */
typedef struct ActorMotionVec3 {
    s32 x, y, z;
} ActorMotionVec3;

/* Battle movement saves the current position before computing a radial destination. */
typedef struct BattleActorRadialMotion {
    s32 x, y, z;
    u8 unk_0c[0xc];
    s32 startX, startY, startZ;
    s32 destinationX, destinationY, destinationZ;
    u8 unk_30[0x62];
    u16 heading;
} BattleActorRadialMotion;
typedef struct BattleActorFormationAnchor {
    u8 unk_00[0x1a8];
    s32 x, y, z;
} BattleActorFormationAnchor;

/* Byte offsets shared by field actor movement routines. */
/* Word indices for routines that access the actor motion block as s32[]. */
enum ActorMotionWord {
    ACTOR_MOTION_X_WORD = 0, ACTOR_MOTION_Y_WORD = 1, ACTOR_MOTION_Z_WORD = 2,
    ACTOR_MOTION_DEST_X_WORD = 9, ACTOR_MOTION_DEST_Y_WORD = 10,
    ACTOR_MOTION_DEST_Z_WORD = 11, ACTOR_MOTION_VX_WORD = 12,
    ACTOR_MOTION_VY_WORD = 13, ACTOR_MOTION_VZ_WORD = 14,
    ACTOR_MOTION_SPEED_WORD = 19,
    ACTOR_HEIGHT_NEAR_DISTANCE = 0xa000, ACTOR_HEIGHT_MIN_TICKS = 8
};

enum ActorMotionOffset {
    ACTOR_POSITION_X = 0, ACTOR_POSITION_Y = 4, ACTOR_POSITION_Z = 8,
    ACTOR_PREVIOUS_POSITION = 0xc,
    ACTOR_GROUND_HEIGHT = 0x50, ACTOR_GROUND_HEIGHT_TIER = 0x7c,
    ACTOR_DESTINATION = 0x24, ACTOR_DESTINATION_Y = 0x28, ACTOR_DESTINATION_Z = 0x2c,
    ACTOR_VELOCITY_X = 0x30, ACTOR_VELOCITY_Y = 0x34, ACTOR_VELOCITY_Z = 0x38,
    ACTOR_KIND = 0x8e, ACTOR_INSTANCE_ID = 0x90, ACTOR_HEADING = 0x92,
    ACTOR_CONTACT_FLAGS = 0xa4, ACTOR_MOTION_FLAGS = 0xac,
    ACTOR_HIT_INFO = 0xb0, ACTOR_BEHAVIOR = 0xd0,
    ACTOR_RENDER_RESOURCE = 0x108,
    ACTOR_RENDER_PENDING_ANIMATION = 0x14,
    ACTOR_MOVE_START = 0xd4, ACTOR_MOVE_END = 0xe0,
    ACTOR_LAST_POSITION = 0xec, ACTOR_LAST_POSITION_Z = 0xf4,
    ACTOR_HIT_PARTNER_ID = 4, ACTOR_BEHAVIOR_MOVING = 8
};
/* Owned actor resources are released before removing the actor itself. */
enum ActorOwnedResourceOffset {
    ACTOR_RESOURCE_118 = 0x118, ACTOR_RESOURCE_11C = 0x11c,
    ACTOR_RESOURCE_120 = 0x120, ACTOR_RESOURCE_124 = 0x124,
    ACTOR_RESOURCE_128 = 0x128, ACTOR_RESOURCE_12C = 0x12c,
    ACTOR_RESOURCE_19C = 0x19c, ACTOR_RESOURCE_1A4 = 0x1a4
};
enum ActorContactFlags {
    ACTOR_CONTACT_PLAYER = 1, ACTOR_CONTACT_ACTOR = 2,
    ACTOR_CONTACT_PROP = 4, ACTOR_CONTACT_NO_MOVEMENT = 8
};
/* Scripted approach stores its grid destination and speed in the actor's command state. */
enum ActorApproachLayout {
    ACTOR_APPROACH_PHASE = 0x1c,
    ACTOR_APPROACH_GRID_SLOT = 0x30, ACTOR_APPROACH_SPEED = 0x34,
    ACTOR_APPROACH_TARGET = 0x44,
    ACTOR_APPROACH_DEFAULT_DURATION = 140,
    ACTOR_APPROACH_STOP_DISTANCE = 20,
    ACTOR_APPROACH_HEIGHT_TOLERANCE = 10
};
/* Battle formation return uses eight angular slots and 88-unit height tiers. */
enum ActorFormationReturnConstant {
    ACTOR_MOVE_SPEED = 0x78, ACTOR_COMMAND_STATE = 0x24,
    ACTOR_RETURN_SPEED_SLOW = 1200, ACTOR_RETURN_SPEED_FAST = 2400,
    ACTOR_FORMATION_ANGLE_STEP = 8192, ACTOR_FORMATION_FULL_TURN = 65536,
    ACTOR_FORMATION_HEIGHT_STEP = 88, ACTOR_FORMATION_BASE_HEIGHT = 32,
    ACTOR_FORMATION_RETURN_EFFECT = 107
};

/* Field walking/running selects a default speed unless a saved speed is active. */
enum ActorFieldMoveAnimation {
    ACTOR_SAVED_MOVE_SPEED = 0x9e,
    ACTOR_FIELD_WALK_SPEED = 3, ACTOR_FIELD_RUN_SPEED = 6,
    ACTOR_FIELD_IDLE_MODE = 0, ACTOR_FIELD_WALK_MODE = 1,
    ACTOR_FIELD_RUN_MODE = 2
};

#define ACTOR_MOVEMENT_COLLISION_ENABLED 1
#define ACTOR_MOVE_CONTACT_DISTANCE 3
#define ACTOR_MOVE_BURST_LAST_TICK 7


/* Roaming actors return home every third destination and delay reacting for 90 ticks. */
enum ActorRoamLayout {
    ACTOR_HOME_POSITION = 0x18, ACTOR_WORLD_PLAYER = 0x68,
    ACTOR_ROAM_TIMER = 0, ACTOR_ROAM_STATE = 1,
    ACTOR_ROAM_PHASE = 4, ACTOR_ROAM_ACTION_PHASE = 6,
    ACTOR_ROAM_DESTINATION_CYCLE = 0xb, ACTOR_ROAM_ALERTED = 0xd,
    ACTOR_ROAM_SPEED = 0x19, ACTOR_ROAM_RADIUS = 0x1c,
    ACTOR_ROAM_ACTION = 0x26, ACTOR_ROAM_MODE = 0x28,
    ACTOR_ROAM_REACTION_DELAY = 90, ACTOR_ROAM_TIMER_LIMIT = 150,
    ACTOR_ROAM_MAX_PLAYER_DISTANCE = 0x80000
};
/* Route movement selects a numbered waypoint, then advances cyclically. */
enum ActorRouteLayout {
    ACTOR_ROUTE_INDEX = 0xa, ACTOR_ROUTE_LIST = 0x30, ACTOR_ROUTE_COUNT = 0x38,
    ACTOR_ROUTE_NODE_ID = 0, ACTOR_ROUTE_NODE_X = 4,
    ACTOR_ROUTE_NODE_Z = 0xc, ACTOR_ROUTE_NODE_NEXT = 0x14,
    ACTOR_ROUTE_BEHAVIOR = 0x25, ACTOR_ROUTE_BEHAVIOR_KIND = 2
};
/* Partial layouts used to prepare a battle approach with an elevated destination. */
typedef struct BattleApproachCommand {
    u8 *targetActor;
    u8 unk_04[0x2a];
    s16 heightOffset;
    u8 unk_30[0x22];
    s16 angleVariant;
} BattleApproachCommand;
typedef struct BattleApproachActor {
    u8 unk_00[4];
    s32 positionY;
    u8 unk_08[0x20];
    s32 destinationY;
    u8 unk_2c[4];
    s32 velocityX, velocityY, velocityZ;
    u8 unk_3c[0xec];
    BattleApproachCommand *command;
} BattleApproachActor;
/* Partial field actor layouts used by horizontal contact checks. */
typedef struct FieldContactActor {
    ActorMotionVec3 pos;
    u8 unk_0c[0x91];
    u8 collisionRadius;
} FieldContactActor;
typedef struct FieldContactManager {
    u8 unk_00[0x68];
    FieldContactActor *player;
} FieldContactManager;
enum { FIELD_CONTACT_HEIGHT_TOLERANCE = 0x10000 };
/* Battle action movement keeps its requested destination in an auxiliary state. */
enum BattleActionMoveLayout {
    BATTLE_ACTION_MOVE_STATE = 0x8c,
    BATTLE_ACTION_MOVE_X = 0xc, BATTLE_ACTION_MOVE_Y = 0x10,
    BATTLE_ACTION_MOVE_Z = 0x14
};
enum ActorRiseConstant {
    ACTOR_RISE_STOP_DISTANCE = 20,
    ACTOR_FALL_GRAVITY = 0xa00,
    ACTOR_RISE_DECELERATION = 0x840,
    ACTOR_RISE_MIN_SPEED = 0x600,
    ACTOR_MOVEMENT_COMPLETE_AXES = 2
};
/* Vertical formation motion stores the height tier, active state, flags, and Q12 velocity. */
enum ActorFormationVerticalMotion {
    ACTOR_VERTICAL_ACTIVE = 0,
    ACTOR_VERTICAL_HEIGHT_TIER = 2,
    ACTOR_VERTICAL_FLAGS = 8,
    ACTOR_VERTICAL_VELOCITY = 0xc,
    ACTOR_VERTICAL_RISING = 0x20,
    ACTOR_VERTICAL_RISE_SPEED = 0xe000,
    ACTOR_VERTICAL_FALLING = 0x40,
    ACTOR_VERTICAL_FALL_SPEED = -0x1000
};
#endif

