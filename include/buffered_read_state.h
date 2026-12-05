#ifndef BUFFERED_READ_STATE_H
#define BUFFERED_READ_STATE_H

/* Size of one pooled reader, including its callback and transfer limits. */
enum { BUFFERED_READ_STORAGE_SIZE = 0x64 };
/* Pool selectors below this boundary use pool kind 1; others use pool kind 0. */
enum { BUFFERED_READ_POOL_SELECTOR_BOUNDARY = 0x100 };
/* Reader prefix used when restarting a buffered transfer. */
typedef struct BufferedReadRestartState {
    u8 allocated, state, ioPending, poolKind;
    u8 unk04[0x14];
    s32 totalSectors;
    u8 unk1c[0xc];
    s32 pendingBuffer;
    s32 pendingBytes;
    u8 unk30[8];
    s32 completedBytes;
    u8 unk3c[0xf];
    u8 resetPending;
    u8 unk4c[4];
    s32 retryCount;
} BufferedReadRestartState;
enum BufferedReadTransferState {
    BUFFERED_TRANSFER_READING = 2,
    BUFFERED_TRANSFER_COMPLETE = 3
};
#endif
