#ifndef CARD_ROM_READ_H
#define CARD_ROM_READ_H
#include "common.h"

/* Card event listeners may unlink themselves while their callback runs. */
typedef void (*CardEventCallback)(void *argument, s32 event, s32 detail);
typedef struct CardEventListener {
    struct CardEventListener *next;
    void *argument;
    CardEventCallback callback;
} CardEventListener;
enum { CARD_EVENT_HEAD_WORDS_BEFORE_TRANSFER_BUFFER = 8 };
/* Shared command buffer sent through the card PXI channel. */
enum CardIpcConstants {
    CARD_IPC_COMMAND_BYTES = 0x60, CARD_IPC_FIFO_TAG = 0xb
};
/* Direct card DMA needs cache-line aligned RAM and whole 512-byte ROM pages. */
enum CardDmaReadLimits {
    CARD_DMA_MAX_CHANNEL = 3,
    CARD_DMA_DESTINATION_ALIGNMENT_MASK = 0x1f,
    CARD_DMA_PAGE_ALIGNMENT_MASK = 0x1ff,
    CARD_DMA_ITCM_END = 0x02000000,
    CARD_DMA_DTCM_SIZE = 0x4000
};

/* Shared card transfer request fields, addressed with their original word widths. */
enum CardReadCommonOffset {
    CARD_READ_SOURCE = 0x4fc, CARD_READ_DESTINATION = 0x500,
    CARD_READ_SIZE = 0x504, CARD_READ_DMA_CHANNEL = 0x508,
    CARD_READ_DMA_OPERATIONS = 0x50c
};
enum CardRomReadOffset {
    CARD_ROM_BASE = 0, CARD_ROM_CACHE_ENABLED = 4,
    CARD_ROM_READ_FUNCTION = 0xc, CARD_ROM_COMPLETION = 0x14,
    CARD_ROM_PROGRESS = 0x18, CARD_ROM_SOURCE = 0x1c,
    CARD_ROM_DESTINATION = 0x20, CARD_ROM_SIZE = 0x24,
    CARD_ROM_TRANSFERRED = 0x28
};
/* CARD_Init creates one worker with its stack embedded before the callback fields. */
/* These two configuration words have not yet been identified. */
#define CARD_COMMON_UNK_0C 0xc
#define CARD_COMMON_UNK_10 0x10
#define CARD_INITIAL_UNK_0C 0x400
#define CARD_INITIAL_UNK_10 0x2400
/* Recursive card-bus ownership; release wakes the waiting thread queue. */
enum CardOwnershipLayout {
    CARD_LOCK_OWNER = 0x14, CARD_LOCK_DEPTH = 0x18,
    CARD_LOCK_WAIT_QUEUE = 0x1c, CARD_LOCK_TARGET = 0x24,
    CARD_LOCK_NO_OWNER = -3,
    CARD_LOCK_TARGET_ROM = 1, CARD_LOCK_TARGET_BACKUP = 2
};
enum CardInitLayout {
    CARD_COMMON_FLAGS = 4, CARD_COMMON_PRIORITY = 8,
    CARD_COMMON_THREAD = 0x28, CARD_COMMON_STACK_TOP = 0x4e8,
    CARD_COMMON_CALLBACK_ARGUMENT = 0x4ec, CARD_COMMON_WAIT_QUEUE = 0x4f0,
    CARD_COMMON_WAIT_QUEUE_TAIL = 0x4f4, CARD_COMMON_CALLBACK = 0x4f8,
    CARD_WORKER_STACK_SIZE = 0x400, CARD_WORKER_PRIORITY = 4,
    CARD_BOOT_HEADER = 0x02fffe00, CARD_HEADER_COPY = 0x02fffa80,
    CARD_HEADER_BYTES = 0x160, CARD_BOOT_FROM_CARD = 1
};
/* Active asynchronous ROM DMA request, indexed as words by the IRQ handler. */
enum CardDmaRequestWord {
    CARD_DMA_REQUEST_CALLBACK = 1, CARD_DMA_REQUEST_CALLBACK_ARGUMENT = 2,
    CARD_DMA_REQUEST_SOURCE = 3, CARD_DMA_REQUEST_DESTINATION = 4,
    CARD_DMA_REQUEST_REMAINING = 5
};
enum CardDmaInterruptConstant {
    CARD_DMA_ACTIVE_REQUEST = 8, CARD_DMA_PAGE_BYTES = 512,
    CARD_DMA_OPERATION_START = 0, CARD_DMA_OPERATION_STOP = 1,
    CARD_DMA_DATA_REGISTER = 0x04100010, CARD_TRANSFER_IRQ_MASK = 0x80000
};
/* ARM7 card-removal notifications and the ARM9 removal latch. */
enum CardRemovalMessage {
    CARD_REMOVAL_BOOT_CARD_ID_ADDRESS = 0x02fffc00,
    CARD_REMOVAL_FIFO_TAG = 0xe,
    CARD_REMOVAL_MESSAGE_MASK = 0x3f,
    CARD_REMOVAL_MESSAGE_RESET = 2,
    CARD_REMOVAL_MESSAGE_PULLED_OUT = 0x11
};
enum CardRemovalStateWord {
    CARD_REMOVAL_RESET_COUNT = 0,
    CARD_REMOVAL_DETECTED = 1,
    CARD_REMOVAL_CALLBACK = 2
};
/* B7 starts a 512-byte ROM read using timing copied from the boot header. */
#define CARD_ROM_READ_OPCODE 0xb7
#define CARD_ROM_READ_CONTROL_REGISTER 0x040001a4
#define CARD_BOOT_ROM_CONTROL_ADDRESS 0x02fffae0
#define CARD_ROM_BLOCK_SIZE_MASK 0x07000000
#define CARD_ROM_READ_START_512 0xa1000000
/* Command writes select the ROM bus and enable transfer-complete interrupts. */
enum CardCommandRegisters {
    CARD_AUXSPICNT_REGISTER = 0x040001a0,
    CARD_COMMAND_SECOND_REGISTER = 0x040001ac,
    CARD_AUXSPICNT_SPI_MODE = 0x2000,
    CARD_AUXSPICNT_ROM_ENABLE_IRQ = 0xc000
};
/* ROM bus locking waits on an event while a periodic alarm retries the hardware lock. */
typedef struct CardRomLockRequest {
    u16 lockId;
    u16 unk_02;
    u32 unk_04[3];
} CardRomLockRequest;
enum CardRomLockWaitLayout {
    CARD_LOCK_WAIT_BYTES = 0x40, CARD_LOCK_WAIT_ALARM = 0xc,
    CARD_LOCK_WAIT_PREDICATE = 0x34, CARD_LOCK_WAIT_ARGUMENT = 0x38,
CARD_LOCK_POLL_SCANLINE = 0xc0, CARD_LOCK_POLL_DELAY = 0x47,
CARD_LOCK_ACQUIRED_EVENT = 1
};
#endif
