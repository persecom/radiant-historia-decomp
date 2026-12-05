#ifndef SCREEN_TEXTURE_H
#define SCREEN_TEXTURE_H
#include "common.h"

/* CSV texture dimensions are encoded as log2(size) - 3 for the DS hardware. */
typedef struct ScreenTextureConfig {
    char *texturePath;
    char *palettePath;
    s32 widthCode;
    s32 heightCode;
    s32 unk_10;
} ScreenTextureConfig;
enum ScreenTextureConfigWord {
    SCREEN_TEXTURE_PATH = 0, SCREEN_TEXTURE_PALETTE_PATH = 1,
    SCREEN_TEXTURE_WIDTH = 2, SCREEN_TEXTURE_HEIGHT = 3,
    SCREEN_TEXTURE_UNK_10 = 4,
    SCREEN_TEXTURE_CONFIG_SIZE = 0x14
};
/* Resource nodes own a texture/palette allocation pair; callback list entries are embedded. */
enum ScreenTextureRendererLayout {
    SCREEN_TEXTURE_DRAW_CALLBACK = 0x14,
    SCREEN_TEXTURE_RESOURCE_LIST = 0x28,
    SCREEN_TEXTURE_QUAD_LIST = 0x34
};
/* Loaded texture/palette pair followed by DS texture size and format codes. */
enum ScreenTextureResourceLayout {
    SCREEN_TEXTURE_RESOURCE_SIZE = 0x1c,
    SCREEN_TEXTURE_RESOURCE_WIDTH = 0x10,
    SCREEN_TEXTURE_RESOURCE_HEIGHT = 0x14,
    SCREEN_TEXTURE_RESOURCE_FORMAT = 0x18,
    SCREEN_TEXTURE_NODE_SIZE = 0x10,
    SCREEN_TEXTURE_NODE_RESOURCE = 0,
    SCREEN_TEXTURE_NODE_ID = 4,
    HUD_TEXTURE_RESOURCE_LIST = 0x40
};
/* The field HUD loads a fixed texture and an area-specific texture as a pair. */
typedef struct FieldHudTextureConfigs {
    ScreenTextureConfig entries[2];
} FieldHudTextureConfigs;
/* NCGR loading retains its allocation, character data and optional CPOS block. */
enum ScreenCharacterResourceLayout {
    SCREEN_CHARACTER_FILE = 4, SCREEN_CHARACTER_DATA = 0x10,
    SCREEN_CHARACTER_POSITION = 0x18, SCREEN_CHARACTER_PATH_CAPACITY = 0x100
};
/* NCLR loading keeps the allocation, palette data and optional compression table. */
enum ScreenPaletteResourceLayout {
    SCREEN_PALETTE_FILE = 0,
    SCREEN_PALETTE_DATA = 0x14,
    SCREEN_PALETTE_COMPRESSION = 0x1c,
    SCREEN_PALETTE_PATH_CAPACITY = 0x100
};
/* Owns the three file allocations; decoded data and optional blocks point into them. */
typedef struct ScreenBackgroundResource {
    void *paletteFile;
    void *characterFile;
    void *screenFile;
    void *screenData;
    void *characterData;
    void *paletteData;
    void *characterPosition;
    void *paletteCompression;
} ScreenBackgroundResource;
/* NSCR loading retains its allocation and unpacked screen block. */
enum ScreenMapResourceLayout {
    SCREEN_MAP_FILE = 8, SCREEN_MAP_DATA = 0xc,
    SCREEN_MAP_PATH_CAPACITY = 0x100
};
#endif
