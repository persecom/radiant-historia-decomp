#ifndef QUAD_RENDERER_H
#define QUAD_RENDERER_H

/* Rectangle registry: a control byte precedes an intrusive list of rectangle records. */
enum OverlayRectangleRegistryLayout {
    OVERLAY_RECTANGLE_LIST = 4,
    OVERLAY_RECTANGLE_REGISTRY_BYTES = 0x10,
    OVERLAY_RECTANGLE_LINK_OFFSET = 0x14,
    OVERLAY_RECTANGLE_RECORD_BYTES = 0x1c
};

/* Rectangle bounds and caller-supplied ID, followed by intrusive list links. */
typedef struct OverlayRectangle {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 id;
    struct OverlayRectangle *previous;
    struct OverlayRectangle *next;
} OverlayRectangle;

/* Overlay quad bounds advance by signed per-frame deltas. */
typedef struct AnimatedOverlayQuad {
    s16 unk00; /* Caller-supplied quad ID, compared as an unsigned halfword. */
    u8 unk02;
    u8 unk03;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0a;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s32 deltaX;
    s32 deltaY;
    s32 deltaWidth;
    s32 deltaHeight;
    s16 unk24;
    u8 unk26;
    u8 unk27[9];
    struct AnimatedOverlayQuad *next;
} AnimatedOverlayQuad;

/* Halfword input used when creating an animated overlay quad. */
enum AnimatedOverlayQuadInput {
    OVERLAY_QUAD_TEXTURE, OVERLAY_QUAD_TEXTURE_X, OVERLAY_QUAD_TEXTURE_Y,
    OVERLAY_QUAD_TEXTURE_WIDTH, OVERLAY_QUAD_TEXTURE_HEIGHT,
    OVERLAY_QUAD_X, OVERLAY_QUAD_Y, OVERLAY_QUAD_WIDTH, OVERLAY_QUAD_HEIGHT,
    OVERLAY_QUAD_Z, OVERLAY_QUAD_ALPHA, OVERLAY_QUAD_ID,
    OVERLAY_QUAD_DEPTH_BIAS = 101
};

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
    UI_CONNECTION_LINE_DEPTH = 150,
    GX_PRIMITIVE_QUAD_STRIP = 3
};
/* Untextured rectangle descriptor halfwords; optional corner colors follow. */
enum SolidQuadDescriptorIndex {
    SOLID_QUAD_FLAGS, SOLID_QUAD_X, SOLID_QUAD_Y, SOLID_QUAD_Z,
    SOLID_QUAD_WIDTH, SOLID_QUAD_HEIGHT, SOLID_QUAD_COLOR
};

/* Uniform-color solid quad: flags, XYZ, width, height, and RGB555 color. */
typedef struct SolidQuadWords { u16 words[7]; } SolidQuadWords;
#define CREDITS_BACKGROUND_POLYGON_ATTR 0x1f00c0
/* Shop panels dim the screen with black, alpha 18, polygon ID 1. */
#define SHOP_SCREEN_SHADE_POLYGON_ATTR 0x011200c0

/* Compact solid rectangle descriptor; a uniform color uses only seven halfwords. */
typedef struct SolidQuadDescriptor { u16 unk[9]; } SolidQuadDescriptor;
enum BattleScreenShadeConstants {
    BATTLE_SCREEN_SHADE_ALPHA_20 = 0x01480c0,
    BATTLE_SCREEN_SHADE_ALPHA_24 = 0x01880c0,
    BATTLE_SCREEN_SHADE_COLOR = 0
};

/* Experience fill dimensions and the four-frame level-up blink cycle. */
enum BattleResultsExpBarConstant {
    RESULTS_EXP_BAR_WIDTH = 83, RESULTS_EXP_BAR_HEIGHT = 4,
    RESULTS_EXP_BAR_Z = 24, RESULTS_EXP_BAR_COLOR = 0x33f7,
    RESULTS_EXP_BAR_POLYGON_ATTR = 0x1f0080,
    RESULTS_EXP_BAR_BLINK_PHASE = 0x69a
};

/* Field letterbox animation is eight steps of two pixels. */
enum FieldOverlayConstant {
    FIELD_LETTERBOX_ENABLED = 0x334, FIELD_LETTERBOX_STEP = 0x335,
    FIELD_LETTERBOX_STEPS = 8, FIELD_LETTERBOX_HEIGHT = 16,
    FIELD_OVERLAY_FADE_ENABLED = 0x18, FIELD_OVERLAY_FADE_ALPHA = 0x1a,
    FIELD_OVERLAY_FADE_TARGET_ALPHA = 0x1c,
    FIELD_LETTERBOX_POLYGON_ATTR = 0x1f0080,
    FIELD_FADE_POLYGON_ATTR = 0x3000080,
    FIELD_SCREEN_WIDTH = 256, FIELD_SCREEN_HEIGHT = 192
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

/* Sliding menu label slots contain a drawable, printer, and encoded-text cursor. */
enum MenuRowTextLayout {
    MENU_ROW_TEXT_STRIDE = 0x50, MENU_ROW_TEXT_RESOURCE = 0xac,
    MENU_ROW_TEXT_DRAWABLE = 0xb4, MENU_ROW_TEXT_PRINTER = 0xb8,
    MENU_ROW_TEXT_CURSOR = 0xec, MENU_ROW_TEXT_X = 0x44,
    MENU_ROW_TEXT_Y = 0x48, MENU_ROW_TEXT_Z = 0x4c,
    MENU_ROW_TEXT_DEPTH = 0x2bc000, MENU_ROW_TEXT_BOTTOM = 197,
    PROMPT_TEXT_PRINTER = 0x38
};

/* Textured overlay owns update/draw scheduler nodes and a texture resource list. */
enum TexturedOverlayLayout {
    TEXTURED_OVERLAY_SIZE = 0x40, TEXTURED_OVERLAY_TEXTURES = 0x28,
    TEXTURED_OVERLAY_TEXTURE_DATA = 0, TEXTURED_OVERLAY_TEXTURE_NEXT = 0xc,
    TEXTURED_OVERLAY_TEXTURE_LINK_OFFSET = 8,
    TEXTURED_OVERLAY_UPDATE_CALLBACK = 0, TEXTURED_OVERLAY_UPDATE_PRIORITY = 4,
    TEXTURED_OVERLAY_DRAW_TASK = 0x14, TEXTURED_OVERLAY_DRAW_PRIORITY = 0x18,
    TEXTURED_OVERLAY_VISIBLE_PARTS = 0x34, TEXTURED_OVERLAY_ENABLED = 0x3c,
    /* Packed blink timer: enable, alternating phase, and a 16-frame counter. */
    TEXTURED_OVERLAY_BLINK = 0x36, TEXTURED_OVERLAY_BLINK_ENABLED = 0x8000,
    TEXTURED_OVERLAY_BLINK_PHASE = 0x4000, TEXTURED_OVERLAY_BLINK_FLAGS = 0xc000,
    TEXTURED_OVERLAY_BLINK_LAST_FRAME = 15,
    TEXTURED_OVERLAY_TASK_PRIORITY = 0x3f6, TEXTURED_OVERLAY_DRAW_PRIORITY_DELTA = 12,
    TEXTURED_OVERLAY_CURRENT_DRAW_LIST = 0, TEXTURED_OVERLAY_FIXED_DRAW_LIST = 1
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
enum BattleSmallMarkerConstants {
    BATTLE_SMALL_MARKER_TEXTURE = 0x79, BATTLE_SMALL_MARKER_SIZE = 12,
    BATTLE_SMALL_MARKER_X = 0x74, BATTLE_SMALL_MARKER_Y_OFFSET = 0x3c,
    BATTLE_SMALL_MARKER_Z = 0x2cc, BATTLE_SMALL_MARKER_POLYGON_ATTR = 0x1f00c0
};
enum QuadDescriptorIndex {
    QUAD_DESC_FLAGS = 0, QUAD_DESC_TEXTURE_X = 1, QUAD_DESC_TEXTURE_Y = 2,
    QUAD_DESC_TEXTURE_WIDTH = 3, QUAD_DESC_TEXTURE_HEIGHT = 4,
    QUAD_DESC_POSITION_X = 5, QUAD_DESC_POSITION_Y = 6, QUAD_DESC_POSITION_Z = 7,
    QUAD_DESC_DISPLAY_WIDTH = 8, QUAD_DESC_DISPLAY_HEIGHT = 9
};

/* Two atlas pieces form a special prompt text row. */
enum PromptSpecialTextRowConstant {
    PROMPT_SPECIAL_COLOR = 0x4b7f, PROMPT_SPECIAL_FIRST_Y = 0x68,
    PROMPT_SPECIAL_SECOND_Y = 0x75, PROMPT_SPECIAL_FIRST_WIDTH = 0x5d,
    PROMPT_SPECIAL_SECOND_WIDTH = 0x7c, PROMPT_SPECIAL_HEIGHT = 0xb,
    PROMPT_SPECIAL_Z = 0x66,
    PROMPT_CONTEXT_TEXTURE = 0x58, PROMPT_CONTEXT_LINE_COUNT = 0x74,
    PROMPT_CONTEXT_LINES = 0x78, PROMPT_LINE_BYTES = 0x28,
    PROMPT_POLYGON_ATTRIBUTES = 0x1f00c0,
    PROMPT_LINE_Y = 0, PROMPT_LINE_TEXT = 4, PROMPT_LINE_STYLE = 0x24,
    PROMPT_LINE_TEXT_CAPACITY = 32, PROMPT_LINE_SPECIAL_STYLE = 2,
    PROMPT_LINE_LEFT = 10, PROMPT_LINE_CLIP_TOP = -13,
    PROMPT_LINE_CLIP_BOTTOM = 192
};

/* World-map marker rendering uses byte offsets into the map and point records. */
/* Allocated map marker records start with a 16-bit script selection ID. */
enum { WORLD_MAP_MARKER_RECORD_BYTES = 0x1c };
enum WorldMapMarkerConstant {
    WORLD_MAP_OFFSET_X = 0x44, WORLD_MAP_OFFSET_Y = 0x48,
    WORLD_MAP_SCALE = 0x6c, WORLD_MAP_MARKER_LIST = 0x124,
    WORLD_MAP_POINT_X = 6, WORLD_MAP_POINT_Y = 8,
    WORLD_MAP_POINT_NEXT = 0xa4,
    WORLD_MAP_MARKER_SIZE = 16, WORLD_MAP_MARKER_TEXTURE = 4,
    WORLD_MAP_MARKER_POLYGON_ATTR = 0x1f0080,
    QUAD_COLOR_WHITE = 0x7fff
};

/* HUD overlay embeds two scheduler tasks and two intrusive lists. */
enum HudOverlayLayout {
    HUD_OVERLAY_SIZE = 0x4c, HUD_OVERLAY_UPDATE_TASK = 0xc,
    HUD_OVERLAY_UPDATE_PRIORITY = 0x10, HUD_OVERLAY_DRAW_TASK = 0x20,
    HUD_OVERLAY_DRAW_PRIORITY = 0x24, HUD_OVERLAY_ELEMENTS = 0x34,
    HUD_OVERLAY_TEXTURES = 0x40, HUD_OVERLAY_TASK_PRIORITY = 0x3f3,
    HUD_OVERLAY_ELEMENT_LINK = 0x2c, HUD_OVERLAY_TEXTURE_LINK = 8
};

/* HUD element byte offsets; animation deltas use 20.12 fixed point. */
enum HudElementLayout {
    HUD_ELEMENT_LIST = 0x34,
    HUD_ELEMENT_VISIBLE = 2, HUD_ELEMENT_TEXTURE = 3,
    HUD_ELEMENT_TEXTURE_X = 4, HUD_ELEMENT_TEXTURE_Y = 6,
    HUD_ELEMENT_TEXTURE_WIDTH = 8, HUD_ELEMENT_TEXTURE_HEIGHT = 10,
    HUD_ELEMENT_POSITION_X = 12, HUD_ELEMENT_POSITION_Y = 14,
    HUD_ELEMENT_DISPLAY_WIDTH = 16, HUD_ELEMENT_DISPLAY_HEIGHT = 18,
    HUD_ELEMENT_DELTA_X = 20, HUD_ELEMENT_DELTA_Y = 24,
    HUD_ELEMENT_DELTA_WIDTH = 28, HUD_ELEMENT_DELTA_HEIGHT = 32,
    HUD_ELEMENT_POSITION_Z = 36, HUD_ELEMENT_ALPHA = 38,
    HUD_ELEMENT_NEXT = 0x30,
    QUAD_DESC_EXPLICIT_DISPLAY_SIZE = 1, QUAD_POLYGON_CULL_NONE = 0xc0
};

/* Battle cell overlays use the grid's cell pointers and per-cell highlight bitmask. */
enum BattleCellHighlightRenderConstant {
    BATTLE_CELL_POINTERS = 8, BATTLE_CELL_HIGHLIGHT_MASK = 0xf0,
    BATTLE_CELL_HIGHLIGHTS_HIDDEN = 0x10c,
    BATTLE_CELL_HIGHLIGHT_TEXTURE = 0x28, BATTLE_CELL_HIGHLIGHT_HEIGHT = 0x23000,
    BATTLE_CELL_HIGHLIGHT_TEXTURE_SIZE = 0x3f,
    BATTLE_CELL_HALF_WIDTH = 0x11, BATTLE_CELL_HALF_DEPTH = 0x18,
    BATTLE_CELL_POLYGON_ATTR = 0x1f00c0,
    BATTLE_CELL_COUNT = 12, BATTLE_CELL_NODE_X = 4, BATTLE_CELL_NODE_Z = 12,
    BATTLE_CELL_BASE_TEXTURE = 0x27, BATTLE_CELL_BASE_HEIGHT = 0x22000,
    BATTLE_CELL_BASE_COLOR = 0x7fea
};

/* An owned group stores a contiguous array of child records linked to its parent. */
enum QuadChildGroupLayout {
    QUAD_CHILD_GROUP_COUNT = 0x5c,
    QUAD_CHILD_GROUP_RECORDS = 0x60,
    QUAD_CHILD_RECORD_SIZE = 0x54
};

/* Owned polygon group and material array released with a quad-renderer task. */
enum QuadRendererResourceLayout {
    QUAD_RENDERER_POLYGON_GROUP_LIST = 0x14,
    QUAD_POLYGON_GROUP_MATERIAL_LIST = 0x10,
    QUAD_POLYGON_GROUP_OWNER = 8,
    QUAD_RENDERER_POLYGON_GROUP = 0x20,
    QUAD_RENDERER_MATERIAL_COUNT = 0x24,
    QUAD_RENDERER_MATERIALS = 0x28,
    QUAD_MATERIAL_SIZE = 0x2c,
    QUAD_MATERIAL_TEXTURE_RESOURCE = 0xc,
    QUAD_MATERIAL_OWNER = 8, QUAD_MATERIAL_OWNER_LIST = 0x10
};
/* Field sprite transforms use 20.12 coordinates and independent XY scales. */
typedef struct FieldSprite {
    void *animation;
    u32 resourceId, instanceId;
    void *frameParts;
    u32 animationEnded, animationPaused, drawFlags;
    u32 x, y, z;
    u32 scaleX, scaleY;
    u8 alpha;
    u8 unk_31[0x13];
} FieldSprite;
enum { FIELD_SPRITE_BYTES = 0x44, FIELD_SPRITE_VISIBLE = 1, FIELD_SPRITE_OPAQUE = 31 };

/* Intrusive list and scheduler records in the world/field sprite manager. */
enum FieldSpriteManagerLayout {
    FIELD_SPRITE_MANAGER_UPDATE_TASK = 0x14,
    FIELD_SPRITE_MANAGER_SECONDARY_TASK = 0x28,
    FIELD_SPRITE_MANAGER_SPRITES = 0x3c,
    FIELD_SPRITE_MANAGER_INSTANCE_LOOKUP = 0x48,
    FIELD_SPRITE_MANAGER_BYTES = 0x58,
    FIELD_SPRITE_LIST_LINK = 0x34, FIELD_SPRITE_LOOKUP_LINK = 0x3c,
FIELD_SPRITE_INSTANCE_ID = 8, FIELD_SPRITE_LOOKUP_NEXT = 0x40,
    FIELD_SPRITE_UPDATE_PRIORITY = 0x18,
    FIELD_SPRITE_SECONDARY_PRIORITY = 0x2c,
    FIELD_SPRITE_TASK_PRIORITY = 1000
};
#endif
