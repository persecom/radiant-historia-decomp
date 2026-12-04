#ifndef TOUCH_ROW_H
#define TOUCH_ROW_H
/* Inclusive touch rectangle for rows spaced twenty pixels apart. */
enum TouchRowLayout {
    TOUCH_ROW_STRIDE = 20,
    TOUCH_ROW_TOP = 132,
    TOUCH_ROW_BOTTOM = 150,
    TOUCH_ROW_LEFT = 138,
    TOUCH_ROW_RIGHT = 255,
    TOUCH_SAMPLE_VALID_OFFSET = 4
};
#endif
