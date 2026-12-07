#ifndef CAMERA_MOTION_H
#define CAMERA_MOTION_H

/* IEEE-754 single precision 1.0, passed as bits to the soft-float runtime. */
#define CAMERA_LERP_ONE_BITS 0x3f800000

/* Orbit angles wrap over a full unsigned 16-bit turn. */
#define CAMERA_HALF_TURN 0x8000
/* Multiply 20.12 degrees by 65536/360, then round before the 44-bit shift. */
#define CAMERA_DEGREES_TO_TURN_MULTIPLIER 0xb60b60b60bLL
#define CAMERA_DEGREES_TO_TURN_ROUNDING 0x80000000000LL
/* Finish tracking when the summed fixed-point axis distances are below two units. */
#define CAMERA_TRACKING_SNAP_DISTANCE 0x2000

/* Field camera constraint state ends with an intrusive list of yaw presets. */
enum FieldCameraConstraintLayout {
    FIELD_CAMERA_CONSTRAINT_BYTES = 0x70,
    FIELD_CAMERA_YAW_PRESET_LINK_OFFSET = 4,
    FIELD_CAMERA_CONSTRAINT_OFFSET = 0xc,
    FIELD_CAMERA_CONSTRAINT_LIST = 0x64
};

/* Camera positions use signed 20.12 coordinates. */
typedef struct CameraPosition { s32 x, y, z; } CameraPosition;
/* Default battle target is centered at X/Z 512 before its height is adjusted. */
enum { BATTLE_CAMERA_DEFAULT_TARGET_XZ = 0x200000 };
enum BattleCameraTargetPreset {
    BATTLE_CAMERA_TARGET_RIGHT = 0, BATTLE_CAMERA_TARGET_LEFT = 1
};

/* Battle camera controller offsets; positions are signed 20.12 fixed point. */
enum BattleCameraOffset {
    BATTLE_CAMERA_BYTES = 0x98,
    BATTLE_CAMERA_POSITION = 0, BATTLE_CAMERA_TARGET = 0xc,
    BATTLE_CAMERA_VECTOR_18 = 0x18, BATTLE_CAMERA_VECTOR_24 = 0x24,
    BATTLE_CAMERA_TRACKED_ACTOR = 0x4c,
    BATTLE_CAMERA_TRACK_UNK_50 = 0x50,
    BATTLE_CAMERA_TRACKED_POSITION = 0x54,
    BATTLE_CAMERA_TRACK_UNK_58 = 0x58,
    BATTLE_CAMERA_TRACK_UNK_74 = 0x74,
    BATTLE_CAMERA_TRACKED_ACTOR_ID = 0x80,
    BATTLE_CAMERA_MODE = 0x5c,
    BATTLE_CAMERA_MODE_TIMER = 0x60,
    BATTLE_CAMERA_MODE_FLAGS = 0x64,
    BATTLE_CAMERA_FLAGS = 0x7c
};
enum BattleCameraFlags {
    BATTLE_CAMERA_RETURN_YAW = 0x40
};
enum BattleCameraZoomFlags {
    BATTLE_CAMERA_ZOOM_IN = 1,
    BATTLE_CAMERA_ZOOM_OUT = 8,
    BATTLE_CAMERA_ZOOM_RESET = 0x80000000
};

/* Field camera owns four 20.12 vectors followed by motion state and an embedded effect block. */
enum FieldCameraInitLayout {
    FIELD_CAMERA_BYTES = 0x1e0,
    FIELD_CAMERA_POSITION_X = 0, FIELD_CAMERA_POSITION_Y = 4, FIELD_CAMERA_POSITION_Z = 8,
    FIELD_CAMERA_DIRECTION_X = 0xc, FIELD_CAMERA_DIRECTION_Y = 0x10, FIELD_CAMERA_DIRECTION_Z = 0x14,
    FIELD_CAMERA_VECTOR18_X = 0x18, FIELD_CAMERA_VECTOR18_Y = 0x1c, FIELD_CAMERA_VECTOR18_Z = 0x20,
    FIELD_CAMERA_VECTOR24_X = 0x24, FIELD_CAMERA_VECTOR24_Y = 0x28, FIELD_CAMERA_VECTOR24_Z = 0x2c
};
/* Axis offsets shared by the camera's signed 20.12 vectors. */
enum CameraVectorLayout { CAMERA_VECTOR_X = 0, CAMERA_VECTOR_Y = 4, CAMERA_VECTOR_Z = 8 };
enum BattleCameraApplyFlags { BATTLE_CAMERA_APPLY_TARGET = 0x80 };
/* Field camera reset reads its configured distance and embedded effect flags. */
enum FieldCameraResetLayout {
    FIELD_CAMERA_CONFIGURED_DISTANCE = 0x8e,
    FIELD_CAMERA_EFFECT_APPLY_FLAGS = 0xd8,
    FIELD_CAMERA_EFFECT_SKIP_APPLY = 1
};
/* Finite shake extension is capped at thirty frames. */
enum CameraShakeOperation {
    CAMERA_SHAKE_SET = 0, CAMERA_SHAKE_EXTEND = 1,
    CAMERA_SHAKE_STOP = 2, CAMERA_SHAKE_START_CONTINUOUS = 3,
    CAMERA_SHAKE_MAX_FRAMES = 30
};
/* Camera target height slides five units between its two battle UI limits. */
enum BattleCameraTargetHeight {
    BATTLE_CAMERA_HEIGHT_STEP = 0x5000,
    BATTLE_CAMERA_HEIGHT_MIN = 0x30, BATTLE_CAMERA_HEIGHT_MAX = 0x41,
    BATTLE_CAMERA_HEIGHT_MIN_FX = 0x30000, BATTLE_CAMERA_HEIGHT_MAX_FX = 0x41000
};
/* Battle motion command entries carry their intrusive next link at byte 0x20. */
enum { BATTLE_MOTION_COMMAND_NEXT = 0x20 };
/* Battle transitions create or destroy the field camera update task. */
enum FieldCameraTaskOperation {
    FIELD_CAMERA_TASK_CREATE = 0, FIELD_CAMERA_TASK_DESTROY = 1
};
#endif
