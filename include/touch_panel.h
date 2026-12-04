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
    u8 unk_0x00[4];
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
    TP_TOUCH_ON = 1
};
/* Rectangle tests use current coordinates, or the last sample for a release. */
enum TouchRectangleMode {
    TOUCH_RECT_CONTACT = 0, TOUCH_RECT_PRESS = 1,
    TOUCH_RECT_RELEASE = 2, TOUCH_RECT_PRESS_ALTERNATE = 3
};
enum TouchSampleIndex { TOUCH_SAMPLE_X, TOUCH_SAMPLE_Y, TOUCH_SAMPLE_CONTACT };
#endif
