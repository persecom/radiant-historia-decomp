#ifndef GX_REGISTERS_H
#define GX_REGISTERS_H

/* Text background offsets pack two nine-bit coordinates into one register word. */
enum GxBackgroundScrollConstant {
    GX_BG_SCROLL_MASK = 0x1ff, GX_BG_SCROLL_Y_SHIFT = 16,
    GX_BG_SCROLL_Y_MASK = 0x01ff0000,
    BG_SCROLL_SUB_BG2_SLOT = 0, BG_SCROLL_SUB_BG3_SLOT = 5
};
/* DISPSTAT bit 3 enables the VBlank interrupt request. */
/* The ninth VCount compare bit is stored at DISPSTAT bit 7. */
enum GxVCountCompareConstant {
    GX_DISPSTAT_STATUS_IRQ_MASK = 0x3f,
    GX_VCOUNT_COMPARE_HIGH_BIT = 0x100
};
enum GxVBlankInterruptControl {
    GX_VBLANK_IRQ_ENABLE = 8, GX_VBLANK_IRQ_DISABLE_MASK = 0xfff7
};
enum GxRegisterAddress {
    GX_REG_DISPCNT = 0x04000000,
    GX_REG_DISPSTAT = 0x04000004,
    GX_REG_BG_CONTROL = 0x04000008,
    GX_REG_BG3_SCROLL = 0x0400001c, /* Packed BG3 horizontal/vertical scroll. */
    GX_REG_BG2PA = 0x04000020,
    GX_REG_BG2PD = 0x04000026,
    GX_REG_BG3PA = 0x04000030,
    GX_REG_BG3PD = 0x04000036,
    GX_REG_BG3_OFFSET = 0x04000014,
    GXS_REG_BG2_OFFSET = 0x04001010,
    GXS_REG_BG3_OFFSET = 0x04001014,
    GX_REG_BLEND_CONTROL = 0x04000050,
    GX_OAM_MAIN = 0x07000000, GX_OAM_SUB = 0x07000400,
    GX_REG_MASTER_BRIGHT = 0x0400006c,
    GX_REG_POWER = 0x04000304,
    GXS_REG_DISPCNT = 0x04001000,
    GXS_REG_BG2PA = 0x04001020,
    GXS_REG_BG2PD = 0x04001026,
    GXS_REG_BG3PA = 0x04001030,
    GXS_REG_BG3PD = 0x04001036
};
/* Display setup for captured 3D frames and main-engine BG0. */
enum Captured3dDisplaySetup {
    GX_ALL_VRAM_BANKS_PLUS_ONE = 0x200, GX_LCDC_VRAM_BASE = 0x06800000,
    GX_LCDC_VRAM_BYTES = 0xa4000, GX_TEXTURE_BANKS_AB = 3,
    GX_TEXTURE_PALETTE_BANK_G = 0x40, GX_MAIN_BG_BANK_E = 0x10,
    GX_MAIN_OBJ_BANK_F = 0x20, GX_DISPLAY_PLANES_MASK = 0x1f00,
    GX_DISPLAY_BG0 = 0x100, GX_BG_PRIORITY_MASK = 3,
    GX_CLEAR_COLOR_LIMIT = 0x8000, GX_CAPTURE_DMA_CHANNEL = 2,
    GX_CAPTURE_WORK_BYTES = 0x4000
};
/* Background dimensions in 8-pixel tiles, selected by BGxCNT and display mode. */
enum GxBackgroundDimensions {
    GX_BG_LAYER_MASK = 3, GX_BG_MAIN_LAST = 3,
    GX_BG_SIZE_MASK = 0xc000, GX_BG_SIZE_SHIFT = 14,
    GX_BG_MODE_MASK = 7,
    GX_BG_EXT_PALETTE_SLOT_SELECT = 0x2000,
    GX_BG_EXT_PALETTE_SLOT_DELTA = 2,
    GX_BG_AFFINE_BASE_TILES = 16,
    GX_BG_TEXT_SMALL_TILES = 32, GX_BG_TEXT_LARGE_TILES = 64
};
enum GxInitConstants {
    GX_POWER_DISPLAY_SWAP = 0x8000,
    GX_POWER_ENGINES = 0x20e,
    GX_POWER_LCD = 1,
    GX_AFFINE_ONE = 0x100,
    GX_LOCK_ID_UNAVAILABLE = -3,
    GX_RESET_FOG_MASK = 0xcfdf, GX_RESET_EDGE_MASK = 0xcfef,
    GX_HIDDEN_SPRITE_WORD = 0xc0, GX_OAM_BYTES = 0x400,
    GX_RESET_BLEND_PLANES = 23, GX_RESET_BLEND_COEFFICIENT = 31
};

/* Geometry-engine state used when preparing a frame. */
enum GxFrameRegister {
    GX_FRAME_DISP3DCNT = 0x04000060,
    GX_FRAME_ALPHA_TEST = 0x04000340,
    GX_FRAME_MATRIX_MODE = 0x04000440,
    GX_FRAME_MATRIX_IDENTITY = 0x04000454,
    GX_FRAME_MATRIX_MULT_3X3 = 0x04000468,
    GX_FRAME_VERTEX_COLOR = 0x04000480,
    GX_FRAME_TEXCOORD = 0x04000484,
    GX_FRAME_DIFFUSE_AMBIENT = 0x040004c0,
    GX_FRAME_SPECULAR_EMISSION = 0x040004c4,
    GX_FRAME_SWAP_BUFFERS = 0x04000540 /* Zero selects automatic sorting and Z buffering. */
};
/* Geometry reset waits for idle and acknowledges display overflow flags. */
enum GxGeometryResetConstants {
    GX_GEOMETRY_FIFO = 0x04000400, /* Packed geometry command FIFO. */
    GX_GEOMETRY_BUSY = 0x08000000,
    GX_DISPLAY_LINE_UNDERFLOW = 0x2000, GX_DISPLAY_RAM_OVERFLOW = 0x1000,
    GX_RESET_POLYGON_ATTR_REGISTER = 0x040004a4,
    GX_RESET_TEXTURE_PARAM_REGISTER = 0x040004a8,
    GX_RESET_PALETTE_BASE_REGISTER = 0x040004ac,
    GX_RESET_POLYGON_ATTR = 0x1f0080
};
enum GxFrameConstants {
    GX_FRAME_POSITION_MATRIX = 1, GX_FRAME_TEXTURE_MATRIX = 3,
    GX_MATRIX_LOAD_4X4_WORD_OFFSET = 6, GX_TEXTURE_MATRIX_TEXEL_SHIFT = 4,
    GX_MATRIX_FIXED_ONE = 0x1000,
    GX_FRAME_WHITE = 0x7fff, GX_FRAME_WHITE_MATERIAL = 0x7fff7fff
};
/* Named VRAM allocations are keyed by name checksum, ordinal and kind. */
enum NamedVramAllocationLayout {
    NAMED_VRAM_ALLOCATION_KEY = 8, NAMED_VRAM_REFERENCES = 0x14,
NAMED_VRAM_RESOURCE_DATA = 0x10,
NAMED_VRAM_ALLOCATE_CALLBACK = 4, NAMED_VRAM_KIND_ONE = 1,
NAMED_VRAM_KIND = 0xc, NAMED_VRAM_ORDINAL = 0x16,
    NAMED_VRAM_NAME_CHECKSUM = 0x18, NAMED_VRAM_NAME = 0x1a,
    NAMED_VRAM_LIST_HEAD = 0x20, NAMED_VRAM_LIST_LINK_OFFSET = 0x2a,
    NAMED_VRAM_ANY_KIND = 2,
    NAMED_VRAM_TRACKING_ENABLED_WORD = 2,
    NAMED_VRAM_PALETTE_CAPACITY_WORD = 1,
    NAMED_VRAM_CONTEXT_ORDINAL_HALFWORD = 0,
    /* Optional callbacks surrounding the named-allocation reset. */
    NAMED_VRAM_AFTER_RESET_CALLBACK = 0x18,
    NAMED_VRAM_BEFORE_RESET_CALLBACK = 0x1c
};
/* Palette keys encode their VRAM byte offset in units of eight bytes. */
enum TexturePaletteUploadConstants {
    TEXTURE_PALETTE_FOUR_COLOR_BYTES = 8,
    TEXTURE_PALETTE_MIN_BYTES = 0x20,
    VRAM_ALLOCATION_KEY = 0, VRAM_ALLOCATION_BYTE_OFFSET = 1
};
/* Main-engine OBJ extended palettes use bank F or G in VRAM mode 5. */
#define GX_OBJ_EXT_PALETTE_ENABLE 0x80000000
enum GxObjExtendedPaletteConstants {
    VRAM_ALLOCATION_MAIN_OBJ_EXT_PALETTE = 8,
    VRAM_MAIN_OBJ_EXT_PALETTE = 0x85
};
/* Sub-engine BG banks: C uses mode 4; H and I use mode 1. */
enum GxSubBackgroundBankConstants {
    VRAM_ALLOCATION_SUB_BG = 9,
    VRAM_SUB_BG_BANK_C = 0x84,
    VRAM_SUB_BG_BANK_HI = 0x81
};
/* Sub-engine BG extended palettes occupy bank H in VRAM mode 2. */
enum GxSubBgExtendedPaletteConstants {
    VRAM_ALLOCATION_SUB_BG_EXT_PALETTE = 11,
    VRAM_SUB_BG_EXT_PALETTE = 0x82
};
/* Sub-engine OBJ extended palettes occupy bank I in VRAM mode 3. */
enum GxSubObjExtendedPaletteConstants {
    VRAM_ALLOCATION_SUB_OBJ_EXT_PALETTE = 12,
    VRAM_SUB_OBJ_EXT_PALETTE = 0x83
};
/* Sub-engine OBJ graphics occupy bank D in mode 4 or bank I in mode 2. */
enum GxSubObjBankConstants {
    VRAM_ALLOCATION_SUB_OBJ = 10,
    VRAM_SUB_OBJ_BANK_D = 0x84,
    VRAM_SUB_OBJ_BANK_I = 0x82
};
/* Small graphics uploads use CPU copies; larger uploads may use the configured DMA channel. */
enum GxUploadConstants {
    GX_UPLOAD_DMA_DISABLED = -1,
    GX_UPLOAD_CPU_COPY_MAX_BYTES = 0x1c,
    GX_UPLOAD_CPU_COPY32_MAX_BYTES = 0x30
};
/* Main-engine background screen and bitmap address fields. */
enum GxBackgroundScreenAddress {
    GX_BG_MAIN_VRAM_BASE = 0x06000000,
    GX_BG_SUB_VRAM_BASE = 0x06200000,
    GX_OBJ_MAIN_VRAM_BASE = 0x06400000,
    GX_OBJ_SUB_VRAM_BASE = 0x06600000,
    GX_REG_SUB_BG0CNT = 0x04001008,
    GX_REG_SUB_BG1CNT = 0x0400100a, /* Sub BG1 character/screen block selection. */
    GX_REG_BG1CNT = 0x0400000a,
    GX_REG_BG2CNT = 0x0400000c,
    GX_BG_SCREEN_BASE_SHIFT = 27,
    GX_BG_EXTENDED_MODE_FIRST = 5,
    GX_BG_CHAR_BASE_MASK = 0x07000000,
    GX_BG_CHAR_BASE_SHIFT = 24, GX_BG_CHAR_BASE_BYTE_SHIFT = 16,
    GX_BG_CHAR_BLOCK_MASK = 0x3c, GX_BG_CHAR_BLOCK_SHIFT = 2,
    GX_BG_CHAR_BLOCK_BYTE_SHIFT = 14,
    GX_BG_SCREEN_BLOCK_SHIFT = 8,
    GX_BG_TEXT_BLOCK_BYTE_SHIFT = 11,
    GX_BG_BITMAP_BLOCK_BYTE_SHIFT = 14,
    GX_BG_SCREEN_BASE_MASK = 0x38000000,
    GX_BG_SCREEN_BLOCK_MASK = 0x1f00,
    GX_BG_BITMAP_ENABLE = 0x80,
    GX_BG2_CONTROL_OFFSET = 0xc,
    GX_BG3_CONTROL_OFFSET = 0xe
};
/* Main display mode and BG0 source occupy bits 16..19 and bit 3 of DISPCNT. */
#define GX_GRAPHICS_MODE_KEEP_MASK 0xfff0fff0u
enum GxGraphicsModeConstants {
    GX_DISPLAY_MODE_SHIFT = 16, GX_BG0_SOURCE_SHIFT = 3,
    GX_DISPLAY_MODE_OFF = 0, GX_DISPLAY_MODE_GRAPHICS = 1,
    GX_BG0_SOURCE_3D_BIT = 8, GX_BG_MODE_TABLE_FLAG = 8,
    GX_DISPLAY_MODE_MASK = 0x30000, GX_DISPLAY_MODE_GRAPHICS_BITS = 0x10000
};
/* DISP3DCNT fog fields and the fog depth offset register. */
enum GxFogConstants {
    GX_FOG_OFFSET_REGISTER = 0x0400035c,
    GX_FOG_CONTROL_MASK = 0x3f40,
    GX_FOG_SLOPE_SHIFT = 8, GX_FOG_MODE_SHIFT = 6,
    GX_FOG_ENABLE = 0x80, GX_FOG_DISABLE_MASK = 0xcf7f
};
/* Geometry result matrices are readable after the geometry engine becomes idle. */
enum GxMatrixResultRegisters {
    GX_GEOMETRY_STATUS_REGISTER = 0x04000600,
    GX_CLIP_MATRIX_RESULT = 0x04000640,
    GX_VECTOR_MATRIX_RESULT = 0x04000680
};
/* GXSTAT matrix-stack status: reads are unavailable while a stack command is busy. */
/* Geometry FIFO interrupt selection in GXSTAT bits 30-31. */
#define GX_FIFO_IRQ_MODE_MASK 0xc0000000u
#define GX_FIFO_IRQ_WHEN_EMPTY 0x80000000u

enum GxMatrixStackStatus {
    GX_MATRIX_STACK_BUSY = 0x4000,
    GX_POSITION_VECTOR_STACK_LEVEL_MASK = 0x1f00,
    GX_POSITION_VECTOR_STACK_LEVEL_SHIFT = 8,
    GX_PROJECTION_STACK_LEVEL_MASK = 0x2000,
    GX_PROJECTION_STACK_LEVEL_SHIFT = 13
};
/* Clear-plane color, alpha, polygon ID, fog flag and 15-bit depth. */
enum GxClearPlaneConstants {
    GX_CLEAR_COLOR_REGISTER = 0x04000350,
    GX_CLEAR_DEPTH_REGISTER = 0x04000354,
    GX_CLEAR_ALPHA_SHIFT = 16,
    GX_CLEAR_POLYGON_ID_SHIFT = 24,
    GX_CLEAR_FOG_ENABLE = 0x8000
};
/* MASTER_BRIGHT selects increasing or decreasing intensity with a signed factor. */
enum GxMasterBrightnessMode {
    GX_MASTER_BRIGHTNESS_INCREASE = 0x4000,
    GX_MASTER_BRIGHTNESS_DECREASE = 0x8000
};
/* Sub-engine BG0 control selects its character and screen blocks. */
enum { GXS_REG_BG0_CONTROL = 0x04001008 };
#endif
