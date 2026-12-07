/* 47 functions from 0x02002D9C to 0x02003D58 (main), found by ds-decomp. */
#include "common.h"
#include "gx_registers.h"

typedef struct Unk_020030f4 {
    u32 a, b, c, d;
} Unk_020030f4;

extern s32 data_02145ba4;
extern u32 func_02003188(void);
extern void func_02008690(s32, void *, u32, u32, s32);
extern void func_02008e08(void *, u32, u32);
extern void func_020030f4(void *);
extern s32 func_0200308c(s32 *);
extern s32 func_020030b8(s32 *);
extern void func_02008eec(void *, void *);
extern void func_02008738(s32, void *, u32, u32, s32, s32, s32);
extern void func_02008568(s32, void *, u32, u32, s32);
extern void func_02008e24(s32, void *, u32);
extern void *memset(void *, int, u32);
extern u32 func_02003420(void);
extern void func_020085ec(s32, void *, u32, u32, s32);
extern void func_02008e38(void *, u32, u32);
extern void func_02008f48(void *, void *);
extern void func_02008f08(void *, void *);

void func_02002d9c(void) {
    /* Flush geometry commands with zero words, then wait for the geometry engine to become idle. */
    func_020030f4((void *)GX_GEOMETRY_FIFO);
    while (*(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER & GX_GEOMETRY_BUSY) {
    }
}

void func_02002dc0(void) {
    /* Reset the matrix stacks and initialize texture, projection and position matrices. */
    s32 positionVectorLevel;
    s32 projectionLevel;

    *(volatile u32 *)G3_STATUS_REGISTER |= G3_STACK_ERROR_RESET;
    while (func_0200308c(&positionVectorLevel)) {
    }
    while (func_020030b8(&projectionLevel)) {
    }
    *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_TEXTURE;
    *(volatile u32 *)G3_MATRIX_IDENTITY_REGISTER = 0;
    *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_PROJECTION;
    if (projectionLevel != 0) {
        *(volatile u32 *)G3_MATRIX_POP_REGISTER = projectionLevel;
    }
    *(volatile u32 *)G3_MATRIX_IDENTITY_REGISTER = 0;
    *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_POSITION_VECTOR;
    *(volatile u32 *)G3_MATRIX_POP_REGISTER = positionVectorLevel;
    *(volatile u32 *)G3_MATRIX_IDENTITY_REGISTER = 0;
}

void func_02002e58(void) {
    /* Reset matrix stacks and texture/position matrices, preserving the projection matrix. */
    s32 positionVectorLevel;
    s32 projectionLevel;

    *(volatile u32 *)G3_STATUS_REGISTER |= G3_STACK_ERROR_RESET;
    while (func_0200308c(&positionVectorLevel)) {
    }
    while (func_020030b8(&projectionLevel)) {
    }
    *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_TEXTURE;
    *(volatile u32 *)G3_MATRIX_IDENTITY_REGISTER = 0;
    *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_PROJECTION;
    if (projectionLevel != 0) {
        *(volatile u32 *)G3_MATRIX_POP_REGISTER = projectionLevel;
    }
    *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_POSITION_VECTOR;
    *(volatile u32 *)G3_MATRIX_POP_REGISTER = positionVectorLevel;
    *(volatile u32 *)G3_MATRIX_IDENTITY_REGISTER = 0;
}

/* Enable fog with the requested blend mode, density slope and depth offset, or disable it. */
void func_02002ee8(s32 enabled, u32 blendMode, u32 densitySlope, u16 depthOffset) {
    if (enabled) {
        *(volatile u16 *)GX_FOG_OFFSET_REGISTER = depthOffset;
        *(volatile u16 *)GX_FRAME_DISP3DCNT = (*(volatile u16 *)GX_FRAME_DISP3DCNT & ~GX_FOG_CONTROL_MASK) | ((densitySlope << GX_FOG_SLOPE_SHIFT) | (blendMode << GX_FOG_MODE_SHIFT) | GX_FOG_ENABLE);
    } else {
        *(volatile u16 *)GX_FRAME_DISP3DCNT &= GX_FOG_DISABLE_MASK;
    }
}

/* Read the 4x4 clip matrix, returning -1 while the geometry engine is busy. */
s32 func_02002f3c(void *clipMatrix) {
    if (*(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER & GX_GEOMETRY_BUSY) {
        return -1;
    }
    func_02008f48((void *)GX_CLIP_MATRIX_RESULT, clipMatrix);
    return 0;
}

/* Read the 3x3 vector matrix, returning -1 while the geometry engine is busy. */
s32 func_02002f6c(void *vectorMatrix) {
    if (*(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER & GX_GEOMETRY_BUSY) {
        return -1;
    }
    func_02008f08((void *)GX_VECTOR_MATRIX_RESULT, vectorMatrix);
    return 0;
}

void func_02002f9c(void *arg0) {
    func_02008eec(arg0, (void *)0x04000360);
}

/* Set the clear-plane color, alpha, depth, polygon ID and fog enable flag. */
void func_02002fb0(u32 color, u32 alpha, u16 depth, u32 polygonId, s32 fogEnabled) {
    u32 clearColor = color | (alpha << GX_CLEAR_ALPHA_SHIFT) | (polygonId << GX_CLEAR_POLYGON_ID_SHIFT);
    if (fogEnabled) {
        clearColor |= GX_CLEAR_FOG_ENABLE;
    }
    *(volatile u32 *)GX_CLEAR_COLOR_REGISTER = clearColor;
    *(volatile u16 *)GX_CLEAR_DEPTH_REGISTER = depth;
}

void func_02002fd8(void) {
    /* Clear edge colors, fog and toon tables, and the shininess table using DMA when available. */
    s32 wordIndex;
    if (data_02145ba4 != -1) {
        func_02008738(data_02145ba4, (void *)G3_EDGE_COLOR_TABLE, 0, G3_EDGE_COLOR_BYTES, 0, 0, 1);
        func_02008568(data_02145ba4, (void *)G3_FOG_AND_TOON_TABLES, 0, G3_FOG_AND_TOON_BYTES, 1);
    } else {
        func_02008e24(0, (void *)G3_EDGE_COLOR_TABLE, G3_EDGE_COLOR_BYTES);
        func_02008e24(0, (void *)G3_FOG_AND_TOON_TABLES, G3_FOG_AND_TOON_BYTES);
    }
    for (wordIndex = 0; wordIndex < G3_SHININESS_WORD_COUNT; wordIndex++) {
        *(volatile u32 *)G3_SHININESS_COMMAND = 0;
    }
}

void func_020038f8(void *source, u32 screenOffset, u32 byteCount) {
    /* Upload the main BG0 screen map, using halfword DMA for larger transfers. */
    u32 screenBase = func_02003188();
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA16_THRESHOLD) {
        func_02008690(data_02145ba4, source, screenBase + screenOffset, byteCount, 1);
    } else {
        func_02008e08(source, screenBase + screenOffset, byteCount);
    }
}

extern u32 func_020031bc(void);
/* Upload sub BG0 screen data, using DMA for transfers larger than 28 bytes. */
void func_02003968(void *source, u32 destinationOffset, u32 byteCount) {
    u32 screenBase = func_020031bc();
    if (data_02145ba4 != -1 && byteCount > 0x1c) {
        func_02008690(data_02145ba4, source, screenBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e08(source, screenBase + destinationOffset, byteCount);
    }
}

extern u32 func_020031dc(void);
/* Upload main BG1 screen data, using DMA for transfers larger than 28 bytes. */
void func_020039d8(void *source, u32 destinationOffset, u32 byteCount) {
    u32 screenBase = func_020031dc();
    if (data_02145ba4 != -1 && byteCount > 0x1c) {
        func_02008690(data_02145ba4, source, screenBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e08(source, screenBase + destinationOffset, byteCount);
    }
}

extern u32 func_02003210(void);
/* Upload sub BG1 screen data, using DMA for transfers above the CPU-copy threshold. */
void func_02003a48(void *source, u32 destinationOffset, u32 byteCount) {
    u32 screenBase = func_02003210();
    if (data_02145ba4 != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY_MAX_BYTES) {
        func_02008690(data_02145ba4, source, screenBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e08(source, screenBase + destinationOffset, byteCount);
    }
}

extern u32 func_02003230(void);
/* Upload main BG2 screen data, using DMA for transfers above the CPU-copy threshold. */
void func_02003ab8(void *source, u32 destinationOffset, u32 byteCount) {
    u32 screenBase = func_02003230();
    if (data_02145ba4 != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY_MAX_BYTES) {
        func_02008690(data_02145ba4, source, screenBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e08(source, screenBase + destinationOffset, byteCount);
    }
}

extern u32 func_020032b4(void);
void func_02003b28(void *source, u32 destinationOffset, u32 byteCount) {
    /* Upload the sub-engine BG2 screen map, using DMA for larger transfers. */
    u32 screenBase = func_020032b4();
    if (data_02145ba4 != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY_MAX_BYTES) {
        func_02008690(data_02145ba4, source, screenBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e08(source, screenBase + destinationOffset, byteCount);
    }
}

extern u32 func_02003328(void);
void func_02003b98(void *source, u32 destinationOffset, u32 byteCount) {
    /* Upload the main-engine BG3 screen map, using DMA for larger transfers. */
    u32 screenBase = func_02003328();
    if (data_02145ba4 != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY_MAX_BYTES) {
        func_02008690(data_02145ba4, source, screenBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e08(source, screenBase + destinationOffset, byteCount);
    }
}

extern u32 func_020033ac(void);
void func_02003c08(void *source, u32 destinationOffset, u32 byteCount) {
    /* Upload the sub-engine BG3 screen map, using DMA for larger transfers. */
    u32 screenBase = func_020033ac();
    if (data_02145ba4 != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY_MAX_BYTES) {
        func_02008690(data_02145ba4, source, screenBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e08(source, screenBase + destinationOffset, byteCount);
    }
}

void func_02003c78(void *source, u32 destinationOffset, u32 byteCount) {
    /* Upload main-engine BG0 character data, using 32-bit DMA for larger transfers. */
    u32 characterBase = func_02003420();
    if (data_02145ba4 != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY32_MAX_BYTES) {
        func_020085ec(data_02145ba4, source, characterBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e38(source, characterBase + destinationOffset, byteCount);
    }
}

extern u32 func_02003454(void);
void func_02003ce8(void *source, u32 destinationOffset, u32 byteCount) {
    /* Upload sub-engine BG0 character data, using 32-bit DMA for larger transfers. */
    u32 characterBase = func_02003454();
    if (data_02145ba4 != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY32_MAX_BYTES) {
        func_020085ec(data_02145ba4, source, characterBase + destinationOffset, byteCount, 1);
    } else {
        func_02008e38(source, characterBase + destinationOffset, byteCount);
    }
}

void func_020030e4(u32 arg0) {
    *(volatile u32 *)0x04000010 = arg0;
}

void func_020030f4(void *arg0) {
    volatile u32 *p = (volatile u32 *)arg0;
    s32 i;
    for (i = 0; i < 32; i++) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
    }
}

/* Return the main-engine BG0 screen-map address selected by the display registers. */
u32 func_02003188(void) {
    s32 screenBlock = (*(volatile u16 *)GX_REG_BG_CONTROL & GX_BG_SCREEN_BLOCK_MASK) >> GX_BG_SCREEN_BLOCK_SHIFT;
    u32 screenBase = ((*(volatile u32 *)GX_REG_DISPCNT & GX_BG_SCREEN_BASE_MASK) >> GX_BG_SCREEN_BASE_SHIFT) << GX_BG_CHAR_BASE_BYTE_SHIFT;
    return GX_BG_MAIN_VRAM_BASE + screenBase + (screenBlock << GX_BG_TEXT_BLOCK_BYTE_SHIFT);
}

/* Return the sub-engine BG0 screen-map address selected by its control register. */
u32 func_020031bc(void) {
    u16 bgControl = *(volatile u16 *)GXS_REG_BG0_CONTROL;
    return GX_BG_SUB_VRAM_BASE + (((bgControl & GX_BG_SCREEN_BLOCK_MASK) >> GX_BG_SCREEN_BLOCK_SHIFT) << GX_BG_TEXT_BLOCK_BYTE_SHIFT);
}

u32 func_020031dc(void) {
    /* Return the main-engine BG1 tile-map address selected by BG1CNT and DISPCNT. */
    s32 screenBlock = (*(volatile u16 *)GX_REG_BG1CNT & GX_BG_SCREEN_BLOCK_MASK) >> GX_BG_SCREEN_BLOCK_SHIFT;
    u32 screenBase = ((*(volatile u32 *)GX_REG_DISPCNT & GX_BG_SCREEN_BASE_MASK) >> GX_BG_SCREEN_BASE_SHIFT) << GX_BG_CHAR_BASE_BYTE_SHIFT;
    return GX_BG_MAIN_VRAM_BASE + screenBase + (screenBlock << GX_BG_TEXT_BLOCK_BYTE_SHIFT);
}

u32 func_02003210(void) {
    /* Return the sub engine BG1 tile-map address selected by BG1CNT. */
    s32 screenBlock = (*(volatile u16 *)GX_REG_SUB_BG1CNT & GX_BG_SCREEN_BLOCK_MASK) >> GX_BG_SCREEN_BLOCK_SHIFT;
    return GX_BG_SUB_VRAM_BASE + (screenBlock << GX_BG_TEXT_BLOCK_BYTE_SHIFT);
}

/* Return the main BG2 screen-map or bitmap address for the current display mode. */
u32 func_02003230(void) {
    volatile u8 *displayRegisters = (volatile u8 *)GX_REG_DISPCNT;
    u32 bgMode = *(volatile u32 *)displayRegisters & GX_BG_MODE_MASK;
    u16 bgControl = *(volatile u16 *)(displayRegisters + GX_BG2_CONTROL_OFFSET);
    u32 screenBase = ((*(volatile u32 *)displayRegisters & GX_BG_SCREEN_BASE_MASK) >> 27) << 16;
    u32 screenBlock = (u32)(bgControl & GX_BG_SCREEN_BLOCK_MASK) >> 8;
    switch (bgMode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return GX_BG_MAIN_VRAM_BASE + screenBase + (screenBlock << 11);
    case 5:
        if (bgControl & GX_BG_BITMAP_ENABLE) {
            return GX_BG_MAIN_VRAM_BASE + (screenBlock << 14);
        } else {
            return GX_BG_MAIN_VRAM_BASE + screenBase + (screenBlock << 11);
        }
    case 6:
        return GX_BG_MAIN_VRAM_BASE;
    default:
        return 0;
    }
}

u32 func_020032b4(void) {
    /* Return sub-engine BG2's tilemap or bitmap base address for its current mode. */
    volatile u8 *displayRegisters = (volatile u8 *)GXS_REG_DISPCNT;
    u32 backgroundMode = *(volatile u32 *)displayRegisters & GX_BG_MODE_MASK;
    u16 backgroundControl = *(volatile u16 *)(displayRegisters + GX_BG2_CONTROL_OFFSET);
    u32 screenBlock = (u32)(backgroundControl & GX_BG_SCREEN_BLOCK_MASK) >> GX_BG_SCREEN_BLOCK_SHIFT;
    switch (backgroundMode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return GX_BG_SUB_VRAM_BASE + (screenBlock << GX_BG_TEXT_BLOCK_BYTE_SHIFT);
    case 5:
        if (backgroundControl & GX_BG_BITMAP_ENABLE) {
            return GX_BG_SUB_VRAM_BASE + (screenBlock << GX_BG_BITMAP_BLOCK_BYTE_SHIFT);
        } else {
            return GX_BG_SUB_VRAM_BASE + (screenBlock << GX_BG_TEXT_BLOCK_BYTE_SHIFT);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}

/* Return the main-engine BG3 screen or bitmap address for the current display mode. */
u32 func_02003328(void) {
    volatile u8 *displayRegisters = (volatile u8 *)GX_REG_DISPCNT;
    u32 backgroundMode = *(volatile u32 *)displayRegisters & GX_BG_MODE_MASK;
    u16 bg3Control = *(volatile u16 *)(displayRegisters + GX_BG3_CONTROL_OFFSET);
    u32 screenBase = ((*(volatile u32 *)displayRegisters & GX_BG_SCREEN_BASE_MASK) >> 27) << 16;
    u32 screenBlock = (u32)(bg3Control & GX_BG_SCREEN_BLOCK_MASK) >> 8;
    switch (backgroundMode) {
    case 0:
    case 1:
    case 2:
        return GX_BG_MAIN_VRAM_BASE + screenBase + (screenBlock << 11);
    case 3:
    case 4:
    case 5:
        if (bg3Control & GX_BG_BITMAP_ENABLE) {
            return GX_BG_MAIN_VRAM_BASE + (screenBlock << 14);
        } else {
            return GX_BG_MAIN_VRAM_BASE + screenBase + (screenBlock << 11);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}

u32 func_020033ac(void) {
    /* Return the sub-engine BG3 screen map or bitmap address for its display mode. */
    volatile u8 *displayRegisters = (volatile u8 *)GXS_REG_DISPCNT;
    u32 bgMode = *(volatile u32 *)displayRegisters & GX_BG_MODE_MASK;
    u16 bgControl = *(volatile u16 *)(displayRegisters + GX_BG3_CONTROL_OFFSET);
    u32 screenBlock = (u32)(bgControl & GX_BG_SCREEN_BLOCK_MASK) >> GX_BG_SCREEN_BLOCK_SHIFT;
    switch (bgMode) {
    case 0:
    case 1:
    case 2:
        return GX_BG_SUB_VRAM_BASE + (screenBlock << GX_BG_TEXT_BLOCK_BYTE_SHIFT);
    case 3:
    case 4:
    case 5:
        if (bgControl & GX_BG_BITMAP_ENABLE) {
            return GX_BG_SUB_VRAM_BASE + (screenBlock << GX_BG_BITMAP_BLOCK_BYTE_SHIFT);
        } else {
            return GX_BG_SUB_VRAM_BASE + (screenBlock << GX_BG_TEXT_BLOCK_BYTE_SHIFT);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}

/* Return the main engine BG0 character-data address selected by display registers. */
u32 func_02003420(void) {
    s32 characterBlock = (*(volatile u16 *)GX_REG_BG_CONTROL & GX_BG_CHAR_BLOCK_MASK) >> GX_BG_CHAR_BLOCK_SHIFT;
    u32 characterBase = ((*(volatile u32 *)0x04000000 & GX_BG_CHAR_BASE_MASK) >> GX_BG_CHAR_BASE_SHIFT) << GX_BG_CHAR_BASE_BYTE_SHIFT;
    return 0x06000000 + characterBase + (characterBlock << GX_BG_CHAR_BLOCK_BYTE_SHIFT);
}

/* Return the sub-engine BG0 character graphics base address. */
u32 func_02003454(void) {
    s32 characterBlock = (*(volatile u16 *)GX_REG_SUB_BG0CNT & GX_BG_CHAR_BLOCK_MASK) >> GX_BG_CHAR_BLOCK_SHIFT;
    return GX_BG_SUB_VRAM_BASE + (characterBlock << GX_BG_CHAR_BLOCK_BYTE_SHIFT);
}

/* Return the main engine BG1 character-data address selected by display registers. */
u32 func_02003474(void) {
    s32 characterBlock = (*(volatile u16 *)(GX_REG_BG_CONTROL + 2) & GX_BG_CHAR_BLOCK_MASK) >> GX_BG_CHAR_BLOCK_SHIFT;
    u32 characterBase = ((*(volatile u32 *)GX_REG_DISPCNT & GX_BG_CHAR_BASE_MASK) >> GX_BG_CHAR_BASE_SHIFT) << GX_BG_CHAR_BASE_BYTE_SHIFT;
    return 0x06000000 + characterBase + (characterBlock << GX_BG_CHAR_BLOCK_BYTE_SHIFT);
}

u32 func_020034a8(void) {
    /* Return the sub-engine BG1 character data address selected by BG1CNT. */
    s32 characterBlock = (*(volatile u16 *)GX_REG_SUB_BG1CNT & GX_BG_CHAR_BLOCK_MASK) >> GX_BG_CHAR_BLOCK_SHIFT;
    return GX_BG_SUB_VRAM_BASE + (characterBlock << GX_BG_CHAR_BLOCK_BYTE_SHIFT);
}

/* Return main BG2's character VRAM address, or zero when BG2 uses bitmap storage. */
u32 func_020034c8(void) {
    s32 bgMode = *(volatile u32 *)GX_REG_DISPCNT & GX_BG_MODE_MASK;
    u16 bg2Control = *(volatile u16 *)GX_REG_BG2CNT;
    if (bgMode < GX_BG_EXTENDED_MODE_FIRST || !(bg2Control & GX_BG_BITMAP_ENABLE)) {
        u32 characterBase = ((*(volatile u32 *)GX_REG_DISPCNT & GX_BG_CHAR_BASE_MASK) >> GX_BG_CHAR_BASE_SHIFT) << GX_BG_CHAR_BASE_BYTE_SHIFT;
        u32 characterBlock = (u32)(bg2Control & GX_BG_CHAR_BLOCK_MASK) >> GX_BG_CHAR_BLOCK_SHIFT;
        return GX_BG_MAIN_VRAM_BASE + characterBase + (characterBlock << GX_BG_CHAR_BLOCK_BYTE_SHIFT);
    }
    return 0;
}

u32 func_02003518(void) {
    /* Return sub-engine BG2 character VRAM, or zero when BG2 uses a bitmap. */
    volatile u8 *registers = (volatile u8 *)GXS_REG_DISPCNT;
    s32 backgroundMode = *(volatile u32 *)registers & GX_BG_MODE_MASK;
    u16 bg2Control = *(volatile u16 *)(registers + GX_BG2_CONTROL_OFFSET);
    if (backgroundMode < GX_BG_EXTENDED_MODE_FIRST || !(bg2Control & GX_BG_BITMAP_ENABLE)) {
        u32 characterBlock = (u32)(bg2Control & GX_BG_CHAR_BLOCK_MASK) >> GX_BG_CHAR_BLOCK_SHIFT;
        return GX_BG_SUB_VRAM_BASE + (characterBlock << GX_BG_CHAR_BLOCK_BYTE_SHIFT);
    }
    return 0;
}

/* Return main BG3's tile graphics address, or zero when BG3 uses bitmap graphics. */
u32 func_02003558(void) {
    s32 backgroundMode = *(volatile u32 *)GX_REG_DISPCNT & 7;
    u16 backgroundControl = *(volatile u16 *)0x0400000e;
    if (backgroundMode < 3 || (backgroundMode < 6 && !(backgroundControl & GX_BG_BITMAP_ENABLE))) {
        u32 characterBase = ((*(volatile u32 *)GX_REG_DISPCNT & 0x07000000) >> 24) << 16;
        u32 characterBlock = (u32)(backgroundControl & 0x3c) >> 2;
        return GX_BG_MAIN_VRAM_BASE + characterBase + (characterBlock << 14);
    }
    return 0;
}

u32 func_020035b0(void) {
    /* Return sub-engine BG3's character base, or zero when it uses bitmap mode. */
    volatile u8 *displayRegisters = (volatile u8 *)GXS_REG_DISPCNT;
    s32 backgroundMode = *(volatile u32 *)displayRegisters & GX_BG_MODE_MASK;
    u16 bg3Control = *(volatile u16 *)(displayRegisters + GX_BG3_CONTROL_OFFSET);
    if (backgroundMode < 3 || (backgroundMode < 6 && !(bg3Control & GX_BG_BITMAP_ENABLE))) {
        u32 characterBlock = (u32)(bg3Control & GX_BG_CHAR_BLOCK_MASK) >> GX_BG_CHAR_BLOCK_SHIFT;
        return GX_BG_SUB_VRAM_BASE + (characterBlock << GX_BG_CHAR_BLOCK_BYTE_SHIFT);
    }
    return 0;
}

void func_020035f8(void *source, u32 paletteOffset, u32 byteCount) {
    /* Upload main-engine BG palette data, using DMA for larger transfers. */
    s32 dmaChannel = data_02145ba4;
    if (dmaChannel != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY_MAX_BYTES) {
        func_02008690(dmaChannel, source, PALETTE_RAM_MAIN + paletteOffset, byteCount, 1);
    } else {
        func_02008e08(source, PALETTE_RAM_MAIN + paletteOffset, byteCount);
    }
}

void func_0200365c(void *source, u32 paletteOffset, u32 byteCount) {
    /* Upload sub-engine BG palette data using 16-bit DMA for larger transfers. */
    s32 dmaChannel = data_02145ba4;
    if (dmaChannel != -1 && byteCount > VRAM_UPLOAD_DMA16_THRESHOLD) {
        func_02008690(dmaChannel, source, PALETTE_RAM_SUB + paletteOffset, byteCount, 1);
    } else {
        func_02008e08(source, PALETTE_RAM_SUB + paletteOffset, byteCount);
    }
}

/* Upload main-engine OBJ palette data, using 16-bit DMA for larger copies. */
void func_020036b8(void *paletteData, u32 byteOffset, u32 byteCount) {
    s32 dmaChannel = data_02145ba4;
    if (dmaChannel != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA16_THRESHOLD) {
        func_02008690(dmaChannel, paletteData, PALETTE_RAM_MAIN_OBJ + byteOffset, byteCount, 1);
    } else {
        func_02008e08(paletteData, PALETTE_RAM_MAIN_OBJ + byteOffset, byteCount);
    }
}

/* Upload sub-engine OBJ palette data, using 16-bit DMA for larger copies. */
void func_02003714(void *paletteData, u32 byteOffset, u32 byteCount) {
    s32 dmaChannel = data_02145ba4;
    if (dmaChannel != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA16_THRESHOLD) {
        func_02008690(dmaChannel, paletteData, PALETTE_RAM_SUB_OBJ + byteOffset, byteCount, 1);
    } else {
        func_02008e08(paletteData, PALETTE_RAM_SUB_OBJ + byteOffset, byteCount);
    }
}

void func_02003770(void *source, u32 oamOffset, u32 byteCount) {
    /* Upload main-engine OAM, using DMA for transfers larger than the CPU-copy threshold. */
    s32 dmaChannel = data_02145ba4;
    if (dmaChannel != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA_THRESHOLD) {
        func_020085ec(dmaChannel, source, GX_OAM_MAIN + oamOffset, byteCount, 1);
    } else {
        func_02008e38(source, GX_OAM_MAIN + oamOffset, byteCount);
    }
}

void func_020037d4(void *source, u32 destinationOffset, u32 byteCount) {
    /* Upload sub-engine sprite attributes, using word DMA for larger transfers. */
    s32 dmaChannel = data_02145ba4;
    if (dmaChannel != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY32_MAX_BYTES) {
        func_020085ec(dmaChannel, source, GX_OAM_SUB + destinationOffset, byteCount, 1);
    } else {
        func_02008e38(source, GX_OAM_SUB + destinationOffset, byteCount);
    }
}

void func_02003830(void *source, u32 destinationOffset, u32 byteCount) {
    /* Upload main-engine OBJ graphics, using 32-bit DMA for larger transfers. */
    s32 dmaChannel = data_02145ba4;
    if (dmaChannel != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY32_MAX_BYTES) {
        func_020085ec(dmaChannel, source, GX_OBJ_MAIN_VRAM_BASE + destinationOffset, byteCount, 1);
    } else {
        func_02008e38(source, GX_OBJ_MAIN_VRAM_BASE + destinationOffset, byteCount);
    }
}

/* Upload sub-engine sprite graphics, using DMA for transfers larger than 48 bytes. */
void func_02003894(void *source, u32 destinationOffset, u32 byteCount) {
    s32 dmaChannel = data_02145ba4;
    if (dmaChannel != GX_UPLOAD_DMA_DISABLED && byteCount > GX_UPLOAD_CPU_COPY32_MAX_BYTES) {
        func_020085ec(dmaChannel, source, GX_OBJ_SUB_VRAM_BASE + destinationOffset, byteCount, 1);
    } else {
        func_02008e38(source, GX_OBJ_SUB_VRAM_BASE + destinationOffset, byteCount);
    }
}

/* Read the position/vector matrix stack depth, returning -1 while a stack command is busy. */
s32 func_0200308c(s32 *stackLevel) {
    if (*(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER & GX_MATRIX_STACK_BUSY) {
        return -1;
    }
    *stackLevel = (*(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER & GX_POSITION_VECTOR_STACK_LEVEL_MASK) >> GX_POSITION_VECTOR_STACK_LEVEL_SHIFT;
    return 0;
}

/* Read the projection stack level, returning -1 while a matrix-stack command is busy. */
s32 func_020030b8(s32 *projectionLevel) {
    if (*(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER & GX_MATRIX_STACK_BUSY) {
        return -1;
    }
    *projectionLevel = (*(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER & GX_PROJECTION_STACK_LEVEL_MASK) >> GX_PROJECTION_STACK_LEVEL_SHIFT;
    return 0;
}

