#ifndef OAM_TRANSFER_H
#define OAM_TRANSFER_H
/* Managed sprite range and optional affine-matrix range in a software OAM buffer. */
typedef struct {
    u32 type;
    u16 first, last, unk_08, affineFirst, affineLast, affineLimit;
    u32 unk_10, full;
} OamManager_2118234;
typedef void (*OamFn)(void *, u32, u32);
enum OamTransferConstants {
    OAM_MAIN_ENGINE = 0, OAM_SUB_ENGINE = 1,
    OAM_ENTRY_BYTES = 8, OAM_ATTRIBUTE_BYTES = 6,
    OAM_AFFINE_STRIDE = 32
};
#endif
