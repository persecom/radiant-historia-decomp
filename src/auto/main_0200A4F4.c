/* 37 functions from 0x02009B24 to 0x0200A980 (main), found by ds-decomp. */
#include "common.h"

extern u32 data_0215d1b8[9];
extern u8 data_0215ec80[0x60];
extern void *data_0215ece8[32];

extern void func_02006510(void *);
extern void func_02006560(void *, u32);
extern s32 func_0200a85c(s32);

typedef struct Unk_0200a328 {
    u32 field_0;
    u32 field_4;
} Unk_0200a328;

typedef struct ChanBits {
    u32 ch : 5;
    u32 pad : 27;
} ChanBits;
typedef union ChanCmd {
    u32 raw;
    ChanBits bits;
} ChanCmd;
extern s32 func_02008128(void);
extern void func_0200813c(s32);
extern s32 func_02009964(s32);
extern void func_02009ec4(void);
s32 func_02009d58(u32);
extern void func_0200a674(s32, void *);
extern void func_020081a4(s32);
extern u32 *data_0215ece0;
extern void func_02006d8c(void *, s32);

extern void func_0200a578(void);
extern u8 data_0215d480[0x1000];
extern u32 data_0215d1dc[9];
extern void func_02006dc4(void *, int);
extern s32 func_0200a6e4(s32, u32, s32);

extern u32 func_02009da8(void);
extern u32 func_02009de4(void);
extern void func_02009ffc(u32);

extern u8 data_0215ec80[0x60];
extern void func_0200a674(s32, void *);
extern s32 func_02009f34(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_020081a4(s32);
extern s32 func_0200a6e4();

extern u32 *data_0215ece0;
extern void func_02006d8c(void *, s32);
extern void func_02006dc4(void *, s32);

extern const u8 data_0213e61c[724];
extern void func_0200986c(void);
extern void func_02009880(void);
extern void func_02006da8(void *, s32);

extern s32 func_0200698c(void);

s32 func_0200a4f4(u8 *arg0) {
    return *(s32 *)(arg0 + 0x38);
}

/* Publish a wave archive entry under the sound mutex and clean its data cache line. */
void func_0200a4fc(u8 *waveArchive, s32 waveIndex, u32 waveOffsetOrAddress) {
    func_0200986c();
    *(u32 *)(waveArchive + waveIndex * 4 + WAVE_ARCHIVE_TABLE) = waveOffsetOrAddress;
    func_02006da8(waveArchive + WAVE_ARCHIVE_TABLE + waveIndex * 4, 4);
    func_02009880();
}

/* Resolve a wave archive entry from an archive-relative offset or an absolute address under the sound mutex. */
s32 func_0200a530(u8 *waveArchive, s32 waveIndex) {
    u32 waveOffsetOrAddress;
    s32 waveAddress;
    func_0200986c();
    waveOffsetOrAddress = *(u32 *)(waveArchive + waveIndex * 4 + WAVE_ARCHIVE_TABLE);
    if (waveOffsetOrAddress != 0) {
        if (waveOffsetOrAddress < WAVE_ARCHIVE_ABSOLUTE_ADDRESS_MIN) {
            waveAddress = (s32)(waveArchive + waveOffsetOrAddress);
        } else {
            waveAddress = (s32)waveOffsetOrAddress;
        }
    } else {
        waveAddress = 0;
    }
    func_02009880();
    return waveAddress;
}

void func_0200a56c(void) {
    func_0200a578();
}

extern u16 data_0215ece4;
extern void func_02005a14(u32);
extern void func_020057e8(u32, void *);
extern void func_020059b4(u32);
extern void func_0200a75c(void);
void func_0200a578(void) {
    /* Initialize PXI FIFO callbacks and synchronize with the other CPU once. */
    PxiSystemWork *work = (void *)0x02fffc00;
    s32 tag;
    s32 savedInterrupts = func_02008128();
    if (!data_0215ece4) {
        s32 timeout;
        u32 syncValue;
        s32 handshakeCount;
        data_0215ece4 = 1;
        work->callbackReady = 0;
        for (tag = 0; tag < PXI_FIFO_TAG_COUNT; tag++) {
            data_0215ece8[tag] = NULL;
        }
        *(volatile u16 *)0x04000184 = PXI_FIFO_INIT_CONTROL;
        func_02005a14(PXI_FIFO_RECV_IRQ);
        func_020057e8(PXI_FIFO_RECV_IRQ, func_0200a75c);
        func_020059b4(PXI_FIFO_RECV_IRQ);
        handshakeCount = 0;
        while (1) {
            syncValue = *(volatile u16 *)0x04000180 & PXI_SYNC_INPUT_MASK;
            *(volatile u16 *)0x04000180 = (u16)(syncValue << PXI_SYNC_OUTPUT_SHIFT);
            if (syncValue == 0 && handshakeCount > 4) {
                break;
            }
            timeout = PXI_SYNC_POLL_TIMEOUT;
            while ((*(volatile u16 *)0x04000180 & PXI_SYNC_INPUT_MASK) == syncValue) {
                if (timeout <= 0) {
                    handshakeCount = 0;
                    break;
                }
                timeout--;
            }
            handshakeCount++;
        }
    }
    func_0200813c(savedInterrupts);
}

/* Register a PXI receive callback and publish its readiness with interrupts disabled. */
void func_0200a674(s32 tag, void *callback) {
    PxiSystemWork *work = (void *)0x02fffc00;
    s32 savedInterrupts = func_02008128();
    data_0215ece8[tag] = callback;
    if (callback != NULL) {
        work->callbackReady |= 1 << tag;
    } else {
        work->callbackReady &= ~(1 << tag);
    }
    func_0200813c(savedInterrupts);
}

/* Test whether the selected processor has registered a callback for this FIFO tag. */
s32 func_0200a6c0(s32 tag, s32 processor) {
    PxiCallbackReadyWork *work = (void *)0x02fffc00;
    return (work->callbackReady[processor] & (1 << tag)) ? 1 : 0;
}
/* Wait for an asynchronous file result, then consume its completion flag. */
u32 func_0200a928(u8 *file, u32 initialResult) {
    s32 savedIrqState;
    u32 result = initialResult;
    u32 flags;
    if (initialResult == FS_RESULT_ASYNC) {
        savedIrqState = func_02008128();
        if ((*(u32 *)(file + FS_FILE_FLAGS_OFFSET) & 8) == 0) {
            do {
                func_02006510(file + FS_FILE_WAIT_QUEUE_OFFSET);
            } while ((*(u32 *)(file + FS_FILE_FLAGS_OFFSET) & 8) == 0);
        }
        func_0200813c(savedIrqState);
        flags = *(u32 *)(file + FS_FILE_FLAGS_OFFSET) & ~8;
        result = *(u32 *)(file + FS_FILE_RESULT_OFFSET);
        *(u32 *)(file + FS_FILE_FLAGS_OFFSET) = flags;
    }
    return result;
}
/* Unlink a completed file command, record its result, and wake waiting threads. */
void func_0200a884(u8 *file, u32 result) {
    s32 savedInterrupts = func_02008128();
    u8 *archive = *(u8 **)(file + FS_FILE_ARCHIVE_OFFSET);
    u8 **queueLink;
    u8 *queuedFile;
    u8 command;
    u32 flags;

    if (archive != NULL) {
        queueLink = (u8 **)(archive + FS_ARCHIVE_QUEUE_OFFSET);
        queuedFile = *queueLink;
        if (queuedFile != NULL) {
            while (1) {
                if (queuedFile == file) {
                    *queueLink = *(u8 **)file;
                    break;
                }
                queueLink = (u8 **)queuedFile;
                queuedFile = *(u8 **)queuedFile;
                if (queuedFile == NULL) break;
            }
        }
        *(u8 **)file = NULL;
    }
    command = (u8)((*(u32 *)(file + FS_FILE_FLAGS_OFFSET) >> 8) & 0xff);
    if (func_0200a85c(command) == 0) {
        if (archive != NULL) {
            *(u32 *)(archive + FS_ARCHIVE_LAST_COMMAND_OFFSET) = command;
            *(u32 *)(archive + FS_ARCHIVE_LAST_RESULT_OFFSET) = result;
        }
    }
    flags = *(u32 *)(file + FS_FILE_FLAGS_OFFSET) & ~FS_FILE_COMPLETION_CLEAR_FLAGS;
    *(u32 *)(file + FS_FILE_RESULT_OFFSET) = result;
    *(u32 *)(file + FS_FILE_FLAGS_OFFSET) = flags;
    func_02006560(file + FS_FILE_WAIT_QUEUE_OFFSET, flags);
    func_0200813c(savedInterrupts);
}

/* Pack a tagged PXI message and send it to the other CPU unless the FIFO is full or errored. */
s32 func_0200a6e4(s32 tag, u32 payload, s32 isError) {
    union {
        struct {
            u32 tag : 5;
            u32 err : 1;
            u32 data : 26;
        } e;
        u32 raw;
    } message;
    s32 interruptState;
    message.e.tag = tag;
    message.e.err = isError;
    message.e.data = payload;
    if ((*(volatile u16 *)0x4000184 & PXI_FIFO_ERROR) != 0) {
        *(volatile u16 *)0x4000184 |= PXI_FIFO_ERROR_ACK;
        return PXI_FIFO_SEND_ERROR;
    }
    interruptState = func_02008128();
    if ((*(volatile u16 *)0x4000184 & PXI_FIFO_SEND_FULL) != 0) {
        func_0200813c(interruptState);
        return PXI_FIFO_SEND_BUSY;
    }
    *(volatile u32 *)0x4000188 = message.raw;
    func_0200813c(interruptState);
    return 0;
}

/* Drain received PXI words, invoking tag callbacks or returning an error for unhandled requests. */
void func_0200a75c(void) {
    volatile u16 *fifoControl = (volatile u16 *)0x04000184;
    ChanCmd command;
    s32 receiveStatus;
    s32 savedInterrupts;
    u32 word = command.raw;
    u32 tag;

    while (1) {
        if ((*fifoControl & PXI_FIFO_ERROR) != 0) {
            *fifoControl |= PXI_FIFO_ERROR_ACK;
            receiveStatus = PXI_FIFO_RECV_ERROR;
        } else {
            savedInterrupts = func_02008128();
            if ((*fifoControl & PXI_FIFO_RECV_EMPTY) != 0) {
                func_0200813c(savedInterrupts);
                receiveStatus = PXI_FIFO_NO_DATA;
            } else {
                word = *(volatile u32 *)0x04100000;
                func_0200813c(savedInterrupts);
                receiveStatus = 0;
            }
        }
        if (receiveStatus == PXI_FIFO_NO_DATA) {
            return;
        }
        if (receiveStatus == PXI_FIFO_RECV_ERROR) {
            continue;
        }
        command.raw = word;
        tag = command.bits.ch;
        if (tag == 0) {
            continue;
        }
        if (((void (**)(u32, u32, u32))data_0215ece8)[tag] != NULL) {
            ((void (**)(u32, u32, u32))data_0215ece8)[tag](tag, word >> 6, (word << 26) >> 31);
            continue;
        }
        if (((word << 26) >> 31) != 0) {
            continue;
        }
        word |= PXI_FIFO_ERROR_RESPONSE;
        if ((*fifoControl & PXI_FIFO_ERROR) != 0) {
            *fifoControl |= PXI_FIFO_ERROR_ACK;
            continue;
        }
        savedInterrupts = func_02008128();
        if ((*fifoControl & PXI_FIFO_SEND_FULL) != 0) {
            func_0200813c(savedInterrupts);
        } else {
            *(volatile u32 *)((u8 *)fifoControl + 4) = word;
            func_0200813c(savedInterrupts);
        }
    }
}

/* Identify file commands whose completion must not replace the archive's last result. */
s32 func_0200a85c(s32 command) {
    u32 commandIndex = command - 9;
    s32 preservesArchiveResult = 0;
    if (commandIndex > 0x1a) {
        return preservesArchiveResult;
    }
    if (0x400030f & (1 << commandIndex)) {
        preservesArchiveResult = 1;
    }
    return preservesArchiveResult;
}

