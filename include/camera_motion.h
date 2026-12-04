#ifndef CAMERA_MOTION_H
#define CAMERA_MOTION_H

/* IEEE-754 single precision 1.0, passed as bits to the soft-float runtime. */
#define CAMERA_LERP_ONE_BITS 0x3f800000

/* Orbit angles wrap over a full unsigned 16-bit turn. */
#define CAMERA_HALF_TURN 0x8000
/* Finish tracking when the summed fixed-point axis distances are below two units. */
#define CAMERA_TRACKING_SNAP_DISTANCE 0x2000

/* Battle camera controller offsets; positions are signed 20.12 fixed point. */
enum BattleCameraOffset {
    BATTLE_CAMERA_BYTES = 0x98,
    BATTLE_CAMERA_POSITION = 0, BATTLE_CAMERA_TARGET = 0xc,
    BATTLE_CAMERA_VECTOR_18 = 0x18, BATTLE_CAMERA_VECTOR_24 = 0x24,
    BATTLE_CAMERA_TRACKED_POSITION = 0x54,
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

#endif
