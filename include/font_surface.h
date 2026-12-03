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
enum FontGlyphLayout { FONT_GLYPH_SIZE = 12, FONT_GLYPH_BITMAP_SLOT = 33 };
#endif
