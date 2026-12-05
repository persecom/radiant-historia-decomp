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
/* Screen maps occupy 2 KiB blocks with a separate main-engine base selector. */
enum BgScreenUploadLayout {
    BG_SCREEN_BASE_MASK = 0x1f00, BG_SCREEN_BASE_SHIFT = 8,
    BG_SCREEN_BLOCK_SHIFT = 11, BG_MAIN_SCREEN_OFFSET_MASK = 0x38000000,
    BG_MAIN_SCREEN_OFFSET_SHIFT = 27, BG_SCREEN_DATA_BYTES = 8,
    BG_SCREEN_DATA = 12
};
/* Text screens with 256 colors follow DISPCNT's extended-palette enable bit. */
enum BgPaletteSelection {
    BG_PALETTE_SCREEN_FORMAT = 3, BG_PALETTE_SCREEN_COLOR_MODE = 2,
    BG_PALETTE_TEXT_SCREEN = 0, BG_PALETTE_AFFINE_SCREEN = 1,
    BG_PALETTE_256_COLOR_MODE = 1, BG_MAIN_LAST_LAYER = 3,
    BG_SUB_DISPLAY_CONTROL = 0x04001000
};
/* Extended affine BG control: size, wraparound, screen base and character base. */
enum ExtendedAffineBgControl {
    EXT_BG_SIZE_SHIFT = 14, EXT_BG_WRAP_SHIFT = 13,
    EXT_BG_SCREEN_BASE_SHIFT = 8, EXT_BG_CHARACTER_BASE_SHIFT = 2,
    EXT_BG_PRESERVE_MASK = 0x43
};
/* Size lookup records contain width, height, and the BG control size code. */
enum BgSizeLookupLayout {
    BG_SIZE_LOOKUP_WIDTH = 0, BG_SIZE_LOOKUP_HEIGHT = 2,
    BG_SIZE_LOOKUP_CODE = 4, BG_SIZE_LOOKUP_RECORD_BYTES = 6
};
#endif
