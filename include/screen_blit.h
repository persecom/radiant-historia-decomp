#ifndef SCREEN_BLIT_H
#define SCREEN_BLIT_H

/* Screen-resource dimensions are pixels; blit rectangles are measured in 8-pixel tiles. */
enum ScreenBlitLayout {
    SCREEN_BLIT_WIDTH_HALFWORD = 0, SCREEN_BLIT_HEIGHT_HALFWORD = 1,
    SCREEN_BLIT_FORMAT_HALFWORD = 3, SCREEN_BLIT_TILE_SHIFT = 3,
    SCREEN_BLIT_TEXT_16 = 0, SCREEN_BLIT_AFFINE_8 = 1,
    SCREEN_BLIT_AFFINE_16 = 2
};

/* Nitro character data is uploaded after any tiles reserved by the preceding image. */
enum BgCharacterUploadLayout {
    BG_CHAR_PIXEL_FORMAT = 4, BG_CHAR_DATA_SIZE = 16, BG_CHAR_DATA = 20,
    BG_CHAR_COLOR_256 = 4, BG_CHAR_TILE_BYTES_256 = 64, BG_CHAR_TILE_BYTES_16 = 32,
    BG_CHAR_BASE_MASK = 0x3c,
    BG_MAIN_VRAM = 0x06000000, BG_SUB_VRAM = 0x06200000,
    BG_MAIN_DISPLAY_CONTROL = 0x04000000, BG_MAIN_CHAR_OFFSET_MASK = 0x07000000
};
#endif
