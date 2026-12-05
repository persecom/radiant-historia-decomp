/* 40 functions from 0x02001D9C to 0x02002D9C (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
#include "gx_registers.h"

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    s32 x, y;
} Vec2;

typedef struct {
    Vec2 xy;
    s32 z;
} Vec3n;

extern u16 data_02145ba0;
extern u16 data_0215cd20;
extern void func_0200f1bc(void);
void func_02002058(s32 arg0, s32 arg1);
void func_02002028(u32 arg0);
s32 func_02001ff4(void);

extern u16 data_02145ba0;
extern void func_02002028(u32);
extern s32 func_02001ff4(void);

/* Enable the main display, restoring its saved mode or selecting graphics mode. */
void func_02002790(void) {
    data_02145ba0 = 1;
    if (data_0215cd20 != GX_DISPLAY_MODE_OFF) {
        *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_MODE_MASK) | (data_0215cd20 << GX_DISPLAY_MODE_SHIFT);
    } else {
        *(volatile u32 *)GX_REG_DISPCNT |= GX_DISPLAY_MODE_GRAPHICS_BITS;
    }
}

/* Cache the requested main display mode and apply BG mode and BG0 source while respecting display enable. */
void func_020027d4(u32 displayMode, u32 backgroundMode, u32 bg0Source) {
    u32 displayControl = *(volatile u32 *)GX_REG_DISPCNT;
    data_0215cd20 = (u16)displayMode;
    if (data_02145ba0 == 0) {
        displayMode = GX_DISPLAY_MODE_OFF;
    }
    *(volatile u32 *)GX_REG_DISPCNT = (displayControl & GX_GRAPHICS_MODE_KEEP_MASK) | (displayMode << GX_DISPLAY_MODE_SHIFT) | backgroundMode | (bg0Source << GX_BG0_SOURCE_SHIFT);
    if (data_0215cd20 == GX_DISPLAY_MODE_OFF) {
        data_02145ba0 = 0;
    }
}

void func_0200283c(u32 arg0) {
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~7) | arg0;
}

/* Apply signed master brightness: positive brightens, negative darkens, zero disables. */
void func_02002858(volatile u16 *brightnessRegister, s32 brightness) {
    if (brightness == 0) {
        *brightnessRegister = 0;
    } else if (brightness > 0) {
        *brightnessRegister = (u16)(brightness | GX_MASTER_BRIGHTNESS_INCREASE);
    } else {
        *brightnessRegister = (u16)((-brightness) | GX_MASTER_BRIGHTNESS_DECREASE);
    }
}

extern void func_02001d9c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 *arg7);
extern void func_02002bbc();
extern void func_02002e58(void);
#pragma optimization_level 4
void func_02002880(u32 addr, const s32 *mtx, s32 centerX, s32 centerY, s32 x1, s32 y1)
{
  s32 x2;
  s32 y2;
  s32 dy = y1 - centerY;
  const s32 *new_var;
  s32 dx = x1 - centerX;
  *((volatile u32 *) (addr + 0)) = ((u16) ((mtx[0] << 12) >> 16)) | (((u16) ((mtx[1] << 12) >> 16)) << 16);
  *((volatile u32 *) (addr + 4)) = ((u16) ((mtx[2] << 12) >> 16)) | (((u16) ((mtx[3] << 12) >> 16)) << 16);
  x2 = (((new_var = mtx)[0] * dx) + (new_var[1] * dy)) + (centerX << 12);
  y2 = ((new_var[2] * dx) + (new_var[3] * dy)) + (centerY << 12);
  *((volatile u32 *) (addr + 8)) = (u32) (x2 >> 4);
  *((volatile u32 *) (addr + 12)) = (u32) (y2 >> 4);
}
void func_02002920(u32 *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    *arg0 = (arg1 | 0x40) | (arg2 << 8) | ((arg3 | (arg4 << 8)) << 16);
}

/* Build an orthographic projection and optionally load it into the geometry engine. */
void func_0200293c(s32 top, s32 bottom, s32 left, s32 right, s32 near, s32 far, s32 scale, s32 loadProjection, s32 *matrix) {
    s32 temporaryMatrix[16];
    if (matrix == NULL) {
        matrix = temporaryMatrix;
    }
    func_02001d9c(top, bottom, left, right, near, far, scale, matrix);
    if (loadProjection != 0) {
        *(volatile u32 *)GX_FRAME_MATRIX_MODE = 0;
        func_02002bbc(matrix);
    }
}

extern void func_02001720(s32, s32, s32, void *);
extern void func_02002bd8(void *);
/* Build a look-at view matrix and optionally load it into the geometry engine. */
void func_020029a0(s32 cameraPosition, s32 cameraUp, s32 target, void *loadView, u8 *viewMatrix) {
    u8 temporaryMatrix[0x30];
    if (viewMatrix == NULL) {
        viewMatrix = temporaryMatrix;
    }
    func_02001720(cameraPosition, cameraUp, target, viewMatrix);
    if (loadView == NULL) {
        return;
    }
    *(volatile u32 *)GX_FRAME_MATRIX_MODE = 2;
    func_02002bd8(viewMatrix);
}

/* Multiply the current geometry matrix by a Z rotation using 20.12 sine and cosine. */
void func_020029ec(u32 sine, u32 cosine) {
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = cosine;
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = sine;
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = 0;
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = -sine;
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = cosine;
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = 0;
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = 0;
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = 0;
    *(volatile u32 *)GX_FRAME_MATRIX_MULT_3X3 = GX_MATRIX_FIXED_ONE;
}

void func_02002a28(const u32 *matrix) {
    /* Load the texture matrix, converting its final two rows to texture-coordinate units. */
    volatile u32 *matrixRegisters = (volatile u32 *)0x04000440;
    matrixRegisters[0] = GX_FRAME_TEXTURE_MATRIX;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[0];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[1];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[2];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[3];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[4];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[5];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[6];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[7];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[8] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[9] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[10] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[11] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[12] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[13] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[14] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[15] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
}

/* Load a texture matrix, converting its first three rows to texel fixed point. */
void func_02002ae0(const u32 *matrix) {
    volatile u32 *matrixRegisters = (volatile u32 *)GX_FRAME_MATRIX_MODE;
    matrixRegisters[0] = GX_FRAME_TEXTURE_MATRIX;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[0] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[1] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[2] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[3] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[4] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[5] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[6] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[7] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[8] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[9] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[10] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[11] << GX_TEXTURE_MATRIX_TEXEL_SHIFT;
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[12];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[13];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[14];
    matrixRegisters[GX_MATRIX_LOAD_4X4_WORD_OFFSET] = matrix[15];
}

extern void func_020055d4();
void func_02002bbc(void *arg0) {
    *(volatile u32 *)0x04000400 = 0x16;
    func_020055d4(arg0);
}

extern void func_020055b0(void *arg0);
extern void func_0200f1bc(void);
extern u16 data_0215cd20;
void func_02002bd8(void *arg0) {
    *(volatile u32 *)0x04000400 = 0x17;
    func_020055b0(arg0);
}

void func_02002bf4(void *arg0) {
    *(volatile u32 *)0x04000400 = 0x19;
    func_020055b0(arg0);
}

extern void func_02008f08(void *);
void func_02002c10(void *arg0) {
    *(volatile u32 *)0x04000400 = 0x1a;
    func_02008f08(arg0);
}

extern void func_02002d9c(void);
extern void func_02002dc0(void);
extern void func_02002fd8(void);
/* Reset the 3D engine's display, matrix stacks, clear/fog state, and rendering attributes. */
void func_02002c2c(void) {
    func_02002d9c();
    *(volatile u32 *)QUAD_GX_END = 0;
    while (*(volatile u32 *)QUAD_GX_STATUS & QUAD_GX_BUSY) {
    }
    *(volatile u16 *)QUAD_GX_DISPLAY_CONTROL = 0;
    *(volatile u32 *)QUAD_GX_STATUS = 0;
    *(volatile u32 *)QUAD_GX_BG0_OFFSET = 0;

    *(volatile u16 *)QUAD_GX_DISPLAY_CONTROL |= 0x2000;
    *(volatile u16 *)QUAD_GX_DISPLAY_CONTROL |= 0x1000;
    *(volatile u16 *)QUAD_GX_DISPLAY_CONTROL &= ~0x3002;
    *(volatile u16 *)QUAD_GX_DISPLAY_CONTROL = (*(volatile u16 *)QUAD_GX_DISPLAY_CONTROL & ~0x3000) | 0x10;
    *(volatile u16 *)QUAD_GX_DISPLAY_CONTROL &= 0xcffb;

    *(volatile u32 *)QUAD_GX_STATUS |= 0x8000;
    *(volatile u32 *)QUAD_GX_STATUS = (*(volatile u32 *)QUAD_GX_STATUS & ~0xc0000000) | 0x80000000;

    func_02002dc0();

    *(volatile u32 *)QUAD_GX_CLEAR_COLOR = 0;
    *(volatile u16 *)QUAD_GX_CLEAR_DEPTH = 0x7fff;
    *(volatile u16 *)QUAD_GX_CLEAR_IMAGE_OFFSET = 0;
    *(volatile u32 *)QUAD_GX_FOG_COLOR = 0;
    *(volatile u16 *)QUAD_GX_FOG_OFFSET = 0;

    *(volatile u16 *)QUAD_GX_BG0_CONTROL &= ~3;

    func_02002fd8();

    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = 0x001f0080;
    *(volatile u32 *)QUAD_GX_TEXIMAGE_PARAM = 0;
    *(volatile u32 *)QUAD_GX_TEXPLTT_BASE = 0;
}

/* Wait for geometry idle, clear engine errors, and restore matrix and polygon defaults. */
void func_02002d30(void) {
    while (*(volatile u32 *)G3_STATUS_REGISTER & GX_GEOMETRY_BUSY) {
    }
    *(volatile u32 *)G3_STATUS_REGISTER |= G3_STACK_ERROR_RESET;
    *(volatile u16 *)GX_FRAME_DISP3DCNT |= GX_DISPLAY_LINE_UNDERFLOW;
    *(volatile u16 *)GX_FRAME_DISP3DCNT |= GX_DISPLAY_RAM_OVERFLOW;
    func_02002e58();
    *(volatile u32 *)GX_RESET_POLYGON_ATTR_REGISTER = GX_RESET_POLYGON_ATTR;
    *(volatile u32 *)GX_RESET_TEXTURE_PARAM_REGISTER = 0;
    *(volatile u32 *)GX_RESET_PALETTE_BASE_REGISTER = 0;
}

