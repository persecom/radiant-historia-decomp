#ifndef DMA_SETUP_H
#define DMA_SETUP_H

/* ARM9 DMA register layout and internal setup options. */
enum DmaSetupConstant {
    DMA_REGISTER_BASE = 0x040000b0,
    DMA_CHANNEL_REGISTER_BYTES = 12,
    DMA_FILL_REGISTER_BASE = 0x040000e0,
    DMA_SETUP_SKIP_IRQ_GUARD = 1,
    DMA_SETUP_READBACK = 2,
    DMA_SETUP_KEEP_CHANNEL_0 = 4,
    DMA_SETUP_FILL_WORD = 0x10,
    DMA_SETUP_FILL_HALFWORD = 0x20
};
/* DMA control words use bit 31 as enable/busy; transfers count 32-bit words. */
#define DMA_CONTROL_ENABLE_BUSY 0x80000000U
#define DMA_CHANNEL_0_DUMMY_CONTROL 0x81400001U

#endif
