#ifndef ANIMATION_BANK_H
#define ANIMATION_BANK_H
#include "common.h"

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
    CELL_BANK_CELLS = 4, CELL_BANK_TRANSFER = 12, CELL_BANK_EXTENSION = 20,
    CELL_OAM_DATA = 4, CELL_TRANSFER_ENTRIES = 4
};
#endif
