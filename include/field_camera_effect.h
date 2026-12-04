#ifndef FIELD_CAMERA_EFFECT_H
#define FIELD_CAMERA_EFFECT_H

/* Camera effect flags are relative to the effect block returned by func_020becfc. */
enum FieldCameraEffectLayout {
    FIELD_CAMERA_EFFECT_FLAGS = 0xd8,
    FIELD_CAMERA_TRACKED_X = 0xac,
    FIELD_CAMERA_TRACKED_Z = 0xb0,
    FIELD_CAMERA_TRACKED_Y = 0xb4,
    FIELD_CAMERA_EFFECT_PHASE = 0xba
};
enum FieldCameraEffectFlag {
    FIELD_CAMERA_EFFECT_IDLE = 1,
    FIELD_CAMERA_EFFECT_SHAKE = 2,
    FIELD_CAMERA_EFFECT_PATH = 4
};
#endif
