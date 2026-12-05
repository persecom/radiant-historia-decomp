#ifndef ANIMATION_BANK_H
#define ANIMATION_BANK_H
#include "common.h"

/* Optional CPOS block in Nitro character graphics resources. */
enum { NITRO_CHARACTER_POSITION_SIGNATURE = 0x43504f53 };

/* Extension pointer tables store offsets relative to the table until unpacked. */
enum NitroExtensionPointerTableLayout {
    NITRO_EXTENSION_POINTER_COUNT = 0,
    NITRO_EXTENSION_POINTER_ARRAY = 4
};

/* ABNK records store offsets on disk and pointers after unpacking. */
typedef struct { u32 offset, value; } AnimationBankFrame;
typedef struct {
    u16 count, pad;
    u32 unk4, unk8;
    AnimationBankFrame *pairs;
} AnimationBankSequence;
enum AnimationBankLayout {
    ANIM_BANK_SEQUENCES = 4, ANIM_BANK_FRAMES = 8,
    ANIM_BANK_CONTENT = 12, ANIM_BANK_EXTENSION = 20
};
/* CEBK cells point to OAM records; optional VRAM-transfer and extension tables follow. */
enum CellBankLayout {
    CELL_BANK_COUNT = 0, CELL_BANK_ATTRIBUTES = 2,
    CELL_BANK_HAS_BOUNDS = 1,
    CELL_WITH_BOUNDS_SIZE_SHIFT = 4, CELL_WITHOUT_BOUNDS_SIZE_SHIFT = 3,
    CELL_BANK_CELLS = 4, CELL_BANK_TRANSFER = 12, CELL_BANK_EXTENSION = 20,
    CELL_OAM_DATA = 4, CELL_TRANSFER_ENTRIES = 4
};
/* Sixty-byte configuration copied by the cell rendering support; unresolved fields retain offsets. */
typedef struct CellRenderConfig {
    u32 unk_0x00[3];
    void *parameters;
    u32 unk_0x10, unk_0x14;
    u16 unk_0x18, unk_0x1a;
    u32 unk_0x1c, unk_0x20, unk_0x24, unk_0x28, unk_0x2c, unk_0x30;
    u16 unk_0x34, unk_0x36, unk_0x38, unk_0x3a;
} CellRenderConfig;
#endif
