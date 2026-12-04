#ifndef FONT_SURFACE_H
#define FONT_SURFACE_H
/* Byte offsets in a tiled 4bpp font destination surface. */
enum FontSurfaceOffset {
    FONT_SURFACE_PIXELS = 0x10,
    FONT_SURFACE_WIDTH = 0x18,
    FONT_SURFACE_HEIGHT = 0x1c,
    FONT_SURFACE_TILE_ROW_SHIFT = 0x30,
    FONT_SURFACE_DIRTY_BITMAP = 0x38
};
/* Texture-backed variant: rows are tracked separately from tiled surfaces. */
enum FontTextureSurfaceLayout {
    FONT_TEXTURE_SURFACE_SIZE = 0x54,
    FONT_TEXTURE_PIXEL_BYTES = 0x14,
    FONT_TEXTURE_UPDATE_TASK = 0x20,
    FONT_TEXTURE_UPDATE_PRIORITY = 0x24,
    FONT_TEXTURE_UPDATE_OWNER = 0x28,
    FONT_TEXTURE_KEY = 0x34,
    FONT_TEXTURE_IMAGE_PARAMS = 0x38,
    FONT_TEXTURE_PALETTE_BASE = 0x3c,
    FONT_TEXTURE_FIELD_40 = 0x40,
    FONT_TEXTURE_POSITION_X = 0x44,
    FONT_TEXTURE_POSITION_Y = 0x48,
    FONT_TEXTURE_POSITION_Z = 0x4c,
    FONT_TEXTURE_DIRTY_ROWS = 0x50
};
enum FontGlyphLayout { FONT_GLYPH_SIZE = 12, FONT_GLYPH_BITMAP_SLOT = 33 };
/* Background tile surface geometry and allocation sizes. */
enum FontTiledSurfaceLayout {
    FONT_TILED_SURFACE_SIZE = 0x3c, FONT_TILED_PIXEL_BYTES = 0x14,
    FONT_TILED_DEST_ROW_WIDTH = 0x20, FONT_TILED_DEST_BASE_TILE = 0x24,
    FONT_TILED_COLUMNS = 0x28, FONT_TILED_ROWS = 0x2c,
    FONT_TILED_DEST_ROW_SHIFT = 0x34,
    FONT_TILE_PIXEL_SHIFT = 3, FONT_TILE_BYTE_SHIFT = 5
};
#endif
