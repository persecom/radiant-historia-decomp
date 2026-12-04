#ifndef TOUCH_PANEL_H
#define TOUCH_PANEL_H
#include "common.h"

/* ARM7 touch samples occupy two halfwords in shared system memory. */
typedef struct { u16 x, y, touch, validity; } TPTouchSample;
typedef union {
    struct { u32 x : 12; u32 y : 12; u32 touch : 1; u32 validity : 2; } e;
    u32 raw;
    u16 half[2];
} TPPackedSample;
typedef struct {
    u16 initialized;
    u16 unk_0x02;
    void (*callback)(s32, s32, s32);
    TPTouchSample latest;
    u16 sampleIndex, samplingFrequency;
    TPTouchSample *samples;
    u16 sampleCount;
    u8 unk_0x1a[0x1a];
    u16 calibrationEnabled, samplingState;
    volatile u16 errorFlags, busyFlags;
} TPTouchState;
enum {
    TP_COMMAND_SAMPLE = 0, TP_COMMAND_AUTO_START = 1,
    TP_COMMAND_AUTO_STOP = 2, TP_COMMAND_AUTO_NOTIFY = 0x10,
    TP_RESPONSE_COMPLETE = 0x01000000,
    TP_RESULT_SUCCESS = 0, TP_RESULT_INVALID_PARAMETER = 1,
    TP_RESULT_ILLEGAL_STATUS = 2, TP_RESULT_EXCLUSIVE = 3,
    TP_RESULT_FIFO_ERROR = 4,
    TP_INVALID_X = 1, TP_INVALID_Y = 2, TP_INVALID_XY = 3,
    TP_TOUCH_ON = 1,
    TP_PXI_FIFO_TAG = 6, TP_PXI_ARM7 = 1
};
/* Rectangle tests use current coordinates, or the last sample for a release. */
enum TouchRectangleMode {
    TOUCH_RECT_CONTACT = 0, TOUCH_RECT_PRESS = 1,
    TOUCH_RECT_RELEASE = 2, TOUCH_RECT_PRESS_ALTERNATE = 3
};
/* Cached calibration stores origins, dot sizes, and 2^28/dotSize reciprocals. */
enum TouchCalibrationStateOffset {
    TP_STATE_X_ORIGIN = 0x1c, TP_STATE_X_DOT_SIZE = 0x20,
    TP_STATE_X_RECIPROCAL = 0x24, TP_STATE_Y_ORIGIN = 0x28,
    TP_STATE_Y_DOT_SIZE = 0x2c, TP_STATE_Y_RECIPROCAL = 0x30,
    TP_STATE_CALIBRATION_ENABLED = 0x34,
    TP_CALIBRATION_RECIPROCAL_NUMERATOR = 0x10000000
};
/* Firmware user settings contain two raw/screen calibration point pairs. */
#define TP_USER_SETTINGS_ADDRESS 0x02fffc80
enum TouchUserCalibrationOffset {
    TP_USER_RAW_X1_HALF = 0x2c, TP_USER_RAW_Y1_HALF = 0x2d,
    TP_USER_RAW_X2_HALF = 0x2f, TP_USER_RAW_Y2_HALF = 0x30,
    TP_USER_SCREEN_X1 = 0x5c, TP_USER_SCREEN_Y1 = 0x5d,
    TP_USER_SCREEN_X2 = 0x62, TP_USER_SCREEN_Y2 = 0x63
};
enum TouchSampleIndex { TOUCH_SAMPLE_X, TOUCH_SAMPLE_Y, TOUCH_SAMPLE_CONTACT };
/* The game's screen-space sample uses signed coordinates for hit testing. */
typedef struct {
    s16 x, y;
    u16 touch, validity;
} ScreenTouchSample;
enum TouchRectangleEdge {
    TOUCH_RECT_LEFT, TOUCH_RECT_TOP, TOUCH_RECT_RIGHT, TOUCH_RECT_BOTTOM
};
#endif
