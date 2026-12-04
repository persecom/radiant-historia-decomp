#ifndef TEXTURE_RESOURCE_INIT_H
#define TEXTURE_RESOURCE_INIT_H
#include "common.h"

/* Null texture names terminate resource tables; zero palette names reuse the texture name. */
typedef struct TextureResourceInitEntry {
    u32 textureName;
    u32 paletteName;
    u32 widthShift;
    u32 heightShift;
    u32 format;
} TextureResourceInitEntry;
#endif
