#ifndef UI_SLIDE_H
#define UI_SLIDE_H
/* Image widgets embed their quad description and horizontal slide settings. */
enum UiSlideFields {
    UI_SLIDE_IMAGE = 0x30,
    UI_SLIDE_ALPHA = 0x42,
    UI_SLIDE_DIRECTION = 0x4c,
    UI_SLIDE_DISTANCE = 0x4d,
    UI_SLIDE_RIGHT = 0,
    UI_SLIDE_LEFT = 1,
    /* The distance counter cycles through 0..12 before drawing divides it by four. */
    UI_SLIDE_DISTANCE_MAX = 12
};
#endif
