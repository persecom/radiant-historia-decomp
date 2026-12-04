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

/* Material texture SRT flags and the extra output coordinate scales. */
enum MaterialTextureMatrixLayout {
    MATERIAL_TEXMTX_VARIANT_MASK = 7,
    MATERIAL_TEXMTX_LOAD = 8,
    MATERIAL_TEXMTX_OUTPUT_SCALE_S = 0x30,
    MATERIAL_TEXMTX_OUTPUT_SCALE_T = 0x34,
    MATERIAL_TEXMTX_ONE = 0x1000,
    MATERIAL_TEXMTX_TWO = 0x2000,
    MATERIAL_TEXMTX_FRACTION_BITS = 12,
    MATERIAL_TEXMTX_PACKET_WORDS = 19,
    MATERIAL_TEXMTX_PARAMETER_WORDS = 18
};

#endif
