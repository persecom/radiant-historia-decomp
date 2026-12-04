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

enum { FIELD_CAMERA_PATH_POINT_COUNT = 4, FIELD_CAMERA_FX_SHIFT = 12 };
#endif
