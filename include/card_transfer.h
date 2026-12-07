#ifndef CARD_TRANSFER_H
#define CARD_TRANSFER_H
#include "common.h"

/* ARM9 card worker state; transfer addresses may refer to backup storage. */
typedef struct CardTransferContext {
    u32 *request;
    volatile u32 flags;
    u8 unk_0x008[0x4f4];
    u32 source;
    u32 destination;
    u32 remaining;
    u8 unk_0x508[8];
    u32 command;
    u32 retries;
    u32 mode;
    u32 unk_0x51c; /* Worker thread awakened by the ARM7 PXI callback. */
} CardTransferContext;

/* Word offsets in the shared ARM7 cartridge request. */
enum CardRequestWord {
    CARD_REQUEST_SOURCE_WORD = 3,
    CARD_REQUEST_DESTINATION_WORD = 4,
    CARD_REQUEST_LENGTH_WORD = 5
};

enum CardTransferMode {
    CARD_TRANSFER_READ = 0,
    CARD_TRANSFER_WRITE = 1,
    CARD_TRANSFER_WRITE_VERIFY = 2,
    CARD_TRANSFER_DIRECT = 3
};
enum CardTransferConstants {
    CARD_TRANSFER_BUFFER_SIZE = 256,
    CARD_REQUEST_INITIALIZED = 2,
    CARD_REQUEST_PENDING = 0x20,
    CARD_PXI_TAG = 11,
    CARD_TRANSFER_FLAGS_OFFSET = 4,
    CARD_TRANSFER_WORKER_THREAD_OFFSET = 0x51c,
    CARD_REQUEST_SIZE = 0x60,
    CARD_RESULT_SUCCESS = 0,
    CARD_RESULT_TIMEOUT = 4,
    CARD_TRANSFER_CANCEL = 0x40,
    CARD_RESULT_CANCELLED = 7,
    CARD_COMMAND_READ = 6,
    CARD_COMMAND_VERIFY = 9,
    CARD_COMMAND_PROGRAM = 11,
    CARD_COMMAND_SECTOR_ERASE = 15
};
/* Cached Slot-2 module ID uses all ones to indicate that no cartridge exists. */
enum CartridgePresence {
    CTRDG_MODULE_ID_ADDRESS = 0x02fffc30,
    CTRDG_MODULE_ID_NONE = 0xffff
};
/* Cartridge initialization clears one word and reserves a Slot-2 lock ID. */
enum CartridgeLockInitialization {
    CTRDG_LOCK_ID_OFFSET = 6,
    CTRDG_CPU_SET_CLEAR_WORD = 0x05000001
};
/* Slot-2 ROM access timing fields in EXMEMCNT; save first and second access settings. */
enum Slot2RomTiming {
    SLOT2_EXMEMCNT = 0x04000204,
    SLOT2_ROM_FIRST_MASK = 0xc, SLOT2_ROM_FIRST_SHIFT = 2,
    SLOT2_ROM_SECOND_MASK = 0x10, SLOT2_ROM_SECOND_SHIFT = 4
};
#endif
