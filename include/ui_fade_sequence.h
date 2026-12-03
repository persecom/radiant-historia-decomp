#ifndef UI_FADE_SEQUENCE_H
#define UI_FADE_SEQUENCE_H

/* States of the paired UI element fade sequence at 020C3850. */
enum UiFadeSequenceState {
    UI_FADE_INITIAL_DELAY = 0,
    UI_FADE_SETUP = 1,
    UI_FADE_FIRST_REVEAL = 2,
    UI_FADE_FIRST_HOLD = 3,
    UI_FADE_SWITCH_CONTENT = 4,
    UI_FADE_SECOND_REVEAL = 5,
    UI_FADE_SECOND_HOLD = 6,
    UI_FADE_FINISH = 11
};
#define UI_FADE_OPACITY_MAX 31

#endif
