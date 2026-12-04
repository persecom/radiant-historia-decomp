#ifndef QUAD_RENDERER_H
#define QUAD_RENDERER_H

/* Geometry commands used by the textured-quad renderer. */
#define QUAD_GX_DISPLAY_CONTROL 0x04000060
#define QUAD_GX_BG0_CONTROL 0x04000008
#define QUAD_GX_BG0_OFFSET 0x04000010
#define QUAD_GX_CLEAR_COLOR 0x04000350
#define QUAD_GX_CLEAR_DEPTH 0x04000354
#define QUAD_GX_CLEAR_IMAGE_OFFSET 0x04000356
#define QUAD_GX_FOG_COLOR 0x04000358
#define QUAD_GX_FOG_OFFSET 0x0400035c
#define QUAD_GX_MTX_PUSH 0x04000444
#define QUAD_GX_MTX_POP 0x04000448
#define QUAD_GX_MTX_SCALE 0x0400046c
#define QUAD_GX_MTX_TRANSLATE 0x04000470
#define QUAD_GX_COLOR 0x04000480
#define QUAD_GX_TEXCOORD 0x04000488
#define QUAD_GX_VTX_16 0x04000490
#define QUAD_GX_POLYGON_ATTR 0x040004a4
#define QUAD_GX_TEXIMAGE_PARAM 0x040004a8
#define QUAD_GX_TEXPLTT_BASE 0x040004ac
#define QUAD_GX_BEGIN 0x04000500
#define QUAD_GX_END 0x04000504
#define QUAD_GX_STATUS 0x04000600
#define QUAD_GX_POLYGON_COUNT 0x04000604
#define QUAD_GX_BUSY 0x08000000
#define QUAD_FX_ONE 0x1000

/* Untextured line strips use fixed-point XY scale and opaque, unculled polygons. */
enum LineStripRenderConstant {
    LINE_STRIP_XY_SCALE = 0x1000000,
    LINE_STRIP_POLYGON_ATTR = 0x1f20c0,
    LINE_STRIP_COLOR_MUTED = 0x4694,
    LINE_STRIP_COLOR_RED = 0x1f,
    GX_PRIMITIVE_QUAD_STRIP = 3
};
/* Untextured rectangle descriptor halfwords; optional corner colors follow. */
enum SolidQuadDescriptorIndex {
    SOLID_QUAD_FLAGS, SOLID_QUAD_X, SOLID_QUAD_Y, SOLID_QUAD_Z,
    SOLID_QUAD_WIDTH, SOLID_QUAD_HEIGHT, SOLID_QUAD_COLOR
};

/* Field letterbox animation is eight steps of two pixels. */
enum FieldOverlayConstant {
    FIELD_LETTERBOX_ENABLED = 0x334, FIELD_LETTERBOX_STEP = 0x335,
    FIELD_LETTERBOX_STEPS = 8, FIELD_LETTERBOX_HEIGHT = 16,
    FIELD_OVERLAY_FADE_ENABLED = 0x18, FIELD_OVERLAY_FADE_ALPHA = 0x1a,
    FIELD_LETTERBOX_POLYGON_ATTR = 0x1f0080
};

/* Four sliding menu rows share a packed textured-quad descriptor. */
typedef struct MenuRowQuad { s16 field[10]; } MenuRowQuad;
enum MenuRowRenderConstant {
    MENU_ROW_STATE_PTR = 0x3a8, MENU_ROW_PHASE = 1, MENU_ROW_SELECTED = 2,
    MENU_ROW_ENABLED = 3, MENU_ROW_X = 8, MENU_ROW_COUNT = 4,
    MENU_ROW_CONFIRMING = 3, MENU_ROW_TEXTURE_NORMAL = 1,
    MENU_ROW_TEXTURE_SELECTED = 2, MENU_ROW_TEXTURE_CONFIRMED = 3,
    MENU_ROW_POLYGON_ATTR = 0x1f00c0, MENU_ROW_BOTTOM = 194, MENU_ROW_SPACING = 25
};

#define QUAD_VISIBLE 1
#define QUAD_EMITTED_POLYGONS 2

/* Credits page images fade in for 62 frames and disappear at frame 270. */
enum CreditsImageRenderConstant {
    CREDITS_IMAGE_FADE_IN_END = 62,
    CREDITS_IMAGE_FADE_OUT_START = 239,
    CREDITS_IMAGE_END = 270,
    CREDITS_IMAGE_MAX_ALPHA = 31,
    CREDITS_IMAGE_POLYGON_BASE = 0x10000c0
};

/* Halfword indices in the 20-byte textured-quad descriptor. */
enum QuadDescriptorIndex {
    QUAD_DESC_FLAGS = 0, QUAD_DESC_TEXTURE_X = 1, QUAD_DESC_TEXTURE_Y = 2,
    QUAD_DESC_TEXTURE_WIDTH = 3, QUAD_DESC_TEXTURE_HEIGHT = 4,
    QUAD_DESC_POSITION_X = 5, QUAD_DESC_POSITION_Y = 6, QUAD_DESC_POSITION_Z = 7,
    QUAD_DESC_DISPLAY_WIDTH = 8, QUAD_DESC_DISPLAY_HEIGHT = 9
};

/* World-map marker rendering uses byte offsets into the map and point records. */
enum WorldMapMarkerConstant {
    WORLD_MAP_OFFSET_X = 0x44, WORLD_MAP_OFFSET_Y = 0x48,
    WORLD_MAP_SCALE = 0x6c, WORLD_MAP_MARKER_LIST = 0x124,
    WORLD_MAP_POINT_X = 6, WORLD_MAP_POINT_Y = 8,
    WORLD_MAP_POINT_NEXT = 0xa4,
    WORLD_MAP_MARKER_SIZE = 16, WORLD_MAP_MARKER_TEXTURE = 4,
    WORLD_MAP_MARKER_POLYGON_ATTR = 0x1f0080,
    QUAD_COLOR_WHITE = 0x7fff
};

#endif
