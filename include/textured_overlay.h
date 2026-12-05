#ifndef TEXTURED_OVERLAY_H
#define TEXTURED_OVERLAY_H
#include "common.h"
/* Texture and optional palette filenames, dimensions as powers of two, and format. */
typedef struct TexturedOverlayTextureRequest {
    u32 textureName;
    u32 paletteName;
    u32 widthShift;
    u32 heightShift;
    u32 format;
} TexturedOverlayTextureRequest;
enum { TEXTURED_OVERLAY_TEXTURE_COUNT = 3 };
typedef struct TexturedOverlayTextureRequests {
    TexturedOverlayTextureRequest entries[TEXTURED_OVERLAY_TEXTURE_COUNT];
} TexturedOverlayTextureRequests;
#endif
