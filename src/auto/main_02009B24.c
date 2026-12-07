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
/* Flush the pending sound command batch, optionally waiting for queue space. */
s32 func_02009b24(u32 flags) {
    s32 interrupts = func_02008128();
    if (data_0215d1b8[SOUND_COMMAND_PENDING_HEAD] == 0) {
        func_0200813c(interrupts);
        return 1;
    }
    if ((s32)data_0215d1b8[SOUND_COMMAND_IN_FLIGHT] >= SOUND_COMMAND_QUEUE_LIMIT) {
        if ((flags & SOUND_COMMAND_BLOCK) == 0) {
            func_0200813c(interrupts);
            return 0;
        }
        do {
            func_02009964(1);
        } while ((s32)data_0215d1b8[SOUND_COMMAND_IN_FLIGHT] >= SOUND_COMMAND_QUEUE_LIMIT);
        if (data_0215d1b8[SOUND_COMMAND_PENDING_HEAD] == 0) {
            func_0200813c(interrupts);
            return 1;
        }
    }
    func_02006dc4(data_0215d480, SOUND_COMMAND_POOL_BYTES);
    if (func_0200a6e4(SOUND_COMMAND_FIFO_TAG, data_0215d1b8[SOUND_COMMAND_PENDING_HEAD], 0) < 0) {
        if ((flags & SOUND_COMMAND_BLOCK) == 0) {
            func_0200813c(interrupts);
            return 0;
        }
        while ((s32)data_0215d1b8[SOUND_COMMAND_IN_FLIGHT] >= SOUND_COMMAND_QUEUE_LIMIT || func_0200a6e4(SOUND_COMMAND_FIFO_TAG, data_0215d1b8[SOUND_COMMAND_PENDING_HEAD], 0) < 0) {
            func_0200813c(interrupts);
            func_02009964(0);
            interrupts = func_02008128();
            func_02006dc4(data_0215d480, SOUND_COMMAND_POOL_BYTES);
            if (data_0215d1b8[SOUND_COMMAND_PENDING_HEAD] == 0) {
                func_0200813c(interrupts);
                return 1;
            }
        }
    }
    data_0215d1dc[data_0215d1b8[SOUND_COMMAND_SEND_INDEX]] = data_0215d1b8[SOUND_COMMAND_PENDING_HEAD];
    data_0215d1b8[SOUND_COMMAND_SEND_INDEX]++;
    if ((s32)data_0215d1b8[SOUND_COMMAND_SEND_INDEX] > SOUND_COMMAND_QUEUE_LIMIT) {
        data_0215d1b8[SOUND_COMMAND_SEND_INDEX] = 0;
    }
    data_0215d1b8[SOUND_COMMAND_PENDING_HEAD] = 0;
    data_0215d1b8[SOUND_COMMAND_PENDING_TAIL] = 0;
    data_0215d1b8[SOUND_COMMAND_IN_FLIGHT]++;
    data_0215d1b8[SOUND_COMMAND_NEXT_TAG]++;
    func_0200813c(interrupts);
    if (flags & SOUND_COMMAND_IMMEDIATE) {
        func_02009ec4();
    }
    return 1;
}

/* Reclaim completed sound commands and wait until the requested command tag has finished. */
void func_02009cc0(u32 commandTag) {
    if (func_02009d58(commandTag)) {
        return;
    }
    while (func_02009964(0) != 0) {
    }
    if (func_02009d58(commandTag)) {
        return;
    }
    func_02009ec4();
    if (func_02009d58(commandTag)) {
        return;
    }
    do {
        func_02009964(SOUND_COMMAND_WAIT);
    } while (!func_02009d58(commandTag));
}

/* Return the completed command tag if no batch is pending, otherwise the pending batch tag. */
u32 func_02009d2c(void) {
    s32 interruptState = func_02008128();
    u32 commandTag = (data_0215d1b8[SOUND_COMMAND_PENDING_HEAD] == 0) ? data_0215d1b8[SOUND_COMMAND_COMPLETED_COUNT] : data_0215d1b8[SOUND_COMMAND_NEXT_TAG];
    func_0200813c(interruptState);
    return commandTag;
}

s32 func_02009d58(u32 commandTag) {
    /* Test sound command completion using a wraparound-safe comparison of sequence tags. */
    s32 interruptState = func_02008128();
    u32 completedTag = data_0215d1b8[SOUND_COMMAND_COMPLETED_COUNT];
    s32 completed;
    if (commandTag > completedTag) {
        if (commandTag - completedTag < 0x80000000U) {
            completed = 0;
        } else {
            completed = 1;
        }
    } else {
        completed = 1;
        if (completedTag - commandTag >= 0x80000000U) {
            completed = 0;
        }
    }
    func_0200813c(interruptState);
    return completed;
}

u32 func_02009da8(void) {
    /* Count available sound command records while interrupts protect the free list. */
    s32 interruptState = func_02008128();
    u32 count = 0;
    u8 *command = (u8 *)data_0215d1b8[SOUND_COMMAND_FREE_HEAD];

    while (command != NULL) {
        command = *(u8 **)command;
        count++;
    }
    func_0200813c(interruptState);
    return count;
}

u32 func_02009de4(void) {
    /* Count sound commands waiting in the pending batch while interrupts are disabled. */
    s32 interruptState = func_02008128();
    u32 count = 0;
    u8 *command = (u8 *)data_0215d1b8[SOUND_COMMAND_PENDING_HEAD];

    while (command != NULL) {
        command = *(u8 **)command;
        count++;
    }
    func_0200813c(interruptState);
    return count;
}

extern u32 func_02009da8(void);
extern u32 func_02009de4(void);
extern void func_02009ffc(u32);
s32 func_02009e20(void) {
    return 0x100 - func_02009da8() - func_02009de4();
}

/* Dispatch a sound FIFO callback token with interrupts disabled. */
void func_02009e3c(u32 fifoTag, u32 callbackToken) {
    s32 interruptState = func_02008128();
    func_02009ffc(callbackToken);
    func_0200813c(interruptState);
}

void func_02009e60(void) {
    /* Register the sound FIFO callback and wait for the other CPU's sound endpoint when required. */
    func_0200a674(SOUND_COMMAND_FIFO_TAG, func_02009e3c);
    if (func_02009f34() == 0) {
        return;
    }
    while (func_0200a6c0(SOUND_COMMAND_FIFO_TAG, 1) == 0) {
        func_020081a4(50);
    }
}

/* Retry until the ARM7 sound command notification is queued successfully. */
void func_02009ec4(void) {
    while (func_0200a6e4(SOUND_COMMAND_FIFO_TAG, 0, 0) < 0) {
    }
}

/* Pop an available sound command with interrupts disabled, clearing the empty-pool state. */
void *func_02009eec(void) {
    s32 interruptState = func_02008128();
    void **command = (void **)data_0215d1b8[0];
    if (command == NULL) {
        func_0200813c(interruptState);
        return NULL;
    }
    data_0215d1b8[0] = (u32)*command;
    if (data_0215d1b8[0] == 0) {
        data_0215d1b8[4] = 0;
    }
    func_0200813c(interruptState);
    return command;
}

/* Check sound support, querying the emulator port only on an emulated console. */
s32 func_02009f34(void) {
    s32 interruptState;
    u32 soundAvailable;
    if (func_0200698c() == 0) {
        return 1;
    }
    interruptState = func_02008128();
    *(volatile u32 *)EMULATOR_SOUND_QUERY_PORT = EMULATOR_SOUND_QUERY;
    soundAvailable = *(volatile u32 *)EMULATOR_SOUND_QUERY_PORT;
    func_0200813c(interruptState);
    return soundAvailable != 0;
}

/* Clear all sound FIFO callback slots and reset their generation counters. */
void func_02009f74(void) {
    s32 slotIndex;
    for (slotIndex = 0; slotIndex < 8; slotIndex++) {
        u8 *slot = data_0215ec80 + slotIndex * SOUND_FIFO_CALLBACK_SLOT_BYTES;
        ((SoundFifoCallbackSlot *)slot)->callback = 0;
        ((SoundFifoCallbackSlot *)slot)->argument = 0;
        ((SoundFifoCallbackSlot *)slot)->generation = 0;
    }
}

extern u8 data_0215ec80[0x60];
extern void func_0200a674(s32, void *);
extern s32 func_02009f34(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_020081a4(s32);
extern s32 func_0200a6e4();
void func_02009fac(s32 slotIndex) {
    /* Invalidate outstanding sound FIFO tokens by advancing the slot's generation. */
    u8 *slot = data_0215ec80 + slotIndex * SOUND_FIFO_CALLBACK_SLOT_BYTES;
    ((SoundFifoCallbackSlot *)slot)->generation++;
}

/* Install a sound FIFO callback and argument, returning its new generation. */
u32 func_02009fcc(s32 slotIndex, u32 callback, u32 argument) {
    u8 *slot = data_0215ec80 + slotIndex * SOUND_FIFO_CALLBACK_SLOT_BYTES;
    *(u32 *)slot = callback;
    *(u32 *)(slot + 4) = argument;
    return ++((SoundFifoCallbackSlot *)slot)->generation;
}

/* Dispatch a sound FIFO callback only when its token's generation is still current. */
void func_02009ffc(u32 callbackToken) {
    u8 *slot = data_0215ec80 + (callbackToken & 0xff) * SOUND_FIFO_CALLBACK_SLOT_BYTES;
    if ((((s32)callbackToken >> 8) & 0xff) != ((SoundFifoCallbackSlot *)slot)->generation) {
        return;
    }
    if (*(void **)slot != NULL) {
        ((SoundFifoCallbackSlot *)slot)->callback(((SoundFifoCallbackSlot *)slot)->argument);
    }
}

/* Invalidate the ARM7 shared channel-status word before reading active channel bits. */
u32 func_0200a040(void) {
    func_02006d8c(data_0215ece0 + SOUND_SHARED_CHANNEL_STATUS_WORD, SOUND_SHARED_STATUS_WORD_BYTES);
    return data_0215ece0[SOUND_SHARED_CHANNEL_STATUS_WORD];
}

extern u32 *data_0215ece0;
extern void func_02006d8c(void *, s32);
extern void func_02006dc4(void *, s32);
/* Invalidate the shared sound status word and read the ARM7's completed-command count. */
u32 func_0200a068(void) {
    func_02006d8c(data_0215ece0, SOUND_SHARED_STATUS_WORD_BYTES);
    return *data_0215ece0;
}

/* Initialize shared sound status and mark all player/global variables unset. */
void func_0200a08c(u8 *sharedWork) {
    s32 playerIndex, variableIndex;
    *(u32 *)(sharedWork + 4) = 0;
    *(u16 *)(sharedWork + 8) = 0;
    *(u16 *)(sharedWork + 0xa) = 0;
    *(u32 *)(sharedWork + 0) = 0;
    for (playerIndex = 0; playerIndex < SOUND_SHARED_PLAYER_COUNT; playerIndex++) {
        u8 *playerBase = sharedWork + playerIndex * SOUND_SHARED_PLAYER_STRIDE;
        *(u32 *)(playerBase + SOUND_SHARED_PLAYER_STATUS) = 0;
        for (variableIndex = 0; variableIndex < SOUND_SHARED_VARIABLE_COUNT; variableIndex++) {
            *(s16 *)(playerBase + SOUND_SHARED_PLAYER_VARIABLES + variableIndex * 2) = SOUND_SHARED_VARIABLE_UNSET;
        }
    }
    for (playerIndex = 0; playerIndex < SOUND_SHARED_VARIABLE_COUNT; playerIndex++) {
        *(s16 *)(sharedWork + SOUND_SHARED_GLOBAL_VARIABLES + playerIndex * 2) = SOUND_SHARED_VARIABLE_UNSET;
    }
    func_02006dc4(sharedWork, SOUND_SHARED_WORK_BYTES);
}

extern const u8 data_0213e61c[724];
extern void func_0200986c(void);
extern void func_02009880(void);
extern void func_02006da8(void *, s32);
u16 func_0200a108(s32 decibels) {
    /* Convert attenuation in tenths of a decibel to packed hardware gain and divider. */
    u32 gain;
    s32 divider;
    if (decibels < SOUND_VOLUME_MIN_DECIBELS) {
        decibels = SOUND_VOLUME_MIN_DECIBELS;
    } else if (decibels > 0) {
        decibels = 0;
    }
    gain = data_0213e61c[decibels + SOUND_VOLUME_TABLE_BIAS];
    if (decibels < SOUND_VOLUME_DIVIDE_16_THRESHOLD) {
        divider = 3;
    } else if (decibels < SOUND_VOLUME_DIVIDE_4_THRESHOLD) {
        divider = 2;
    } else if (decibels < SOUND_VOLUME_DIVIDE_2_THRESHOLD) {
        divider = 1;
    } else {
        divider = 0;
    }
    return (u16)(gain | (divider << SOUND_VOLUME_DIVIDER_SHIFT));
}

/* Replace a bank's wave archive slot and maintain the archives' referencing-bank lists. */
void func_0200a178(u8 *bankData, s32 archiveSlot, u8 *waveArchive) {
    SoundBankWaveArchiveSlots *bank = (void *)bankData;
    u8 *previousArchive;
    func_0200986c();
    previousArchive = bank->links[archiveSlot].waveArchive;
    if (previousArchive != NULL) {
        if (waveArchive == previousArchive) {
            func_02009880();
            return;
        }
        {
            u8 *link = *(u8 **)(previousArchive + SOUND_WAVE_ARCHIVE_BANK_LINKS);
            u8 *slotLink = (u8 *)&bank->links[archiveSlot];
            if (slotLink == link) {
                *(u8 **)(previousArchive + SOUND_WAVE_ARCHIVE_BANK_LINKS) = bank->links[archiveSlot].next;
                func_02006da8(bank->links[archiveSlot].waveArchive, SOUND_WAVE_ARCHIVE_HEADER_SIZE);
            } else {
                while (link != NULL) {
                    if (slotLink == *(u8 **)(link + SOUND_BANK_WAVE_LINK_NEXT)) {
                        break;
                    }
                    link = *(u8 **)(link + SOUND_BANK_WAVE_LINK_NEXT);
                }
                *(u8 **)(link + SOUND_BANK_WAVE_LINK_NEXT) = bank->links[archiveSlot].next;
                func_02006da8(link, SOUND_BANK_WAVE_LINK_BYTES);
            }
        }
    }
    {
        u8 *oldHead = *(u8 **)(waveArchive + SOUND_WAVE_ARCHIVE_BANK_LINKS);
        *(u8 **)(waveArchive + SOUND_WAVE_ARCHIVE_BANK_LINKS) = (u8 *)&bank->links[archiveSlot];
        bank->links[archiveSlot].next = oldHead;
        bank->links[archiveSlot].waveArchive = waveArchive;
    }
    func_02009880();
    func_02006da8(bankData, SOUND_WAVE_ARCHIVE_HEADER_SIZE);
    func_02006da8(waveArchive, SOUND_WAVE_ARCHIVE_HEADER_SIZE);
}

void func_0200a248(u8 *bank) {
    /* Unlink this bank's four wave archive references and flush the changed links. */
    SoundBankWaveArchiveSlots *slots = (void *)bank;
    s32 slotIndex;
    func_0200986c();
    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        u8 *waveArchive = slots->links[slotIndex].waveArchive;
        if (waveArchive != NULL) {
            u8 *currentLink = *(u8 **)(waveArchive + SOUND_WAVE_ARCHIVE_BANK_LINKS);
            u8 *bankLink = (u8 *)&slots->links[slotIndex];
            if (bankLink == currentLink) {
                *(u8 **)(waveArchive + SOUND_WAVE_ARCHIVE_BANK_LINKS) = slots->links[slotIndex].next;
                func_02006da8(waveArchive, 0x3c);
            } else {
                while (currentLink != NULL) {
                    if (bankLink == *(u8 **)(currentLink + SOUND_BANK_WAVE_LINK_NEXT)) {
                        break;
                    }
                    currentLink = *(u8 **)(currentLink + SOUND_BANK_WAVE_LINK_NEXT);
                }
                *(u8 **)(currentLink + SOUND_BANK_WAVE_LINK_NEXT) = slots->links[slotIndex].next;
                func_02006da8(currentLink, SOUND_BANK_WAVE_LINK_BYTES);
            }
        }
    }
    func_02009880();
}

/* Clear every referencing bank link in a wave archive and flush the changes under the sound lock. */
void func_0200a2e0(u8 *waveArchive) {
    u8 *bankLink;
    func_0200986c();
    bankLink = *(u8 **)(waveArchive + SOUND_WAVE_ARCHIVE_BANK_LINKS);
    while (bankLink != NULL) {
        u8 *nextLink = *(u8 **)(bankLink + SOUND_BANK_WAVE_LINK_NEXT);
        *(u32 *)(bankLink + 0) = 0;
        *(u32 *)(bankLink + SOUND_BANK_WAVE_LINK_NEXT) = 0;
        func_02006da8(bankLink, SOUND_BANK_WAVE_LINK_BYTES);
        bankLink = nextLink;
    }
    func_02009880();
}

extern s32 func_0200698c(void);
/* Start iterating at the first instrument and its first region. */
void func_0200a328(SoundInstrumentIterator *iterator) {
    volatile u32 instrumentIndex;
    volatile u32 regionIndex;
    regionIndex = 0;
    instrumentIndex = 0;
    iterator->instrumentIndex = 0;
    iterator->regionIndex = 0;
}
