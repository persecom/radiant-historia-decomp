#ifndef FIELD_CAMERA_EFFECT_H
#define FIELD_CAMERA_EFFECT_H

/* Camera effect flags are relative to the effect block returned by func_020becfc. */
enum FieldCameraEffectLayout {
    FIELD_CAMERA_EFFECT_FLAGS = 0xd8,
    FIELD_CAMERA_TRACKED_X = 0xac,
    FIELD_CAMERA_TRACKED_Z = 0xb0,
    FIELD_CAMERA_TRACKED_Y = 0xb4
};
enum FieldCameraEffectFlag {
    FIELD_CAMERA_EFFECT_IDLE = 1,
    FIELD_CAMERA_EFFECT_SHAKE = 2,
    FIELD_CAMERA_EFFECT_PATH = 4
};
/* Four integer control points, evaluated over durationFrames updates. */
typedef struct FieldCameraPath {
    f32 durationFrames;
    f32 fraction;
    s32 controlPoints[4][3];
} FieldCameraPath;

/* Linear interpolation stores start/end integer vectors and the latest result. */
enum FieldCameraLinearMotionOffset {
    FIELD_CAMERA_LINEAR_TRACKS = 0x54, FIELD_CAMERA_LINEAR_TRACK_COUNT = 3,
    FIELD_CAMERA_LINEAR_TRACK_BYTES = 0x2c,
    FIELD_CAMERA_LINEAR_DURATION = 0, FIELD_CAMERA_LINEAR_FRACTION = 4,
    FIELD_CAMERA_LINEAR_START = 8, FIELD_CAMERA_LINEAR_END = 0x14,
    FIELD_CAMERA_LINEAR_VECTOR_BYTES = 0xc,
    FIELD_CAMERA_LINEAR_RESULT_X = 0x20, FIELD_CAMERA_LINEAR_RESULT_Y = 0x24,
    FIELD_CAMERA_LINEAR_RESULT_Z = 0x28
};
enum { FIELD_CAMERA_PATH_POINT_COUNT = 4, FIELD_CAMERA_FX_SHIFT = 12 };
/* Byte layout used by the path setup routine's soft-float bit stores. */
enum FieldCameraPathOffset {
    FIELD_CAMERA_PATH_DURATION = 0, FIELD_CAMERA_PATH_FRACTION = 4,
    FIELD_CAMERA_PATH_POINTS = 8, FIELD_CAMERA_PATH_POINTS_BYTES = 0x30
};
#endif
