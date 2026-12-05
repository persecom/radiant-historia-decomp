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
/* Byte offsets in the quad sprite; presets contain eleven signed halfwords each. */
enum UiQuadSpritePresetLayout {
    UI_QUAD_SPRITE_X = 0, UI_QUAD_SPRITE_Y = 4, UI_QUAD_SPRITE_Z = 8,
    UI_QUAD_SPRITE_RESOURCE = 0x14, UI_QUAD_SPRITE_ID = 0x16,
    UI_QUAD_SPRITE_ALPHA = 0x18, UI_QUAD_SPRITE_FLAGS = 0x2a,
    UI_QUAD_SPRITE_SOLID_WIDTH = 0x1e, UI_QUAD_SPRITE_SOLID_HEIGHT = 0x20,
    UI_QUAD_SPRITE_TEXTURE_X = 0x22, UI_QUAD_SPRITE_TEXTURE_Y = 0x24,
    UI_QUAD_SPRITE_TEXTURE_WIDTH = 0x26, UI_QUAD_SPRITE_TEXTURE_HEIGHT = 0x28,
    UI_QUAD_SPRITE_PRESET_FIELDS = 11, UI_QUAD_SPRITE_SHORT_PRESET_COUNT = 8,
    UI_QUAD_SPRITE_LONG_PRESET_COUNT = 12
};

/* Operations on a quad sprite's flag halfword. */
enum UiQuadSpriteFlagOperation {
    UI_QUAD_FLAGS_SET = 0,
    UI_QUAD_FLAGS_CLEAR = 1,
    UI_QUAD_FLAGS_RESET = 2
};

#endif
