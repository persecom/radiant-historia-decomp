#ifndef DMA_SETUP_H
#define DMA_SETUP_H

/* Delay between synchronous power-off retries, in OS_SpinWait cycles. */
enum { PM_POWER_OFF_RETRY_CYCLES = 0x51d23 };

/* ARM9 DMA register layout and internal setup options. */
enum DmaSetupConstant {
    DMA_IO_REGISTER_BASE = 0x04000000,
    DMA_CONTROL_REGISTER_OFFSET = 0xb8,
    DMA_REGISTER_BASE = 0x040000b0,
    DMA_START_VBLANK = 0x08000000,
    DMA_START_HBLANK = 0x10000000,
    DMA_START_CARTRIDGE = 0x30000000,
    DMA_START_GEOMETRY_FIFO = 0x38000000,
    DMA_CONTROL_REGISTER_BASE = 0x040000b8,
    DMA_LAST_CHANNEL = 3,
    /* Channel zero cannot read I/O or the cartridge address space. */
    DMA_ADDRESS_REGION_MASK = 0xff000000,
    DMA_CARTRIDGE_REGION_BASE = 0x08000000,
    DMA_SOURCE_DECREMENT = 0x00800000,
    DMA_START_TIMING_MASK = 0x38000000,
    DMA_START_CARD = 0x28000000,
    DMA_START_MAIN_MEMORY_DISPLAY = 0x18000000,
    DMA_START_DISPLAY_FIFO = 0x20000000,
    DMA_REPEAT = 0x02000000,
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
/* Fixed-source, fixed-destination halfword DMA triggered by game-card requests. */
#define DMA_CARD_RECEIVE_CONTROL 0xaf000001U
#define DMA_SOURCE_FIXED 0x01000000U

#endif
