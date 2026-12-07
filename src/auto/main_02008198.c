/* 48 functions from 0x02007C2C to 0x02008BF4 (main), found by ds-decomp. */
#include "common.h"
#include "event_flags.h"
#include "dma_setup.h"
#include "os_owner_info.h"
extern volatile u32 data_0215d17c[8];
extern u32 func_02005870(u32);
extern void func_02008bf4(void);
extern u8 data_027e0000[];
extern u16 data_0215d138;
extern u64 func_02007904(void);
extern void func_020079a4(u8 *);
extern void func_02007a88(void *, u64);

extern u8 data_04000247;
extern u8 data_0215d144[20];
typedef struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; } D;
extern u32 data_0215d15c;
extern u16 data_0215d160[10];
extern u32 func_02008354(u32);
extern void *data_0215d174[2];
extern void func_02008444(void);
extern void func_02006510(void *);
extern u16 data_0215d158;
extern void func_02009008(u32, u32, u32);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_02005a84(void);
extern u32 func_02005df8(void);
extern void func_0200f9b0(u32);
extern void func_02005988(u32);
extern void func_02005a14(s32);
extern void func_02008a00(void);
extern void func_02005ab4(s32);
extern u32 func_02007664(void);
extern void func_01ff81b8(void);
extern void func_02008e08(void *, void *, u32);
extern u32 func_02008128(void);
extern void func_02008454(void);
extern void func_020081a4(u32);
extern u32 func_020081f0(void);
extern void func_020059e4(u32);
extern void func_02007ee4();
extern void func_02008414(void);
extern u32 func_020080d8(u32 arg0);
extern void func_0200813c(u32 arg0);
extern void func_020057e8(u32 irq, void (*handler)(void));
extern void func_020026e0(s32 count);
extern void func_020059b4(u32 irq);
extern void func_02007f24(void);
extern void func_02007dd4(u8 *);

extern void func_02008ab4(int, u32, u32, u32);
extern void func_01ff845c(u32, const void *, void *, u32, u32);

extern s32 func_0200808c(u8 *, s32, s32);
extern void func_02007e0c(u8 *);

#pragma opt_propagation off
extern u8 data_0215d144[];
#pragma optimization_level 3
extern void func_0200813c(u32);
#pragma push
#pragma opt_scheduling off

#pragma pop

u32 func_02008198(u32 x) {
    do {
        x -= 4;
    } while (x >= 4);
    return x;
}

extern void WaitByLoop(s32);
extern void func_02005650(s32, u32);
void func_020081a4(u32 arg0) {
    u32 x = arg0 << 1;
    if (x > 0x10) {
        func_02008198(x - 0x10);
    }
}

/* Delay briefly, then wait for a newly signaled VBlank interrupt. */
void func_020081c0(void) {
    s32 waitCount;
    for (waitCount = 1; waitCount < 2; waitCount++) {
        WaitByLoop(waitCount);
        func_02005650(waitCount, waitCount);
    }
}

u16 func_020081e0(void) {
    return *(u16 *)func_020081f0();
}

u32 func_020081f0(void) {
    return 0x2fffc40;
}

void func_020081fc(void) {
    /* Initialize the reset service once and install its FIFO callback after ARM7 is ready. */
    if (data_0215d158 != 0) return;
    data_0215d158 = 1;
    func_0200a56c();
    while (func_0200a6c0(PXI_FIFO_TAG_OS, PXI_ARM7_PROCESSOR) == 0) {}
    func_0200a674(PXI_FIFO_TAG_OS, func_02005a84);
}

void func_02008250(u32 resetParameter) {
    /* Lock the card, stop DMA, and hand the reset parameter to the reboot routine. */
    if (*(u16 *)0x2fffc40 == 2) func_02008414();
    func_0200f9b0((u16)func_02005df8());
    func_02005988(0x40000);
    func_02005a14(-1);
    func_02008a00();
    {
        u32 *resetInfo = (u32 *)0x2fffc20;
        *resetInfo = resetParameter;
        func_02005ab4(0x10);
        resetInfo[0xdf] = func_02007664();
    }
    func_01ff81b8();
}

extern void func_02009008(u32, u32, u32);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_02005a84(void);
extern u32 func_02005df8(void);
extern void func_0200f9b0(u32);
extern void func_02005988(u32);
extern void func_02005a14(s32);
extern void func_02008a00(void);
extern void func_02005ab4(s32);
extern u32 func_02007664(void);
extern void func_01ff81b8(void);
extern void func_02008e08(void *, void *, u32);
void func_020082b8(u32 arg0) {
    void *p = (void *)0x2fffcf4;
    ((void (*)(void *, u32, s32))func_02009008)(p, arg0, 6);
}

/* Read the console owner's firmware profile and terminate its UTF-16 strings. */
void func_020082d4(u8 *ownerInfo) {
    u8 *firmware = (u8 *)OS_FIRMWARE_USER_INFO_ADDRESS;
    *(u8 *)ownerInfo = (u32)(*(u16 *)(firmware + 0x64) << 29) >> 29;
    *(u8 *)(ownerInfo + 1) = (u32)(*(u8 *)(firmware + 2) << 28) >> 28;
    *(u8 *)(ownerInfo + 2) = *(u8 *)(firmware + 3);
    *(u8 *)(ownerInfo + 3) = *(u8 *)(firmware + 4);
    *(u16 *)(ownerInfo + 0x1a) = *(u8 *)(firmware + 0x1a);
    *(u16 *)(ownerInfo + 0x52) = *(u8 *)(firmware + 0x50);
    func_02008e08(firmware + 6, ownerInfo + 4, OS_OWNER_NICKNAME_BYTES);
    func_02008e08(firmware + 0x1c, ownerInfo + 0x1c, OS_OWNER_COMMENT_BYTES);
    *(u16 *)(ownerInfo + 0x18) = 0;
    *(u16 *)(ownerInfo + 0x50) = 0;
}

u32 func_02008354(u32 x) {
    return __builtin_clz(x);
}

/* Clear the VRAM bank lock mask and each bank's owner lock ID. */
void func_0200835c(void) {
    s32 bankIndex;
    data_0215d15c = 0;
    for (bankIndex = 0; bankIndex < 9; bankIndex++) {
        data_0215d160[bankIndex] = 0;
    }
}

/* Unlock selected VRAM banks only when they belong to the supplied lock ID. */
void func_02008390(u16 bankMask, u16 lockId) {
    u32 remainingBanks;
    u32 interruptState = func_02008128();
    remainingBanks = bankMask & data_0215d15c & OS_VRAM_BANK_MASK;
    while (1) {
        s32 bankIndex = OS_BITMAP_HIGHEST_BIT - func_02008354(remainingBanks);
        u32 keepMask;
        if (bankIndex < 0) {
            break;
        }
        keepMask = ~(1 << bankIndex);
        remainingBanks &= keepMask;
        if (data_0215d160[bankIndex] == lockId) {
            data_0215d160[bankIndex] = 0;
            data_0215d15c &= keepMask;
        }
    }
    func_0200813c(interruptState);
}

/* Invoke the termination callback once, then halt with interrupts disabled. */
void func_02008414(void) {
    void (*terminationCallback)(void *) = (void (*)(void *))data_0215d174[0];
    if (terminationCallback != NULL) {
        data_0215d174[0] = NULL;
        terminationCallback(data_0215d174[1]);
    }
    func_02008444();
}

void func_02008444(void) {
    func_02008128();
    while (1) {
        func_02008454();
    }
}

extern void func_02008414(void);
extern u32 func_020080d8(u32 arg0);
extern void func_0200813c(u32 arg0);
extern void func_020057e8(u32 irq, void (*handler)(void));
extern void func_020026e0(s32 count);
extern void func_020059b4(u32 irq);
extern void func_02007f24(void);
void func_02008460(u32 *arg0) {
    arg0[2] = 0;
    arg0[1] = 0;
    arg0[0] = 0;
}

/* Wait for all or any requested event bits, return the bits, and clear the requested mask. */
u32 func_02008474(volatile u32 *event, u32 pattern, s32 mode, u32 clearBitPattern) {
    u32 matchedBits = 0;
    u32 interruptState = func_02008128();

    switch (mode) {
    case EVENT_WAIT_ALL:
        while ((*event & pattern) != pattern) {
            func_02006510((void *)(event + 1));
        }
        matchedBits = *event;
        break;
    case EVENT_WAIT_ANY:
        while ((*event & pattern) == 0) {
            func_02006510((void *)(event + 1));
        }
        matchedBits = *event;
        break;
    }

    if (matchedBits != 0) {
        *event &= ~clearBitPattern;
    }

    func_0200813c(interruptState);
    return matchedBits;
}

extern void func_02006560(void *, u32);
void func_0200851c(u8 *event, u32 flags) {
    /* Set event bits and wake waiting threads while interrupts are disabled. */
    u32 interruptState = func_02008128();
    if (flags != 0) {
        *(u32 *)event |= flags;
        func_02006560(event + 4, *(u32 *)event);
    }
    func_0200813c(interruptState);
}

void func_02008558(u8 arg0) {
    data_04000247 = arg0;
}

/* Fill words through DMA, optionally starting the transfer immediately, and wait for the channel. */
void func_02008568(u32 dmaChannel, u32 destination, u32 fillValue, u32 byteCount, u32 startImmediately) {
    if (byteCount == 0) {
        return;
    }
    {
        volatile u32 *controlRegister = (volatile u32 *)(DMA_IO_REGISTER_BASE + 0xb0 + ((dmaChannel * 3) + 2) * 4);
        while (*controlRegister & DMA_CONTROL_ENABLE_BUSY) {
        }
        {
            u32 wordCount = byteCount >> 2;
            if (startImmediately != 0) {
                func_01ff845c(dmaChannel, (const void *)fillValue, (void *)destination, DMA_FILL32_ENABLED_CONTROL | wordCount, DMA_SETUP_FILL_WORD | DMA_SETUP_READBACK);
            } else {
                func_01ff845c(dmaChannel, (const void *)fillValue, (void *)destination, DMA_FILL32_CONTROL | wordCount, DMA_SETUP_FILL_WORD | DMA_SETUP_READBACK | DMA_SETUP_KEEP_CHANNEL_0);
            }
        }
        while (*controlRegister & DMA_CONTROL_ENABLE_BUSY) {
        }
    }
}

/* Set up a 32-bit DMA copy and wait for the channel before and after programming it. */
void func_020085ec(u32 dmaChannel, u32 sourceAddress, u32 destinationAddress, u32 byteCount, u32 startImmediately) {
    if (byteCount == 0) {
        return;
    }
    func_02008ab4(dmaChannel, sourceAddress, byteCount, 0);
    {
        volatile u32 *controlRegister = (volatile u32 *)(0x04000000 + 0xb0 + ((dmaChannel * 3) + 2) * 4);
        while (*controlRegister & DMA_CONTROL_ENABLE_BUSY) {
        }
        {
            u32 wordCount = byteCount >> 2;
            if (startImmediately != 0) {
                func_01ff845c(dmaChannel, (const void *)sourceAddress, (void *)destinationAddress, DMA_COPY32_ENABLED_CONTROL | wordCount, DMA_SETUP_READBACK);
            } else {
                func_01ff845c(dmaChannel, (const void *)sourceAddress, (void *)destinationAddress, DMA_COPY32_CONTROL | wordCount, DMA_SETUP_READBACK | DMA_SETUP_KEEP_CHANNEL_0);
            }
        }
        while (*controlRegister & DMA_CONTROL_ENABLE_BUSY) {
        }
    }
}

void func_02008690(u32 channel, const void *source, void *destination, u32 byteCount, u32 enableNow) {
    volatile u32 *controlRegister;

    /* Configure a 16-bit DMA copy and wait for the channel to become idle. */
    if (byteCount == 0) {
        return;
    }

    func_02008ab4(channel, (u32)source, byteCount, 0);
    controlRegister = (volatile u32 *)(DMA_REGISTER_BASE + (channel * 3 + 2) * 4);
    while (*controlRegister & 0x80000000) {
    }

    if (enableNow != 0) {
        func_01ff845c(channel, source, destination, (byteCount >> 1) | 0x80000000, DMA_SETUP_READBACK);
    } else {
        func_01ff845c(channel, source, destination, byteCount >> 1, DMA_SETUP_READBACK | DMA_SETUP_KEEP_CHANNEL_0);
    }

    while (*controlRegister & 0x80000000) {
    }
}

void func_0200893c(u32);
void func_020058fc(u32, void (*)(void *), void *);
/* Configure a 32-bit DMA fill, optionally enabling it now and invoking a completion callback. */
void func_02008738(u32 channel, void *destination, const void *fillValue, u32 byteCount, void (*callback)(void *), void *callbackArg, u32 enableNow) {
    if (byteCount == 0) {
        if (callback) callback(callbackArg);
        return;
    }
    func_0200893c(channel);
    if (callback) {
        func_020058fc(channel, callback, callbackArg);
        if (enableNow) func_01ff845c(channel, fillValue, destination, (byteCount >> 2) | DMA_FILL32_ENABLED_IRQ_CONTROL, DMA_SETUP_FILL32);
        else func_01ff845c(channel, fillValue, destination, (byteCount >> 2) | DMA_FILL32_IRQ_CONTROL, DMA_SETUP_FILL32_KEEP_CHANNEL0);
    } else {
        if (enableNow) func_01ff845c(channel, fillValue, destination, (byteCount >> 2) | DMA_FILL32_ENABLED_CONTROL, DMA_SETUP_FILL32);
        else func_01ff845c(channel, fillValue, destination, (byteCount >> 2) | DMA_FILL32_CONTROL, DMA_SETUP_FILL32_KEEP_CHANNEL0);
    }
}

extern void func_0200893c(u32);
extern void func_020058fc(u32, void (*)(void *), void *);
/* Configure a 32-bit DMA copy, optionally starting it and invoking a completion callback. */
void func_02008840(u32 channel, const void *source, void *destination, u32 byteCount, void (*callback)(void *), void *callbackArg, u32 startNow) {
    func_02008ab4(channel, (u32)source, byteCount, 0);
    if (byteCount == 0) { if (callback) callback(callbackArg); return; }
    func_0200893c(channel);
    if (callback) {
        func_020058fc(channel, callback, callbackArg);
        if (startNow) func_01ff845c(channel, source, destination, (byteCount >> 2) | DMA_COPY32_ENABLED_IRQ_CONTROL, 0);
        else func_01ff845c(channel, source, destination, (byteCount >> 2) | DMA_COPY32_IRQ_CONTROL, DMA_SETUP_KEEP_CHANNEL0);
    } else {
        if (startNow) func_01ff845c(channel, source, destination, (byteCount >> 2) | DMA_COPY32_ENABLED_CONTROL, 0);
        else func_01ff845c(channel, source, destination, (byteCount >> 2) | DMA_COPY32_CONTROL, DMA_SETUP_KEEP_CHANNEL0);
    }
}

/* Wait for DMA completion with IRQs masked, then reset channel 0 with a dummy transfer. */
void func_0200893c(u32 dmaChannel) {
    u32 savedInterruptMask = func_02008128();
    volatile u32 *dmaControl = (volatile u32 *)(DMA_CONTROL_REGISTER_BASE + dmaChannel * DMA_CHANNEL_REGISTER_BYTES);

    while (*dmaControl & DMA_CONTROL_ENABLE_BUSY) {
    }

    if (dmaChannel == 0) {
        volatile u32 *dmaRegisters = (volatile u32 *)(DMA_REGISTER_BASE + dmaChannel * DMA_CHANNEL_REGISTER_BYTES);
        dmaRegisters[0] = 0;
        dmaRegisters[1] = 0;
        dmaRegisters[2] = DMA_CHANNEL_0_DUMMY_CONTROL;
    }

    func_0200813c(savedInterruptMask);
}

void func_02008998(u32 channel) {
    /* Stop a DMA channel and restore the channel-zero dummy transfer. */
    u32 interruptState = func_02008128();
    volatile u32 *control = (volatile u32 *)(DMA_CONTROL_REGISTER_BASE + channel * DMA_CHANNEL_REGISTER_BYTES);
    *control &= ~(DMA_START_TIMING_MASK | DMA_REPEAT);
    *control &= ~DMA_CONTROL_ENABLE_BUSY;
    (void)*control;
    (void)*control;
    if (channel == 0) {
        volatile u32 *registers = (volatile u32 *)(DMA_REGISTER_BASE + channel * DMA_CHANNEL_REGISTER_BYTES);
        registers[0] = 0; registers[1] = 0; registers[2] = DMA_CHANNEL_0_DUMMY_CONTROL;
    }
    func_0200813c(interruptState);
}

extern void func_02008998(u32);
/* Stop all four hardware DMA channels. */
void func_02008a00(void) {
    func_02008998(0);
    func_02008998(1);
    func_02008998(2);
    func_02008998(3);
}

void func_02008a28(s32 requestedChannel, u32 requestedTiming) {
    /* Terminate on a conflicting active DMA timing, allowing VBlank and HBlank together. */
    s32 channel;
    for (channel = 0; channel < DMA_LAST_CHANNEL; channel++) {
        u32 control, timing;
        if(channel == requestedChannel) continue;
        control = *(u32 *)(DMA_IO_REGISTER_BASE + channel * DMA_CHANNEL_REGISTER_BYTES + DMA_CONTROL_REGISTER_OFFSET);
        if ((control & DMA_CONTROL_ENABLE_BUSY) == 0) continue;
        timing = control & DMA_START_TIMING_MASK;
        if (timing == requestedTiming) continue;
        if (timing == DMA_START_VBLANK && requestedTiming == DMA_START_HBLANK) continue;
        if (timing == DMA_START_HBLANK && requestedTiming == DMA_START_VBLANK) continue;
        if (timing != DMA_START_MAIN_MEMORY_DISPLAY && timing != DMA_START_DISPLAY_FIFO && timing != DMA_START_CARD && timing != DMA_START_CARTRIDGE && timing != DMA_START_GEOMETRY_FIFO && timing != DMA_START_VBLANK && timing != DMA_START_HBLANK) continue;
        func_02008414();
    }
}

void func_02008ab4(s32 channel, u32 sourceAddress, u32 byteCount, u32 sourceMode) {
    /* Terminate if either end of a channel-zero DMA source range is in a forbidden region. */
    u32 startRegion;
    u32 endRegion;
    if (channel != 0) {
        return;
    }
    startRegion = sourceAddress & DMA_ADDRESS_REGION_MASK;
    if (sourceMode != 0) {
        if (sourceMode == DMA_SOURCE_DECREMENT) {
            sourceAddress -= byteCount;
        }
    } else {
        sourceAddress += byteCount;
    }
    endRegion = sourceAddress & DMA_ADDRESS_REGION_MASK;
    if (startRegion == DMA_IO_REGISTER_BASE || startRegion >= DMA_CARTRIDGE_REGION_BASE || endRegion == DMA_IO_REGISTER_BASE || endRegion >= DMA_CARTRIDGE_REGION_BASE) {
        func_02008414();
    }
}

/* Start an asynchronous geometry FIFO transfer using FIFO interrupts to feed DMA. */
void func_02008b08(s32 channel, u32 source, u32 size, void (*callback)(void *), void *callbackArg) {
    u32 interruptState;
    if (size == 0) { if (callback) callback(callbackArg); return; }
    while (data_0215d17c[GX_DMA_BUSY]) {}
    while (!(((*(volatile u32 *)GX_DMA_STATUS_ADDR & GX_DMA_FIFO_STATUS_MASK) >> GX_DMA_FIFO_STATUS_SHIFT) & GX_DMA_FIFO_LESS_THAN_HALF)) {}
    data_0215d17c[GX_DMA_BUSY] = 1;
    data_0215d17c[GX_DMA_CHANNEL] = channel;
    data_0215d17c[GX_DMA_SOURCE] = source;
    data_0215d17c[GX_DMA_REMAINING] = size;
    data_0215d17c[GX_DMA_CALLBACK] = (u32)callback;
    data_0215d17c[GX_DMA_CALLBACK_ARG] = (u32)callbackArg;
    func_02008ab4(channel, source, size, 0);
    func_0200893c(channel);
    interruptState = func_02008128();
    data_0215d17c[GX_DMA_SAVED_FIFO_IRQ_MODE] = (*(volatile u32 *)GX_DMA_STATUS_ADDR & GX_DMA_FIFO_IRQ_MODE_MASK) >> GX_DMA_FIFO_IRQ_MODE_SHIFT;
    data_0215d17c[GX_DMA_SAVED_IRQ_HANDLER] = func_02005870(GX_DMA_FIFO_IRQ);
    *(volatile u32 *)GX_DMA_STATUS_ADDR = (*(volatile u32 *)GX_DMA_STATUS_ADDR & ~GX_DMA_FIFO_IRQ_MODE_MASK) | GX_DMA_FIFO_IRQ_LESS_THAN_HALF;
    func_020057e8(GX_DMA_FIFO_IRQ, func_02008bf4);
    func_020059b4(GX_DMA_FIFO_IRQ);
    func_02008bf4();
    func_0200813c(interruptState);
}

