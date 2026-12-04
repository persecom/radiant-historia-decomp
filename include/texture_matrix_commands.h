#ifndef TEXTURE_MATRIX_COMMANDS_H
#define TEXTURE_MATRIX_COMMANDS_H

/* Geometry FIFO opcodes and matrix modes used by environment texture mapping. */
enum TextureMatrixCommand {
    TEXMTX_CMD_MODE = 0x10,
    TEXMTX_CMD_LOAD_4X4 = 0x16,
    TEXMTX_CMD_MULT_4X4 = 0x18,
    TEXMTX_CMD_MULT_3X3 = 0x1a,
    TEXMTX_CMD_SCALE = 0x1b,
    TEXMTX_CMD_TEXCOORD = 0x22
};
enum TextureMatrixMode { TEXMTX_MODE_POSITION_VECTOR = 2, TEXMTX_MODE_TEXTURE = 3 };

#endif
