#ifndef SCREEN_BLIT_H
#define SCREEN_BLIT_H

/* Screen-resource dimensions are pixels; blit rectangles are measured in 8-pixel tiles. */
enum ScreenBlitLayout {
    SCREEN_BLIT_WIDTH_HALFWORD = 0, SCREEN_BLIT_HEIGHT_HALFWORD = 1,
    SCREEN_BLIT_FORMAT_HALFWORD = 3, SCREEN_BLIT_TILE_SHIFT = 3,
    SCREEN_BLIT_TEXT_16 = 0, SCREEN_BLIT_AFFINE_8 = 1,
    SCREEN_BLIT_AFFINE_16 = 2
};

#endif
